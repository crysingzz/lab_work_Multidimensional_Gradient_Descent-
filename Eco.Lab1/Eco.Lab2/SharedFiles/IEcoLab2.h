/*
 * <character encoding>UTF-8 with signature</character encoding>
 * <summary>IEcoLab2</summary>
 * <description>Arithmetic routed through aggregated Eco.Lab1.</description>
 * <reference>IEcoLab2.idl</reference>
 * <author>Eco.Lab2 contributors</author>
 */

#ifndef __I_ECO_LAB2_H__
#define __I_ECO_LAB2_H__

#include "IEcoBase1.h"

/* IEcoLab2 IID = {37F2B6AD-4A30-4CAE-BFCD-5F7BA05058EF} */
static const UGUID IID_IEcoLab2 = {0x01, 0x10,
    {0x37, 0xF2, 0xB6, 0xAD, 0x4A, 0x30, 0x4C, 0xAE,
     0xBF, 0xCD, 0x5F, 0x7B, 0xA0, 0x50, 0x58, 0xEF}};

#define ECO_LAB2_ADD ((uint32_t)1)
#define ECO_LAB2_SUBTRACT ((uint32_t)2)
#define ECO_LAB2_MULTIPLY ((uint32_t)3)
#define ECO_LAB2_DIVIDE ((uint32_t)4)

typedef struct IEcoLab2* IEcoLab2Ptr_t;

typedef struct IEcoLab2VTbl {
    int16_t (ECOCALLMETHOD *QueryInterface)(/* in */ IEcoLab2Ptr_t me,
        /* in */ const UGUID* riid, /* out */ voidptr_t* ppv);
    uint32_t (ECOCALLMETHOD *AddRef)(/* in */ IEcoLab2Ptr_t me);
    uint32_t (ECOCALLMETHOD *Release)(/* in */ IEcoLab2Ptr_t me);
    int16_t (ECOCALLMETHOD *Calculate)(/* in */ IEcoLab2Ptr_t me,
        /* in */ uint32_t operation, /* in */ double_t a, /* in */ double_t b,
        /* out */ double_t* outResult);
} IEcoLab2VTbl;

interface IEcoLab2 {
    IEcoLab2VTbl* pVTbl;
} IEcoLab2;

#endif
