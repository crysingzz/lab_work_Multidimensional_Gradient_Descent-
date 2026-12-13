/*
 * <character encoding>
 *   Cyrillic (UTF-8 with signature) - Codepage 65001
 * </character encoding>
 *
 * <summary>
 *   CEcoLab1_9907DB59
 * </summary>
 *
 * <description>
 *   This header describes the implementation of the CEcoLab1_9907DB59 component
 * </description>
 *
 * <author>
 *   Copyright (c) 2018 . All rights reserved.
 * </author>
 *
 */

#ifndef __C_ECOLAB1_H__
#define __C_ECOLAB1_H__

#include "IEcoArtificialIntelligence.h"
#include "IEcoOptimizationTrace.h"
#include "CEcoVector.h"
#include "CEcoLab1ConnectionPoint.h"
#include "IEcoSystem1.h"
#include "IdEcoMemoryManager1.h"

typedef struct CEcoLab1_9907DB59* CEcoLab1_9907DB59Ptr_t;

typedef struct CEcoLab1_9907DB59 {

    IEcoArtificialIntelligenceVTbl* m_pVTblIEcoArtificialIntelligence;
    IEcoOptimizationTraceVTbl* m_pVTblIEcoOptimizationTrace;
    IEcoConnectionPointContainer container;
    CEcoLab1ConnectionPoint m_connectionPoint;
    int16_t (ECOCALLMETHOD *Fire_OnIterationCompleted)(CEcoLab1_9907DB59Ptr_t me, uint32_t step, double_t weight);

    /* Instance initialization */
    int16_t (ECOCALLMETHOD *Init)(/*in*/ CEcoLab1_9907DB59Ptr_t pCMe, /* in */ IEcoUnknownPtr_t pIUnkSystem);
    /* Instance creation */
    int16_t (ECOCALLMETHOD *Create)(/*in*/ CEcoLab1_9907DB59Ptr_t pCMe, /* in */ IEcoUnknownPtr_t pIUnkSystem, /* in */ IEcoUnknownPtr_t pIUnkOuter);
    /* Deletion */
    void (ECOCALLMETHOD *Delete)(/*in*/ CEcoLab1_9907DB59Ptr_t pCMe);


    /* Reference counter */
    uint32_t m_cRef;

    /* Interface for memory operations */
    IEcoMemoryAllocator1* m_pIMem;

    /* System interface */
    IEcoSystem1* m_pISys;

} CEcoLab1_9907DB59;

#endif /* __C_ECOLAB1_H__ */
