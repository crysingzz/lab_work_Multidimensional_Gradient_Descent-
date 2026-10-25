/*
 * <character encoding>UTF-8 with signature</character encoding>
 * <summary>IEcoCalculatorY</summary>
 * <description>InsideACOM multiplication and division interface.</description>
 * <reference>IEcoCalculatorY.idl</reference>
 * <author>Eco.Lab2 contributors</author>
 */

#ifndef __I_ECO_CALCULATOR_Y_H__
#define __I_ECO_CALCULATOR_Y_H__

#include "IEcoBase1.h"

/* IEcoCalculatorY IID = {BD6414C2-9096-423E-A90C-04D77AFD1CAD} */
#ifndef __IID_IEcoCalculatorY
static const UGUID IID_IEcoCalculatorY = {0x01, 0x10,
    {0xBD, 0x64, 0x14, 0xC2, 0x90, 0x96, 0x42, 0x3E,
     0xA9, 0x0C, 0x04, 0xD7, 0x7A, 0xFD, 0x1C, 0xAD}};
#endif

typedef struct IEcoCalculatorY* IEcoCalculatorYPtr_t;

typedef struct IEcoCalculatorYVTbl {
    int16_t (ECOCALLMETHOD *QueryInterface)(/* in */ IEcoCalculatorYPtr_t me,
        /* in */ const UGUID* riid, /* out */ voidptr_t* ppv);
    uint32_t (ECOCALLMETHOD *AddRef)(/* in */ IEcoCalculatorYPtr_t me);
    uint32_t (ECOCALLMETHOD *Release)(/* in */ IEcoCalculatorYPtr_t me);
    int32_t (ECOCALLMETHOD *Multiplication)(/* in */ IEcoCalculatorYPtr_t me,
        /* in */ int16_t a, /* in */ int16_t b);
    int16_t (ECOCALLMETHOD *Division)(/* in */ IEcoCalculatorYPtr_t me,
        /* in */ int16_t a, /* in */ int16_t b);
} IEcoCalculatorYVTbl;

interface IEcoCalculatorY {
    IEcoCalculatorYVTbl* pVTbl;
} IEcoCalculatorY;

#endif
