/*
 * <character encoding>UTF-8 with signature</character encoding>
 * <summary>EcoLab2 UnitTest</summary>
 * <description>Console checks for A-E containment and two-level aggregation.</description>
 * <reference>implement-lab2-acom-composition</reference>
 * <author>Eco.Lab2 contributors</author>
 */

#include "IEcoSystem1.h"
#include "IEcoInterfaceBus1.h"
#include "IEcoCalculatorX.h"
#include "IEcoCalculatorY.h"
#include "IdEcoCalculators.h"
#include "ErrEcoCalculator.h"
#include "CEcoCalculators.h"
#include "IEcoLab1.h"
#include "IEcoArtificialIntelligence.h"
#include "IEcoOptimizationTrace.h"
#include "IdEcoLab1.h"
#include "CEcoLab1.h"
#include "IEcoLab2.h"
#include "IdEcoLab2.h"
#include "IEcoMemoryAllocator1.h"
#include "IdEcoMemoryManager1.h"
#include <stddef.h>
#include <stdio.h>

#define CHECK(condition, code) \
    do { if (!(condition)) { result = (code); goto Cleanup; } } while (0)

int16_t Lab2CheckFailurePaths(IEcoUnknown* realSystem);

static const UGUID g_unknownIid = {0x01, 0x10,
    {0x13, 0xB1, 0x37, 0x26, 0x00, 0x00, 0x40, 0x00,
     0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01}};

#ifdef LAB2_NEGATIVE_CONTROL
#define LAB2_EXPECTED_ADD 9
#else
#define LAB2_EXPECTED_ADD 8
#endif

static int16_t CheckX(IEcoCalculatorX* pIX) {
    if (pIX == 0) return 101;
    if (pIX->pVTbl->Addition(pIX, 3, 5) != LAB2_EXPECTED_ADD) return 102;
    if (pIX->pVTbl->Subtraction(pIX, 3, 5) != -2) return 103;
    if (pIX->pVTbl->Addition(pIX, -5, 2) != -3) return 104;
    if (pIX->pVTbl->Addition(pIX, 32767, 32767) != 65534) return 105;
    if (pIX->pVTbl->Subtraction(pIX, -32768, 1) != -32768) return 106;
    if (pIX->pVTbl->Subtraction(pIX, 32767, -1) != 32767) return 107;
    return pIX->pVTbl->Addition(pIX, 3, 5) == 8 ? ERR_ECO_SUCCESS : 108;
}

static int16_t CheckY(IEcoCalculatorY* pIY) {
    if (pIY == 0) return 111;
    if (pIY->pVTbl->Multiplication(pIY, 3, 5) != 15) return 112;
    if (pIY->pVTbl->Division(pIY, 15, 5) != 3) return 113;
    if (pIY->pVTbl->Multiplication(pIY, -3, 5) != -15) return 114;
    if (pIY->pVTbl->Division(pIY, -15, 5) != -3) return 115;
    if (pIY->pVTbl->Division(pIY, 15, 0) != 0) return 116;
    if (pIY->pVTbl->Division(pIY, -32768, -1) != 32767) return 117;
    if (pIY->pVTbl->Division(pIY, 7, 2) != 3) return 118;
    if (pIY->pVTbl->Multiplication(pIY, 32767, 32767) != 1073676289)
        return 119;
    return pIY->pVTbl->Division(pIY, 15, 5) == 3 ? ERR_ECO_SUCCESS : 120;
}

static int16_t ShowX(const char* name, IEcoCalculatorX* pIX) {
    int32_t sum = pIX->pVTbl->Addition(pIX, 3, 5);
    int16_t difference = pIX->pVTbl->Subtraction(pIX, 3, 5);
    if (sum != 8 || difference != -2) return 1;
    printf("  %-13s %7ld %7d\n", name, (long)sum, (int)difference);
    return ERR_ECO_SUCCESS;
}

static int16_t ShowY(const char* name, IEcoCalculatorY* pIY) {
    int32_t product = pIY->pVTbl->Multiplication(pIY, 3, 5);
    int16_t quotient = pIY->pVTbl->Division(pIY, 15, 5);
    if (product != 15 || quotient != 3) return 1;
    printf("  %-13s %7ld %7d\n", name, (long)product, (int)quotient);
    return ERR_ECO_SUCCESS;
}

