#include <stdio.h>

int main (void) {
    int k; // 정수 K
    scanf("%d", &k);

    int STACK[100001]; // 스택
    int top = -1;

    for (int i=0; i<k; i++) {
        int n;
        scanf("%d", &n);

        if (n != 0) { // 숫자가 0이 아닌경우 push
            top ++;
            STACK[top] = n;
        }

        else { // 숫자가 0인 경우에는 pop
            top--;
        }
    }

    int total = 0; // 총합
    for (int i=0; i<=top; i++) { // 합을 모두 구한다.
        total += STACK[i];
    }

    printf("%d", total);

    return 0;
}