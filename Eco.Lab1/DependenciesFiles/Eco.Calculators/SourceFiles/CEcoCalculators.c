/*
 * <character encoding>UTF-8 with signature</character encoding>
 * <summary>CEcoCalculators</summary>
 * <description>Five ACOM calculator components with containment and aggregation.</description>
 * <reference>implement-lab2-acom-composition</reference>
 * <author>Eco.Lab2 contributors</author>
 */

#include "IEcoCalculatorX.h"
#include "IEcoCalculatorY.h"
#include "IdEcoCalculators.h"
#include "IEcoSystem1.h"
#include "IEcoInterfaceBus1.h"
#include "IEcoMemoryAllocator1.h"
#include "IdEcoMemoryManager1.h"
#include "CEcoCalculators.h"
#include <stddef.h>

#define CALC_A ((uint32_t)1)
#define CALC_B ((uint32_t)2)
#define CALC_C ((uint32_t)3)
#define CALC_D ((uint32_t)4)
#define CALC_E ((uint32_t)5)

typedef struct CEcoCalculatorFactory {
    IEcoComponentFactoryVTbl* m_pVTbl;
    uint32_t m_cRef;
    uint32_t m_kind;
} CEcoCalculatorFactory;

static CEcoCalculator* Calc_FromX(IEcoCalculatorX* me) {
    return (CEcoCalculator*)((byte_t*)me - offsetof(CEcoCalculator, m_pVTblX));
}

static CEcoCalculator* Calc_FromY(IEcoCalculatorY* me) {
    return (CEcoCalculator*)((byte_t*)me - offsetof(CEcoCalculator, m_pVTblY));
}

static CEcoCalculator* Calc_FromInner(IEcoUnknown* me) {
    return (CEcoCalculator*)((byte_t*)me -
        offsetof(CEcoCalculator, m_pVTblInnerUnknown));
}

static uint32_t Calc_AddRefLocal(CEcoCalculator* pCMe) {
    ++pCMe->m_cRef;
    return pCMe->m_cRef;
}

static uint32_t Calc_ReleaseLocal(CEcoCalculator* pCMe) {
    IEcoMemoryAllocator1* pIMem;
    uint32_t count;
    count = --pCMe->m_cRef;
    if (count != 0) {
        return count;
    }
    pIMem = pCMe->m_pIMem;
    if (pCMe->m_pInnerX != 0) {
        pCMe->m_pInnerX->pVTbl->Release(pCMe->m_pInnerX);
    }
    if (pCMe->m_pInnerY != 0) {
        pCMe->m_pInnerY->pVTbl->Release(pCMe->m_pInnerY);
    }
    pIMem->pVTbl->Free(pIMem, pCMe);
    pIMem->pVTbl->Release(pIMem);
    return 0;
}

/* Local QI never asks the controlling outer object to find an inner IID. */
static int16_t Calc_QueryLocal(CEcoCalculator* pCMe,
    const UGUID* riid, voidptr_t* ppv) {
    if (ppv != 0) {
        *ppv = 0;
    }
    if (pCMe == 0 || riid == 0 || ppv == 0) {
        return ERR_ECO_POINTER;
    }
    if (IsEqualUGUID(riid, &IID_IEcoUnknown) && pCMe->m_pOuter != 0) {
        *ppv = &pCMe->m_pVTblInnerUnknown;
        Calc_AddRefLocal(pCMe);
        return ERR_ECO_SUCCESS;
    }
    if ((IsEqualUGUID(riid, &IID_IEcoUnknown) &&
         pCMe->m_kind != CALC_E) ||
        (IsEqualUGUID(riid, &IID_IEcoCalculatorX) &&
         pCMe->m_kind != CALC_E)) {
        *ppv = &pCMe->m_pVTblX;
    }
    else if ((IsEqualUGUID(riid, &IID_IEcoUnknown) &&
              pCMe->m_kind == CALC_E) ||
             (IsEqualUGUID(riid, &IID_IEcoCalculatorY) &&
              (pCMe->m_kind == CALC_C || pCMe->m_kind == CALC_D ||
               pCMe->m_kind == CALC_E))) {
        *ppv = &pCMe->m_pVTblY;
    }
    else {
        return ERR_ECO_NOINTERFACE;
    }
    if (pCMe->m_pOuter != 0) {
        pCMe->m_pOuter->pVTbl->AddRef(pCMe->m_pOuter);
    }
    else {
        Calc_AddRefLocal(pCMe);
    }
    return ERR_ECO_SUCCESS;
}

