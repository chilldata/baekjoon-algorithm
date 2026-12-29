#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TABLE_SIZE 200003

typedef struct Node {
    char url[21]; // 사이트 주소. 최대 20글자이고 '\0'도 포함해야 한다. 
    char password[21]; // 비밀번호. 최대 20글자이고 '\0'도 포함해야 한다. 
    int occupied; // 배열이 사용중인지 아닌지 판단하는 변수. 
} Node;

// Node 구조체 저장하는 해시 테이블 
Node hash_table[TABLE_SIZE];

int hash(char *url) {

    int hash_value = 0;

    for (int i = 0; url[i] != '\0'; i++) {
        hash_value = (hash_value * 31 + url[i]) % TABLE_SIZE;
    }

    return hash_value;
}

void insert(char *url, char *password) {

    // 해시 인덱스 계산
    int idx = hash(url);

    // 현재 인덱스가 occupied인 경우 계속 반복한다
    while (hash_table[idx].occupied==1) {

        // occupied된 경우이므로 다음 인덱스로 이동한다
        idx = (idx + 1) % TABLE_SIZE;
    }

    // occupied가 되어있지 않은 경우 주소와 비밀번호를 복사한다. 
    strcpy(hash_table[idx].url, url);
    strcpy(hash_table[idx].password, password);
    // 그리고 해당 인덱스를 사용중인 상태로 변경한다.
    hash_table[idx].occupied = 1;
}

char *search(char *url) {

    // 입력 받은 주소의 해시 인덱스 계산한다 
    int idx = hash(url);

    // 현재 인덱스가 사용 중인 동안 반복
    while (hash_table[idx].occupied==1) {

        // 사이트 주소가 입력받은 주소와 일치하는지 비교
        if (strcmp(hash_table[idx].url, url)==0) {

            // 일치하면 비밀번호 반환
            return hash_table[idx].password;
        }

        // 일치하지 않으면 다음 인덱스로 이동
        idx = (idx+1) % TABLE_SIZE;
    }

    // 값을 찾지 못한 경우
    return NULL;
}

int main(void) {

    int N, M;
    scanf("%d %d", &N, &M);

    char url[21];
    char password[21];

    // 사이트 주소와 비밀번호 저장
    for (int i = 0; i < N; i++) {

        scanf("%20s %20s", url, password);

        insert(url, password);
    }

    // 사이트 주소를 이용하여 비밀번호 탐색
    for (int i = 0; i < M; i++) {

        scanf("%20s", url);

        char *result = search(url);

        printf("%s\n", result);
    }

    return 0;
}