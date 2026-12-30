#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TABLE_SIZE 20003
#define BLOOM_SIZE 100003

typedef struct Node {
    char word[501]; // 문자열 변수 
    int occupied; // 배열이 사용중인지 아닌지 판단하는 변수. 
} Node;

// 해시 테이블
Node hash_table[TABLE_SIZE];

// 블룸 필터 
// unsigned char는 음수가 없는 작은 정수를 저장하는 자료형이다.
// 어처피 0과 1 밖에 저장하지 않을거기에 사용한다.
unsigned char bloom_filter[BLOOM_SIZE];

// 첫번째 해시 함수 - 31을 곱하는 방식 이용 
int hash1(char *word) {

    int hash_value = 0;

    // 문자열의 마지막까지 반복
    for (int i=0; word[i]!='\0'; i++) {
        // 해시 처리 
        hash_value = (hash_value * 31 + word[i]) % BLOOM_SIZE;
    }

    return hash_value;
}

// 두 번째 해시 함수 - 37을 곱하는 방식 이용
int hash2(char *word) {

    int hash_value = 0;

    // 문자열의 마지막까지 반복
    for (int i=0; word[i]!='\0'; i++) {
        // 해시 처리 
        hash_value = (hash_value * 37 + word[i]) % BLOOM_SIZE;
    }

    return hash_value;
}

// 블룸 필터 삽입함수
// hash1과 hash2를 이용해서 각각 인덱스를 계산하고
// 해당 위치를 모두 1로 변경한다.
void bloom_insert(char *word) {

    // 첫 번째 해시 인덱스 계산
    int idx1 = hash1(word);

    // 두 번째 해시 인덱스 계산
    int idx2 = hash2(word);

    // 각 인덱스에 해당하는 위치에 1로 변경 
    bloom_filter[idx1] = 1;
    bloom_filter[idx2] = 1;
}

int bloom_search(char *word) {

    // 두 해시 인덱스 계산
    int idx1 = hash1(word);
    int idx2 = hash2(word);

    // 두 위치가 모두 1인지 확인. 
    if (bloom_filter[idx1]==1 && bloom_filter[idx2]==1) {

        return 1; // 존재할 가능성이 있음
    }
    
    // 두 위치중 하나라도 0인 경우에는 확실히 존재하지 않음 
    return 0;  
}

// 실제 문자열을 저장할 해시 테이블의 인덱스 계산
int hash(char *word) {

    int hash_value = 0;

    for (int i=0; word[i]!='\0'; i++) {
        hash_value = (hash_value * 31 + word[i]) % TABLE_SIZE;
    }

    return hash_value;
}

// 해시 테이블 삽입 함수 
void hash_insert(char *word) {

    // 해시 인덱스 계산
    int idx = hash(word);


    // 사용 중인 칸이라면 계속 다음 인덱스로 이동
    while (hash_table[idx].occupied==1) {

        idx = (idx+1) % TABLE_SIZE;
    }

    // 사용중인 칸이 없는 경우, 빈자리에 문자열 복사
    strcpy(hash_table[idx].word, word);

    // 사용 중인 칸으로 표시
    hash_table[idx].occupied = 1;
}

// 해시테이블에서 탐색 
int hash_search(char *word) {

    // 입력 받은 단어의 해시 인덱스 계산
    int idx = hash(word);


    // 사용 중인 칸인 동안 반복
    while (hash_table[idx].occupied==1) {

        // 문자열이 입력받은 문자열과 일치하는지 비교
        if (strcmp(hash_table[idx].word, word)==0) {

            return 1;
        }

        // 일치하지 않으면 다음 인덱스로 이동
        idx = (idx+1) % TABLE_SIZE;

    }

    // 찾지 못한 경우
    return 0;
}

int main(void) {

    int N, M;
    scanf("%d %d", &N, &M);

    // 문자열 변수
    char word[501];
    
    // 몇 개가 집합 S에 포함되어 있는지 세는 개수 
    int cnt = 0;

    // N개의 문자열 저장
    for (int i = 0; i < N; i++) {

        // 문자열 입력받기
        scanf("%500s", word);

        // 블룸 필터에 흔적 저장
        bloom_insert(word);

        // 해시 테이블에 실제 문자열 저장
        hash_insert(word);
    }

    // M개의 문자열 검사
    for (int i = 0; i < M; i++) {

        // 검사할 문자열 입력
        scanf("%500s", word);

        // 블룸 필터에서 존재할 가능성이 있는지 검사
        if (bloom_search(word)==1) {

            // 해시 테이블에서 실제로 존재하는지 검사
            if (hash_search(word)==1) {

                // 집합 S에 포함된 문자열 개수 증가
                cnt++;
            }
        }
    }

    // 최종 개수 출력
    printf("%d\n", cnt);

    return 0;
}