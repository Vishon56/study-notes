---
tags: [Cpp, 二维vector, 枚举, 模拟, 函数]
类型: 题目笔记
日期: 2026-10-22
状态: 提示后完成，待独立复写
aliases: [MAJSTOR, 剪刀石头布最高得分]
---

# P7184 MAJSTOR：固定一轮，比较三种选择

> [!abstract] 先抓住这一句话
> 实际分：照着sven原来的出拳逐个计分。最高分：固定一轮，让Sven分别假设出S、P、R，先算每种选择对所有朋友的总分，再选最大的一个；下一轮重新统计。

## 当前代码已经修正了什么

1. **存储与取值一致**：朋友按n行、轮次按r列，输入两层范围for都加引用，比较时用friends[j][i]。
2. **三种候选分别累计**：scores有3个元素，SPR[k]是候选手势，scores[k]保存它的得分；胜2分和平1分都计算。
3. **累计范围正确**：当前本地稿已把scores放进i循环；maxi在j循环结束后，每轮只加一次最大值。

以上是本轮实际读取的最终稿现状，不把早期聊天错误当作当前代码仍有的问题。整理版只补显式algorithm头文件、把i/j改为size_t，并将scores(3)写成scores(3, 0)说明初值；这些不改变当前正确算法。源文件与原注释保留，不回写。

## 题目到底让你计算哪两件事

