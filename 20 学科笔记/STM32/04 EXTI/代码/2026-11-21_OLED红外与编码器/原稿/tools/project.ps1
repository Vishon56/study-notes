param(
    [ValidateSet('Configure', 'Build', 'Rebuild', 'Flash', 'Probe')]
    [string]$Action = 'Build',
    [switch]$DryRun
)

$ErrorActionPreference = 'Stop'
$projectRoot = Split-Path -Parent $PSScriptRoot
$config = Get-Content -LiteralPath (Join-Path $projectRoot '.vscode\toolchain.json') -Raw -Encoding UTF8 | ConvertFrom-Json
$utf8 = New-Object System.Text.UTF8Encoding($false)

function Write-ChangedText([string]$Path, [string]$Text) {
    if (!(Test-Path -LiteralPath $Path) -or [IO.File]::ReadAllText($Path) -cne $Text) {
        [IO.File]::WriteAllText($Path, $Text, $utf8)
    }
}

function Require-Tool([string]$Path) {
    if (!(Test-Path -LiteralPath $Path -PathType Leaf)) {
        throw "找不到工具：$Path。请检查 .vscode/toolchain.json 中的安装路径。"
    }
}

$hash = [Security.Cryptography.SHA256]::Create()
$key = [BitConverter]::ToString($hash.ComputeHash([Text.Encoding]::UTF8.GetBytes($projectRoot.ToLowerInvariant()))).Replace('-', '')
$hash.Dispose()
$projectMutex = New-Object Threading.Mutex($false, ('Local\STM32Project_' + $key))
$owned = $false