static int16_t Calc_QueryPublic(CEcoCalculator* pCMe,
    const UGUID* riid, voidptr_t* ppv) {
    if (ppv != 0) {
        *ppv = 0;
    }
    if (pCMe == 0 || riid == 0 || ppv == 0) {
        return ERR_ECO_POINTER;
    }
    if (pCMe->m_pOuter != 0) {
        return pCMe->m_pOuter->pVTbl->QueryInterface(
            pCMe->m_pOuter, riid, ppv);
    }
    return Calc_QueryLocal(pCMe, riid, ppv);
}

static uint32_t Calc_AddRefPublic(CEcoCalculator* pCMe) {
    if (pCMe->m_pOuter != 0) {
        return pCMe->m_pOuter->pVTbl->AddRef(pCMe->m_pOuter);
    }
    return Calc_AddRefLocal(pCMe);
}

static uint32_t Calc_ReleasePublic(CEcoCalculator* pCMe) {
    if (pCMe->m_pOuter != 0) {
        return pCMe->m_pOuter->pVTbl->Release(pCMe->m_pOuter);
    }
    return Calc_ReleaseLocal(pCMe);
}

static int16_t ECOCALLMETHOD Calc_XQuery(IEcoCalculatorX* me,
    const UGUID* riid, voidptr_t* ppv) {
    return Calc_QueryPublic(me != 0 ? Calc_FromX(me) : 0, riid, ppv);
}

static uint32_t ECOCALLMETHOD Calc_XAddRef(IEcoCalculatorX* me) {
    return me != 0 ? Calc_AddRefPublic(Calc_FromX(me)) : 0;
}

static uint32_t ECOCALLMETHOD Calc_XRelease(IEcoCalculatorX* me) {
    return me != 0 ? Calc_ReleasePublic(Calc_FromX(me)) : 0;
}

static int32_t ECOCALLMETHOD Calc_Addition(IEcoCalculatorX* me,
    int16_t a, int16_t b) {
    CEcoCalculator* pCMe;
    if (me == 0) return 0;
    pCMe = Calc_FromX(me);
    if (pCMe->m_pInnerX != 0) {
        return pCMe->m_pInnerX->pVTbl->Addition(pCMe->m_pInnerX, a, b);
    }
    return (int32_t)a + (int32_t)b;
}

static int16_t ECOCALLMETHOD Calc_Subtraction(IEcoCalculatorX* me,
    int16_t a, int16_t b) {
    CEcoCalculator* pCMe;
    int32_t difference;
    if (me == 0) return 0;
    pCMe = Calc_FromX(me);
    if (pCMe->m_pInnerX != 0) {
        return pCMe->m_pInnerX->pVTbl->Subtraction(pCMe->m_pInnerX, a, b);
    }
    difference = (int32_t)a - (int32_t)b;
    if (difference > 32767) return 32767;
    if (difference < -32768) return -32768;
    return (int16_t)difference;
}

static int16_t ECOCALLMETHOD Calc_YQuery(IEcoCalculatorY* me,
    const UGUID* riid, voidptr_t* ppv) {
    return Calc_QueryPublic(me != 0 ? Calc_FromY(me) : 0, riid, ppv);
}

static uint32_t ECOCALLMETHOD Calc_YAddRef(IEcoCalculatorY* me) {
    return me != 0 ? Calc_AddRefPublic(Calc_FromY(me)) : 0;
}

static uint32_t ECOCALLMETHOD Calc_YRelease(IEcoCalculatorY* me) {
    return me != 0 ? Calc_ReleasePublic(Calc_FromY(me)) : 0;
}

