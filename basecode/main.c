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

static player_t players[MAX_PLAYER];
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
int rolldie(int player);
void actionNode(int player);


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

    for (i=0;i<n;i++)
    {
        printf("Input player %i name : ", i);
        scanf("%s", players[i].name);
        fflush(stdin);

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
               players[i].position, smmObj_getNodeName(players[i].position),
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
        printf("  => Jump to %s\n", smmObj_getNodeName(players[player].position));

        //집을 지나가면 에너지 충전
        if (players[player].position == 0)
        {
            players[player].energy += smmObj_getNodeEnergy(0);
            printf("   -> returned to HOME! energy charged by %i (total : %i)\n",
                   smmObj_getNodeEnergy(0), players[player].energy);

            //졸업 학점을 채우고 집에 오면 졸업 (바로 멈춤)
            if (players[player].credit >= GRADUATE_CREDIT)
            {
                players[player].flag_graduated = 1;
                break;
            }
        }
    }
}


int rolldie(int player)
{
    char c;
    printf(" Press any key to roll a die (press g to see grade): ");
    c = getchar();
    fflush(stdin);

#if 0
    if (c == 'g')
        printGrades(player);
#endif

    return (rand()%MAX_DIE + 1);
}


//action code when a player stays at a node
void actionNode(int player)
{
    int pos = players[player].position;
    smmNode_e type = smmObj_getNodeType(pos);
    char* name = smmObj_getNodeName(pos);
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
                       name, smmObj_getNodeCredit(pos), smmObj_getNodeEnergy(pos));
                scanf("%s", input);
                fflush(stdin);

                if (strcmp(input, "join") == 0 || strcmp(input, "drop") == 0)
                    break;
                printf("   -> invalid input! input \"drop\" or \"join\"!\n");
            }

            if (strcmp(input, "drop") == 0)
            {
                printf("   -> %s drops the lecture %s!\n", p->name, name);
            }
            else if (p->energy < smmObj_getNodeEnergy(pos))
            {
                printf("   -> %s is too hungry to take the lecture %s (remained:%i, required:%i)\n",
                       p->name, name, p->energy, smmObj_getNodeEnergy(pos));
            }
            else
            {
                p->credit += smmObj_getNodeCredit(pos);
                p->energy -= smmObj_getNodeEnergy(pos);
                printf("   -> %s takes the lecture %s! (credit : %i, remained energy : %i)\n",
                       p->name, name, p->credit, p->energy);
            }
            break;
        }

        //식당 : 에너지 보충
        case SMMNODE_TYPE_RESTAURANT:
            p->energy += smmObj_getNodeEnergy(pos);
            printf("   -> Let's eat in %s and charge %i energies (remained energy : %i)\n",
                   name, smmObj_getNodeEnergy(pos), p->energy);
            break;

        //실험실 : 실험중이면 주사위가 기준값 이상 나와야 탈출
        case SMMNODE_TYPE_LABORATORY:
            if (p->flag_exp > 0)
            {
                int result;

                printf("\n   -> Experiment time! (threshold: %i)\n", p->flag_exp);
                p->energy -= smmObj_getNodeEnergy(pos);     //실험할 때마다 에너지 소요 (음수 가능)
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
                printf("Congratulation!!!! %s graduates with credits %i!\n", p->name, p->credit);
                printf("=======================================================================\n");
            }
            break;

        //보충찬스, 축제 : 카드가 필요해서 다음 주차에 구현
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

        smmObj_genNode(name, type, credit, energy);
        board_nr++;
    }
    fclose(fp);
    printf("Total number of board nodes : %i\n", board_nr);



#if 0   //음식카드, 축제카드는 다음 주차에 구현
    //2. food card config
    if ((fp = fopen(FOODFILEPATH,"r")) == NULL)
    {
        printf("[ERROR] failed to open %s. This file should be in the same directory of SMMarble.exe.\n", FOODFILEPATH);
        return -1;
    }

    printf("\n\nReading food card component......\n");
    while () //read a food parameter set
    {
        //store the parameter set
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
    while () //read a festival card string
    {
        //store the parameter set
    }
    fclose(fp);
    printf("Total number of festival cards : %i\n", festival_nr);
#endif


    //2. Player configuration ---------------------------------------------------------------------------------
    do
    {
        //input player number to player_nr
        printf("Input No. of players (1 ~ %i) : ", MAX_PLAYER);
        scanf("%i", &player_nr);
        fflush(stdin);
    }
    while (player_nr <= 0 || player_nr > MAX_PLAYER);

    generatePlayers(player_nr, smmObj_getNodeEnergy(0));   //시작 에너지 = 집(0번 칸) 에너지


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
