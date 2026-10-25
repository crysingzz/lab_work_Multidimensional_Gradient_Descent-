/*
 * <character encoding>UTF-8 with signature</character encoding>
 * <summary>IdEcoLab2</summary>
 * <description>Identifier and static factory of Eco.Lab2.</description>
 * <reference>implement-lab2-acom-composition</reference>
 * <author>Eco.Lab2 contributors</author>
 */

#ifndef __ID_ECO_LAB2_H__
#define __ID_ECO_LAB2_H__

#include "IEcoBase1.h"

/* EcoLab2 CID = {2BB68F61-77A7-40D7-AB39-8FC81A61B89E} */
static const UGUID CID_EcoLab2 = {0x01, 0x10,
    {0x2B, 0xB6, 0x8F, 0x61, 0x77, 0xA7, 0x40, 0xD7,
     0xAB, 0x39, 0x8F, 0xC8, 0x1A, 0x61, 0xB8, 0x9E}};

extern IEcoComponentFactory* GetIEcoComponentFactoryPtr_2BB68F6177A740D7AB398FC81A61B89E;

#endif
