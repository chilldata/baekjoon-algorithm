#include <stdio.h>

int main(void) {
    char str[101];
    scanf("%s", str);

    int cnt = 0;

    for (int i=0; str[i]!='\0'; i++) {
        cnt++;
    }

    printf("%d", cnt);
    
    return 0;
}