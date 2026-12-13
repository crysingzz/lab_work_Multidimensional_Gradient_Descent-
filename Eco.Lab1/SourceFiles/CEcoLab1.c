/*
 * <character encoding>UTF-8 with signature</character encoding>
 * <summary>CEcoLab1_9907DB59</summary>
 * <description>ACOM gradient descent.</description>
 * <reference>IEcoArtificialIntelligence.idl</reference>
 * <author>Eco.Lab1 contributors</author>
 */

#include "CEcoLab1.h"
#include "CEcoLab1EnumConnectionPoints.h"
#include "IEcoLab1Events.h"
#include "ErrEcoLab1.h"
#include <stddef.h>

/* Interface pointers address their vtable fields inside the component. */
static CEcoLab1_9907DB59* CEcoLab1_FromAI(IEcoArtificialIntelligence* me) {
    return (CEcoLab1_9907DB59*)((unsigned char*)me -
        offsetof(CEcoLab1_9907DB59, m_pVTblIEcoArtificialIntelligence));
}

static CEcoLab1_9907DB59* CEcoLab1_FromTrace(IEcoOptimizationTrace* me) {
    return (CEcoLab1_9907DB59*)((unsigned char*)me -
        offsetof(CEcoLab1_9907DB59, m_pVTblIEcoOptimizationTrace));
}

static int16_t CEcoLab1_Query(CEcoLab1_9907DB59* pCMe,
    const UGUID* riid, voidptr_t* ppv) {
    if (ppv != 0) {
        *ppv = 0;
    }
    if (pCMe == 0 || riid == 0 || ppv == 0) {
        return ERR_ECO_POINTER;
    }
    if (IsEqualUGUID(riid, &IID_IEcoUnknown) ||
        IsEqualUGUID(riid, &IID_IEcoArtificialIntelligence)) {
        *ppv = &pCMe->m_pVTblIEcoArtificialIntelligence;
    }
    else if (IsEqualUGUID(riid, &IID_IEcoOptimizationTrace)) {
        *ppv = (IEcoOptimizationTrace*)
            &pCMe->m_pVTblIEcoOptimizationTrace;
    }
    else if (IsEqualUGUID(riid, &IID_IEcoConnectionPointContainer)) {
        *ppv = &pCMe->container;
    }
    else {
        return ERR_ECO_NOINTERFACE;
    }
    pCMe->m_pVTblIEcoArtificialIntelligence->AddRef((IEcoArtificialIntelligence*)pCMe);
    return ERR_ECO_SUCCESS;
}

static uint32_t CEcoLab1_AddRef(CEcoLab1_9907DB59* pCMe) {
    if (pCMe == 0) {
        return 0;
    }
    ++pCMe->m_cRef;
    return pCMe->m_cRef;
}

static uint32_t CEcoLab1_Release(CEcoLab1_9907DB59* pCMe) {
    uint32_t remaining;
    if (pCMe == 0) {
        return 0;
    }
    remaining = --pCMe->m_cRef;
    if (remaining == 0) {
        pCMe->Delete(pCMe);
    }
    return remaining;
}

static int16_t ECOCALLMETHOD CEcoLab1_AIQuery(IEcoArtificialIntelligence* me,
    const UGUID* riid, voidptr_t* ppv) {
    if (me == 0) {
        if (ppv != 0) {
            *ppv = 0;
        }
        return ERR_ECO_POINTER;
    }
    return CEcoLab1_Query(CEcoLab1_FromAI(me), riid, ppv);
}

static uint32_t ECOCALLMETHOD CEcoLab1_AIAddRef(IEcoArtificialIntelligence* me) {
    if (me == 0) {
        return 0;
    }
    return CEcoLab1_AddRef(CEcoLab1_FromAI(me));
}

static uint32_t ECOCALLMETHOD CEcoLab1_AIRelease(IEcoArtificialIntelligence* me) {
    if (me == 0) {
        return 0;
    }
    return CEcoLab1_Release(CEcoLab1_FromAI(me));
}

static int16_t ECOCALLMETHOD CEcoLab1_TraceQuery(IEcoOptimizationTrace* me,
    const UGUID* riid, voidptr_t* ppv) {
    if (me == 0) {
        if (ppv != 0) {
            *ppv = 0;
        }
        return ERR_ECO_POINTER;
    }
    return CEcoLab1_Query(CEcoLab1_FromTrace(me), riid, ppv);
}

static uint32_t ECOCALLMETHOD CEcoLab1_TraceAddRef(IEcoOptimizationTrace* me) {
    if (me == 0) {
        return 0;
    }
    return CEcoLab1_AddRef(CEcoLab1_FromTrace(me));
}

