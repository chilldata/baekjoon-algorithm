#include <stdio.h>

// N은 전체 도시 개수, M은 여행계획상 방문 횟수이다. 
int N, M;

// 각 도시의 부모 번호 저장 (도시는 최대 200개) 
int parent[201] = {0};

// 부모를 따라서 대표를 찾는 함수 
int Find(int city) {

    // 현재 원소가 대표 원소라면 종료
    if (parent[city]==city) {
        return city;
    }

    // 부모를 인자로 넘김
    int root = Find(parent[city]);

    return root;
}

// 두 집합을 하나로 합치는 함수 
void Union(int city1, int city2) {

    // 각 도시의 대표를 찾는다
    int root1 = Find(city1);
    int root2 = Find(city2);

    // 대표가 서로 다른 경우 집합을 병합한다
    // 어느 쪽을 대표로 선택하든 최종적으로 같은 집합에 속하게된다
    // 대표가 같은 경우에는 이미 같은 집합이기에 따로 처리할 게 없다. 
    if (root1!=root2) {
        parent[root2] = root1;
    }
}

int main(void) {
    scanf("%d %d", &N, &M);

    // 자기 자신을 대표 원소로 지정하도록 초기화 한다. 
    for (int i=1; i<=N; i++) {
        parent[i] = i;
    }
    // 지도에서 연결되었는지 안되었는지 저장하는 변수 
    int connected;

    for (int i=1; i<=N; i++) {
        for (int j=1; j<=N; j++) {
            // 연결 여부를 입력 받는다.
            scanf("%d", &connected);
            // 연결되어있다면 병합 실행
            if (connected==1) {
                Union(i,j);
            }
        }
    }

    // 여행 계획의 기준점 도시 하나
    int base_city;
    scanf("%d", &base_city);

    // 기준점 도시의 대표 찾기 
    int base_root = Find(base_city);
    // 나머지 입력받는 도시 
    int city;
    // 나머지 여행 도시 확인
    for (int i = 2; i <= M; i++) {
        // 현재 여행 도시 입력받기
        scanf("%d", &city);

        // 현재 여행 도시의 대표 찾기
        int root = Find(city);

        if (root!=base_root) {
            printf("NO");

            return 0;
        }

    }

    // 모두 같은 집합인 경우
    printf("YES");

    return 0;
}