//
//  main.c
//  SMMarble
//
//  Created by Juyeop Kim on 2023/11/05.
//

#include <time.h>
#include <string.h>
#include "smm_object.h"
#include "smm_database.h"
#include "smm_common.h"

#define BOARDFILEPATH "marbleBoardConfig.txt"
#define FOODFILEPATH "marbleFoodConfig.txt"
#define FESTFILEPATH "marbleFestivalConfig.txt"


//board configuration parameters
static int board_nr;
static int food_nr;
static int festival_nr;

static int lab_nr;          //실험실 칸 번호


//player 정보 : 배열 여러 개 → 구조체 하나로
typedef struct player {
    char name[MAX_CHARNAME];    //이름
    int position;               //현재 위치 (칸 번호)
    int credit;                 //누적 학점
    int energy;                 //현재 에너지
    int flag_exp;               //실험중이면 성공 기준값(1~6), 아니면 0
    int flag_graduated;         //졸업했으면 1
} player_t;

static player_t* players;       //13주차 : 플레이어 수만큼 malloc으로 만듦
static int player_nr;


//function prototypes
#if 0
int isGraduated(void); //check if any player is graduated
void generatePlayers(int n, int initEnergy); //generate a new player
void printGrades(int player); //print grade history of the player
void goForward(int player, int step); //make player go "step" steps on the board (check if player is graduated)
void printPlayerStatus(void); //print all player status at the beginning of each turn
float calcAverageGrade(int player); //calculate average grade of the player
smmGrade_e takeLecture(int player, char *lectureName, int credit); //take the lecture (insert a grade of the player)
void* findGrade(int player, char *lectureName); //find the grade from the player's grade history
void printGrades(int player); //print all the grade history of the player
#endif
int isGraduated(void);
void generatePlayers(int n, int initEnergy);
void goForward(int player, int step);
void printPlayerStatus(void);
float calcAverageGrade(int player);
smmGrade_e takeLecture(int player, char *lectureName, int credit);
void* findGrade(int player, char *lectureName);
void printGrades(int player);
int rolldie(int player);
void actionNode(int player);


