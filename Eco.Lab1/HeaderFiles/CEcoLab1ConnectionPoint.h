/*
 * <character encoding>
 *   Cyrillic (UTF-8 with signature) - Codepage 65001
 * </character encoding>
 *
 * <summary>
 *   CEcoLab1ConnectionPoint
 * </summary>
 *
 * <description>
 *   This header describes the implementation of the CEcoLab1ConnectionPoint component
 * </description>
 *
 * <author>
 *   Copyright (c) 2018 Vladimir Bashev. All rights reserved.
 * </author>
 *
 */

#ifndef CECO_LAB1_CONNECTION_POINT_H
#define CECO_LAB1_CONNECTION_POINT_H

#include "IEcoConnectionPointContainer.h"
#include "IEcoEnumConnections.h"
#include "IEcoMemoryAllocator1.h"

typedef struct CEcoLab1ConnectionPoint {
    IEcoConnectionPoint point;
    EcoConnectionData sink;
} CEcoLab1ConnectionPoint;

extern IEcoConnectionPointVTbl g_EcoLab1ConnectionPointVTbl;

#endif