/* Every public pointer must reach every IID and the same controlling unknown. */
static int16_t CheckMatrix(IEcoUnknown* pBase, const UGUID* const* iids,
    uint32_t count, int16_t errorBase) {
    IEcoUnknown* pCanonical;
    IEcoUnknown* pFirst;
    IEcoUnknown* pNext;
    IEcoUnknown* pUnknown;
    voidptr_t rejected;
    uint32_t i;
    uint32_t j;
    uint32_t added;
    int16_t result;
    pCanonical = 0;
    pFirst = 0;
    pNext = 0;
    pUnknown = 0;
    result = pBase->pVTbl->QueryInterface(pBase, &IID_IEcoUnknown,
        (voidptr_t*)&pCanonical);
    if (result != ERR_ECO_SUCCESS || pCanonical == 0) {
        return errorBase;
    }
    for (i = 0; i < count; ++i) {
        result = pBase->pVTbl->QueryInterface(pBase, iids[i],
            (voidptr_t*)&pFirst);
        if (result != ERR_ECO_SUCCESS || pFirst == 0) {
            result = (int16_t)(errorBase + 1);
            goto Cleanup;
        }
        result = pFirst->pVTbl->QueryInterface(pFirst, &IID_IEcoUnknown,
            (voidptr_t*)&pUnknown);
        if (result != ERR_ECO_SUCCESS || pUnknown != pCanonical) {
            result = (int16_t)(errorBase + 2);
            goto Cleanup;
        }
        pUnknown->pVTbl->Release(pUnknown);
        pUnknown = 0;
        added = pFirst->pVTbl->AddRef(pFirst);
        if (pFirst->pVTbl->Release(pFirst) + 1 != added) {
            result = (int16_t)(errorBase + 3);
            goto Cleanup;
        }
        for (j = 0; j < count; ++j) {
            result = pFirst->pVTbl->QueryInterface(pFirst, iids[j],
                (voidptr_t*)&pNext);
            if (result != ERR_ECO_SUCCESS || pNext == 0) {
                result = (int16_t)(errorBase + 4);
                goto Cleanup;
            }
            if (i == j && pNext != pFirst) {
                result = (int16_t)(errorBase + 5);
                goto Cleanup;
            }
            pNext->pVTbl->Release(pNext);
            pNext = 0;
        }
        for (j = 0; j < 2; ++j) {
            rejected = pFirst;
            if (pFirst->pVTbl->QueryInterface(pFirst, &g_unknownIid,
                    &rejected) != ERR_ECO_NOINTERFACE || rejected != 0) {
                result = (int16_t)(errorBase + 6);
                goto Cleanup;
            }
        }
        pFirst->pVTbl->Release(pFirst);
        pFirst = 0;
    }
    result = ERR_ECO_SUCCESS;

Cleanup:
    if (pUnknown != 0) {
        pUnknown->pVTbl->Release(pUnknown);
    }
    if (pNext != 0) {
        pNext->pVTbl->Release(pNext);
    }
    if (pFirst != 0) {
        pFirst->pVTbl->Release(pFirst);
    }
    pCanonical->pVTbl->Release(pCanonical);
    return result;
}

static CEcoCalculator* FromCalculatorY(IEcoCalculatorY* me) {
    return (CEcoCalculator*)((byte_t*)me -
        offsetof(CEcoCalculator, m_pVTblY));
}

static int16_t CheckContainedIdentity(IEcoUnknown* outer,
    IEcoUnknown* inner) {
    IEcoUnknown* outerUnknown = 0;
    IEcoUnknown* innerUnknown = 0;
    int16_t result = 1;
    if (outer == 0 || inner == 0) return 1;
    if (outer->pVTbl->QueryInterface(outer, &IID_IEcoUnknown,
        (voidptr_t*)&outerUnknown) == ERR_ECO_SUCCESS &&
        inner->pVTbl->QueryInterface(inner, &IID_IEcoUnknown,
        (voidptr_t*)&innerUnknown) == ERR_ECO_SUCCESS &&
        outerUnknown != innerUnknown) result = ERR_ECO_SUCCESS;
    if (innerUnknown != 0) innerUnknown->pVTbl->Release(innerUnknown);
    if (outerUnknown != 0) outerUnknown->pVTbl->Release(outerUnknown);
    return result;
}

static int16_t CheckVectorIdentity(IEcoUnknown* owner) {
    IEcoArtificialIntelligence* ai = 0;
    IEcoVector* vector = 0;
    IEcoUnknown* ownerUnknown = 0;
    IEcoUnknown* vectorUnknown = 0;
    double_t values[1] = {2.0};
    int16_t result = 1;
    if (owner == 0 || owner->pVTbl->QueryInterface(owner, &IID_IEcoUnknown,
            (voidptr_t*)&ownerUnknown) != ERR_ECO_SUCCESS ||
        ownerUnknown == 0 ||
        owner->pVTbl->QueryInterface(owner, &IID_IEcoArtificialIntelligence,
            (voidptr_t*)&ai) != ERR_ECO_SUCCESS ||
        ai == 0 ||
        ai->pVTbl->CreateVector(ai, 1, values, &vector) != ERR_ECO_SUCCESS ||
        vector == 0 ||
        vector->pVTbl->QueryInterface(vector, &IID_IEcoUnknown,
            (voidptr_t*)&vectorUnknown) != ERR_ECO_SUCCESS ||
        vectorUnknown == 0) goto Cleanup;
    if (vectorUnknown != ownerUnknown) result = ERR_ECO_SUCCESS;
Cleanup:
    if (vectorUnknown != 0) vectorUnknown->pVTbl->Release(vectorUnknown);
    if (vector != 0) vector->pVTbl->Release(vector);
    if (ai != 0) ai->pVTbl->Release(ai);
    if (ownerUnknown != 0) ownerUnknown->pVTbl->Release(ownerUnknown);
    return result;
}

