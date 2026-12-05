//
//  smm_node.c
//  SMMarble
//
//  Created by Juyeop Kim on 2023/11/05.
//

#include "smm_common.h"
#include "smm_object.h"
#include <string.h>

#define MAX_NODETYPE    7
#define MAX_GRADE       9

#define MAX_NODE        50


static char smmNodeName[MAX_NODETYPE][MAX_CHARNAME] = {
    "lecture",
    "restaurant",
    "laboratory",
    "home",
    "experiment",
    "foodChance",
    "festival"
};

static char smmGradeName[MAX_GRADE][MAX_CHARNAME] = {
    "A+",
    "A0",
    "A-",
    "B+",
    "B0",
    "B-",
    "C+",
    "C0",
    "C-"
};



//보드 정보 저장 (이 파일 안에서만 접근 가능)
static char board_name[MAX_NODE][MAX_CHARNAME];
static smmNode_e board_type[MAX_NODE];
static int board_credit[MAX_NODE];
static int board_energy[MAX_NODE];
static int board_nr = 0;


//object generation
void smmObj_genNode(char* name, smmNode_e type, int credit, int energy)
{
    if (board_nr >= MAX_NODE)      //칸이 너무 많으면 더 저장하지 않음
        return;

    strcpy(board_name[board_nr], name);
    board_type[board_nr] = type;
    board_credit[board_nr] = credit;
    board_energy[board_nr] = energy;

    board_nr++;
}



//member retrieving
char* smmObj_getBoardName(int idx)
{
    return board_name[idx];
}

smmNode_e smmObj_getBoardType(int idx)
{
    return board_type[idx];
}

int smmObj_getBoardCredit(int idx)
{
    return board_credit[idx];
}

int smmObj_getBoardEnergy(int idx)
{
    return board_energy[idx];
}



//element to string
char* smmObj_getNodeName(smmNode_e type)
{
    return smmNodeName[type];
}

char* smmObj_getGradeName(smmGrade_e grade)
{
    return smmGradeName[grade];
}
