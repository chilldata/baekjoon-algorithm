#include <stdio.h>

// 지도의 행과 열
int N, M;
// 지도 배열
int map[50][50];

int dist[50][50];

// 좌표 형태로 큐에 넣기 위해서 구조체 선언 
typedef struct Position {
    int row; // 행
    int col; // 열
} Position;

// 큐 선언 및 초기화
Position queue[2500];
int front = 0;
int rear = 0; 

// 행과 열 변화량 
int dr[8] = {-1, -1, -1, 0, 0, 1, 1, 1};
int dc[8] = {-1, 0, 1, -1, 1, -1, 0, 1};

void BFS(void) {
    // 큐에 데이터가 남아 있는 동안 반복
    while (front<rear) {
        // 큐에서 맨 앞에있는 좌표를 가져오고 front를 올린다. 
        int row = queue[front].row;
        int col = queue[front].col;
        front++; 

        for (int i=0; i<8; i++) {
            // 다음 행과 다음 열 
            int next_row = row + dr[i];
            int next_col = col + dc[i];

            // 범위를 넘어서는 경우
            if (next_row<0||next_row>=N||next_col<0||next_col>=M) {
                continue;
            }
            // 이미 방문한 경우 
            if (dist[next_row][next_col] != -1) {
                continue;
            }

            // 현재거리에서 +1 한거를 표시해둔다 
            dist[next_row][next_col] = dist[row][col]+1 ;

            // 새로운 좌표를 큐에 삽입한다. 
            queue[rear].row = next_row;
            queue[rear].col = next_col;
            rear++;
        }
    }


}

int main(void) {
    // 행과 열 입력 받기
    scanf("%d %d", &N, &M);

    // 지도 정보 입력 받음
    for (int i=0; i<N; i++) {
        for (int j=0; j<M; j++) {
            scanf("%d", &map[i][j]);
            // dist 칸을 -1로 초기화 
            dist[i][j] = -1;

            // 상어가 존재하는 칸의 경우에는 dist의 경우 자신과의 거리가 0이다
            if (map[i][j]==1) {
                dist[i][j] = 0;
                
                // 상어 좌표를 큐에 넣음 
                queue[rear].row = i;
                queue[rear].col = j;
                rear++;
            }
        }
    }

    BFS();

    // dist 배열에서의 최댓값 
    int mx = 0;
    // 최댓값 찾는 로직 
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            if (dist[i][j]>mx) {
                mx = dist[i][j];
            }
        }
    }

    printf("%d", mx);

    return 0;
}