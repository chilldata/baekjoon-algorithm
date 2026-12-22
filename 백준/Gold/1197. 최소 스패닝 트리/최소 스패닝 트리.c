#include <stdio.h>
#include <stdlib.h>

int V, E;

typedef struct Node {
    int vertex;// 연결된 상대 정점 번호
    int weight; // 간선의 가중치
    struct Node *next; // 다음 노드의 주소
} Node;


typedef struct HeapNode {
    int vertex; // 연결할 정점 번호
    int weight; // 간선의 가중치
} HeapNode;

// 각 정점 관리하는 head 포인터 배열 선언 
Node *head[10001] = {NULL};

// 힙 배열 선언
HeapNode heap[200001];
int heap_size = 0; // 힙의 원소 개수 저장 

// Prim에서 이미 연결된 정점인지 확인하기 위한 방문 배열 
int visited[10001] = {0};

// 간선 정보를 인접 리스트에 저장하는 함수
void add_edge(int from, int to, int weight) {
    // malloc을 이용하여 새로운 Node 생성
    Node *newnode = malloc(sizeof(Node));
    
    // 누구와 연결되어있느냐를 봐야하므로 상대정점인 to를 저장한다. 
    // from은 어처피 head[]에 저장된 내용이랑 같으니까 
    newnode->vertex = to; 
    newnode->weight = weight; // 새로운 노드의 cost에 가중치 저장

    // 새 노드가 기존 연결리스트의 첫 노드를 가리키게 함 
    // 노드가 처음 1개일때도 마찬가지. 그때는 head[from]이 NULL이라서 연결관계는 유지된다. 
    newnode->next = head[from]; 
    head[from] = newnode;
}

// curr는 마지막에 있는 원소를 가리키는 변수 선언 
void sift_up(int curr) {
    // curr가 루트 인덱스 갈때까지 반복 
    // curr==1이면 더이상 부모가 없다는 뜻이다. 
    while (curr>1) {
        // 부모 인덱스 계산 
        int parent = curr/2;

        // 만약 부모 weight보다 자식이 작은 경우 
        if(heap[curr].weight<heap[parent].weight) {

            // 서로 교환한다.
            HeapNode temp = heap[curr];
            heap[curr] = heap[parent]; 
            heap[parent] = temp;

            // 인덱스를 업데이트 한다. 
            curr = parent;
        }
        // 부모 weight이 더 작은 경우 최소 힙 유지해야하므로 반복문 종료 
        else {
            break;
        }
    }
}


void push(int vertex, int weight) {
    heap_size++; // heap_size를 1 증가시킨다.
    heap[heap_size].vertex = vertex; // heap의 마지막 원소에 vertex를 저장한다.
    heap[heap_size].weight = weight; // heap의 마지막 원소에 weight를 저장한다.

    sift_up(heap_size);
}


void sift_down(int curr) {
    // 왼쪽 자식이 존재하는 한 반복 
    while (curr*2<=heap_size) {
        int left = curr * 2;
        int right = curr * 2 + 1;

        int smallest = left; // 일단 작은 가중치가 왼쪽 자식에 있다고 가정 

        // 오른쪽 자식이 존재하고, 오른쪽 자식의 가중치가 더 작은 경우
        if (right<=heap_size && heap[right].weight<heap[left].weight) {
            smallest = right;
        }
        // 현재 가중치가 자식중 작은놈의 가중치보다 크다면 교환한다. 
        if (heap[curr].weight>heap[smallest].weight) {
            HeapNode temp = heap[curr];
            heap[curr] = heap[smallest];
            heap[smallest] = temp;

            curr = smallest;
        }
        else {
            break;
        }

    }
}

HeapNode pop(void) {

    HeapNode result = heap[1]; // 루트 원소를 result 변수에 저장한다.

    heap[1] = heap[heap_size]; // 마지막 원소를 루트에 복사한다.
    heap_size--;

    sift_down(1); // 옮겼으면 그 루트노드부터 문제가 발생하기에 인덱스1부터 sift_down 해준다. 

    return result;
}


long long prim(int start) {
    
    // 선택한 간선들의 누적 합 
    long long total = 0;

    // 시작 정점을 가중치 0으로 힙에 삽입
    push(start, 0);

    // 힙이 비어 있지 않은 동안 반복
    while (heap_size>0) {

        // 최소 가중치를 가진 원소를 꺼낸다.
        HeapNode curr = pop();

        // 정점과 가중치를 가져온다. 
        int vertex = curr.vertex;
        int weight = curr.weight;

        if (visited[vertex]==1) { // 이미 방문했다면 넘어간다.
            continue;
        }

        visited[vertex] = 1; // 방문 처리

        total += weight; // 선택한 가중치를 total에 누적함 

        Node *p = head[vertex]; // 연결리스트의 첫 헤드 노드가 가리키는 주소를 복사한 포인터 변수 선언 

        // 연결리스트 끝까지 순회
        while (p!=NULL) {

            if(visited[p->vertex]!=1) { // 만약 아직 방문한 정점이 아니라면

                push(p->vertex, p->weight); // 최소힙에 정점과 가중치를 넣는다. 
            }

            p = p->next;
        }
    }

    return total;
}


int main(void) {
    scanf("%d %d", &V, &E);

    for (int i = 0; i < E; i++) {
        int A, B, C; // A,B는 정점, C는 가중치이다. 
        scanf("%d %d %d", &A, &B, &C);

        // 인접 연결 리스트 생성
        add_edge(A,B,C);
        add_edge(B,A,C);
    }

    long long result = prim(1); // 1번 인덱스부터 탐색한다. 

    printf("%lld\n", result);

    return 0;
}