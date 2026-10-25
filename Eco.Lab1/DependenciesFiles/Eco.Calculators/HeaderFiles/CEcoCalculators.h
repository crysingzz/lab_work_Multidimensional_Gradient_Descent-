/* Private object layout for the implementation and composition UnitTest. */
#ifndef __C_ECO_CALCULATORS_H__
#define __C_ECO_CALCULATORS_H__

#include "IEcoCalculatorX.h"
#include "IEcoCalculatorY.h"
#include "IEcoMemoryAllocator1.h"

typedef struct CEcoCalculator {
    IEcoCalculatorXVTbl* m_pVTblX;
    IEcoCalculatorYVTbl* m_pVTblY;
    IEcoUnknownVTbl* m_pVTblInnerUnknown;
    uint32_t m_cRef;
    uint32_t m_kind;
    IEcoUnknown* m_pOuter;
    IEcoMemoryAllocator1* m_pIMem;
    IEcoCalculatorX* m_pInnerX;
    IEcoCalculatorY* m_pInnerY;
} CEcoCalculator;

#endif
