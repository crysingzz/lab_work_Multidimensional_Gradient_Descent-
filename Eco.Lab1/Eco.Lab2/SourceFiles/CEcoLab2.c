/*
 * <character encoding>UTF-8 with signature</character encoding>
 * <summary>CEcoLab2</summary>
 * <description>Outer ACOM object aggregating Eco.Lab1.</description>
 * <reference>implement-lab2-acom-composition</reference>
 * <author>Eco.Lab2 contributors</author>
 */

#include "IEcoLab2.h"
#include "IdEcoLab2.h"
#include "IEcoLab1.h"
#include "IEcoArtificialIntelligence.h"
#include "IEcoOptimizationTrace.h"
#include "IEcoCalculatorX.h"
#include "IEcoCalculatorY.h"
#include "ErrEcoCalculator.h"
#include "IdEcoLab1.h"
#include "IEcoSystem1.h"
#include "IEcoInterfaceBus1.h"
#include "IEcoMemoryAllocator1.h"
#include "IdEcoMemoryManager1.h"
#include <stddef.h>

typedef struct CEcoLab2 {
    IEcoLab2VTbl* m_pVTbl;
    uint32_t m_cRef;
    IEcoMemoryAllocator1* m_pIMem;
    IEcoUnknown* m_pInnerLab1;
} CEcoLab2;

typedef struct CEcoLab2Factory {
    IEcoComponentFactoryVTbl* m_pVTbl;
    uint32_t m_cRef;
} CEcoLab2Factory;

static uint32_t ECOCALLMETHOD Lab2_AddRef(IEcoLab2* me) {
    if (me == 0) {
        return 0;
    }
    return ++((CEcoLab2*)me)->m_cRef;
}

static uint32_t ECOCALLMETHOD Lab2_Release(IEcoLab2* me) {
    CEcoLab2* pCMe;
    IEcoMemoryAllocator1* pIMem;
    uint32_t count;
    if (me == 0) {
        return 0;
    }
    pCMe = (CEcoLab2*)me;
    count = --pCMe->m_cRef;
    if (count != 0) {
        return count;
    }
    pIMem = pCMe->m_pIMem;
    if (pCMe->m_pInnerLab1 != 0) {
        pCMe->m_pInnerLab1->pVTbl->Release(pCMe->m_pInnerLab1);
    }
    pIMem->pVTbl->Free(pIMem, pCMe);
    pIMem->pVTbl->Release(pIMem);
    return 0;
}

static int16_t ECOCALLMETHOD Lab2_Query(IEcoLab2* me,
    const UGUID* riid, voidptr_t* ppv) {
    CEcoLab2* pCMe;
    if (ppv != 0) {
        *ppv = 0;
    }
    if (me == 0 || riid == 0 || ppv == 0) {
        return ERR_ECO_POINTER;
    }
    pCMe = (CEcoLab2*)me;
    if (IsEqualUGUID(riid, &IID_IEcoUnknown) ||
        IsEqualUGUID(riid, &IID_IEcoLab2)) {
        *ppv = me;
        Lab2_AddRef(me);
        return ERR_ECO_SUCCESS;
    }
    if (IsEqualUGUID(riid, &IID_IEcoLab1) ||
        IsEqualUGUID(riid, &IID_IEcoArtificialIntelligence) ||
        IsEqualUGUID(riid, &IID_IEcoOptimizationTrace) ||
        IsEqualUGUID(riid, &IID_IEcoCalculatorX) ||
        IsEqualUGUID(riid, &IID_IEcoCalculatorY)) {
        return pCMe->m_pInnerLab1->pVTbl->QueryInterface(
            pCMe->m_pInnerLab1, riid, ppv);
    }
    return ERR_ECO_NOINTERFACE;
}

static int16_t ECOCALLMETHOD Lab2_Calculate(IEcoLab2* me,
    uint32_t operation, double_t a, double_t b, double_t* outResult) {
    CEcoLab2* pCMe;
    IEcoCalculatorX* pIX;
    IEcoCalculatorY* pIY;
    int16_t integerA;
    int16_t integerB;
    int16_t result;
    if (outResult != 0) {
        *outResult = 0.0;
    }
    if (me == 0 || outResult == 0) {
        return ERR_ECO_POINTER;
    }
    if (operation < ECO_LAB2_ADD || operation > ECO_LAB2_DIVIDE) {
        return ERR_ECO_INVALIDARG;
    }
    if (a != a || b != b || a > 1.7976931348623157e308 ||
        a < -1.7976931348623157e308 || b > 1.7976931348623157e308 ||
        b < -1.7976931348623157e308) {
        return ERR_ECOCALCULATOR_NONFINITE;
    }
    if (a < -32768.0 || a > 32767.0 || b < -32768.0 || b > 32767.0) {
        return ERR_ECO_INVALIDARG;
    }
    integerA = (int16_t)a;
    integerB = (int16_t)b;
    if ((double_t)integerA != a || (double_t)integerB != b) {
        return ERR_ECO_INVALIDARG;
    }
    if (operation == ECO_LAB2_DIVIDE && integerB == 0) {
        return ERR_ECOCALCULATOR_DIVIDE_BY_ZERO;
    }
    pCMe = (CEcoLab2*)me;
    if (operation == ECO_LAB2_ADD || operation == ECO_LAB2_SUBTRACT) {
        pIX = 0;
        result = pCMe->m_pInnerLab1->pVTbl->QueryInterface(
            pCMe->m_pInnerLab1, &IID_IEcoCalculatorX, (voidptr_t*)&pIX);
        if (result != ERR_ECO_SUCCESS || pIX == 0) {
            return result != ERR_ECO_SUCCESS ? result : ERR_ECO_NOINTERFACE;
        }
        if (operation == ECO_LAB2_ADD) {
            *outResult = (double_t)pIX->pVTbl->Addition(pIX,
                integerA, integerB);
        }
        else {
            *outResult = (double_t)pIX->pVTbl->Subtraction(pIX,
                integerA, integerB);
        }
        pIX->pVTbl->Release(pIX);
        return ERR_ECO_SUCCESS;
    }
    pIY = 0;
    result = pCMe->m_pInnerLab1->pVTbl->QueryInterface(
        pCMe->m_pInnerLab1, &IID_IEcoCalculatorY, (voidptr_t*)&pIY);
    if (result != ERR_ECO_SUCCESS || pIY == 0) {
        return result != ERR_ECO_SUCCESS ? result : ERR_ECO_NOINTERFACE;
    }
    if (operation == ECO_LAB2_MULTIPLY) {
        *outResult = (double_t)pIY->pVTbl->Multiplication(pIY,
            integerA, integerB);
    }
    else {
        *outResult = (double_t)pIY->pVTbl->Division(pIY,
            integerA, integerB);
    }
    pIY->pVTbl->Release(pIY);
    return ERR_ECO_SUCCESS;
}

