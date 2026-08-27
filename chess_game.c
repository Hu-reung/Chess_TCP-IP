#include <stdio.h>
#include <string.h>

char map[8][8];
int first = 0;
int end = 7;
int col;
int row;
char choice_chess;
int moving = 0;
int maxmoving = 0;

//보드 기초 세팅
void starting_setting(){
    for (int i = 0; i < 8; i++){
        for (int j = 0; j < 8; j++){
            map[i][j]='.';
            if ((i == first || i == end) && (j == first || j ==end)){
                map[i][j] = 'L';
                if (i == end){
                    map[i][j] = 'l';
                }
            }
            if ((i == first || i == end) && (j == first + 1 || j == end - 1)){
                map[i][j] = 'N';
                if (i == end){
                    map[i][j] = 'n';
                }
            }
            if ((i == first || i == end) && (j == first + 2 || j == end - 2)){
                map[i][j] = 'B';
                if (i == end){
                    map[i][j] = 'b';
                }
            }
            if ((i == first || i == end) && (j == first + 3)){
                map[i][j] = 'Q';
                if (i == end){
                    map[i][j] = 'q';
                }
            }
            if ((i == first || i == end) && (j == end - 3)){
                map[i][j] = 'K';
                if (i == end){
                    map[i][j] = 'k';
                }
            }
            if (i == first + 1 || i == end - 1){
                map[i][j] = 'P';
                if (i == end - 1){
                    map[i][j] = 'p';
                }
            }
        }
    }
}

// 1, 3번줄만 P (.이 아닐 시 이동 못하게 하도록 테스트용)
void test_setting(){
    for (int i = 0; i < 8; i++){
        for (int j = 0; j < 8; j++){
            map[i][j]='.';
            if (i == first + 1 || i == end - 1){
                map[i][j] = 'P';
                if (i == end - 1){
                    map[i][j] = 'p';
                }
            }

            if (i == first + 3 || i == end - 1){
                map[i][j] = 'P';
                if (i == end - 1){
                    map[i][j] = 'p';
                }
            }
        }
    }
}

//보드 전체 출력
void print_board(){
    for (int i = 0; i < 8; i++){
        printf("%d ", i);
        for (int j = 0; j < 8; j++){
            printf("%c ", map[i][j]);
        }
        printf("\n");
    }
}

//위쪽 팀 Pawn 만 움직이는 함수
// 말 종류, 몇 칸 움직일 건지, 행열
void move_Pawn(char choice, int chess_moving, int col, int row){
    int moving_data = 0;
    maxmoving = 1;
    
    //printf("%c %d %d %d", choice, chess_moving, col, row);
    
    // 현재 pawn가 2칸으로 가는 범위와 1칸으로 가는 범위 수정 중!
    if (col == 1){
        maxmoving = 2;
    }

    if (chess_moving <= maxmoving){
        // pawn이 초기 위치 그대로라면 최대 2칸까지 갈 수 있음
        // 근데 P가 first + 1 만 설정해두면 '아 뒤로 갈 일이 업구나..'

        //움직일 좌표 값 업데이트
        moving_data = col + chess_moving;
        //printf("%d", moving_data);

        if (moving_data > 7){
            printf("out of bounds\n");
            return;
        }

        // 이동하고 싶은 위치가 .이 아니면
        if (map[moving_data][row] != '.'){
            // 막혓다고 하거나 말을 잡거나
            printf("blockage \n");
            return;
        }

        else{
            //map[col][row] <- 움직일 말의 위치 P나 p를 가리키는 거임
            // if (choice == 'P'){
            map[col][row]='.';
            map[moving_data][row] = choice;
            return;
            // }
            // else {
            //     map[moving_data][row] = choice;
            //     return;
            // }
        }
    }
    
}

//어떤 체스 기수를 선택했는 지 좌표 확인 ex_P, Q, K
char find_coordinates(int col, int row){
    //printf("%d %d ",col, row);
    for (int i = 0; i < 8; i++){
        for (int j = 0; j < 8; j++){
            if (map[i][j] == map[col][row]){
                return map[i][j];
            }
        }
    }
}

//해당 체스 기수로 움직이기 위한 로직 ex_if p면 move pawn으로!
char user_choice(char choice, int col , int row){
    printf("Move : ");
    scanf("%d", &moving);
    if ('P'){
        move_Pawn(choice, moving, col, row);
        
        printf("-----------------------\n");
        printf("Result : \n");
        print_board();
        printf("-----------------------\n");
        return 0;
    }
}

int main(){
    //초기 세팅
    starting_setting();
    //test_setting();
    printf("------ Board ------\n");
    print_board();

    while(1){
        //사용자가 움직일 말 선택
        printf("Col : ");
        scanf("%d", &col);

        printf("Row : ");
        scanf("%d", &row);
        
        char choice1 = find_coordinates(col, row);
        //printf("test Choice : %c \n", choice1);

        if (choice1 == '.' || 65 > choice1 || choice1 > 90){
            printf("Wrong choice!\n");
            printf("--------------------\n");
        }
        else{
            printf("Choice : %c \n", choice1);
            user_choice(choice1, col, row);
        }
        
    }
    

    //printf ("");
}