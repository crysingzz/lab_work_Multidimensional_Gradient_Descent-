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

#include "CEcoLab1EnumConnectionPoints.h"
#include "CEcoLab1EnumConnections.h"
#include "ErrEcoCodes.h"

typedef struct CEcoLab1EnumConnectionPoints {
    IEcoEnumConnectionPoints iface;
    uint32_t refs;
    IEcoMemoryAllocator1* mem;
    IEcoConnectionPoint* point;
    bool_t consumed;
} CEcoLab1EnumConnectionPoints;

static uint32_t ECOCALLMETHOD AddRef(IEcoEnumConnectionPoints* me) {
    return me ? ++((CEcoLab1EnumConnectionPoints*)me)->refs : 0;
}

static uint32_t ECOCALLMETHOD Release(IEcoEnumConnectionPoints* me) {
    CEcoLab1EnumConnectionPoints* e = (CEcoLab1EnumConnectionPoints*)me;
    IEcoMemoryAllocator1* mem;
    if (!e || --e->refs) {
        return e ? e->refs : 0;
    }
    mem = e->mem;
    e->point->pVTbl->Release(e->point);
    mem->pVTbl->Free(mem, e);
    mem->pVTbl->Release(mem);
    return 0;
}

static int16_t ECOCALLMETHOD QueryInterface(IEcoEnumConnectionPoints* me,
    const UGUID* iid, voidptr_t* out) {
    if (!out) {
        return ERR_ECO_POINTER;
    }
    *out = 0;
    if (!me || !iid) {
        return ERR_ECO_POINTER;
    }
    if (!IsEqualUGUID(iid, &IID_IEcoEnumConnectionPoints) &&
        !IsEqualUGUID(iid, &IID_IEcoUnknown)) {
        return ERR_ECO_NOINTERFACE;
    }
    *out = me;
    AddRef(me);
    return ERR_ECO_SUCCESS;
}

static int16_t ECOCALLMETHOD Skip(IEcoEnumConnectionPoints* me, uint32_t count) {
    CEcoLab1EnumConnectionPoints* e = (CEcoLab1EnumConnectionPoints*)me;
    if (!e) {
        return ERR_ECO_POINTER;
    }
    if (!count) {
        return ERR_ECO_SUCCESS;
    }
    if (e->consumed) {
        return ECO_LAB1_ENUM_PARTIAL;
    }
    e->consumed = 1;
    return count == 1 ? ERR_ECO_SUCCESS : ECO_LAB1_ENUM_PARTIAL;
}

static int16_t ECOCALLMETHOD Next(IEcoEnumConnectionPoints* me, uint32_t count,
    IEcoConnectionPoint** out, uint32_t* fetched) {
    CEcoLab1EnumConnectionPoints* e = (CEcoLab1EnumConnectionPoints*)me;
    if (fetched) {
        *fetched = 0;
    }
    if (!e || (count && !out) || (count > 1 && !fetched)) {
        return ERR_ECO_POINTER;
    }
    if (count) {
        *out = 0;
        if (!e->consumed) {
            *out = e->point;
            e->point->pVTbl->AddRef(e->point);
            if (fetched) {
                *fetched = 1;
            }
        }
    }
    return Skip(me, count);
}

static int16_t ECOCALLMETHOD Reset(IEcoEnumConnectionPoints* me) {
    if (!me) {
        return ERR_ECO_POINTER;
    }
    ((CEcoLab1EnumConnectionPoints*)me)->consumed = 0;
    return ERR_ECO_SUCCESS;
}

static int16_t ECOCALLMETHOD Clone(IEcoEnumConnectionPoints* me,
    IEcoEnumConnectionPoints** out) {
    CEcoLab1EnumConnectionPoints* e = (CEcoLab1EnumConnectionPoints*)me;
    int16_t result;
    if (!out) {
        return ERR_ECO_POINTER;
    }
    *out = 0;
    if (!e) {
        return ERR_ECO_POINTER;
    }
    result = EcoLab1EnumConnectionPoints(e->mem, e->point, out);
    if (!result) {
        ((CEcoLab1EnumConnectionPoints*)*out)->consumed = e->consumed;
    }
    return result;
}

static IEcoEnumConnectionPointsVTbl g_PointsVTbl = {
    QueryInterface, AddRef, Release, Next, Skip, Reset, Clone
};

int16_t EcoLab1EnumConnectionPoints(IEcoMemoryAllocator1* mem, IEcoConnectionPoint* point,
    IEcoEnumConnectionPoints** out) {
    CEcoLab1EnumConnectionPoints* e;
    if (!out) {
        return ERR_ECO_POINTER;
    }
    *out = 0;
    e = mem->pVTbl->Alloc(mem, sizeof(*e));
    if (!e) {
        return ERR_ECO_OUTOFMEMORY;
    }
    e->iface.pVTbl = &g_PointsVTbl;
    e->refs = 1;
    e->mem = mem;
    e->point = point;
    e->consumed = 0;
    mem->pVTbl->AddRef(mem);
    point->pVTbl->AddRef(point);
    *out = &e->iface;
    return ERR_ECO_SUCCESS;
}