//입력 버퍼 비우기 : 엔터(\n)까지 남은 글자를 전부 읽어서 버림
//(fflush(stdin)은 윈도우에서만 동작하고 맥에서는 버퍼가 안 비워져서 직접 만듦)
void clearBuffer(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

//아무 키(엔터) 기다리기 : 처음 누른 글자를 돌려줌
int waitKey(void)
{
    int c = getchar();
    if (c != '\n' && c != EOF)
        clearBuffer();
    return c;
}


//졸업한 플레이어가 있으면 그 번호, 없으면 -1
int isGraduated(void)
{
    int i;
    for (i=0;i<player_nr;i++)
    {
        if (players[i].flag_graduated == 1)
            return i;
    }
    return -1;
}


//플레이어 n명의 이름을 입력받고 초기화
void generatePlayers(int n, int initEnergy)
{
    int i;

    players = (player_t*)malloc(n * sizeof(player_t));     //플레이어 n명만큼 메모리 할당
    if (players == NULL)
    {
        printf("[ERROR] failed to allocate players!\n");
        exit(1);
    }

    for (i=0;i<n;i++)
    {
        printf("Input player %i name : ", i);
        scanf("%s", players[i].name);
        clearBuffer();

        players[i].credit = 0;
        players[i].energy = initEnergy;      //시작 에너지 = 집 칸의 에너지
        players[i].position = 0;             //집에서 출발
        players[i].flag_exp = 0;
        players[i].flag_graduated = 0;
    }
}


//모든 플레이어 상태 출력 (위치, 누적 학점, 현재 에너지)
void printPlayerStatus(void)
{
    int i;

    printf("\n========================== PLAYER STATUS ==========================\n");
    for (i=0;i<player_nr;i++)
    {
        printf("%s at %i.%s%s, credit: %i, energy: %i\n",
               players[i].name,
               players[i].position, smmObj_getNodeName(smmdb_getData(LISTNO_NODE, players[i].position)),
               (players[i].flag_exp > 0) ? "(exp.)" : "",     //실험중이면 (exp.) 표시
               players[i].credit, players[i].energy);
    }
    printf("===================================================================\n\n");
}


//step 칸만큼 한 칸씩 이동하면서 지나가는 칸 이름 출력
void goForward(int player, int step)
{
    int i;

    for (i=0;i<step;i++)
    {
        players[player].position = (players[player].position + 1) % board_nr;   //마지막 칸 다음은 집(0번)
        printf("  => Jump to %s\n", smmObj_getNodeName(smmdb_getData(LISTNO_NODE, players[player].position)));

        //집을 지나가면 에너지 충전
        if (players[player].position == 0)
        {
            players[player].energy += smmObj_getNodeEnergy(smmdb_getData(LISTNO_NODE, 0));
            printf("   -> returned to HOME! energy charged by %i (total : %i)\n",
                   smmObj_getNodeEnergy(smmdb_getData(LISTNO_NODE, 0)), players[player].energy);

            //졸업 학점을 채우고 집에 오면 졸업 (바로 멈춤)
            if (players[player].credit >= GRADUATE_CREDIT)
            {
                players[player].flag_graduated = 1;
                break;
            }
        }
    }
}


//평균 학점 = (학점 x 성적점수)의 합 / 학점의 합
float calcAverageGrade(int player)
{
    int i;
    int len = smmdb_len(LISTNO_OFFSET_GRADE + player);     //이 플레이어가 들은 강의 수
    int sumCredit = 0;
    float sumScore = 0.0;

    if (len == 0)
        return 0.0;

    for (i=0;i<len;i++)
    {
        void* gradePtr = smmdb_getData(LISTNO_OFFSET_GRADE + player, i);
        int credit = smmObj_getNodeCredit(gradePtr);

        sumScore += credit * smmObj_getGradeScore(smmObj_getNodeGrade(gradePtr));
        sumCredit += credit;
    }

    return sumScore / sumCredit;
}


//강의 수강 : 랜덤 성적으로 수강 이력 객체를 만들어서 플레이어의 linked list에 저장
smmGrade_e takeLecture(int player, char *lectureName, int credit)
{
    smmGrade_e grade = (smmGrade_e)(rand() % 9);       //A+ ~ C- 중 랜덤
    void* gradePtr = smmObj_genObject(lectureName, SMMNODE_TYPE_LECTURE, credit, 0, grade);

    smmdb_addTail(LISTNO_OFFSET_GRADE + player, gradePtr);

    return grade;
}


//이미 들은 강의인지 찾기 (있으면 그 수강 이력, 없으면 NULL)
void* findGrade(int player, char *lectureName)
{
    int i;
    int len = smmdb_len(LISTNO_OFFSET_GRADE + player);

    for (i=0;i<len;i++)
    {
        void* gradePtr = smmdb_getData(LISTNO_OFFSET_GRADE + player, i);
        if (strcmp(smmObj_getNodeName(gradePtr), lectureName) == 0)
            return gradePtr;
    }
    return NULL;
}


//플레이어가 들은 강의의 이름, 학점, 성적 출력
void printGrades(int player)
{
    int i;
    int len = smmdb_len(LISTNO_OFFSET_GRADE + player);

    printf("--> Printing player %s's grade (average %f) ::::\n", players[player].name, calcAverageGrade(player));
    for (i=0;i<len;i++)
    {
        void* gradePtr = smmdb_getData(LISTNO_OFFSET_GRADE + player, i);
        printf("  => %s (credit:%i) : %s\n",
               smmObj_getNodeName(gradePtr), smmObj_getNodeCredit(gradePtr),
               smmObj_getGradeName(smmObj_getNodeGrade(gradePtr)));
    }
}


int rolldie(int player)
{
    int c;
    printf(" Press any key to roll a die (press g to see grade): ");
    c = waitKey();

    if (c == 'g')       //g를 누르면 성적 출력
        printGrades(player);

    return (rand()%MAX_DIE + 1);
}


//action code when a player stays at a node
void actionNode(int player)
{
    int pos = players[player].position;
    void* boardPtr = smmdb_getData(LISTNO_NODE, pos);      //지금 칸의 객체
    smmNode_e type = smmObj_getNodeType(boardPtr);
    char* name = smmObj_getNodeName(boardPtr);
    player_t* p = &players[player];      //구조체 포인터 : players[player].xxx 를 p->xxx 로 짧게 쓰기

    switch(type)
    {
        //강의 : join 하면 학점 +, 에너지 - (에너지가 모자라면 못 들음)
        case SMMNODE_TYPE_LECTURE:
        {
            char input[MAX_CHARNAME];

            while (1)
            {
                printf("   -> Lecture %s (credit:%i, energy:%i) starts! join or drop? : ",
                       name, smmObj_getNodeCredit(boardPtr), smmObj_getNodeEnergy(boardPtr));
                scanf("%s", input);
                clearBuffer();

                if (strcmp(input, "join") == 0 || strcmp(input, "drop") == 0)
                    break;
                printf("   -> invalid input! input \"drop\" or \"join\"!\n");
            }

            if (strcmp(input, "drop") == 0)
            {
                printf("   -> %s drops the lecture %s!\n", p->name, name);
            }
            else if (p->energy < smmObj_getNodeEnergy(boardPtr))
            {
                printf("   -> %s is too hungry to take the lecture %s (remained:%i, required:%i)\n",
                       p->name, name, p->energy, smmObj_getNodeEnergy(boardPtr));
            }
            else if (findGrade(player, name) != NULL)     //이미 들은 강의는 못 들음
            {
                printf("   -> %s has already taken the lecture %s!!\n", p->name, name);
            }
            else
            {
                smmGrade_e grade = takeLecture(player, name, smmObj_getNodeCredit(boardPtr));

                p->credit += smmObj_getNodeCredit(boardPtr);
                p->energy -= smmObj_getNodeEnergy(boardPtr);
                printf("   -> %s successfully takes the lecture %s with grade %s (average : %f, remained energy : %i)\n",
                       p->name, name, smmObj_getGradeName(grade), calcAverageGrade(player), p->energy);
            }
            break;
        }

        //식당 : 에너지 보충
        case SMMNODE_TYPE_RESTAURANT:
            p->energy += smmObj_getNodeEnergy(boardPtr);
            printf("   -> Let's eat in %s and charge %i energies (remained energy : %i)\n",
                   name, smmObj_getNodeEnergy(boardPtr), p->energy);
            break;

        //실험실 : 실험중이면 주사위가 기준값 이상 나와야 탈출
        case SMMNODE_TYPE_LABORATORY:
            if (p->flag_exp > 0)
            {
                int result;

                printf("\n   -> Experiment time! (threshold: %i)\n", p->flag_exp);
                p->energy -= smmObj_getNodeEnergy(boardPtr);     //실험할 때마다 에너지 소요 (음수 가능)
                result = rolldie(player);
                printf("   -> Experiment result : %i, ", result);

                if (result >= p->flag_exp)
                {
                    printf("success! %s can exit this lab!\n", p->name);
                    p->flag_exp = 0;
                }
                else
                {
                    printf("fail T_T. %s needs more experiment......\n", p->name);
                }
            }
            else
            {
                printf("   -> This is not experiment time. You can go through this lab.\n");
            }
            break;

        //실험 : 실험실로 이동 + 성공 기준값(1~6) 랜덤으로 정하기
        case SMMNODE_TYPE_EXPERIMENT:
            p->position = lab_nr;
            p->flag_exp = rand() % MAX_DIE + 1;
            printf("   -> OMG! This is experiment time!! %s goes to the lab.\n", p->name);
            break;

        //집 : 졸업했으면 축하 메시지
        case SMMNODE_TYPE_HOME:
            if (p->flag_graduated == 1)
            {
                printf("\n=======================================================================\n");
                printf("Congratulation!!!! %s graduates with credits %i (grade:%f)!\n",
                       p->name, p->credit, calcAverageGrade(player));
                printf("=======================================================================\n");
                printGrades(player);       //졸업한 플레이어가 들은 강의 출력
            }
            break;

        //보충찬스 : 음식카드 한 장을 랜덤으로 골라서 에너지 보충
        case SMMNODE_TYPE_FOODCHANCE:
        {
            void* foodPtr;

            printf("   -> %s gets a food chance! press any key to pick a food card:", p->name);
            waitKey();

            foodPtr = smmdb_getData(LISTNO_FOODCARD, rand() % food_nr);
            p->energy += smmObj_getNodeEnergy(foodPtr);
            printf("   -> %s picks %s and charges %i (remained energy : %i)\n",
                   p->name, smmObj_getNodeName(foodPtr), smmObj_getNodeEnergy(foodPtr), p->energy);
            break;
        }

        //축제 : 축제카드 한 장을 랜덤으로 골라서 미션 수행
        case SMMNODE_TYPE_FESTIVAL:
        {
            void* festPtr;

            printf("   -> %s participates to Snow Festival! press any key to pick a festival card:", p->name);
            waitKey();

            festPtr = smmdb_getData(LISTNO_FESTCARD, rand() % festival_nr);
            printf("   -> MISSION : %s !!\n", smmObj_getNodeName(festPtr));
            printf("   (Press any key when mission is ended.)");
            waitKey();
            break;
        }

        default:
            break;
    }
}



int main(int argc, const char * argv[]) {

    FILE* fp;
    char name[MAX_CHARNAME];
    int type;
    int credit;
    int energy;
    void* objPtr;
    int turn = 0;

    board_nr = 0;
    food_nr = 0;
    festival_nr = 0;

    srand(time(NULL));


    //1. import parameters ---------------------------------------------------------------------------------
    //1-1. boardConfig
    if ((fp = fopen(BOARDFILEPATH,"r")) == NULL)
    {
        printf("[ERROR] failed to open %s. This file should be in the same directory of SMMarble.exe.\n", BOARDFILEPATH);
        getchar();
        return -1;
    }

    printf("Reading board component......\n");
    while (4 == fscanf(fp, "%s %i %i %i", name, &type, &credit, &energy)) //read a node parameter set
    {
        //store the parameter set
        printf(" => %i. %s (%s), credit:%i, energy:%i\n",
               board_nr, name, smmObj_getTypeName(type), credit, energy);
        if (type == SMMNODE_TYPE_LABORATORY)    //실험실 위치 기억
            lab_nr = board_nr;

        objPtr = smmObj_genObject(name, type, credit, energy, SMMNODE_GRADE_APLUS);    //칸 객체 만들기
        if (objPtr == NULL)
        {
            printf("[ERROR] failed to create a board node!\n");
            return -1;
        }
        smmdb_addTail(LISTNO_NODE, objPtr);                 //보드 linked list에 저장
        board_nr++;
    }
    fclose(fp);
    printf("Total number of board nodes : %i\n", board_nr);



    //2. food card config
    if ((fp = fopen(FOODFILEPATH,"r")) == NULL)
    {
        printf("[ERROR] failed to open %s. This file should be in the same directory of SMMarble.exe.\n", FOODFILEPATH);
        return -1;
    }

    printf("\n\nReading food card component......\n");
    while (2 == fscanf(fp, "%s %i", name, &energy)) //read a food parameter set
    {
        //store the parameter set
        printf(" => %i. %s, charge:%i\n", food_nr, name, energy);

        objPtr = smmObj_genObject(name, SMMNODE_TYPE_FOODCHANCE, 0, energy, SMMNODE_GRADE_APLUS);
        if (objPtr == NULL)
        {
            printf("[ERROR] failed to create a food card!\n");
            return -1;
        }
        smmdb_addTail(LISTNO_FOODCARD, objPtr);             //음식카드 linked list에 저장
        food_nr++;
    }
    fclose(fp);
    printf("Total number of food cards : %i\n", food_nr);



    //3. festival card config
    if ((fp = fopen(FESTFILEPATH,"r")) == NULL)
    {
        printf("[ERROR] failed to open %s. This file should be in the same directory of SMMarble.exe.\n", FESTFILEPATH);
        return -1;
    }

    printf("\n\nReading festival card component......\n");
    while (1 == fscanf(fp, "%s", name)) //read a festival card string
    {
        //store the parameter set
        printf(" => %i. %s\n", festival_nr, name);

        objPtr = smmObj_genObject(name, SMMNODE_TYPE_FESTIVAL, 0, 0, SMMNODE_GRADE_APLUS);
        if (objPtr == NULL)
        {
            printf("[ERROR] failed to create a festival card!\n");
            return -1;
        }
        smmdb_addTail(LISTNO_FESTCARD, objPtr);             //축제카드 linked list에 저장
        festival_nr++;
    }
    fclose(fp);
    printf("Total number of festival cards : %i\n", festival_nr);


    //2. Player configuration ---------------------------------------------------------------------------------
    do
    {
        //input player number to player_nr
        printf("Input No. of players (1 ~ %i) : ", MAX_PLAYER);
        if (scanf("%i", &player_nr) != 1)     //숫자가 아닌 걸 입력하면 다시 물어봄
            player_nr = 0;
        clearBuffer();
    }
    while (player_nr <= 0 || player_nr > MAX_PLAYER);

    generatePlayers(player_nr, smmObj_getNodeEnergy(smmdb_getData(LISTNO_NODE, 0)));   //시작 에너지 = 집(0번 칸) 에너지


    //3. SM Marble game starts ---------------------------------------------------------------------------------
    while (isGraduated() < 0) //is anybody graduated?
    {
        int die_result;

        //4-1. initial printing
        printPlayerStatus();

        //4-2. die rolling (if not in experiment)
        printf("This is %s's turn ::::", players[turn].name);
        if (players[turn].flag_exp == 0)     //실험중이면 이동하지 않음
        {
            die_result = rolldie(turn);
            printf("--> result : %i\n", die_result);

            //4-3. go forward
            goForward(turn, die_result);
        }

		//4-4. take action at the destination node of the board
        actionNode(turn);

        //4-5. next turn
        turn = (turn + 1) % player_nr;
    }

    return 0;
}
