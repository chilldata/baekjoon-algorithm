#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TABLE_SIZE 100003

typedef struct Node {
    char url[21]; // 사이트 주소. 최대 20글자이고 '\0'도 포함해야 한다. 
    char password[21]; // 비밀번호. 최대 20글자이고 '\0'도 포함해야 한다. 
    struct Node *next;
} Node;

// 해시테이블 선언. 
Node *hash_table[TABLE_SIZE]; 

// 해시 함수. 
// 사이트 주소를 전달받아 사이트가 저장될 배열의 인덱스 반환 
int hash(char *url) {

    int hash_value = 0;

    // 반복문을 이용하여 문자열의 각 문자에 접근한다.
    for (int i=0; url[i]!='\0'; i++) {
        // 31은 해싱충돌을 방지하기 위한 숫자이다.
        // 31을 매번 곱하면 자료형을 벗어날 수 있기에 TABLE_SIZE로 나눈 나머지로 처리한다. 
        hash_value = (hash_value * 31 + url[i]) % TABLE_SIZE;
    }

    return hash_value;
}

// 주소와 비밀번호를 전달받아 해시 테이블에 저장하는 함수 
void insert(char *url, char *password) {

    // 해시 함수를 호출하여 index를 계산
    int idx = hash(url);

    // 새로운 노드를 생성
    Node *newnode =  malloc(sizeof(Node));

    // newnode 초기화
    strcpy(newnode->url, url); // 사이트 주소 복사
    strcpy(newnode->password, password); // 비밀번호 복사

    // 새로운 노드의 next에 기존 노드 주소 저장
    newnode->next = hash_table[idx];

    // 해시 테이블에 새로운 노드 주소 저장 
    hash_table[idx] = newnode;
}

char *search(char *url) {
    // 해시 함수를 호출하여 인덱스 계산
    int idx = hash(url);

    // 해당 인덱스의 첫 번째 노드 주소를 curr에 저장
    // curr는 next를 따라 계속 연결리스트를 탐색하는 포인터 
    Node *curr = hash_table[idx];

    // 연결리스트 끝까지 반복한다.
    while (curr!=NULL) {

        // 만약 두 비교 문자열이 같으면 0이 나온다.
        if (strcmp(curr->url, url)==0) {
            return curr->password; // 일치하는 경우 현재 노드의 비밀번호를 반환한다
        }

        // 문자열이 서로 다른 경우 next로 포인터 이동 
        curr = curr->next;
    }

    // 값을 찾지 못한 경우
    return NULL;
}

int main(void) {
    int N, M;
    scanf("%d %d", &N, &M);

    char url[21];
    char password[21];

    for (int i=0; i<N; i++) {

        // 사이트 주소와 비밀번호 입력받기
        scanf("%20s %20s", url, password);

        // 해시 테이블에 데이터 삽입
        insert(url, password);
    }

    for (int i=0; i<M; i++) {
        // 찾으려는 사이트 주소 입력받기
        scanf("%20s", url);

        // search 함수를 호출하여 비밀번호 주소를 result에 저장
        char *result = search(url);

        // 비밀번호 출력하기
        printf("%s\n", result);
    }

    return 0;
}