static int16_t ECOCALLMETHOD AggregatedLoss(const double_t* weights,
    uint32_t count, voidptr_t context, double_t* outLoss) {
    double_t difference;
    if (weights == 0 || context == 0 || outLoss == 0 || count != 1) {
        return ERR_ECO_POINTER;
    }
    difference = weights[0] - *(double_t*)context;
    *outLoss = difference * difference;
    return ERR_ECO_SUCCESS;
}

static int16_t CheckAggregatedOptimizer(IEcoLab2* owner) {
    IEcoArtificialIntelligence* ai = 0;
    IEcoVector* initial = 0;
    IEcoVector* optimized = 0;
    double_t start[1] = {3.0};
    double_t target = 1.0;
    double_t weight = 0.0;
    double_t loss = 0.0;
    uint32_t iterations = 0;
    bool_t converged = 0;
    int16_t result = 1;
    if (owner->pVTbl->QueryInterface(owner, &IID_IEcoArtificialIntelligence,
            (voidptr_t*)&ai) != ERR_ECO_SUCCESS || ai == 0 ||
        ai->pVTbl->CreateVector(ai, 1, start, &initial) != ERR_ECO_SUCCESS ||
        initial == 0 ||
        ai->pVTbl->Optimize(ai, initial, AggregatedLoss, &target,
            0.25, 80, 0.00001, 0.000001, &optimized, &iterations,
            &converged, &loss) != ERR_ECO_SUCCESS || optimized == 0 ||
        !converged || iterations == 0 || iterations >= 80 ||
        optimized->pVTbl->GetValue(optimized, 0, &weight) != ERR_ECO_SUCCESS ||
        weight < 0.99999 || weight > 1.00001 ||
        initial->pVTbl->GetValue(initial, 0, &weight) != ERR_ECO_SUCCESS ||
        weight != 3.0 || loss < 0.0 || loss > 0.000000001) goto Cleanup;
    result = ERR_ECO_SUCCESS;
Cleanup:
    if (optimized != 0) optimized->pVTbl->Release(optimized);
    if (initial != 0) initial->pVTbl->Release(initial);
    if (ai != 0) ai->pVTbl->Release(ai);
    return result;
}

