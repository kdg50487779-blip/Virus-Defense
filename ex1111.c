#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10
#define MAX_TURN 10

char maps[3][SIZE][SIZE + 1] = {
    {
        "..........",
        "...#...A..",
        "...#.#....",
        "...#......",
        "....V.....",
        "...##.#...",
        "..##..#...",
        ".B....#...",
        "......C...",
        ".........."
    },
    {
        "...A......",
        "..##..#...",
        "......#...",
        ".#...V....",
        ".#..#.....",
        "....#..#..",
        "...#...#..",
        "..B..#....",
        "......#...",
        ".......C.."
    },
    {
        "..........",
        ".A..#.....",
        "...##...#.",
        "........#.",
        ".##...V...",
        "......##..",
        "...#......",
        "...#...#..",
        "...B....C.",
        ".........."
    }
};

char board[SIZE][SIZE + 1];

typedef struct VirusNode {
    int row;
    int col;
    struct VirusNode* next;
} VirusNode;

VirusNode* head = NULL;
VirusNode* tail = NULL;

int score = 1000;
int wallsLeft = 8;
int infectedHospitals = 0;
int mapNumber = 0;
int previousMap = -1;

void addVirus(int row, int col) //6
{
    VirusNode* p = (VirusNode*)malloc(sizeof(VirusNode));
    if (p == NULL) {
        printf("메모리 할당에 실패했습니다.\n");
        exit(1);//프로그램 오류시 전체 함수 종료위함
    }
    p->row = row;
    p->col = col;
    p->next = NULL;

    if (head == NULL)
        head = p;
    else
        tail->next = p;
    tail = p;
}

void freeViruses(void) //8
{
    VirusNode* temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
    tail = NULL;
}

void clearInput(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}
//사용자가 잘못입력한 문자를 제거해서, 다음 입력을 정상적으로 받을 수 있도록 하는 함수

void initGame(void) //1
{
    int r, c;
    freeViruses();

    if (previousMap == -1)
        mapNumber = rand() % 3;
    else
        mapNumber = (previousMap + 1 + rand() % 2) % 3;
    previousMap = mapNumber;

    score = 1000;
    wallsLeft = 8;
    infectedHospitals = 0;

    for (r = 0; r < SIZE; r++) {
        for (c = 0; c < SIZE; c++) {
            board[r][c] = maps[mapNumber][r][c];
            if (board[r][c] == 'V')
                addVirus(r, c);
        }
        board[r][SIZE] = '\0';
    }
}

void printMap(void) //2
{
    int r, c;
    printf("\n지도 %d  |  . 빈칸  # 장애물  V 바이러스  W 방화벽\n", mapNumber + 1);
    printf("A/B/C 병원  X 감염된 병원\n");
    printf("     0 1 2 3 4 5 6 7 8 9\n");
    for (r = 0; r < SIZE; r++) {
        printf(" %d | ", r);
        for (c = 0; c < SIZE; c++)
            printf("%c ", board[r][c]);
        printf("\n");
    }
}

int putWall(void) //3
{
    int r, c;
    if (wallsLeft == 0) {
        printf("남은 방화벽이 없습니다.\n");
        return 0;
    }

    printf("방화벽 설치 좌표 (행 열): ");
    fflush(stdout); //printf("선택: ");에는 줄바꿈 문자 \n이 없다. 줄바꿈이 없는 출력이 버퍼에 남아 있을 수 있으므로 사용자가 입력해야 하는 상황인데도 선택 : 이라는 안내 문구가 화면에 바로 표시되지 않을 수 있다.
    if (scanf("%d %d", &r, &c) != 2) {
        clearInput();
        printf("행과 열을 숫자로 입력하세요.\n");
        return 0;
    }
    if (r < 0 || r >= SIZE || c < 0 || c >= SIZE) {
        printf("지도를 벗어난 좌표입니다.\n");
        return 0;
    }
    if (board[r][c] != '.') {
        printf("빈 칸에만 방화벽을 설치할 수 있습니다.\n");
        return 0;
    }

    board[r][c] = 'W';
    wallsLeft--;
    printf("(%d, %d)에 방화벽을 설치했습니다.\n", r, c);
    return 1;
}

