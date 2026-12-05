//
//  smm_object.h
//  SMMarble object
//
//  Created by Juyeop Kim on 2023/11/05.
//

#ifndef smm_object_h
#define smm_object_h

/* node type :
    lecture,
    restaurant,
    laboratory,
    home,
    experiment,
    foodChance,
    festival
*/
typedef enum smmNode {
    SMMNODE_TYPE_LECTURE = 0,
    SMMNODE_TYPE_RESTAURANT,
    SMMNODE_TYPE_LABORATORY,
    SMMNODE_TYPE_HOME,
    SMMNODE_TYPE_EXPERIMENT,
    SMMNODE_TYPE_FOODCHANCE,
    SMMNODE_TYPE_FESTIVAL
} smmNode_e;


/* grade :
    A+,
    A0,
    A-,
    B+,
    B0,
    B-,
    C+,
    C0,
    C-
*/
typedef enum smmGrade {
    SMMNODE_GRADE_APLUS = 0,
    SMMNODE_GRADE_AZERO,
    SMMNODE_GRADE_AMINU,
    SMMNODE_GRADE_BPLUS,
    SMMNODE_GRADE_BZERO,
    SMMNODE_GRADE_BMINU,
    SMMNODE_GRADE_CPLUS,
    SMMNODE_GRADE_CZERO,
    SMMNODE_GRADE_CMINU
} smmGrade_e;



//object generation
void smmObj_genNode(char* name, smmNode_e type, int credit, int energy);

//member retrieving
char* smmObj_getNodeName(int node_nr);
smmNode_e smmObj_getNodeType(int node_nr);
int smmObj_getNodeCredit(int node_nr);
int smmObj_getNodeEnergy(int node_nr);

//element to string
char* smmObj_getTypeName(smmNode_e type);
char* smmObj_getGradeName(smmGrade_e grade);



#endif /* smm_object_h */