static uint32_t ECOCALLMETHOD CEcoLab1_TraceRelease(IEcoOptimizationTrace* me) {
    if (me == 0) {
        return 0;
    }
    return CEcoLab1_Release(CEcoLab1_FromTrace(me));
}

static CEcoLab1_9907DB59* CEcoLab1_FromContainer(IEcoConnectionPointContainer* me) {
    return me ? (CEcoLab1_9907DB59*)((unsigned char*)me -
        offsetof(CEcoLab1_9907DB59, container)) : 0;
}

static int16_t ECOCALLMETHOD ContainerQuery(IEcoConnectionPointContainer* me,
    const UGUID* iid, voidptr_t* out) {
    return CEcoLab1_Query(CEcoLab1_FromContainer(me), iid, out);
}

static uint32_t ECOCALLMETHOD ContainerAddRef(IEcoConnectionPointContainer* me) {
    return CEcoLab1_AddRef(CEcoLab1_FromContainer(me));
}

static uint32_t ECOCALLMETHOD ContainerRelease(IEcoConnectionPointContainer* me) {
    return CEcoLab1_Release(CEcoLab1_FromContainer(me));
}

static int16_t ECOCALLMETHOD ContainerEnum(IEcoConnectionPointContainer* me,
    IEcoEnumConnectionPoints** out) {
    CEcoLab1_9907DB59* owner = CEcoLab1_FromContainer(me);
    if (!out) {
        return ERR_ECO_POINTER;
    }
    *out = 0;
    if (!owner) {
        return ERR_ECO_POINTER;
    }
    return EcoLab1EnumConnectionPoints(owner->m_pIMem, &owner->m_connectionPoint.point, out);
}

static int16_t ECOCALLMETHOD ContainerFind(IEcoConnectionPointContainer* me,
    const UGUID* iid, IEcoConnectionPoint** out) {
    if (!out) {
        return ERR_ECO_POINTER;
    }
    *out = 0;
    if (!me || !iid) {
        return ERR_ECO_POINTER;
    }
    if (!IsEqualUGUID(iid, &IID_IEcoLab1Events)) {
        return ERR_ECO_NOINTERFACE;
    }
    *out = &CEcoLab1_FromContainer(me)->m_connectionPoint.point;
    (*out)->pVTbl->AddRef(*out);
    return ERR_ECO_SUCCESS;
}

static IEcoConnectionPointContainerVTbl g_ContainerVTbl = {
    ContainerQuery, ContainerAddRef, ContainerRelease, ContainerEnum, ContainerFind
};

static int16_t ECOCALLMETHOD CEcoLab1_9907DB59_IEcoLab1Events_Fire_OnIterationCompleted(
    CEcoLab1_9907DB59Ptr_t me, uint32_t step, double_t weight) {
    IEcoConnectionPoint* point;
    int16_t result;
    IEcoEnumConnections* pEnum = 0;
    IEcoLab1Events* pIEvents = 0;
    EcoConnectionData cd;
    if (!me) {
        return ERR_ECO_POINTER;
    }
    if (!me->m_connectionPoint.sink.pUnk) {
        return ERR_ECO_SUCCESS;
    }
    point = &me->m_connectionPoint.point;
    result = point->pVTbl->EnumConnections(point, &pEnum);
    if (result != ERR_ECO_SUCCESS) {
        return result;
    }
    while (result == ERR_ECO_SUCCESS && pEnum->pVTbl->Next(pEnum, 1, &cd, 0) == ERR_ECO_SUCCESS) {
        result = cd.pUnk->pVTbl->QueryInterface(cd.pUnk, &IID_IEcoLab1Events, (voidptr_t*)&pIEvents);
        if (result == ERR_ECO_SUCCESS) {
            result = pIEvents->pVTbl->OnIterationCompleted(pIEvents, step, weight);
            pIEvents->pVTbl->Release(pIEvents);
        }
        cd.pUnk->pVTbl->Release(cd.pUnk);
    }
    pEnum->pVTbl->Release(pEnum);
    return result;
}

static int16_t ECOCALLMETHOD CEcoLab1_CreateVector(
    IEcoArtificialIntelligence* me, uint32_t count, const double_t* values,
    IEcoVector** outVector) {
    CEcoLab1_9907DB59* pCMe;
    if (me == 0) {
        if (outVector != 0) {
            *outVector = 0;
        }
        return ERR_ECO_POINTER;
    }
    pCMe = CEcoLab1_FromAI(me);
    return EcoLab1CreateVector(pCMe->m_pIMem, count, values, outVector);
}

