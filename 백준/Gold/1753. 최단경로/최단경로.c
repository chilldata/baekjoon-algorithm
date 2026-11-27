#include <stdio.h>
#include <stdlib.h>

#define INF 1000000000

typedef struct Node {
    int vertex; // 정점
    int weight; // 가중치
    struct Node* next; // 다음 주소값 
} Node;

// 탐색 후보들을 저장하고, 누적 거리가 가장 짧은 후보 꺼내기 위해 최소힙 사용 
typedef struct HeapNode {
    int vertex; // 정점
    int distance; // 시작 정점부터 해당 정점까지 발견한 경로 누적 가중치
} HeapNode;

// 각 정점의 연결 리스트 첫 번째 노드 주소 저장
Node* graph[20001];
// 힙 배열 
HeapNode heap[300001];

int heap_size = 0;

// 각 정점까지 발견한 최단 거리에 대한 배열 
int dist[200001] = {0};

Node* make_node(int vertex, int weight) {
    Node* newnode = malloc(sizeof(Node));

    if (newnode==NULL) {
        return NULL;
    }
    // 초기화 
    newnode->vertex = vertex;
    newnode->weight = weight;
    newnode->next = NULL;

    return newnode;
}

void insert_node(int start, int vertex, int weight) {

    Node* newnode = make_node(vertex, weight);

    if (newnode==NULL) {
        exit(EXIT_FAILURE);
    }
    // 새로운 노드의 next에 시작 주소를 저장
    // 마찬가지로 시작 주소도 newnode의 주소값이랑 연결 
    newnode->next = graph[start];
    graph[start] = newnode;
}

// 누적거리가 더 짧은 노드가 루트에 있도록 두 노드 교환
void swap(int idx1, int idx2) {
    HeapNode temp = heap[idx1];
    heap[idx1] = heap[idx2];
    heap[idx2] = temp;
}

// 위로 올라가면서 부모>자식이면 바꾸는 함수 
void sift_up(int curr) {
    // 루트 노드 올때까지 반복 
    while(curr>1) { 
        int parent = curr/2; // 부모 노드 인덱스 

        if (heap[parent].distance<=heap[curr].distance) { // 부모가 더 작거나 같은 경우 종료
            break;
        }

        swap(parent, curr);

        curr = parent; // 새로운 위치를 가리키도록 갱신 
    }
}

void sift_down(int curr) {
    // 자식이 존재하는 경우 반복문 적용
    while (curr*2<=heap_size) {
        int left = curr*2; // 왼쪽 자식 인덱스 
        int right = curr*2+1; // 오른쪽 자식 인덱스
        
        int smallest = left; // 항상 존재하는 왼쪽 자식을 기준으로 한다. 

        // 오른쪽 자식이 존재하고, 오른쪽 자식이 더 작은 경우
        if (right<=heap_size && heap[right].distance<heap[left].distance) {
            smallest = right;
        }

        // 최소 힙이 이미 성립되어서 바꿀 필요가 없는 경우 
        if (heap[smallest].distance>=heap[curr].distance) {
            break;
        }
        // 부모>자식인 경우 swap 
        swap(smallest, curr);

        curr = smallest; // curr 값 갱신 
    }
}

void push(int vertex, int distance) {
    // 힙의 원소 개수 1증가
    heap_size++;

    // heap 배열 마지막에 새로 들어온 정보 저장 
    heap[heap_size].vertex = vertex;
    heap[heap_size].distance = distance;

    // 배열의 마지막 인덱스 전달 
    sift_up(heap_size);
}

HeapNode pop(void) {
    // 최솟값을 잠시 보관한다.
    HeapNode min = heap[1];
    // 루트노드에 맨 마지막 노드를 복사한다. 
    heap[1] = heap[heap_size];  

    heap_size--; // 사이즈 1개 줄인다. 

    sift_down(1); // 인덱스 1부터 sift_down 시킨다. 

    return min; // 최솟값 반환 
}

void dijkstra(int V, int K) {
    // 모든 정점의 거리를 INF로 초기화
    // 왜냐하면 처음에 0으로 dist배열이 초기화 되었는데
    // 거리를 비교하면 항상 0이 더 작게 나오므로, 일단 INF로 초기화
    for (int i = 1; i<=V; i++) {
        dist[i] = INF;
    } 
    // 자기 자신 거리는 0으로 만들어야 한다.
    dist[K] = 0;

    // 시작 정점 최소 힙에 삽입
    push(K, 0);

    while (heap_size!=0) { // 탐색할 후보가 있을때까지 
        // 최소 거리 후보 저장 
        HeapNode current = pop();

        // 현재 꺼낸 누적거리가 > dist 배열에 기록된 거리이면 continue
        if (current.distance>dist[current.vertex]) { 
            continue;
        }
        // graph 정점에 연결된 노드들 탐색할 포인터 
        Node* p = graph[current.vertex];

        while (p!=NULL) {
            // 새로운 누적 거리 계산
            int new_dist = current.distance + p->weight;

            // 새로운 거리가 기존거리보다 짧다면 갱신
            if (new_dist<dist[p->vertex]) {
                dist[p->vertex] = new_dist;

                // 새로운 탐색 후보를 최소 힙에 삽입
                push(p->vertex, new_dist);
            }

            // 다음 노드로 이동
            p = p->next;
        }
    }
}

int main(void) {
    // 정점 개수, 간선 개수, 시작 정점 변수 선언
    int V, E, K;
    scanf("%d %d", &V, &E);
    scanf("%d", &K);

    for (int i=0; i<E; i++) {
        int u, v, w;
        scanf("%d %d %d", &u, &v, &w);

        insert_node(u, v, w);
    }

    dijkstra(V, K);

    for (int i=1; i<=V; i++) {
        if(dist[i]==INF) {
            printf("INF\n");
        }
        else {
            printf("%d\n", dist[i]);
        }
    }

    return 0;
}