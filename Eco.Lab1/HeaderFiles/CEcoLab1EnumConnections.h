/*
 * <character encoding>
 *   Cyrillic (UTF-8 with signature) - Codepage 65001
 * </character encoding>
 *
 * <summary>
 *   CEcoLab1EnumConnections
 * </summary>
 *
 * <description>
 *   This header describes the implementation of the CEcoLab1EnumConnections component
 * </description>
 *
 * <author>
 *   Copyright (c) 2018 Vladimir Bashev. All rights reserved.
 * </author>
 *
 */

#ifndef CECO_LAB1_ENUM_CONNECTIONS_H
#define CECO_LAB1_ENUM_CONNECTIONS_H

#include "IEcoEnumConnections.h"
#include "IEcoMemoryAllocator1.h"

#define ECO_LAB1_ENUM_PARTIAL ((int16_t)1)

int16_t EcoLab1EnumConnections(IEcoMemoryAllocator1* mem,
    const EcoConnectionData* sink, IEcoEnumConnections** out);

#endif