static int16_t CEcoLab1_Evaluate(EcoLossFunction loss, const double_t* base,
    double_t* trial, uint32_t count, uint32_t probeIndex, double_t probeValue,
    bool_t useProbe, voidptr_t context, double_t* outLoss) {
    uint32_t i;
    int16_t result;
    for (i = 0; i < count; ++i) {
        trial[i] = base[i];
    }
    if (useProbe) {
        trial[probeIndex] = probeValue;
    }
    result = loss(trial, count, context, outLoss);
    if (result != ERR_ECO_SUCCESS) {
        return result;
    }
    if (!EcoLab1IsFinite(*outLoss)) {
        return ERR_ECOLAB1_NONFINITE;
    }
    return ERR_ECO_SUCCESS;
}

/* All gradients refer to base; the working weights change only afterwards. */
static int16_t CEcoLab1_Gradient(EcoLossFunction loss,
    const double_t* base, double_t* trial, double_t* gradient,
    uint32_t count, double_t differenceStep, voidptr_t context,
    double_t* outMaximum) {
    uint32_t i;
    double_t scale;
    double_t h;
    double_t plusPoint;
    double_t minusPoint;
    double_t plusLoss;
    double_t minusLoss;
    double_t numerator;
    double_t denominator;
    double_t magnitude;
    int16_t result;
    *outMaximum = 0.0;
    for (i = 0; i < count; ++i) {
        scale = base[i] < 0.0 ? -base[i] : base[i];
        if (scale < 1.0) {
            scale = 1.0;
        }
        h = differenceStep * scale;
        if (!EcoLab1IsFinite(h)) {
            return ERR_ECOLAB1_NONFINITE;
        }
        if (h == 0.0) {
            return ERR_ECOLAB1_NUMERIC_ERROR;
        }
        plusPoint = base[i] + h;
        minusPoint = base[i] - h;
        if (!EcoLab1IsFinite(plusPoint) || !EcoLab1IsFinite(minusPoint)) {
            return ERR_ECOLAB1_NONFINITE;
        }
        if (plusPoint == base[i] || minusPoint == base[i]) {
            return ERR_ECOLAB1_NUMERIC_ERROR;
        }
        result = CEcoLab1_Evaluate(loss, base, trial, count, i, plusPoint,
            1, context, &plusLoss);
        if (result != ERR_ECO_SUCCESS) {
            return result;
        }
        result = CEcoLab1_Evaluate(loss, base, trial, count, i, minusPoint,
            1, context, &minusLoss);
        if (result != ERR_ECO_SUCCESS) {
            return result;
        }
        numerator = plusLoss - minusLoss;
        denominator = 2.0 * h;
        if (!EcoLab1IsFinite(numerator) || !EcoLab1IsFinite(denominator)) {
            return ERR_ECOLAB1_NONFINITE;
        }
        if (denominator == 0.0) {
            return ERR_ECOLAB1_NUMERIC_ERROR;
        }
        gradient[i] = numerator / denominator;
        if (!EcoLab1IsFinite(gradient[i])) {
            return ERR_ECOLAB1_NONFINITE;
        }
        magnitude = gradient[i] < 0.0 ? -gradient[i] : gradient[i];
        if (magnitude > *outMaximum) {
            *outMaximum = magnitude;
        }
    }
    return ERR_ECO_SUCCESS;
}