static IEcoLab2VTbl g_lab2VTbl = {
    Lab2_Query, Lab2_AddRef, Lab2_Release, Lab2_Calculate
};

static int16_t ECOCALLMETHOD Lab2_FactoryQuery(IEcoComponentFactory* me,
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
    ++((CEcoLab2Factory*)me)->m_cRef;
    return ERR_ECO_SUCCESS;
}

static uint32_t ECOCALLMETHOD Lab2_FactoryAddRef(IEcoComponentFactory* me) {
    return me != 0 ? ++((CEcoLab2Factory*)me)->m_cRef : 0;
}

static uint32_t ECOCALLMETHOD Lab2_FactoryRelease(IEcoComponentFactory* me) {
    CEcoLab2Factory* pCMe;
    if (me == 0) {
        return 0;
    }
    pCMe = (CEcoLab2Factory*)me;
    if (pCMe->m_cRef != 0) {
        --pCMe->m_cRef;
    }
    return pCMe->m_cRef;
}

static int16_t ECOCALLMETHOD Lab2_FactoryAlloc(IEcoComponentFactory* me,
    IEcoUnknown* pISystem, IEcoUnknown* pIUnknownOuter,
    const UGUID* riid, voidptr_t* ppv) {
    IEcoSystem1* pISys;
    IEcoInterfaceBus1* pIBus;
    IEcoMemoryAllocator1* pIMem;
    CEcoLab2* pCObj;
    int16_t result;
    if (ppv != 0) {
        *ppv = 0;
    }
    if (me == 0 || pISystem == 0 || riid == 0 || ppv == 0) {
        return ERR_ECO_POINTER;
    }
    if (pIUnknownOuter != 0) {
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
    if (sizeof(CEcoLab2) > (size_t)~(uint32_t)0) {
        result = ERR_ECO_OUTOFMEMORY;
        goto Cleanup;
    }
    pCObj = (CEcoLab2*)pIMem->pVTbl->Alloc(pIMem, (uint32_t)sizeof(CEcoLab2));
    if (pCObj == 0) {
        result = ERR_ECO_OUTOFMEMORY;
        goto Cleanup;
    }
    pCObj->m_pVTbl = &g_lab2VTbl;
    pCObj->m_cRef = 1;
    pCObj->m_pIMem = pIMem;
    pCObj->m_pInnerLab1 = 0;
    pIMem = 0;
    result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoLab1,
        (IEcoUnknown*)pCObj, &IID_IEcoUnknown,
        (voidptr_t*)&pCObj->m_pInnerLab1);
    if (result == ERR_ECO_SUCCESS && pCObj->m_pInnerLab1 == 0) {
        result = ERR_ECO_COMPONENT_NOTFOUND;
    }
    if (result != ERR_ECO_SUCCESS) {
        goto Cleanup;
    }
    result = Lab2_Query((IEcoLab2*)pCObj, riid, ppv);

Cleanup:
    if (pCObj != 0) {
        Lab2_Release((IEcoLab2*)pCObj);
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

static int16_t ECOCALLMETHOD Lab2_FactoryInit(IEcoComponentFactory* me,
    IEcoUnknown* pISystem, voidptr_t pv) {
    if (me == 0 || pISystem == 0) {
        return ERR_ECO_POINTER;
    }
    (void)pv;
    return ERR_ECO_SUCCESS;
}

static char_t* ECOCALLMETHOD Lab2_FactoryName(IEcoComponentFactory* me) {
    return me != 0 ? (char_t*)"EcoLab2" : 0;
}

static char_t* ECOCALLMETHOD Lab2_FactoryVersion(IEcoComponentFactory* me) {
    return me != 0 ? (char_t*)"1.0.0" : 0;
}

static char_t* ECOCALLMETHOD Lab2_FactoryManufacturer(IEcoComponentFactory* me) {
    return me != 0 ? (char_t*)"Eco.Lab2 contributors" : 0;
}

static IEcoComponentFactoryVTbl g_lab2FactoryVTbl = {
    Lab2_FactoryQuery, Lab2_FactoryAddRef, Lab2_FactoryRelease,
    Lab2_FactoryAlloc, Lab2_FactoryInit, Lab2_FactoryName,
    Lab2_FactoryVersion, Lab2_FactoryManufacturer
};
static CEcoLab2Factory g_lab2Factory = {&g_lab2FactoryVTbl, 1};

IEcoComponentFactory* GetIEcoComponentFactoryPtr_2BB68F6177A740D7AB398FC81A61B89E =
    (IEcoComponentFactory*)&g_lab2Factory;
