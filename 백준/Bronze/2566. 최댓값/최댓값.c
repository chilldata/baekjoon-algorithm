#include <stdio.h>

int main(void) {
    // 2차원 배열 선언 
    int arr[9][9];

    // 입력 받는 부분 
    for (int i=0; i<9; i++) {
        for (int j=0; j<9; j++) {
            scanf("%d", &arr[i][j]);
        }
    }

    int mx = arr[0][0];
    int mx_row = 0;
    int mx_col = 0;

    for (int i=0; i<9; i++) {
        for (int j=0; j<9; j++) {
            if (arr[i][j]>mx) {
                mx = arr[i][j];
                mx_row = i;
                mx_col = j;
            }
        }
    }

    printf("%d\n", mx);
    printf("%d %d", mx_row+1, mx_col+1);
    
    return 0;
}