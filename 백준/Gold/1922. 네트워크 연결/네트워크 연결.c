#include <stdio.h>
#include <stdlib.h>

// N은 컴퓨터 수
// M은 연결할 수 있는 선의 수
int N, M;

typedef struct Edge {
    int vertex1;    // 컴퓨터1
    int vertex2;    // 컴퓨터2
    int cost; // 연결 비용
} Edge;

// 간선 정보를 저장할 배열
Edge edges[100000];

// 서로소 집합에 사용할 parent 배열
int parent[1001];

// 비용 기준 오름차순 비교 함수
int compare(const void *p1, const void *p2) {
    const Edge *e1 = (const Edge *)p1;
    const Edge *e2 = (const Edge *)p2;

    // 각 간선의 비용 가져오기
    int cost1 = e1->cost;
    int cost2 = e2->cost;

    // 두 비용의 차이 계산
    int result = cost1 - cost2;

    return result;
}

int Find(int x) {
    // 현재 컴퓨터가 대표 원소라면 종료
    if (parent[x]==x) {

        return x;
    }

    // 부모를 인자로 전달하여 재귀 호출
    int root = Find(parent[x]);

    // 찾은 대표 번호 반환
    return root;
}

void Union(int computer1, int computer2) {

    // 각 컴퓨터가 속한 집합의 대표 찾기
    int root1 = Find(computer1);
    int root2 = Find(computer2);

    // 대표가 서로 다른 경우
    if (root1!=root2) {
        // root2의 부모를 root1으로 변경
        parent[root2] = root1;
    }
}

int Kruskal(void) {
    // 간선들의 비용 누적 합계 
    int total_cost = 0;
    // 연결선의 개수
    // 모든 컴퓨터가 연결되었는지 판단하는 변수
    int count = 0;

    for (int i=0; i<M; i++) {
        // 각 반복문에서 컴퓨터들과 비용을 가져온다. 
        int vertex1 = edges[i].vertex1;
        int vertex2 = edges[i].vertex2;
        int cost = edges[i].cost;

        // vertex들의 대표원소를 각각 찾아서 저장
        int root1 = Find(vertex1);
        int root2 = Find(vertex2);

        // 대표가 서로 다른 경우 병합한다.
        if (root1!=root2) {
            Union(vertex1, vertex2);
            // 비용을 누적하고, 선 개수를 증가 시킨다
            total_cost += cost; 
            count++;

            // 만약 전체 컴퓨터가 연결된 경우
            // 정점이 N이면 간선의 개수는 N-1이다.
            if(N-1==count) {
                break;
            }
        }
    }

    return total_cost;
}


int main(void) {
    scanf("%d", &N);
    scanf("%d", &M);

    // M개의 간선 정보 입력받기
    for (int i = 0; i < M; i++) {
        scanf("%d %d %d", &edges[i].vertex1, &edges[i].vertex2, &edges[i].cost);
    }

    // 간선을 비용 기준 오름차순 정렬
    qsort(edges, M, sizeof(Edge), compare);

    // 자기 자신을 대표로 일단 설정 
    for (int i=1; i<=N; i++) {
        parent[i] = i;
    }

    int result = Kruskal();

    printf("%d", result);

    return 0;
}