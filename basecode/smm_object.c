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



static float smmGradeScore[MAX_GRADE] = {
    4.3, 4.0, 3.7, 3.4, 3.0, 2.7, 2.4, 2.0, 1.7
};



//1. 구조체 정의 : 보드 칸, 음식카드, 축제카드, 수강 이력을 모두 이 구조체 하나로 표현 (이 파일 안에서만 사용)
typedef struct smmObject {
    char name[MAX_CHARNAME];    //이름 (칸 이름 / 음식 이름 / 미션 / 강의 이름)
    smmNode_e type;             //칸 종류
    int credit;                 //학점
    int energy;                 //소요/보충 에너지
    smmGrade_e grade;           //성적 (수강 이력일 때만 사용)
} smmObject_t;

//2. 12주차의 static 구조체 배열 → 13주차에는 malloc으로 하나씩 만들고 linked list(smm_database)에 저장



//3. object generation : malloc으로 객체를 만들어서 주소(void*)를 돌려줌
void* smmObj_genObject(char* name, smmNode_e type, int credit, int energy, smmGrade_e grade)
{
    smmObject_t* ptr = (smmObject_t*)malloc(sizeof(smmObject_t));

    if (ptr == NULL)        //메모리 할당 실패 (출력은 main.c에서만 하므로 NULL만 돌려줌)
        return NULL;

    strcpy(ptr->name, name);
    ptr->type = type;
    ptr->credit = credit;
    ptr->energy = energy;
    ptr->grade = grade;

    return (void*)ptr;
}



//member retrieving : void*를 구조체 포인터로 바꿔서 멤버를 꺼냄
char* smmObj_getNodeName(void* obj)
{
    smmObject_t* ptr = (smmObject_t*)obj;
    return ptr->name;
}

smmNode_e smmObj_getNodeType(void* obj)
{
    smmObject_t* ptr = (smmObject_t*)obj;
    return ptr->type;
}

int smmObj_getNodeCredit(void* obj)
{
    smmObject_t* ptr = (smmObject_t*)obj;
    return ptr->credit;
}

int smmObj_getNodeEnergy(void* obj)
{
    smmObject_t* ptr = (smmObject_t*)obj;
    return ptr->energy;
}

smmGrade_e smmObj_getNodeGrade(void* obj)
{
    smmObject_t* ptr = (smmObject_t*)obj;
    return ptr->grade;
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

float smmObj_getGradeScore(smmGrade_e grade)
{
    return smmGradeScore[grade];
}