int16_t EcoMain(IEcoUnknown* pIUnk) {
    static const UGUID* xIids[2] = {&IID_IEcoUnknown, &IID_IEcoCalculatorX};
    static const UGUID* yIids[2] = {&IID_IEcoUnknown, &IID_IEcoCalculatorY};
    static const UGUID* xyIids[3] = {
        &IID_IEcoUnknown, &IID_IEcoCalculatorX, &IID_IEcoCalculatorY
    };
    static const UGUID* lab1Iids[6] = {
        &IID_IEcoUnknown, &IID_IEcoLab1, &IID_IEcoArtificialIntelligence,
        &IID_IEcoOptimizationTrace, &IID_IEcoCalculatorX, &IID_IEcoCalculatorY
    };
    static const UGUID* lab2Iids[7] = {
        &IID_IEcoUnknown, &IID_IEcoLab2, &IID_IEcoLab1,
        &IID_IEcoArtificialIntelligence, &IID_IEcoOptimizationTrace,
        &IID_IEcoCalculatorX, &IID_IEcoCalculatorY
    };
    IEcoSystem1* pISys = 0;
    IEcoInterfaceBus1* pIBus = 0;
    IEcoCalculatorX* pIXA = 0;
    IEcoCalculatorX* pIXC = 0;
    IEcoCalculatorX* pIXB = 0;
    IEcoCalculatorY* pIYC = 0;
    IEcoCalculatorX* pIXD = 0;
    IEcoCalculatorY* pIYD = 0;
    IEcoCalculatorY* pIYE = 0;
    IEcoCalculatorX* pIXLab1 = 0;
    IEcoCalculatorY* pIYLab1 = 0;
    IEcoCalculatorX* pIXDirect = 0;
    IEcoCalculatorX* pIXExtraB = 0;
    IEcoLab1* pILab1 = 0;
    IEcoLab1* pILab1ViaLab2 = 0;
    IEcoLab2* pILab2 = 0;
    IEcoLab2* pRepeat = 0;
    IEcoUnknown* pIUnknownLab1 = 0;
    IEcoUnknown* pIUnknownLab2 = 0;
    IEcoUnknown* pIUnknownInner = 0;
    IEcoUnknown* pIUnknownExtra = 0;
    IEcoUnknown* pInnerB = 0;
    voidptr_t rejected;
    double_t value;
    double_t lab2Values[4];
    double_t infinity;
    volatile double_t huge;
    volatile double_t zero;
    int16_t result;
    uint32_t i;
    if (pIUnk == 0) {
        return ERR_ECO_POINTER;
    }
    result = pIUnk->pVTbl->QueryInterface(pIUnk, &GID_IEcoSystem,
        (voidptr_t*)&pISys);
    CHECK(result == ERR_ECO_SUCCESS && pISys != 0, 201);
    result = pISys->pVTbl->QueryInterface(pISys, &IID_IEcoInterfaceBus1,
        (voidptr_t*)&pIBus);
    CHECK(result == ERR_ECO_SUCCESS && pIBus != 0, 202);

    CHECK(Lab2CheckFailurePaths(pIUnk) == ERR_ECO_SUCCESS, 251);

    rejected = pIUnk;
    result = GetIEcoComponentFactoryPtr_D995D3079C0C4080BD3E8261BE5CD1FB->
        pVTbl->Alloc(GetIEcoComponentFactoryPtr_D995D3079C0C4080BD3E8261BE5CD1FB,
        pIUnk, 0, &IID_IEcoCalculatorX, &rejected);
    CHECK(result != ERR_ECO_SUCCESS && rejected == 0, 203);
    rejected = pIUnk;
    result = GetIEcoComponentFactoryPtr_72A5C4F19CE74A6B8F1EEE6C9907DB59->
        pVTbl->Alloc(GetIEcoComponentFactoryPtr_72A5C4F19CE74A6B8F1EEE6C9907DB59,
        pIUnk, 0, &IID_IEcoLab1, &rejected);
    CHECK(result != ERR_ECO_SUCCESS && rejected == 0, 204);

    result = pIBus->pVTbl->RegisterComponent(pIBus, &CID_EcoCalculatorC,
        (IEcoUnknown*)GetIEcoComponentFactoryPtr_D995D3079C0C4080BD3E8261BE5CD1FB);
    CHECK(result == ERR_ECO_SUCCESS, 205);
    result = pIBus->pVTbl->RegisterComponent(pIBus, &CID_EcoCalculatorE,
        (IEcoUnknown*)GetIEcoComponentFactoryPtr_1D0111DEF39F43B5AC5DF26631C3F5E5);
    CHECK(result == ERR_ECO_SUCCESS, 299);
    result = pIBus->pVTbl->RegisterComponent(pIBus, &CID_EcoCalculatorB,
        (IEcoUnknown*)GetIEcoComponentFactoryPtr_608CE31B7B5348E19B53A4F48E4C142D);
    CHECK(result == ERR_ECO_SUCCESS, 300);
    result = pIBus->pVTbl->RegisterComponent(pIBus, &CID_EcoLab1,
        (IEcoUnknown*)GetIEcoComponentFactoryPtr_72A5C4F19CE74A6B8F1EEE6C9907DB59);
    CHECK(result == ERR_ECO_SUCCESS, 206);
    result = pIBus->pVTbl->RegisterComponent(pIBus, &CID_EcoLab2,
        (IEcoUnknown*)GetIEcoComponentFactoryPtr_2BB68F6177A740D7AB398FC81A61B89E);
    CHECK(result == ERR_ECO_SUCCESS, 207);

    rejected = pIUnk;
    CHECK(pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoCalculatorC, 0,
        &IID_IEcoCalculatorX, &rejected) == ERR_ECO_COMPONENT_NOTFOUND &&
        rejected == 0, 310);
    rejected = pIUnk;
    CHECK(pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoCalculatorE, 0,
        &IID_IEcoCalculatorY, &rejected) == ERR_ECO_COMPONENT_NOTFOUND &&
        rejected == 0, 311);
    rejected = pIUnk;
    result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoCalculatorB, 0,
        &IID_IEcoCalculatorX, &rejected);
    CHECK(result == ERR_ECO_SUCCESS &&
        rejected != 0, 312);
    ((IEcoCalculatorX*)rejected)->pVTbl->Release((IEcoCalculatorX*)rejected);
    rejected = pIUnk;
    CHECK(pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoLab1, 0,
        &IID_IEcoLab1, &rejected) == ERR_ECO_COMPONENT_NOTFOUND &&
        rejected == 0, 313);
    rejected = pIUnk;
    CHECK(pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoLab2, 0,
        &IID_IEcoLab2, &rejected) == ERR_ECO_COMPONENT_NOTFOUND &&
        rejected == 0, 314);
    result = pIBus->pVTbl->RegisterComponent(pIBus, &CID_EcoCalculatorA,
        (IEcoUnknown*)GetIEcoComponentFactoryPtr_C209FA4D8F9F4EEC8E64402D524A7269);
    CHECK(result == ERR_ECO_SUCCESS, 315);
    result = pIBus->pVTbl->RegisterComponent(pIBus, &CID_EcoCalculatorD,
        (IEcoUnknown*)GetIEcoComponentFactoryPtr_000F84EDD5364A7B84E3FA96608FC2DA);
    CHECK(result == ERR_ECO_SUCCESS, 316);

    result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoCalculatorA, 0,
        &IID_IEcoCalculatorX, (voidptr_t*)&pIXA);
    CHECK(result == ERR_ECO_SUCCESS && CheckX(pIXA) == ERR_ECO_SUCCESS, 208);
    result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoCalculatorC, 0,
        &IID_IEcoCalculatorX, (voidptr_t*)&pIXC);
    CHECK(result == ERR_ECO_SUCCESS && CheckX(pIXC) == ERR_ECO_SUCCESS, 209);
    result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoCalculatorD, 0,
        &IID_IEcoCalculatorY, (voidptr_t*)&pIYD);
    CHECK(result == ERR_ECO_SUCCESS && CheckY(pIYD) == ERR_ECO_SUCCESS, 210);
    result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoCalculatorE, 0,
        &IID_IEcoCalculatorY, (voidptr_t*)&pIYE);
    CHECK(result == ERR_ECO_SUCCESS && CheckY(pIYE) == ERR_ECO_SUCCESS, 211);
    result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoCalculatorB, 0,
        &IID_IEcoCalculatorX, (voidptr_t*)&pIXB);
    CHECK(result == ERR_ECO_SUCCESS && CheckX(pIXB) == ERR_ECO_SUCCESS, 212);
    result = pIXC->pVTbl->QueryInterface(pIXC, &IID_IEcoCalculatorY,
        (voidptr_t*)&pIYC);
    CHECK(result == ERR_ECO_SUCCESS && CheckY(pIYC) == ERR_ECO_SUCCESS, 261);
    result = pIYD->pVTbl->QueryInterface(pIYD, &IID_IEcoCalculatorX,
        (voidptr_t*)&pIXD);
    CHECK(result == ERR_ECO_SUCCESS && CheckX(pIXD) == ERR_ECO_SUCCESS, 262);
    CHECK(CheckMatrix((IEcoUnknown*)pIXA, xIids, 2, 213) == ERR_ECO_SUCCESS,
        213);
    CHECK(CheckMatrix((IEcoUnknown*)pIXC, xyIids, 3, 260) == ERR_ECO_SUCCESS,
        260);
    CHECK(CheckMatrix((IEcoUnknown*)pIYD, xyIids, 3, 267) == ERR_ECO_SUCCESS,
        267);
    CHECK(CheckMatrix((IEcoUnknown*)pIYE, yIids, 2, 274) == ERR_ECO_SUCCESS,
        274);
    CHECK(CheckMatrix((IEcoUnknown*)pIXB, xIids, 2, 281) == ERR_ECO_SUCCESS,
        281);
    CHECK(CheckContainedIdentity((IEcoUnknown*)pIXC,
        (IEcoUnknown*)((CEcoCalculator*)pIXC)->m_pInnerX) == ERR_ECO_SUCCESS,
        291);
    CHECK(CheckContainedIdentity((IEcoUnknown*)pIYE,
        (IEcoUnknown*)FromCalculatorY(pIYE)->m_pInnerY) == ERR_ECO_SUCCESS,
        292);
    CHECK(CheckContainedIdentity((IEcoUnknown*)pIXD,
        (IEcoUnknown*)((CEcoCalculator*)pIXD)->m_pInnerX) == ERR_ECO_SUCCESS,
        293);
    rejected = pIXA;
    CHECK(pIXA->pVTbl->QueryInterface(pIXA, &IID_IEcoCalculatorY,
        &rejected) == ERR_ECO_NOINTERFACE && rejected == 0, 214);

    result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoLab1, 0,
        &IID_IEcoLab1, (voidptr_t*)&pILab1);
    CHECK(result == ERR_ECO_SUCCESS && pILab1 != 0, 215);
    result = pILab1->pVTbl->QueryInterface(pILab1, &IID_IEcoUnknown,
        (voidptr_t*)&pIUnknownLab1);
    CHECK(result == ERR_ECO_SUCCESS && pIUnknownLab1 == (IEcoUnknown*)pILab1, 216);
    result = pILab1->pVTbl->QueryInterface(pILab1, &IID_IEcoCalculatorX,
        (voidptr_t*)&pIXLab1);
    CHECK(result == ERR_ECO_SUCCESS && pIXLab1 != 0 &&
        CheckX(pIXLab1) == ERR_ECO_SUCCESS, 217);
    result = pILab1->pVTbl->QueryInterface(pILab1, &IID_IEcoCalculatorY,
        (voidptr_t*)&pIYLab1);
    CHECK(result == ERR_ECO_SUCCESS && pIYLab1 != 0 &&
        pIYLab1 != ((CEcoLab1_9907DB59*)pILab1)->m_pIncludedY &&
        CheckY(pIYLab1) == ERR_ECO_SUCCESS, 218);
    result = ((CEcoLab1_9907DB59*)pILab1)->m_pAggregatedX->pVTbl->QueryInterface(
        ((CEcoLab1_9907DB59*)pILab1)->m_pAggregatedX,
        &IID_IEcoCalculatorX, (voidptr_t*)&pIXDirect);
    CHECK(result == ERR_ECO_SUCCESS && pIXDirect == pIXLab1, 219);
    CHECK(CheckContainedIdentity((IEcoUnknown*)pILab1,
        (IEcoUnknown*)((CEcoLab1_9907DB59*)pILab1)->m_pIncludedY) ==
        ERR_ECO_SUCCESS, 322);
    result = pIXLab1->pVTbl->QueryInterface(pIXLab1, &IID_IEcoUnknown,
        (voidptr_t*)&pIUnknownInner);
    CHECK(result == ERR_ECO_SUCCESS && pIUnknownInner == pIUnknownLab1, 323);
    pIUnknownInner->pVTbl->Release(pIUnknownInner);
    pIUnknownInner = 0;
    result = CheckMatrix((IEcoUnknown*)pILab1, lab1Iids, 6, 220);
    CHECK(result == ERR_ECO_SUCCESS, result);
    CHECK(CheckVectorIdentity((IEcoUnknown*)pILab1) == ERR_ECO_SUCCESS, 317);

    rejected = pILab1;
    result = GetIEcoComponentFactoryPtr_608CE31B7B5348E19B53A4F48E4C142D->
        pVTbl->Alloc(GetIEcoComponentFactoryPtr_608CE31B7B5348E19B53A4F48E4C142D,
        pIUnk, pIUnknownLab1, &IID_IEcoCalculatorX, &rejected);
    CHECK(result == ERR_ECO_NOAGGREGATION && rejected == 0, 288);
    rejected = pILab1;
    result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoCalculatorB,
        pIUnknownLab1, &IID_IEcoCalculatorX, &rejected);
    CHECK(result == ERR_ECO_COMPONENT_NOTFOUND && rejected == 0, 227);
    result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoCalculatorB,
        pIUnknownLab1, &IID_IEcoUnknown, (voidptr_t*)&pInnerB);
    CHECK(result == ERR_ECO_SUCCESS && pInnerB != 0, 228);
    result = pInnerB->pVTbl->QueryInterface(pInnerB, &IID_IEcoCalculatorX,
        (voidptr_t*)&pIXExtraB);
    CHECK(result == ERR_ECO_SUCCESS && pIXExtraB != 0, 229);
    result = pIXExtraB->pVTbl->QueryInterface(pIXExtraB, &IID_IEcoUnknown,
        (voidptr_t*)&pIUnknownExtra);
    CHECK(result == ERR_ECO_SUCCESS && pIUnknownExtra == pIUnknownLab1, 230);

    rejected = pILab1;
    result = GetIEcoComponentFactoryPtr_72A5C4F19CE74A6B8F1EEE6C9907DB59->
        pVTbl->Alloc(GetIEcoComponentFactoryPtr_72A5C4F19CE74A6B8F1EEE6C9907DB59,
        pIUnk, pIUnknownLab1, &IID_IEcoLab1, &rejected);
    CHECK(result == ERR_ECO_NOAGGREGATION && rejected == 0, 289);
    rejected = pILab1;
    result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoLab1,
        pIUnknownLab1, &IID_IEcoLab1, &rejected);
    CHECK(result == ERR_ECO_COMPONENT_NOTFOUND && rejected == 0, 231);
    rejected = pILab1;
    result = GetIEcoComponentFactoryPtr_2BB68F6177A740D7AB398FC81A61B89E->
        pVTbl->Alloc(GetIEcoComponentFactoryPtr_2BB68F6177A740D7AB398FC81A61B89E,
        pIUnk, pIUnknownLab1, &IID_IEcoLab2, &rejected);
    CHECK(result == ERR_ECO_NOAGGREGATION && rejected == 0, 290);
    rejected = pILab1;
    result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoLab2,
        pIUnknownLab1, &IID_IEcoLab2, &rejected);
    CHECK(result == ERR_ECO_COMPONENT_NOTFOUND && rejected == 0, 232);

    result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoLab2, 0,
        &IID_IEcoLab2, (voidptr_t*)&pILab2);
    CHECK(result == ERR_ECO_SUCCESS && pILab2 != 0, 233);
    result = pILab2->pVTbl->QueryInterface(pILab2, &IID_IEcoUnknown,
        (voidptr_t*)&pIUnknownLab2);
    CHECK(result == ERR_ECO_SUCCESS && pIUnknownLab2 == (IEcoUnknown*)pILab2,
        324);
    result = pILab2->pVTbl->QueryInterface(pILab2, &IID_IEcoLab1,
        (voidptr_t*)&pILab1ViaLab2);
    CHECK(result == ERR_ECO_SUCCESS && pILab1ViaLab2 != 0 &&
        (voidptr_t)pILab1ViaLab2 != (voidptr_t)pILab2, 325);
    result = pILab1ViaLab2->pVTbl->QueryInterface(pILab1ViaLab2,
        &IID_IEcoUnknown, (voidptr_t*)&pIUnknownInner);
    CHECK(result == ERR_ECO_SUCCESS && pIUnknownInner == pIUnknownLab2, 326);
    pIUnknownInner->pVTbl->Release(pIUnknownInner);
    pIUnknownInner = 0;
    result = CheckMatrix((IEcoUnknown*)pILab2, lab2Iids, 7, 234);
    CHECK(result == ERR_ECO_SUCCESS, result);
    CHECK(CheckVectorIdentity((IEcoUnknown*)pILab2) == ERR_ECO_SUCCESS, 318);
    CHECK(CheckAggregatedOptimizer(pILab2) == ERR_ECO_SUCCESS, 321);
    value = 99.0;
    CHECK(pILab2->pVTbl->Calculate(pILab2, ECO_LAB2_ADD, 3.0, 5.0,
        &value) == ERR_ECO_SUCCESS && value == 8.0, 242);
    CHECK(pILab2->pVTbl->Calculate(pILab2, ECO_LAB2_SUBTRACT, 3.0, 5.0,
        &value) == ERR_ECO_SUCCESS && value == -2.0, 243);
    CHECK(pILab2->pVTbl->Calculate(pILab2, ECO_LAB2_MULTIPLY, 3.0, 5.0,
        &value) == ERR_ECO_SUCCESS && value == 15.0, 244);
    CHECK(pILab2->pVTbl->Calculate(pILab2, ECO_LAB2_DIVIDE, 15.0, 5.0,
        &value) == ERR_ECO_SUCCESS && value == 3.0, 245);
    CHECK(pILab2->pVTbl->Calculate(pILab2, ECO_LAB2_ADD, 32767.0, 32767.0,
        &value) == ERR_ECO_SUCCESS && value == 65534.0, 344);
    CHECK(pILab2->pVTbl->Calculate(pILab2, ECO_LAB2_SUBTRACT, -32768.0, 1.0,
        &value) == ERR_ECO_SUCCESS && value == -32768.0, 345);
    CHECK(pILab2->pVTbl->Calculate(pILab2, ECO_LAB2_DIVIDE, -32768.0, -1.0,
        &value) == ERR_ECO_SUCCESS && value == 32767.0, 346);
    value = 99.0;
    CHECK(pILab2->pVTbl->Calculate(pILab2, ECO_LAB2_DIVIDE, 15.0, 0.0,
        &value) == ERR_ECOCALCULATOR_DIVIDE_BY_ZERO && value == 0.0, 246);
    huge = 1.0e308;
    infinity = huge * huge;
    value = 99.0;
    CHECK(pILab2->pVTbl->Calculate(pILab2, ECO_LAB2_ADD, infinity, 1.0,
        &value) == ERR_ECOCALCULATOR_NONFINITE && value == 0.0, 319);
    value = 99.0;
    CHECK(pILab2->pVTbl->Calculate(pILab2, ECO_LAB2_MULTIPLY, huge, huge,
        &value) == ERR_ECO_INVALIDARG && value == 0.0, 320);
    zero = 0.0;
    value = 99.0;
    CHECK(pILab2->pVTbl->Calculate(pILab2, ECO_LAB2_ADD, zero / zero, 1.0,
        &value) == ERR_ECOCALCULATOR_NONFINITE && value == 0.0, 338);
    value = 99.0;
    CHECK(pILab2->pVTbl->Calculate(pILab2, ECO_LAB2_ADD, 1.5, 2.0,
        &value) == ERR_ECO_INVALIDARG && value == 0.0, 339);
    value = 99.0;
    CHECK(pILab2->pVTbl->Calculate(pILab2, ECO_LAB2_ADD, 32768.0, 1.0,
        &value) == ERR_ECO_INVALIDARG && value == 0.0, 340);
    value = 99.0;
    CHECK(pILab2->pVTbl->Calculate(pILab2, 99, 3.0, 5.0, &value) ==
        ERR_ECO_INVALIDARG && value == 0.0, 247);
    value = 99.0;
    CHECK(pILab2->pVTbl->Calculate(0, ECO_LAB2_ADD, 3.0, 5.0, &value) ==
        ERR_ECO_POINTER && value == 0.0, 248);
    CHECK(pILab2->pVTbl->Calculate(pILab2, ECO_LAB2_ADD, 3.0, 5.0, 0) ==
        ERR_ECO_POINTER, 249);
    for (i = 0; i < 20; ++i) {
        CHECK(pILab2->pVTbl->Calculate(pILab2, ECO_LAB2_ADD, 3.0, 5.0,
            &value) == ERR_ECO_SUCCESS && value == 8.0, 250);
    }
    for (i = 0; i < 4; ++i) {
        result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoLab2, 0,
            &IID_IEcoLab2, (voidptr_t*)&pRepeat);
        CHECK(result == ERR_ECO_SUCCESS && pRepeat != 0, 296);
        CHECK(pRepeat->pVTbl->Calculate(pRepeat, ECO_LAB2_MULTIPLY,
            3.0, 5.0, &value) == ERR_ECO_SUCCESS && value == 15.0, 297);
        CHECK(pRepeat->pVTbl->Release(pRepeat) == 0, 298);
        pRepeat = 0;
    }
    printf("ACOM topology (checked on live objects):\n");
    printf("EcoLab2 [IEcoLab2; controlling IUnknown]\n");
    printf("`-- aggregate --> EcoLab1 [IEcoLab1; same IUnknown]\n");
    printf("    |-- aggregate --> B [IEcoCalculatorX; same IUnknown]\n");
    printf("    `-- include --> E [IEcoCalculatorY; own IUnknown]\n");
    printf("        `-- include --> D [IEcoCalculatorX/Y; own IUnknown]\n");
    printf("            `-- include --> C [IEcoCalculatorX/Y; own IUnknown]\n");
    printf("                `-- include --> A [IEcoCalculatorX; own IUnknown]\n");
    printf("Arithmetic from actual interface calls:\n");
    printf("  %-13s %7s %7s\n", "X route", "3 + 5", "3 - 5");
    CHECK(ShowX("A", pIXA) == ERR_ECO_SUCCESS, 327);
    CHECK(ShowX("C -> A", pIXC) == ERR_ECO_SUCCESS, 328);
    CHECK(ShowX("D -> C", pIXD) == ERR_ECO_SUCCESS, 341);
    CHECK(ShowX("B", pIXB) == ERR_ECO_SUCCESS, 342);
    CHECK(ShowX("EcoLab1 -> B", pIXLab1) == ERR_ECO_SUCCESS, 329);
    printf("  %-13s %7s %7s\n", "Y route", "3 * 5", "15 / 5");
    CHECK(ShowY("C", pIYC) == ERR_ECO_SUCCESS, 343);
    CHECK(ShowY("D -> C", pIYD) == ERR_ECO_SUCCESS, 330);
    CHECK(ShowY("E -> D", pIYE) == ERR_ECO_SUCCESS, 331);
    CHECK(ShowY("EcoLab1 -> E", pIYLab1) == ERR_ECO_SUCCESS, 333);
    CHECK(pILab2->pVTbl->Calculate(pILab2, ECO_LAB2_ADD, 3.0, 5.0,
        &lab2Values[0]) == ERR_ECO_SUCCESS && lab2Values[0] == 8.0, 334);
    CHECK(pILab2->pVTbl->Calculate(pILab2, ECO_LAB2_SUBTRACT, 3.0, 5.0,
        &lab2Values[1]) == ERR_ECO_SUCCESS && lab2Values[1] == -2.0, 335);
    CHECK(pILab2->pVTbl->Calculate(pILab2, ECO_LAB2_MULTIPLY, 3.0, 5.0,
        &lab2Values[2]) == ERR_ECO_SUCCESS && lab2Values[2] == 15.0, 336);
    CHECK(pILab2->pVTbl->Calculate(pILab2, ECO_LAB2_DIVIDE, 15.0, 5.0,
        &lab2Values[3]) == ERR_ECO_SUCCESS && lab2Values[3] == 3.0, 337);
    printf("  EcoLab2 Calculate: 3+5=%.0f, 3-5=%.0f, 3*5=%.0f, 15/5=%.0f\n",
        (double)lab2Values[0], (double)lab2Values[1],
        (double)lab2Values[2], (double)lab2Values[3]);
    printf("QI matrices: EcoLab1 6x6; EcoLab2 7x7; canonical Unknown OK\n");
    printf("Aggregated EcoLab1 optimizer: 1D quadratic converged to 1\n");
    printf("Errors: division by zero=1201; unknown IID and operation rejected\n");
    printf("Fault injection: missing bus, manager, dependency, Alloc failure OK\n");
    result = ERR_ECO_SUCCESS;