void infect(int r, int c) //5
{
    char tile;
    if (r < 0 || r >= SIZE || c < 0 || c >= SIZE)
        return;

    tile = board[r][c];
    if (tile != '.' && tile != 'A' && tile != 'B' && tile != 'C')
        return;

    addVirus(r, c);

    if (tile == '.')
        board[r][c] = 'V';
    else {
        board[r][c] = 'X';
        infectedHospitals++;
        if (tile == 'A') score -= 300;
        if (tile == 'B') score -= 200;
        if (tile == 'C') score -= 500;
        printf("[경고] %c병원 감염! 현재 점수: %d점\n", tile, score);
    }
}

void spreadVirus(void) //4
{
    VirusNode* p = head;
    VirusNode* last = tail;

    while (p != NULL) {
        infect(p->row - 1, p->col);
        infect(p->row + 1, p->col);
        infect(p->row, p->col - 1);
        infect(p->row, p->col + 1);

        if (p == last)
            break;
        p = p->next;
    }
}

void printResult(int completedTurns) //7
{
    printMap();
    printf("\n========== 최종 결과 ==========\n");
    printf("진행한 턴: %d / %d\n", completedTurns, MAX_TURN);
    printf("최종 점수: %d / 1000점\n", score);
    printf("생존 병원: %d / 3개\n", 3 - infectedHospitals);

    if (score == 1000) printf("등급: S (완벽한 방어)\n");
    else if (score >= 800) printf("등급: A\n");
    else if (score >= 500) printf("등급: B\n");
    else if (score > 0) printf("등급: C\n");
    else printf("등급: F\n");
}

int main(void)
{
    int turn, choice, usedWall, again = 1, quit;
 
    srand(time(NULL));

    printf("===== 바이러스 디펜스: 최후의 10턴 =====\n");
    printf("지도 3개 중 무작위로 하나를 선택합니다.\n");
    printf("A병원 -300점, B병원 -200점, C병원 -500점\n");

    while (again == 1) {
        initGame();
        turn = 1;
        quit = 0;

        while (turn <= MAX_TURN && infectedHospitals < 3) {
            usedWall = 0;
            while (1) {
                printf("\n===== %d / %d 턴 =====\n", turn, MAX_TURN);
                printMap();
                printf("현재 점수: %d | 남은 방화벽: %d | 생존 병원: %d/3\n",
                    score, wallsLeft, 3 - infectedHospitals);
                printf("1. 방화벽 설치  2. 다음 턴  0. 종료\n선택: ");
                fflush(stdout);

                if (scanf("%d", &choice) != 1) {
                    if (feof(stdin)) {
                        freeViruses();
                        return 0;
                    }
                    clearInput();
                    printf("메뉴 번호를 숫자로 입력하세요.\n");
                    continue;
                }

                if (choice == 0) {
                    quit = 1;
                    break;
                }
                else if (choice == 1) {
                    if (usedWall)
                        printf("한 턴에는 방화벽을 1개만 설치할 수 있습니다.\n");
                    else if (putWall())
                        usedWall = 1;
                }
                else if (choice == 2) {
                    spreadVirus();
                    turn++;
                    break;
                }
                else
                    printf("0, 1, 2 중에서 선택하세요.\n");
            }
            if (quit)
                break;
        }

        if (quit)
            break;

        printResult(turn - 1);
        printf("\n다시 플레이하시겠습니까? (1: 예 / 0: 아니요): ");
        fflush(stdout);
        if (scanf("%d", &again) != 1)
            again = 0;
    }

    freeViruses();
    printf("게임을 종료합니다.\n");
    return 0;
}
