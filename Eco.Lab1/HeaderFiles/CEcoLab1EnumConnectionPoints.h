/*
 * <character encoding>
 *   Cyrillic (UTF-8 with signature) - Codepage 65001
 * </character encoding>
 *
 * <summary>
 *   CEcoLab1EnumConnectionPoints
 * </summary>
 *
 * <description>
 *   This header describes the implementation of the CEcoLab1EnumConnectionPoints component
 * </description>
 *
 * <author>
 *   Copyright (c) 2018 Vladimir Bashev. All rights reserved.
 * </author>
 *
 */

#ifndef CECO_LAB1_ENUM_CONNECTION_POINTS_H
#define CECO_LAB1_ENUM_CONNECTION_POINTS_H

#include "IEcoEnumConnectionPoints.h"
#include "IEcoMemoryAllocator1.h"

int16_t EcoLab1EnumConnectionPoints(IEcoMemoryAllocator1* mem, IEcoConnectionPoint* point,
    IEcoEnumConnectionPoints** out);

#endif