/* The output vector is published only after every callback and allocation succeeds. */
static int16_t CEcoLab1_OptimizeCore(
    CEcoLab1_9907DB59* pCMe, IEcoVector* initial,
    EcoLossFunction loss, voidptr_t context, double_t learningRate,
    uint32_t maxIterations, double_t differenceStep,
    double_t gradientTolerance, EcoIterationObserver observer,
    voidptr_t observerContext, IEcoVector** outWeights,
    uint32_t* outIterations, bool_t* outConverged, double_t* outLoss) {
    IEcoMemoryAllocator1* pIMem;
    double_t* weights;
    double_t* trial;
    double_t* gradient;
    IEcoVector* resultVector;
    uint32_t count;
    uint32_t i;
    uint32_t iteration;
    uint32_t bytes;
    double_t maximum;
    double_t delta;
    double_t value;
    double_t finalLoss;
    bool_t converged;
    int16_t result;
    if (outWeights != 0) {
        *outWeights = 0;
    }
    if (outIterations != 0) {
        *outIterations = 0;
    }
    if (outConverged != 0) {
        *outConverged = 0;
    }
    if (outLoss != 0) {
        *outLoss = 0.0;
    }
    if (pCMe == 0 || initial == 0 || loss == 0 || outWeights == 0 ||
        outIterations == 0 || outConverged == 0 || outLoss == 0) {
        return ERR_ECO_POINTER;
    }
    if (!EcoLab1IsFinite(learningRate) || !EcoLab1IsFinite(differenceStep) ||
        !EcoLab1IsFinite(gradientTolerance)) {
        return ERR_ECOLAB1_NONFINITE;
    }
    if (learningRate <= 0.0 || differenceStep <= 0.0 || maxIterations == 0 ||
        gradientTolerance < 0.0) {
        return ERR_ECOLAB1_INVALID_ARGUMENT;
    }
    result = initial->pVTbl->GetSize(initial, &count);
    if (result != ERR_ECO_SUCCESS) {
        return result;
    }
    if (count == 0 || count > ((uint32_t)~(uint32_t)0) / sizeof(double_t)) {
        return ERR_ECOLAB1_INVALID_ARGUMENT;
    }
    pIMem = pCMe->m_pIMem;
    bytes = count * (uint32_t)sizeof(double_t);
    weights = (double_t*)pIMem->pVTbl->Alloc(pIMem, bytes);
    trial = 0;
    gradient = 0;
    resultVector = 0;
    if (weights == 0) {
        return ERR_ECO_OUTOFMEMORY;
    }
    result = ERR_ECO_SUCCESS;
    for (i = 0; i < count; ++i) {
        result = initial->pVTbl->GetValue(initial, i, &value);
        if (result != ERR_ECO_SUCCESS) {
            goto Cleanup;
        }
        if (!EcoLab1IsFinite(value)) {
            result = ERR_ECOLAB1_NONFINITE;
            goto Cleanup;
        }
        weights[i] = value;
    }
    trial = (double_t*)pIMem->pVTbl->Alloc(pIMem, bytes);
    if (trial == 0) {
        result = ERR_ECO_OUTOFMEMORY;
        goto Cleanup;
    }
    gradient = (double_t*)pIMem->pVTbl->Alloc(pIMem, bytes);
    if (gradient == 0) {
        result = ERR_ECO_OUTOFMEMORY;
        goto Cleanup;
    }
    if (observer != 0) {
        result = observer(weights, count, 0, observerContext);
        if (result != ERR_ECO_SUCCESS) {
            goto Cleanup;
        }
    }
    converged = 0;
    iteration = 0;
    while (iteration < maxIterations) {
        result = CEcoLab1_Gradient(loss, weights, trial, gradient, count,
            differenceStep, context, &maximum);
        if (result != ERR_ECO_SUCCESS) {
            goto Cleanup;
        }
        if (maximum <= gradientTolerance) {
            converged = 1;
            break;
        }
        for (i = 0; i < count; ++i) {
            delta = learningRate * gradient[i];
            value = weights[i] - delta;
            if (!EcoLab1IsFinite(delta) || !EcoLab1IsFinite(value)) {
                result = ERR_ECOLAB1_NONFINITE;
                goto Cleanup;
            }
            trial[i] = value;
        }
        for (i = 0; i < count; ++i) {
            weights[i] = trial[i];
        }
        ++iteration;
        result = pCMe->Fire_OnIterationCompleted(pCMe, iteration, weights[0]);
        if (result != ERR_ECO_SUCCESS) {
            goto Cleanup;
        }
        if (observer != 0) {
            result = observer(weights, count, iteration, observerContext);
            if (result != ERR_ECO_SUCCESS) {
                goto Cleanup;
            }
        }
    }
    result = CEcoLab1_Evaluate(loss, weights, trial, count, 0, 0.0,
        0, context, &finalLoss);
    if (result != ERR_ECO_SUCCESS) {
        goto Cleanup;
    }
    result = EcoLab1CreateVector(pIMem, count, weights, &resultVector);
    if (result != ERR_ECO_SUCCESS) {
        goto Cleanup;
    }
    *outWeights = resultVector;
    *outIterations = iteration;
    *outConverged = converged;
    *outLoss = finalLoss;

Cleanup:
    if (gradient != 0) {
        pIMem->pVTbl->Free(pIMem, gradient);
    }
    if (trial != 0) {
        pIMem->pVTbl->Free(pIMem, trial);
    }
    pIMem->pVTbl->Free(pIMem, weights);
    return result;
}

static int16_t ECOCALLMETHOD CEcoLab1_9907DB59_Optimize(
    IEcoArtificialIntelligencePtr_t me, IEcoVector* initial,
    EcoLossFunction loss, voidptr_t context, double_t learningRate,
    uint32_t maxIterations, double_t differenceStep,
    double_t gradientTolerance, IEcoVector** outWeights,
    uint32_t* outIterations, bool_t* outConverged, double_t* outLoss) {
    CEcoLab1_9907DB59* pCMe = (CEcoLab1_9907DB59*)me;
    return CEcoLab1_OptimizeCore(pCMe, initial, loss, context,
        learningRate, maxIterations, differenceStep, gradientTolerance,
        0, 0, outWeights, outIterations, outConverged, outLoss);
}