static int32_t ECOCALLMETHOD Calc_Multiplication(IEcoCalculatorY* me,
    int16_t a, int16_t b) {
    CEcoCalculator* pCMe;
    if (me == 0) return 0;
    pCMe = Calc_FromY(me);
    if (pCMe->m_pInnerY != 0) {
        return pCMe->m_pInnerY->pVTbl->Multiplication(pCMe->m_pInnerY, a, b);
    }
    return (int32_t)a * (int32_t)b;
}

static int16_t ECOCALLMETHOD Calc_Division(IEcoCalculatorY* me,
    int16_t a, int16_t b) {
    CEcoCalculator* pCMe;
    if (me == 0 || b == 0) return 0;
    if (a == -32768 && b == -1) return 32767;
    pCMe = Calc_FromY(me);
    if (pCMe->m_pInnerY != 0) {
        return pCMe->m_pInnerY->pVTbl->Division(pCMe->m_pInnerY, a, b);
    }
    return (int16_t)(a / b);
}

static int16_t ECOCALLMETHOD Calc_InnerQuery(IEcoUnknown* me,
    const UGUID* riid, voidptr_t* ppv) {
    return Calc_QueryLocal(me != 0 ? Calc_FromInner(me) : 0, riid, ppv);
}

static uint32_t ECOCALLMETHOD Calc_InnerAddRef(IEcoUnknown* me) {
    return me != 0 ? Calc_AddRefLocal(Calc_FromInner(me)) : 0;
}

static uint32_t ECOCALLMETHOD Calc_InnerRelease(IEcoUnknown* me) {
    return me != 0 ? Calc_ReleaseLocal(Calc_FromInner(me)) : 0;
}

static IEcoCalculatorXVTbl g_xVTbl = {
    Calc_XQuery, Calc_XAddRef, Calc_XRelease, Calc_Addition, Calc_Subtraction
};
static IEcoCalculatorYVTbl g_yVTbl = {
    Calc_YQuery, Calc_YAddRef, Calc_YRelease, Calc_Multiplication, Calc_Division
};
static IEcoUnknownVTbl g_innerVTbl = {
    Calc_InnerQuery, Calc_InnerAddRef, Calc_InnerRelease
};

static int16_t ECOCALLMETHOD Calc_FactoryQuery(IEcoComponentFactory* me,
    const UGUID* riid, voidptr_t* ppv) {
    if (ppv != 0) {
        *ppv = 0;
    }
    if (me == 0 || riid == 0 || ppv == 0) {
        return ERR_ECO_POINTER;
    }
    if (!IsEqualUGUID(riid, &IID_IEcoUnknown) &&
        !IsEqualUGUID(riid, &IID_IEcoComponentFactory)) {
        return ERR_ECO_NOINTERFACE;
    }
    *ppv = me;
    ++((CEcoCalculatorFactory*)me)->m_cRef;
    return ERR_ECO_SUCCESS;
}

static uint32_t ECOCALLMETHOD Calc_FactoryAddRef(IEcoComponentFactory* me) {
    if (me == 0) {
        return 0;
    }
    return ++((CEcoCalculatorFactory*)me)->m_cRef;
}

static uint32_t ECOCALLMETHOD Calc_FactoryRelease(IEcoComponentFactory* me) {
    CEcoCalculatorFactory* pCMe;
    if (me == 0) {
        return 0;
    }
    pCMe = (CEcoCalculatorFactory*)me;
    if (pCMe->m_cRef != 0) {
        --pCMe->m_cRef;
    }
    return pCMe->m_cRef;
}