try {
    try { $owned = $projectMutex.WaitOne(300000) } catch [Threading.AbandonedMutexException] { $owned = $true }
    if (!$owned) { throw 'Another project task is still running. Please retry.' }
    if ($Action -eq 'Probe') {
        Require-Tool $config.programmer
        & $config.programmer -l stlink
        exit $LASTEXITCODE
    }

    Require-Tool $config.armclang
    if (!(Test-Path -LiteralPath (Join-Path $config.intellisenseInclude 'stdint.h'))) {
        throw '找不到 ARM 标准头文件。请检查 toolchain.json 中的 intellisenseInclude。'
    }

    # Hardware 位于 include 列表最前，同名共享模块让位于本地模块。
    $managedDirs = @('Hardware', 'user', 'my_lib', 'std_periph_driver')
    $sharedRoot = $null
    $sharedFiles = @()
    if ($config.sharedLibrary) {
        $sharedRoot = [IO.Path]::GetFullPath($config.sharedLibrary).TrimEnd('\')
        if (!(Test-Path -LiteralPath $sharedRoot -PathType Container)) {
            throw "找不到共享驱动目录：$sharedRoot。请检查 toolchain.json 的 sharedLibrary。"
        }
        $sharedFiles = @(Get-ChildItem -LiteralPath $sharedRoot -File -Recurse |
            Where-Object { $_.Extension -in '.c', '.h' } | Sort-Object FullName)
    }
    $localFiles = @(foreach ($dir in $managedDirs) {
        $path = Join-Path $projectRoot $dir
        if (Test-Path -LiteralPath $path -PathType Container) {
            Get-ChildItem -LiteralPath $path -File -Recurse |
                Where-Object { $_.Extension -in '.c', '.h' } | Sort-Object FullName
        }
    })
    # 启用共享库后，旧 my_lib 留作原稿备查，源文件统一从共享目录收录。
    if ($sharedRoot) {
        $localFiles = @($localFiles | Where-Object {
            !$_.FullName.StartsWith((Join-Path $projectRoot 'my_lib') + '\',
                [StringComparison]::OrdinalIgnoreCase)
        })
    }
    $hardwareRoot = (Join-Path $projectRoot 'Hardware') + '\'
    $hardwareFiles = @($localFiles | Where-Object {
        $_.FullName.StartsWith($hardwareRoot, [StringComparison]::OrdinalIgnoreCase)
    })
    $localModules = @($hardwareFiles | Select-Object -ExpandProperty BaseName -Unique)
    $sharedFiles = @($sharedFiles | Where-Object { $_.BaseName -notin $localModules })
    $allFiles = @($localFiles) + @($sharedFiles)
    $includeDirs = @('Hardware')
    $includeDirs += @($hardwareFiles | Where-Object Extension -eq '.h' | ForEach-Object {
        $_.DirectoryName.Substring($projectRoot.Length + 1).Replace('\', '/')
    })
    $includeDirs += @('user', 'std_periph_driver/inc')
    $includeDirs += @($localFiles | Where-Object Extension -eq '.h' | ForEach-Object {
        $_.DirectoryName.Substring($projectRoot.Length + 1).Replace('\', '/')
    })
    if ($sharedRoot) {
        $includeDirs += $sharedRoot.Replace('\', '/')
        $includeDirs += @($sharedFiles | Where-Object Extension -eq '.h' | ForEach-Object {
            $_.DirectoryName.Replace('\', '/')
        })
    }
    $includeDirs = @($includeDirs | Select-Object -Unique)
    $parseFlags = @('--target=arm-none-eabi', '-mcpu=cortex-m3', '-mthumb', '-std=c99',
        '-DSTM32F10X_MD', '-DUSE_STDPERIPH_DRIVER')
    $parseFlags += @($includeDirs | ForEach-Object { '-I' + $_ })
    $parseFlags += @('-isystem', $config.intellisenseInclude.Replace('\', '/'))
    Write-ChangedText (Join-Path $projectRoot 'compile_flags.txt') (($parseFlags -join "`n") + "`n")

    # 编译数据库为全部 .c 建立索引，让 F12 可找到尚未打开的实现文件。
    $commands = @($allFiles | Where-Object Extension -eq '.c' | Sort-Object FullName | ForEach-Object {
        $relative = $_.FullName.Replace('\', '/')
        if ($_.FullName.StartsWith($projectRoot + '\', [StringComparison]::OrdinalIgnoreCase)) {
            $relative = $_.FullName.Substring($projectRoot.Length + 1).Replace('\', '/')
        }
        [ordered]@{
            directory = $projectRoot.Replace('\', '/')
            file = $relative
            arguments = @($config.armclang.Replace('\', '/')) + $parseFlags + @('-c', $relative)
        }
    })
    Write-ChangedText (Join-Path $projectRoot 'compile_commands.json') ((ConvertTo-Json -InputObject $commands -Depth 5) + "`n")

    $settingsPath = Join-Path $projectRoot '.vscode\settings.json'
    $settings = Get-Content -LiteralPath $settingsPath -Raw -Encoding UTF8 | ConvertFrom-Json
    $settings.'stm32cube-ide-clangd.path' = $config.clangd
    Write-ChangedText $settingsPath (($settings | ConvertTo-Json -Depth 6) + "`n")

    $projectFile = Join-Path $projectRoot 'template.uvprojx'
    [xml]$project = Get-Content -LiteralPath $projectFile -Raw -Encoding UTF8
    $target = $project.Project.Targets.Target
    $target.TargetOption.TargetArmAds.Cads.VariousControls.IncludePath =
        (($includeDirs | ForEach-Object {
            if ([IO.Path]::IsPathRooted($_)) { $_.Replace('/', '\') }
            else { '.\' + $_.Replace('/', '\') }
        }) -join ';')
    foreach ($dir in @($managedDirs) + @('goat-shared')) {
        $group = @($target.Groups.Group | Where-Object GroupName -eq $dir)[0]
        if ($null -eq $group) {
            $group = $project.CreateElement('Group')
            $name = $project.CreateElement('GroupName')
            $name.InnerText = $dir
            [void]$group.AppendChild($name)
            [void]$group.AppendChild($project.CreateElement('Files'))
            [void]$target.Groups.AppendChild($group)
        }
        $filesNode = $group.SelectSingleNode('Files')
        $filesNode.RemoveAll()
        $groupFiles = @($localFiles | Where-Object {
            $_.FullName.StartsWith((Join-Path $projectRoot $dir) + '\', [StringComparison]::OrdinalIgnoreCase)
        })
        if ($dir -eq 'goat-shared') { $groupFiles = $sharedFiles }
        foreach ($file in @($groupFiles | Sort-Object FullName)) {
            $filePath = $file.FullName
            if ($file.FullName.StartsWith($projectRoot + '\', [StringComparison]::OrdinalIgnoreCase)) {
                $filePath = '.\' + $file.FullName.Substring($projectRoot.Length + 1)
            }
            $node = $project.CreateElement('File')
            foreach ($pair in @(@('FileName', $file.Name), @('FileType', $(if ($file.Extension -eq '.c') { '1' } else { '5' })), @('FilePath', $filePath))) {
                $child = $project.CreateElement($pair[0])
                $child.InnerText = $pair[1]
                [void]$node.AppendChild($child)
            }
            [void]$filesNode.AppendChild($node)
        }
    }
    $writerSettings = New-Object System.Xml.XmlWriterSettings
    $writerSettings.Indent = $true
    $writerSettings.Encoding = $utf8
    $memory = New-Object System.IO.MemoryStream
    $writer = [System.Xml.XmlWriter]::Create($memory, $writerSettings)
    $project.Save($writer)
    $writer.Close()
    Write-ChangedText $projectFile ($utf8.GetString($memory.ToArray()))
    $memory.Dispose()
    Write-Host ("配置就绪：{0} 个 C 文件，{1} 个头文件目录。" -f $commands.Count, $includeDirs.Count)
    if ($Action -eq 'Configure') { exit 0 }

    Require-Tool $config.uv4
    $objects = Join-Path $projectRoot 'Objects'
    New-Item -ItemType Directory -Path $objects -Force | Out-Null
    $logFile = Join-Path $objects 'vscode-build.log'
    # 清空旧日志，失败时不能把上一次的成功记录误认成本次成功。
    [IO.File]::WriteAllText($logFile, '', $utf8)
    $buildSwitch = if ($Action -eq 'Rebuild') { '-r' } else { '-b' }
    $buildArgs = "$buildSwitch `"$projectFile`" -t `"default`" -o `"$logFile`" -j0"
    $process = Start-Process -FilePath $config.uv4 -ArgumentList $buildArgs -WorkingDirectory $projectRoot -WindowStyle Hidden -Wait -PassThru
    $buildLog = [IO.File]::ReadAllText($logFile)
    Write-Host $buildLog
    # Keil: 0=成功，1=仅警告，2及以上=失败。还须核对本次日志和产物。
    if ($process.ExitCode -gt 1 -or $buildLog -notmatch '\b0 Error\(s\)') {
        throw "编译失败（退出码 $($process.ExitCode)）。已停止，未执行烧录。"
    }
    $hexFile = Join-Path $objects 'template.hex'
    $axfFile = Join-Path $objects 'template.axf'
    if (!(Test-Path -LiteralPath $hexFile) -or !(Test-Path -LiteralPath $axfFile)) {
        throw '本次构建没有生成 HEX/AXF，已停止。'
    }
    if ($Action -ne 'Flash') { exit 0 }

    Require-Tool $config.programmer
    $flashArgs = @('-c', 'port=SWD', 'freq=1000', 'mode=NORMAL', 'reset=SWrst', '-w', $hexFile, '-v', '-rst')
    if ($DryRun) {
        Write-Host '烧录命令预览（未连接目标、未写入）：'
        Write-Host ('"' + $config.programmer + '" ' + (($flashArgs | ForEach-Object { '"' + $_ + '"' }) -join ' '))
        exit 0
    }
    # 明确选中“编译并烧录”才会到这里；编译、下载或校验失败均返回失败状态。
    & $config.programmer @flashArgs
    if ($LASTEXITCODE -ne 0) { throw "烧录或校验失败（退出码 $LASTEXITCODE）。请检查 ST-LINK、供电和 SWD 接线。" }
    Write-Host '烧录、校验及复位命令执行成功。'
    exit 0
} catch {
    Write-Host ('错误：' + $_.Exception.Message) -ForegroundColor Red
    exit 1
}
finally {
    if ($owned) { $projectMutex.ReleaseMutex() }
    $projectMutex.Dispose()
}
