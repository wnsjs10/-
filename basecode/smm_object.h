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



//object generation
void smmObj_genNode(char* name, int type, int credit, int energy)

//member retrieving
void smmObj_genNode(char* name, int type, int credit, int energy)
{
    strcpy(&board_name[board_nr][0],name);
    board_type[board_nr] = type;
    board_credit[board_nr] = credit;
    board_energy[board_nr] = energy;

    board_nr++;
}



//member retrieving
char* smmObj_getBoardName(int idx);
int smmObj_getBoardType(int idx);
int smmObj_getBoardCredit(int idx);
int smmObj_getBoardEnergy(int idx);

//element to string
char* smmObj_getNodeName(int type);
char* smmObj_getGradeName(int grade);




//element to string



#endif /* smm_object_h */
