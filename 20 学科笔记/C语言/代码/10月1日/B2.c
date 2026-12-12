#include <stdio.h>
int main () {
    int number;
    printf("pls enter ur numbers:");
    scanf("%d", &number );
    int arr[99];
    int index = 0;
    if(number == 0) {
        printf("0");
        return 0;
    }
    else {
        while(number!=0) {
            arr[index] = number % 2;
            number = number / 2;
            index ++;

        }
        for (int i = index-1;i >= 0; i --) {
            printf("%d", arr[i]);
        }
        printf("\n");
        return 0;
    }
}
