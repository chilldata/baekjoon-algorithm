#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int vertex;
    struct Node* next;
} Node; 

// 각 사람의 첫번째 친구 노드 주소 저장할 배열
Node* graph[2000] = {0};
// 사람의 수 N, 친구 관계의 수 M
int N, M;
// 방문 여부 표시 배열
int visited[2000] = {0};
// 최종적으로 서로 다른 5명 만나는데 성공했는지 여부
int found = 0;

void add_edge(int from, int to) {
   Node* newnode = malloc(sizeof(Node));

   if (newnode==NULL) {
    exit(EXIT_FAILURE); 
   }

   newnode->vertex = to; // graph 시작점에 연결될 노드를 할당한다.
   newnode->next = graph[from]; // 기존 첫 번째 노드와 연결

   graph[from] = newnode;
}

// depth는 경로에 포함된 사람의 수이다.
void dfs(int current, int depth) {
    // 정답 발견
    if (depth==5) {
        found = 1;
        return;
    }

    // 현재 정점 방문 처리
    visited[current] = 1;
    // 친구 목록 노드를 순회할 포인터 선언 
    Node* p = graph[current];

    while (p!=NULL) {
        // 다음 방문 후보 정점
        int next_vertex = p->vertex; 

        // 방문 여부 검사
        // 같은 사람이 경로에 중복 포함되는것을 방지 
        if (visited[next_vertex]==0) {
            // 재귀 호출 
            dfs(next_vertex, depth+1);

            if (found==1) {
                break;
            }
        }

        p = p->next;
    }
    // 백트래킹
    visited[current] = 0;
}

int main(void) {
    scanf("%d %d", &N, &M);

    for (int i=0; i<M; i++) {
        // 친구 관계 입력 받음 
        int a, b;
        scanf("%d %d", &a, &b);

        add_edge(a, b);
        add_edge(b, a);
    }
    // 반복문을 굳이 도는 이유는 (0,1) 출발점에서 경로를 발견한다는
    // 보장이 없기 때문이다.
    // 다른 출발점에서 원하는 경로를 발견할 수 있다. 
    for (int i=0; i<N; i++) {
        dfs(i,1);

        if (found==1) {
            break;
        }
    }

    printf("%d", found);

    return 0;
}