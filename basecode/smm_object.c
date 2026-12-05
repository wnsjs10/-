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



//1. 구조체 정의 : 보드 칸 하나의 정보 (이 파일 안에서만 사용)
typedef struct smmObject {
    char name[MAX_CHARNAME];    //칸 이름
    smmNode_e type;             //칸 종류
    int credit;                 //학점
    int energy;                 //소요/보충 에너지
} smmObject_t;

//2. 구조체 배열로 보드 저장 (예전의 name[], type[], credit[], energy[] 배열 4개 → 구조체 배열 1개)
static smmObject_t smm_node[MAX_NODE];
static int smmObj_noNode = 0;



//3. object generation
void smmObj_genNode(char* name, smmNode_e type, int credit, int energy)
{
    if (smmObj_noNode >= MAX_NODE)      //칸이 너무 많으면 더 저장하지 않음
        return;

    strcpy(smm_node[smmObj_noNode].name, name);
    smm_node[smmObj_noNode].type = type;
    smm_node[smmObj_noNode].credit = credit;
    smm_node[smmObj_noNode].energy = energy;

    smmObj_noNode++;
}



//member retrieving
char* smmObj_getNodeName(int node_nr)
{
    return smm_node[node_nr].name;
}

smmNode_e smmObj_getNodeType(int node_nr)
{
    return smm_node[node_nr].type;
}

int smmObj_getNodeCredit(int node_nr)
{
    return smm_node[node_nr].credit;
}

int smmObj_getNodeEnergy(int node_nr)
{
    return smm_node[node_nr].energy;
}



//element to string
char* smmObj_getTypeName(smmNode_e type)
{
    return smmNodeName[type];
}

char* smmObj_getGradeName(smmGrade_e grade)
{
    return smmGradeName[grade];
}