static int16_t ECOCALLMETHOD Calc_FactoryAlloc(IEcoComponentFactory* me,
    IEcoUnknown* pISystem, IEcoUnknown* pIUnknownOuter,
    const UGUID* riid, voidptr_t* ppv) {
    CEcoCalculatorFactory* pFactory;
    CEcoCalculator* pCObj;
    IEcoSystem1* pISys;
    IEcoInterfaceBus1* pIBus;
    IEcoMemoryAllocator1* pIMem;
    const UGUID* innerCid;
    const UGUID* innerIid;
    int16_t result;
    if (ppv != 0) {
        *ppv = 0;
    }
    if (me == 0 || pISystem == 0 || riid == 0 || ppv == 0) {
        return ERR_ECO_POINTER;
    }
    pFactory = (CEcoCalculatorFactory*)me;
    if (pIUnknownOuter != 0 &&
        (pFactory->m_kind != CALC_B || !IsEqualUGUID(riid, &IID_IEcoUnknown))) {
        return ERR_ECO_NOAGGREGATION;
    }
    pISys = 0;
    pIBus = 0;
    pIMem = 0;
    pCObj = 0;
    result = pISystem->pVTbl->QueryInterface(pISystem,
        &GID_IEcoSystem, (voidptr_t*)&pISys);
    if (result != ERR_ECO_SUCCESS || pISys == 0) {
        return result != ERR_ECO_SUCCESS ? result : ERR_ECO_NOSYSTEM;
    }
    result = pISys->pVTbl->QueryInterface(pISys,
        &IID_IEcoInterfaceBus1, (voidptr_t*)&pIBus);
    if (result != ERR_ECO_SUCCESS || pIBus == 0) {
        result = result != ERR_ECO_SUCCESS ? result : ERR_ECO_NOBUS;
        goto Cleanup;
    }
    result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoMemoryManager1,
        0, &IID_IEcoMemoryAllocator1, (voidptr_t*)&pIMem);
    if (result != ERR_ECO_SUCCESS || pIMem == 0) {
        result = result != ERR_ECO_SUCCESS ? result : ERR_ECO_GET_MEMORY_ALLOCATOR;
        goto Cleanup;
    }
    if (sizeof(CEcoCalculator) > (size_t)~(uint32_t)0) {
        result = ERR_ECO_OUTOFMEMORY;
        goto Cleanup;
    }
    pCObj = (CEcoCalculator*)pIMem->pVTbl->Alloc(pIMem,
        (uint32_t)sizeof(CEcoCalculator));
    if (pCObj == 0) {
        result = ERR_ECO_OUTOFMEMORY;
        goto Cleanup;
    }
    pCObj->m_pVTblX = &g_xVTbl;
    pCObj->m_pVTblY = &g_yVTbl;
    pCObj->m_pVTblInnerUnknown = &g_innerVTbl;
    pCObj->m_cRef = 1;
    pCObj->m_kind = pFactory->m_kind;
    pCObj->m_pOuter = pIUnknownOuter;
    pCObj->m_pIMem = pIMem;
    pCObj->m_pInnerX = 0;
    pCObj->m_pInnerY = 0;
    pIMem = 0;
    innerCid = 0;
    innerIid = 0;
    if (pCObj->m_kind == CALC_C) {
        innerCid = &CID_EcoCalculatorA;
        innerIid = &IID_IEcoCalculatorX;
    }
    else if (pCObj->m_kind == CALC_D) {
        innerCid = &CID_EcoCalculatorC;
        innerIid = &IID_IEcoCalculatorX;
    }
    else if (pCObj->m_kind == CALC_E) {
        innerCid = &CID_EcoCalculatorD;
        innerIid = &IID_IEcoCalculatorY;
    }
    if (innerCid != 0) {
        if (innerIid == &IID_IEcoCalculatorX) {
            result = pIBus->pVTbl->QueryComponent(pIBus, innerCid, 0,
                innerIid, (voidptr_t*)&pCObj->m_pInnerX);
            if (result == ERR_ECO_SUCCESS && pCObj->m_pInnerX == 0) {
                result = ERR_ECO_COMPONENT_NOTFOUND;
            }
        }
        else {
            result = pIBus->pVTbl->QueryComponent(pIBus, innerCid, 0,
                innerIid, (voidptr_t*)&pCObj->m_pInnerY);
            if (result == ERR_ECO_SUCCESS && pCObj->m_pInnerY == 0) {
                result = ERR_ECO_COMPONENT_NOTFOUND;
            }
        }
        if (result != ERR_ECO_SUCCESS) {
            goto Cleanup;
        }
        if (pCObj->m_kind == CALC_D) {
            result = pCObj->m_pInnerX->pVTbl->QueryInterface(
                pCObj->m_pInnerX, &IID_IEcoCalculatorY,
                (voidptr_t*)&pCObj->m_pInnerY);
            if (result == ERR_ECO_SUCCESS && pCObj->m_pInnerY == 0) {
                result = ERR_ECO_NOINTERFACE;
            }
            if (result != ERR_ECO_SUCCESS) {
                goto Cleanup;
            }
        }
    }
    result = Calc_QueryLocal(pCObj, riid, ppv);

