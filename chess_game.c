#include <stdio.h>
#include <string.h>

char map[8][8];
int first = 0;
int end = 7;
int maxmoving = 0;
int col;
int row;
char choice_chess;
int moving = 0;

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

void move_pawn(char choice, int chess_moving, int col, int row){
    maxmoving = 1;
    int moving_data = 0;
    
    for (int i = 0; i < 8; i++){
        for (int j = 0; j < 8; j++){
            
            // pawn이 초기 위치 그대로라면 최대 2칸까지 갈 수 있음
            if (col == first + 1 || col == end - 1){
                maxmoving = 3;
            }
            else{
                maxmoving = 1;
            }

            // 최대 거리를 넘음
            if (chess_moving >= maxmoving){
                printf("out of bounds\n");
                break;
            }
            
            //움직일 좌표 값 업데이트
            moving_data = col + chess_moving;
            //printf("%d", moving_data);

            // 이동하고 싶은 위치가 .이 아니면
            if (map[moving_data][row] != '.'){
                // 막혓다고 하거나 말을 잡거나
                printf("blockage");
                return;
            }

            else{
                //map[col][row] <- 움직일 말의 위치 P나 p를 가리키는 거임
                if (choice == 'P'){
                    map[col][row]='.';
                    map[moving_data][row] = choice;
                    return;
                }
                else {
                    map[moving_data][row] = choice;
                    return;
                }
                
                // else{
                //     //if 다른 말로 막힌 건지 그 말을 잡을 수 있는 지 설정
                //     printf("blockage \n");
                //     return;
                // }
            }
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
        move_pawn(choice, moving, col, row);
        
        printf("Result : \n");
        print_board();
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

        if (choice1 == '.'){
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