来源：[洛谷P7184 · CRCI2008-2009 MAJSTOR](https://www.luogu.com.cn/problem/P7184)。本轮依据用户给定的完整题面与源码整理，不是蓝桥杯原题，也未在线提交。

- r轮，n位朋友，1≤r,n≤50。输入依次为r、Sven长为r的出拳串、n、n位朋友各长为r的出拳串。
- S剪刀胜P布，P布胜R石头，R石头胜S剪刀。Sven胜得2分，平得1分，负得0分。
- 第一行输出原出拳记录下的总分；第二行假定朋友出拳不变，Sven每轮可以重新选择手势，输出最高总分。

**同一轮只选一种手势，同时面对所有朋友；不同轮允许选择不同手势。** 不能对朋友0出剪刀、对朋友1又改出布，也不要求整场始终出同一个手势。

主讲样例2：

```text
5
SSPPR
2
PPRRS
RRSSP
```

输出：

```text
10
15
```

## 1. 把二维vector当作“每行是一位朋友的记录”

```cpp
vector<vector<char>> friends(n, vector<char>(r)); // n行r列
```

先有一个含r个字符的行容器，再创建n行。因此外层容器里的每个元素本身又是一个vector<char>。这里画的是逻辑矩阵，不据此推断不同内层vector在物理内存中连续。

| 表达式 | 取到什么 | 本题含义 |
|---|---|---|
| friends | 整个二维容器 | 所有朋友的记录 |
| friends[j] | 第j行，一个vector<char> | 第j位朋友的所有轮次 |
| friends[j][i] | 第j行的第i个char | 第j位朋友在第i轮的手势 |
| friends.size() | 外层元素数 | 行数n，即朋友人数 |
| friends[j].size() | 第j行的元素数 | 列数r，即这位朋友的轮数 |
| sven.size() | string正文字符数 | Sven的轮数r |

`[]`的作用是取出一个元素；它不固定表示“列”。第一次取出一整行，对这一行调用size才得到该行的列数。普通char a[50][50]没有.size成员函数；vector与string提供这个函数。sizeof(vector对象)是容器对象本身的字节数，不能拿来当行数或列数。

![[20 学科笔记/C++/代码/10月22日/assets/P7184_二维矩阵与下标.svg]]

### 为什么i先循环，取值却是[j][i]

i表示轮次，也就是“先选哪一列”；j表示朋友，也就是“沿当前列向下检查哪一行”。**先循环哪一个变量，不决定下标必须按哪个顺序写。下标顺序由存储结构决定。**

固定i后，要把这一列中的所有朋友检查完，所以j的上界是friends.size()。一列有多少个元素，取决于行数n，不是列数r。若写j < friends[j].size()，你拿到的是第j行的长度r；当j超出朋友人数，条件求值时friends[j]本身就已经越界。

### size_t与.size()是两件事

size_t是一种表示大小、长度、下标的无符号整数类型；这里用它与.size()返回的无符号计数配合，消除int与无符号数比较的警告。不是因为i定义成size_t，sven才“获得了”size函数：size函数本来就属于string/vector。

size返回**数量，不是最后下标**。5个元素的有效下标为0～4。当前题目很小，原稿int循环没有因此算错；整理版换类型是为了明确计数类型。本题不需要负下标，不要将size_t当作能自然表示-1的有符号整数。

### 输入为什么两层都要加&

```cpp
for (auto &x : friends) {
    for (auto &y : x) {
        cin >> y;
    }
}
```

x引用原容器中的一整行，y引用该行里的一个字符；cin才能写到原容器中。若去掉外层&，x是一行副本；即使内层有&，也只改了副本。若外层有&、内层没&，y仍是单个字符的副本。当前本地稿两层都已正确加上引用。

## 2. 一次处理一轮：i、j、k各有自己的对象

| 变量 | 正在选择什么 | 变化时保持什么不变 |
|---|---|---|
| i | 当前轮次/列 | 进入本轮后，对手这一列出拳固定 |
| j | 当前朋友/行 | 本轮i不变 |
| k | Sven的候选手势S/P/R | 本轮i与当前朋友j不变 |

外层i确定一轮，中层j逐位朋友累计，内层k把三种假设都计算一遍。不是让Sven真的在一轮中同时出三种手势，而是在计算三份备选方案。

```cpp
string SPR = "SPR";
```

| k | SPR[k] | scores[k]在记录什么 |
|---|---|---|
| 0 | S | 假设本轮始终出剪刀，对已统计朋友的总分 |
| 1 | P | 假设本轮始终出布，对已统计朋友的总分 |
| 2 | R | 假设本轮始终出石头，对已统计朋友的总分 |

处理完某位朋友后，scores[k]仍是**同一种候选手势**的累计分，不能混入其他手势的分数。这样才保证最终选一个手势同时面对所有朋友。

![[20 学科笔记/C++/代码/10月22日/assets/P7184_三层循环与候选得分.svg]]

### bool判断怎样变成2分、1分、0分

```cpp
scores[k] += 2 * isWin(SPR[k], friends[j][i])
             + isTie(SPR[k], friends[j][i]);
```

isWin(a,b)判断a是否战胜b，isTie(a,b)判断双方是否相同。这两个函数返回bool；参与整数运算时，true为1、false为0：赢时2×1+0=2，平时2×0+1=1，输时两项均0。a必须是Sven的候选手势，b是朋友的手势，不能反过来。原isTie注释沿用了isWin的文字，但函数体实际做平局判断，原注释仍保留。

实际分使用sven[i]，候选分使用SPR[k]。i可能大于2，不能用SPR[i]来枚举手势；k才是0、1、2三个候选下标。scores[3]也不是“第3种”，因为3个元素只有0、1、2三个有效下标。

### 为什么maxi必须在j循环结束后再加

每种候选对所有朋友的分数统计完，才知道该轮选谁最好。图中本轮三种总分为2、3、1，所以选择P，给maxi加3。如果在j循环内部加max，就会把处理第一位朋友时的最大值2，和处理完两位朋友后的最大值3重复相加成5。

样例2每一轮最高都为3，所以最高总分15；实际给定SSPPR每轮都是2分，总分10。可以选择PPRRS得到15分，但“选出策略”不是本题的输出要求。

## 3. scores为什么要每轮重新创建

```cpp
for (size_t i = 0; i < sven.size(); i++) {
    vector<int> scores(3, 0);
    // 先统计本轮所有朋友，再把本轮最大分加到maxi
}
```

vector<int> scores(3)本来就会创建3个初值为0的元素，写成(3,0)只是把初值表达得更明确。真正关键是它在i循环里：**每进入新一轮，都从[0,0,0]开始统计。**

![[20 学科笔记/C++/代码/10月22日/assets/P7184_每轮清零与累计范围.svg]]

可以用一个计分上界自查：总共n×r次对阵，每次最多2分，任一总分都不应超过2nr。这个上界能发现图中6>4的重复计分，但不是完整正确性证明。

| 状态 | 统计范围 | 放在哪里初始化 |
|---|---|---|
| sven_score | 整场实际得分 | i循环外，只初始化一次 |
| maxi | 各轮最高分之和 | i循环外，只初始化一次 |
| scores[0..2] | 当前一轮三种选择的得分 | i循环内、j循环外，每轮初始化 |

如果把scores放在j循环里，就只剩当前朋友的候选分，无法累计全体朋友；放在i循环外，又会混入上轮得分。因此它必须恰好处于“本轮开始、尚未遍历朋友”的位置。

## 4. 为什么逐轮选择就能得到整场最高分

朋友出拳已固定，各轮之间没有“某手势只能出几次”之类的限制，因此本轮选什么不会影响下一轮的得分。每轮先取能得到的最高分，再相加，就能实现整场最高分。

设p(a,b)为a对b的单次得分，a_i是Sven在第i轮选的手势：

$$
\max_{a_0,\ldots,a_{r-1}}\sum_{i=0}^{r-1}\sum_{j=0}^{n-1}p(a_i,\mathrm{friends}[j][i])
=\sum_{i=0}^{r-1}\max_{a\in\{S,P,R\}}\sum_{j=0}^{n-1}p(a,\mathrm{friends}[j][i]).
$$

先对同一轮的所有朋友求和，再选手势；再把各轮相加。不能在同一轮对每个朋友分别选最优手势。程序只需3nr次候选判断，时间O(nr)，存储朋友记录O(nr)，候选得分额外O(1)。单项总分最多5000，int足够。

## 5. 完整整理版与原稿

整理版保留原三层循环、变量名、胜负函数和全部原注释；只显式包含algorithm、改i/j为size_t、把scores的零初值写出。注意当前原稿的scores已经位于i循环内，并不是待修复的错误版本。

```cpp
#include <iostream>
#include <string>
#include <vector>
#include <algorithm> // max


using namespace std;
bool isWin(char a, char b) { // whether a beat b
    if((a == 'S'&&b == 'P')||(a == 'P'&&b == 'R')||(a == 'R'&&b == 'S')) {
        return true;
    }
    else return false;
}
bool isTie(char a, char b) { // whether a beat b
    if(a == b) {
        return true;
    }
    else return false;
}
void score_sven(string &sven,vector<vector<char>> &friends) {
    int sven_score = 0;
    int maxi = 0;
    string SPR = "SPR";
    
    for(size_t i = 0;i < sven.size(); i++) {//列
        vector<int> scores(3, 0); // 只统计本轮；每轮重新清零
        for(size_t j =0; j < friends.size(); j++) {//行 friend[j].size才是列
            if(isWin(sven[i], friends[j][i])) sven_score += 2;
            else if(isTie(sven[i], friends[j][i])) sven_score += 1;
            for(int k = 0;k < 3; k ++) {
               scores[k] += 2 * isWin(SPR[k], friends[j][i])
             + isTie(SPR[k], friends[j][i]);
            }    
        }
        maxi += max(scores[0], max(scores[1], scores[2]));
     }
    cout << sven_score << endl;
    cout << maxi << endl;
    return;
}

int main() {
    int r;
    cin >> r;
    string sven;
    cin >> sven;
    int n;
    cin >> n;

    vector<vector<char>> friends(n, vector<char> (r)); // n行r列
    for(auto &x : friends) {
        for (auto &y : x) { //引用
            cin >> y;
        }
    }

    
    score_sven(sven, friends);
    return 0;
}
```

整理版文件：[P7184_MAJSTOR.cpp](P7184_MAJSTOR.cpp)。

> [!note]- 展开用户当前原稿（字节归档，不回写源文件）
> 来源：`D:\CPPs\.vscode\P7184.cpp`；原始副本：[原始/P7184.cpp](原始/P7184.cpp)。
> SHA-256：`3D9AD251703449FC9029E5699B85E5CCEA25EEB123FBDE1DE2AF82E07CF2B797`。
>
> ```cpp
> #include <iostream>
> #include <string>
> #include <vector>
>
>
> using namespace std;
> bool isWin(char a, char b) { // whether a beat b
>     if((a == 'S'&&b == 'P')||(a == 'P'&&b == 'R')||(a == 'R'&&b == 'S')) {
>         return true;
>     }
>     else return false;
> }
> bool isTie(char a, char b) { // whether a beat b
>     if(a == b) {
>         return true;
>     }
>     else return false;
> }
> void score_sven(string &sven,vector<vector<char>> &friends) {
>     int sven_score = 0;
>     int maxi = 0;
>     string SPR = "SPR";
>     
>     for(int i = 0;i < sven.size(); i++) {//列
>         vector<int> scores(3);
>         for(int j =0; j < friends.size(); j++) {//行 friend[j].size才是列
>             if(isWin(sven[i], friends[j][i])) sven_score += 2;
>             else if(isTie(sven[i], friends[j][i])) sven_score += 1;
>             for(int k = 0;k < 3; k ++) {
>                scores[k] += 2 * isWin(SPR[k], friends[j][i])
>              + isTie(SPR[k], friends[j][i]);
>             }    
>         }
>         maxi += max(scores[0], max(scores[1], scores[2]));
>      }
>     cout << sven_score << endl;
>     cout << maxi << endl;
>     return;
> }
>
> int main() {
>     int r;
>     cin >> r;
>     string sven;
>     cin >> sven;
>     int n;
>     cin >> n;
>
>     vector<vector<char>> friends(n, vector<char> (r)); // n行r列
>     for(auto &x : friends) {
>         for (auto &y : x) { //引用
>             cin >> y;
>         }
>     }
>
>     
>     score_sven(sven, friends);
>     return 0;
> }
> ```

## 6. 早期错误回顾：这些在当前稿中已修正

| 早期写法/误解 | 修正后的依据 |
|---|---|
| friends(r, vector<char>(n)) | 每行来自一位朋友，应n行r列 |
| 范围for不用& | 修改的是副本，输入不会写回原容器 |
| sizeof(vector)/sizeof(char)求宽度 | vector对象字节大小不是元素数量，使用size |
| j < friends[j].size()遍历朋友 | j是行下标，按friends.size()控制；不能先访问越界行再判断 |
| 以为带[]就是列、不带就是行 | []只是取元素，friends[j]取出一整行 |
| 空scores、访问scores[3] | 创建3个元素，仅下标0、1、2有效 |
| 用SPR[i]枚举候选 | i为轮次，候选用SPR[k] |
| 候选分只计算胜利 | 还要加平局的1分 |
| 在j循环里累加maxi | 全体朋友统计完，每轮只加一次max |
| scores放在i循环外 | 候选分只属于本轮，每轮必须重新清零 |

## 7. 本轮验证与下一次复习

- 当前用户稿与整理版都按C++17、-Wall -Wextra -Wpedantic并开启libstdc++下标断言编译。原稿有2处signed/unsigned比较警告；整理版无警告。
- 两版各48组检查通过：3个题目样例、9种单次手势组合、6组边界（混合对手、跨轮清零、三类对手均衡、50×50、单朋友多轮、单轮多朋友）、30组随机小场景。随机场景通过枚举整场3^r种策略，独立核对最高分。
- 三个样例的两行结果分别为(5,10)、(10,15)、(12,21)。当前原稿已与整理版输出一致，不仅是助手版本通过。
- 三张SVG已通过XML、矩阵字符/下标、候选得分与清零反例核对，并渲染PNG检查文字、箭头与边界。图中数据来自样例2与明确标出的两轮反例。
- 原始副本与源文件SHA-256相同，完整代码块与对应文件核对；相关笔记链接、图片路径、进度JSON已检查。未在线提交，未验排真实Obsidian阅读视图/手机/Code Runner。
- 能力状态仅记“提示后完成，待独立复写”，不将助手编译和测试当作独立掌握。

> [!tip] 三条要记住的结论
> 1. friends[j][i]先取朋友那一行，再取第i轮；j按朋友人数控制。
> 2. scores[k]是本轮固定出SPR[k]时，对所有朋友的总分；全体统计完才取最大值。
> 3. 整场累计量放i循环外，单轮累计量放i循环内、j循环外。

复习时先遮住代码：说出i/j/k各代表谁，再解释为什么交换两个下标会改变含义，最后独立把scores与maxi放回正确的括号层级。

[C++索引](../../README.md) · [字典：vector与常用STL](../../C++字典（呕心沥血版）.md#7. `vector` 与常用 STL) · [易错点](../../深坑！.md)
