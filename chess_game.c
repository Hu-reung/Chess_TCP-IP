#include <stdio.h>
#include <string.h>
#include "chess.h"

char map[8][8];
int first = 0;
int end = 7;
int col;
int row;
char choice_chess;
int moving = 0;
int maxmoving = 0;
int change_data;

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
            }
        

            if (i == first + 3 || i == end - 1){
                map[i][j] = 'p';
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

void result_board(){
    printf("-----------------------\n");
    printf("Result : \n");
    print_board();
    printf("-----------------------\n");
}

// 움직이거나 잡을 좌표 값 업데이트
int choice_coordinates (char choice, int chess_moving, int col, int row){
    int moving_data = 0;

    //printf("%d %d \n", col, row);
    //움직일 좌표 값 업데이트
    if (65 <= choice || choice <= 90){
        moving_data = col + chess_moving;
    }
    else{
        moving_data = col - chess_moving;
    }
    
    printf("%d", moving_data);

    if (moving_data > 7 || moving_data < 0){
        printf("out of bounds\n");
        return 0;
    }

    //printf("%d \n", moving_data);

    return moving_data;
}

// Pawn 움직이는 함수
// 매개변수 : 말 종류, 몇 칸 움직일 건지, 행열

void move_Pawn(char choice, int chess_moving, int col, int row){
    maxmoving = 1;
    //printf("%c %d %d %d", choice, chess_moving, col, row);
    
    if (col == 1){
        maxmoving = 2;
    }

    if (chess_moving <= maxmoving){
        // pawn이 초기 위치 그대로라면 최대 2칸까지 갈 수 있음
        change_data = choice_coordinates(choice, chess_moving, col, row);

        //map[col][row] <- 움직일 말의 위치 P나 p를 가리키는 거임
        map[col][row]='.';
        map[change_data][row] = choice;

        return;
    }
    
}

void catch_Pawn(char choice, int col, int row){
        int catch_range[4];
        int count = 0;
        int choose;

        //pawn 공격 가능 범위
        for (int i = col - 1; i <= col + 1; i++) {
            for (int j = row - 1; j <= row + 1; j++) {

                if (choice == 'P'){
                    if (i == col + 1 && (j == row - 1 || j == row + 1)) {
                        if (map[i][j] != '.') {
                            catch_range[count++] = i;
                            catch_range[count++] = j;
                        }
                    }
                }
                else {
                    if (i == col - 1 && (j == row - 1 || j == row + 1)){
                        if (map[i][j] != '.') {
                            catch_range[count++] = i;
                            catch_range[count++] = j;
                        }
                    }
                }
            }
                //pawn 공격 가능 위치
                
        }
        

        // 잡을 수 있는 말이 2개 이상이면 선택
        if (count >= 4) {

            printf("Choose One:\n");

            for (int i = 0; i < count / 2; i++) {
                printf("%d. [ %d, %d ]\n",
                        i + 1,
                    catch_range[i * 2],
                    catch_range[i * 2 + 1]);
            }

            scanf("%d", &choose);

            // 잘못된 번호
            if (choose < 1 || choose > count / 2) {
                printf("Error\n");
                return;
            }

            // 선택한 좌표
            int selected = (choose - 1) * 2;

            map[catch_range[selected]][catch_range[selected + 1]] = choice;
            map[col][row] = '.';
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
    int move_catch;

    printf("Move(0) or Catch(1)?\n");
    scanf("%d", &move_catch);

    if (move_catch == 0){
        printf("Move : ");
        scanf("%d", &moving);
        if ('P' || 'p'){
            move_Pawn(choice, moving, col, row);
        }
    }

    else{
        if ('P' || 'p'){
            catch_Pawn(choice, col, row);
        }
    }

    result_board();
    return 0;
}

int main(){
    //초기 세팅
    //starting_setting();
    test_setting();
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
            //대문자 팀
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