Cleanup:
    if (pIUnknownInner != 0) {
        pIUnknownInner->pVTbl->Release(pIUnknownInner);
    }
    if (pILab1ViaLab2 != 0) {
        pILab1ViaLab2->pVTbl->Release(pILab1ViaLab2);
    }
    if (pIUnknownLab2 != 0) {
        pIUnknownLab2->pVTbl->Release(pIUnknownLab2);
    }
    if (pRepeat != 0) {
        pRepeat->pVTbl->Release(pRepeat);
    }
    if (pIUnknownExtra != 0) {
        pIUnknownExtra->pVTbl->Release(pIUnknownExtra);
    }
    if (pIXExtraB != 0) {
        pIXExtraB->pVTbl->Release(pIXExtraB);
    }
    if (pInnerB != 0) {
        pInnerB->pVTbl->Release(pInnerB);
    }
    if (pIXDirect != 0) {
        pIXDirect->pVTbl->Release(pIXDirect);
    }
    if (pIYLab1 != 0) {
        pIYLab1->pVTbl->Release(pIYLab1);
    }
    if (pIXLab1 != 0) {
        pIXLab1->pVTbl->Release(pIXLab1);
    }
    if (pIUnknownLab1 != 0) {
        pIUnknownLab1->pVTbl->Release(pIUnknownLab1);
    }
    if (pILab1 != 0) {
        if (pILab1->pVTbl->Release(pILab1) != 0 &&
            result == ERR_ECO_SUCCESS) result = 294;
    }
    if (pIXB != 0) {
        pIXB->pVTbl->Release(pIXB);
    }
    if (pIYE != 0) {
        pIYE->pVTbl->Release(pIYE);
    }
    if (pIYD != 0) {
        pIYD->pVTbl->Release(pIYD);
    }
    if (pIXD != 0) {
        pIXD->pVTbl->Release(pIXD);
    }
    if (pIYC != 0) {
        pIYC->pVTbl->Release(pIYC);
    }
    if (pIXC != 0) {
        pIXC->pVTbl->Release(pIXC);
    }
    if (pIXA != 0) {
        pIXA->pVTbl->Release(pIXA);
    }
    if (pILab2 != 0) {
        if (pILab2->pVTbl->Release(pILab2) != 0 &&
            result == ERR_ECO_SUCCESS) result = 295;
    }
    if (pIBus != 0) {
        pIBus->pVTbl->Release(pIBus);
    }
    if (pISys != 0) {
        pISys->pVTbl->Release(pISys);
    }
    if (result == ERR_ECO_SUCCESS) {
        printf("LAB2_ACOM_UNITTEST_OK\n");
    }
    else {
        printf("LAB2_ACOM_UNITTEST_FAILED code=%d\n", (int)result);
    }
    return result;
}
