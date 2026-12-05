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

//player 정보
static int player_nr;
static int player_credit[MAX_PLAYER];               //누적 학점
static int player_energy[MAX_PLAYER];               //현재 에너지
static int player_position[MAX_PLAYER];             //현재 위치 (칸 번호)
static int player_graduated[MAX_PLAYER];            //졸업했으면 1
static char player_name[MAX_PLAYER][MAX_CHARNAME];  //이름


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
        if (player_graduated[i] == 1)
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
        scanf("%s", player_name[i]);
        fflush(stdin);

        player_credit[i] = 0;
        player_energy[i] = initEnergy;      //시작 에너지 = 집 칸의 에너지
        player_position[i] = 0;             //집에서 출발
        player_graduated[i] = 0;
    }
}


//모든 플레이어 상태 출력 (위치, 누적 학점, 현재 에너지)
void printPlayerStatus(void)
{
    int i;

    printf("\n========================== PLAYER STATUS ==========================\n");
    for (i=0;i<player_nr;i++)
    {
        printf("%s at %i.%s, credit: %i, energy: %i\n",
               player_name[i],
               player_position[i], smmObj_getBoardName(player_position[i]),
               player_credit[i], player_energy[i]);
    }
    printf("===================================================================\n\n");
}


//step 칸만큼 한 칸씩 이동하면서 지나가는 칸 이름 출력
void goForward(int player, int step)
{
    int i;

    for (i=0;i<step;i++)
    {
        player_position[player] = (player_position[player] + 1) % board_nr;   //마지막 칸 다음은 집(0번)
        printf("  => Jump to %s\n", smmObj_getBoardName(player_position[player]));

        //집을 지나가면 에너지 충전
        if (player_position[player] == 0)
        {
            player_energy[player] += smmObj_getBoardEnergy(0);
            printf("   -> returned to HOME! energy charged by %i (total : %i)\n",
                   smmObj_getBoardEnergy(0), player_energy[player]);

            //졸업 학점을 채우고 집에 오면 졸업 (바로 멈춤)
            if (player_credit[player] >= GRADUATE_CREDIT)
            {
                player_graduated[player] = 1;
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
    smmNode_e type = smmObj_getBoardType(player_position[player]);

    switch(type)
    {
        //case lecture: (다음 주차에 구현)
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
               board_nr, name, smmObj_getNodeName(type), credit, energy);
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

    generatePlayers(player_nr, smmObj_getBoardEnergy(0));   //시작 에너지 = 집(0번 칸) 에너지


    //3. SM Marble game starts ---------------------------------------------------------------------------------
    while (isGraduated() < 0) //is anybody graduated?
    {
        int die_result;

        //4-1. initial printing
        printPlayerStatus();

        //4-2. die rolling (if not in experiment)
        printf("This is %s's turn ::::", player_name[turn]);
        die_result = rolldie(turn);
        printf("--> result : %i\n", die_result);

        //4-3. go forward
        goForward(turn, die_result);

		//4-4. take action at the destination node of the board
        actionNode(turn);

        //4-5. next turn
        turn = (turn + 1) % player_nr;
    }

    return 0;
}