static int16_t ECOCALLMETHOD CEcoLab1_OptimizeObserved(
    IEcoOptimizationTrace* me, IEcoVector* initial,
    EcoLossFunction loss, voidptr_t context, double_t learningRate,
    uint32_t maxIterations, double_t differenceStep,
    double_t gradientTolerance, EcoIterationObserver observer,
    voidptr_t observerContext, IEcoVector** outWeights,
    uint32_t* outIterations, bool_t* outConverged, double_t* outLoss) {
    CEcoLab1_9907DB59* pCMe = 0;
    if (me != 0) {
        pCMe = CEcoLab1_FromTrace(me);
    }
    if (observer == 0) {
        if (outWeights != 0) {
            *outWeights = 0;
        }
        if (outIterations != 0) {
            *outIterations = 0;
        }
        if (outConverged != 0) {
            *outConverged = 0;
        }
        if (outLoss != 0) {
            *outLoss = 0.0;
        }
        return ERR_ECO_POINTER;
    }
    return CEcoLab1_OptimizeCore(pCMe, initial, loss, context,
        learningRate, maxIterations, differenceStep, gradientTolerance,
        observer, observerContext, outWeights, outIterations,
        outConverged, outLoss);
}

static int16_t ECOCALLMETHOD initCEcoLab1_9907DB59(
    CEcoLab1_9907DB59Ptr_t me, IEcoUnknownPtr_t pIUnkSystem) {
    int16_t result;
    if (me == 0 || pIUnkSystem == 0) {
        return ERR_ECO_POINTER;
    }
    result = pIUnkSystem->pVTbl->QueryInterface(pIUnkSystem,
        &GID_IEcoSystem, (voidptr_t*)&me->m_pISys);
    if (result != ERR_ECO_SUCCESS || me->m_pISys == 0) {
        return result != ERR_ECO_SUCCESS ? result : ERR_ECO_NOSYSTEM;
    }
    return ERR_ECO_SUCCESS;
}

static int16_t ECOCALLMETHOD createCEcoLab1_9907DB59(
    CEcoLab1_9907DB59Ptr_t me, IEcoUnknownPtr_t pIUnkSystem,
    IEcoUnknownPtr_t pIUnkOuter) {
    if (me == 0 || pIUnkSystem == 0) {
        return ERR_ECO_POINTER;
    }
    if (pIUnkOuter != 0) {
        return ERR_ECO_NOAGGREGATION;
    }
    return ERR_ECO_SUCCESS;
}

static void ECOCALLMETHOD deleteCEcoLab1_9907DB59(
    CEcoLab1_9907DB59Ptr_t me) {
    IEcoMemoryAllocator1* pIMem;
    if (me == 0) {
        return;
    }
    pIMem = me->m_pIMem;
    if (me->m_connectionPoint.sink.pUnk) {
        IEcoConnectionPoint* point = &me->m_connectionPoint.point;
        point->pVTbl->Unadvise(point, me->m_connectionPoint.sink.cCookie);
    }
    if (me->m_pISys != 0) {
        me->m_pISys->pVTbl->Release(me->m_pISys);
    }
    pIMem->pVTbl->Free(pIMem, me);
    pIMem->pVTbl->Release(pIMem);
}

static IEcoArtificialIntelligenceVTbl g_AIVTbl = {
    CEcoLab1_AIQuery,
    CEcoLab1_AIAddRef,
    CEcoLab1_AIRelease,
    CEcoLab1_CreateVector,
    CEcoLab1_9907DB59_Optimize
};

static IEcoOptimizationTraceVTbl g_TraceVTbl = {
    CEcoLab1_TraceQuery,
    CEcoLab1_TraceAddRef,
    CEcoLab1_TraceRelease,
    CEcoLab1_OptimizeObserved
};

CEcoLab1_9907DB59 g_xCEcoLab1_9907DB59 = {
    &g_AIVTbl,
    &g_TraceVTbl,
    {&g_ContainerVTbl},
    {{&g_EcoLab1ConnectionPointVTbl}, {0, 0}},
    CEcoLab1_9907DB59_IEcoLab1Events_Fire_OnIterationCompleted,
    initCEcoLab1_9907DB59,
    createCEcoLab1_9907DB59,
    deleteCEcoLab1_9907DB59,
    1,
    0,
    0
};
