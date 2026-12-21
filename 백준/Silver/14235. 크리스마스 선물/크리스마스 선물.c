#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data; // 선물의 가치
    int count; // 선물의 개수
    struct Node *left; // 왼쪽 자식의 주소
    struct Node *right; // 오른쪽 자식의 주소
} Node;

Node *search(Node *curr, int target) {
    // 찾으려는 값이 없으면 NULL을 반환한다.
    if (curr==NULL) {
        return NULL;
    }

    // 찾으려는 값을 노드에서 발견한 경우
    if (target==curr->data) {
        return curr;
    }

    Node *result = NULL;

    // 왼쪽 서브트리 탐색
    if(target<curr->data) {
        result = search(curr->left, target);
        
        return result;
    }

    // 오른쪽 서브트리 탐색
    else {
        result = search(curr->right, target);

        return result;
    }
}

// 삽입할 노드의 부모를 찾아주는 함수
Node *find_parent(Node *curr, int target) {
    // 직전에 방문한 노드의 주소를 기억하는 변수
    Node *parent = NULL;

    // 더이상 이동할 곳이 없을때까지 반복한다. 
    while (curr!=NULL) {
        // 이미 트리에 삽입하려는 노드 번호가 있으면 삽입하지 않는다. 
        if (target==curr->data) {
            return NULL;
        }
        // 이전 노드를 기억하기위해 parent 변수에 현재 주소 저장 
        parent = curr;

        // target이 더 작은 경우 -> 왼쪽으로 이동
        if (target<curr->data){
            // curr를 왼쪽 자식으로 포인터를 옮긴다. 
            curr = curr->left;
        }
        // target이 더 큰 경우 -> 오른쪽으로 이동 
        else {
            // curr를 오른쪽 자식으로 포인터를 옮긴다.
            curr = curr->right;
        }
    }

    return parent;
}

void insert(Node **tree_address, int target) {
    // *tree_address는 tree에 저장된 주소를 전달한다. 
    Node *result = search(*tree_address, target);

    // NULL이 아닌 경우이며 트리에 이미 있는 중복된 값이다.
    // NULL인 경우는 트리에 없는 새로운 값이다  
    if (result!=NULL) { // 중복된 값인 경우
        // 개수를 증가시키고 함수 종료한다
        result->count++;
        
        return;
    }

    Node *newnode = malloc(sizeof(Node)); 

    // 메모리 할당 실패 확인
    if (newnode == NULL) {
        exit(EXIT_FAILURE);
    }

    // 초기화
    newnode->data = target;
    newnode->count = 1;
    newnode->left = NULL;
    newnode->right = NULL;

    // 시작노드부터 탐색한다. 
    Node *parent = find_parent(*tree_address, target);

    // 부모 노드가 없는 경우
    if (parent == NULL) {
        // tree에 저장된 값(주소)에 newnode를 저장한다 
        *tree_address = newnode;
        return;
    }

    // 부모보다 작은 경우
    if (target<parent->data) {
        // 왼쪽 자식으로 연결
        parent->left = newnode;  
    }
    // 부모보다 큰 경우 
    else {
        // 오른쪽 자식으로 연결
         parent->right = newnode;  
    }
}

Node *find_max(Node *curr) {
    // 현재 트리가 비어 있다면 NULL 반환
    if (curr==NULL) {
        return NULL;
    }
    // 최댓값을 찾으려면 제일 오른쪽으로 이동해야한다.
    // curr의 오른쪽이 NULL일때까지 반복한다. 
    while (curr->right!=NULL) {
        curr = curr->right;
    }

    return curr;

}

void delete(Node **tree_address, int target) {
    // curr를 트리의 시작 노드 주소로 초기화
    Node *curr = *tree_address;

    // parent를 NULL로 초기화
    Node *parent = NULL; 

    // curr가 NULL이 아니며, target과 값이 다른경우 
    while (curr!=NULL && curr->data!=target) {
        // 현재 노드 주소를 parent에 저장
        parent = curr;

        // target이 작은경우
        if (target<curr->data) {
            curr = curr->left; // 왼쪽으로 이동 
        }
        // target보다 큰 경우 
        else {
            curr = curr->right; // 오른쪽으로 이동 
        }
    }
    // 삭제할 값이 없는 경우
    if(curr==NULL) {
        return;
    }

    // 같은 가치의 선물이 2개이상인 경우
    if(curr->count>=2) {
        curr->count--;
        return;
    }

    // 삭제할 노드에 자식이 없는 경우 (자식이 0개)
    if (curr->left==NULL && curr->right==NULL) {

        // 자식도 없으면서 부모도 없는 경우 
        if (parent==NULL) {
            *tree_address = NULL;
        }
        // 부모가 있는경우인데 왼쪽에 있는 경우
        else if (curr==parent->left) {
            // 왼쪽에 있는걸 지운다 
            parent->left = NULL;
        }

        else {
            parent->right = NULL; // 오른쪽을 지운다. 
        }

        free(curr);

        return;
    }

    // 자식이 1개있는 경우
    if(curr->left==NULL || curr->right==NULL) {

        Node *child = NULL;

        // 왼쪽에 자식이 있는 경우
        if(curr->left!=NULL) {
            child = curr->left;
        }
        // 오른쪽에 자식이 있는 경우 
        else {
            child = curr->right;
        }
        
        // 자식이 1개 있으면서 부모가 없는 경우
        if (parent==NULL) {
            *tree_address = child;
        }
        // 부모가 있는데 부모 왼쪽에 있는경우 
        else if (curr==parent->left) {
            parent->left = child; // 부모의 왼쪽에 child 연결
        }
        else { // 부모가 있는데 부모 오른쪽에 있는 경우
            parent->right = child; // 부모의 오른쪽에 child 연결
        }

        free(curr);

        return;
    }

    // 자식이 2개인 경우
    Node *replacement = find_max(curr->left);
    
    curr->data = replacement->data;
    curr->count = replacement->count;
    // 삭제될 수 있도록 count를 1로 바꿈 
    replacement->count = 1;

    delete(&curr->left, replacement->data);
}

int main(void) {
    Node *tree = NULL;

    // 방문 횟수 입력받기
    int n;
    scanf("%d", &n);

    for (int i=0; i<n; i++) {
        int a;
        scanf("%d", &a);

        // 아이를 만난 경우
        if (a==0) {
            Node *result = find_max(tree);

            // 선물이 없는경우
            if (result==NULL) {
                printf("-1\n");
            }

            // 선물이 있는 경우
            else {
                printf("%d\n", result->data); // 가장 가치가 큰 선물 출력

                delete(&tree, result->data);

            }
        }

        // 거점지를 방문한 경우
        else {
            for (int i=0; i<a; i++) {
                int target;
                scanf("%d", &target);

                insert(&tree, target);

            }
        }
    }


}