Cleanup:
    if (pCObj != 0) {
        Calc_ReleaseLocal(pCObj);
    }
    if (pIMem != 0) {
        pIMem->pVTbl->Release(pIMem);
    }
    if (pIBus != 0) {
        pIBus->pVTbl->Release(pIBus);
    }
    if (pISys != 0) {
        pISys->pVTbl->Release(pISys);
    }
    return result;
}

static int16_t ECOCALLMETHOD Calc_FactoryInit(IEcoComponentFactory* me,
    IEcoUnknown* pISystem, voidptr_t pv) {
    if (me == 0 || pISystem == 0) {
        return ERR_ECO_POINTER;
    }
    (void)pv;
    return ERR_ECO_SUCCESS;
}

static char_t* ECOCALLMETHOD Calc_FactoryName(IEcoComponentFactory* me) {
    if (me == 0) {
        return 0;
    }
    switch (((CEcoCalculatorFactory*)me)->m_kind) {
    case CALC_A: return (char_t*)"EcoCalculatorA";
    case CALC_B: return (char_t*)"EcoCalculatorB";
    case CALC_C: return (char_t*)"EcoCalculatorC";
    case CALC_D: return (char_t*)"EcoCalculatorD";
    default: return (char_t*)"EcoCalculatorE";
    }
}

static char_t* ECOCALLMETHOD Calc_FactoryVersion(IEcoComponentFactory* me) {
    return me != 0 ? (char_t*)"1.0.0" : 0;
}

static char_t* ECOCALLMETHOD Calc_FactoryManufacturer(IEcoComponentFactory* me) {
    return me != 0 ? (char_t*)"Eco.Lab2 contributors" : 0;
}

static IEcoComponentFactoryVTbl g_factoryVTbl = {
    Calc_FactoryQuery, Calc_FactoryAddRef, Calc_FactoryRelease,
    Calc_FactoryAlloc, Calc_FactoryInit, Calc_FactoryName,
    Calc_FactoryVersion, Calc_FactoryManufacturer
};

static CEcoCalculatorFactory g_factoryA = {&g_factoryVTbl, 1, CALC_A};
static CEcoCalculatorFactory g_factoryB = {&g_factoryVTbl, 1, CALC_B};
static CEcoCalculatorFactory g_factoryC = {&g_factoryVTbl, 1, CALC_C};
static CEcoCalculatorFactory g_factoryD = {&g_factoryVTbl, 1, CALC_D};
static CEcoCalculatorFactory g_factoryE = {&g_factoryVTbl, 1, CALC_E};

IEcoComponentFactory* GetIEcoComponentFactoryPtr_C209FA4D8F9F4EEC8E64402D524A7269 =
    (IEcoComponentFactory*)&g_factoryA;
IEcoComponentFactory* GetIEcoComponentFactoryPtr_608CE31B7B5348E19B53A4F48E4C142D =
    (IEcoComponentFactory*)&g_factoryB;
IEcoComponentFactory* GetIEcoComponentFactoryPtr_D995D3079C0C4080BD3E8261BE5CD1FB =
    (IEcoComponentFactory*)&g_factoryC;
IEcoComponentFactory* GetIEcoComponentFactoryPtr_000F84EDD5364A7B84E3FA96608FC2DA =
    (IEcoComponentFactory*)&g_factoryD;
IEcoComponentFactory* GetIEcoComponentFactoryPtr_1D0111DEF39F43B5AC5DF26631C3F5E5 =
    (IEcoComponentFactory*)&g_factoryE;
