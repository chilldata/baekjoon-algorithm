#include <stdio.h>

// 지도 크기
int w,h;

// 지도 배열 
int map[50][50] = {0};
// 방문 여부 표시
int visited[50][50] = {0};

// 상, 하, 좌, 우, 좌상, 우상, 좌하, 우하 
int dx[8] = {0, 0, -1, 1, -1, 1, -1, 1};
int dy[8] = {-1, 1, 0, 0, -1, -1, 1, 1};

// 여기서 y는 행, x는 열이다. 
void dfs(int y, int x) {
    visited[y][x] = 1;

    for (int i=0; i<8; i++) {
        // 다음 좌표 
        int next_y = y+dy[i];
        int next_x = x+dx[i];

        // 경계를 벗어났을 때 
        if (next_y<0 || next_y>=h || next_x<0 || next_x>=w) {
            continue;
        }

        // 다음 좌표가 바다인 경우 
        if (map[next_y][next_x]==0) {
            continue;
        }
        // 이미 방문한 경우 
        if(visited[next_y][next_x]==1) {
            continue;
        }
        // 모든 조건을 다 통과했으면 재귀함수 호출 
        dfs(next_y, next_x);
    }
}

int main (void) {
    while (1) {
        // 지도 크기 입력받기
        scanf("%d %d", &w, &h);

        // 0 0 을 입력받으면 테스트 케이스 종료 
        if (w==0 && h==0) {
            break;
        }

        for (int i=0; i<h; i++) {
            for (int j=0; j<w; j++) {
                // 지도 입력 받기 
                scanf("%d", &map[i][j]);
                // 방문 기록 위치 초기화
                visited[i][j] = 0;
            }
        }
        // 섬 개수 
        int island_cnt = 0; 

        for (int i=0; i<h; i++) {
            for (int j=0; j<w; j++) {
                // 섬이면서 방문은 아직하지 않은 경우 
                if (map[i][j]==1 && visited[i][j]==0) {
                    dfs(i,j);
                    // 새로운 섬 발견했으므로 개수 증가
                    island_cnt++;
                }
            }
        }

        printf("%d\n", island_cnt);
    }

    return 0;
}