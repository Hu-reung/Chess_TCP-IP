void catch_Pawn(char choice, int col, int row)
{
    int catch_range[4];
    int count = 0;
    int choose;

    for (int i = col - 1; i <= col + 1; i++) {
        for (int j = row - 1; j <= row + 1; j++) {

            // 대각선 두 칸만 확인
            if (i == col + 1 && (j == row - 1 || j == row + 1)) {

                if (map[i][j] != '.') {
                    catch_range[count++] = i;
                    catch_range[count++] = j;
                }
            }
        }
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