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

#include "CEcoLab1EnumConnections.h"
#include "ErrEcoCodes.h"

typedef struct CEcoLab1EnumConnections {
    IEcoEnumConnections iface;
    uint32_t refs;
    IEcoMemoryAllocator1* mem;
    EcoConnectionData sink;
    uint32_t count;
    uint32_t index;
} CEcoLab1EnumConnections;

static uint32_t ECOCALLMETHOD AddRef(IEcoEnumConnections* me) {
    return me ? ++((CEcoLab1EnumConnections*)me)->refs : 0;
}

static uint32_t ECOCALLMETHOD Release(IEcoEnumConnections* me) {
    CEcoLab1EnumConnections* e = (CEcoLab1EnumConnections*)me;
    IEcoMemoryAllocator1* mem;
    if (!e || --e->refs) {
        return e ? e->refs : 0;
    }
    mem = e->mem;
    if (e->sink.pUnk) {
        e->sink.pUnk->pVTbl->Release(e->sink.pUnk);
    }
    mem->pVTbl->Free(mem, e);
    mem->pVTbl->Release(mem);
    return 0;
}

static int16_t ECOCALLMETHOD QueryInterface(IEcoEnumConnections* me,
    const UGUID* iid, voidptr_t* out) {
    if (!out) {
        return ERR_ECO_POINTER;
    }
    *out = 0;
    if (!me || !iid) {
        return ERR_ECO_POINTER;
    }
    if (!IsEqualUGUID(iid, &IID_IEcoEnumConnections) &&
        !IsEqualUGUID(iid, &IID_IEcoUnknown)) {
        return ERR_ECO_NOINTERFACE;
    }
    *out = me;
    AddRef(me);
    return ERR_ECO_SUCCESS;
}

static int16_t ECOCALLMETHOD Next(IEcoEnumConnections* me, uint32_t count,
    EcoConnectionData* out, uint32_t* fetched) {
    CEcoLab1EnumConnections* e = (CEcoLab1EnumConnections*)me;
    uint32_t n = 0;
    if (fetched) {
        *fetched = 0;
    }
    if (!e || (count && !out) || (count > 1 && !fetched)) {
        return ERR_ECO_POINTER;
    }
    if (count && e->index < e->count) {
        *out = e->sink;
        out->pUnk->pVTbl->AddRef(out->pUnk);
        ++e->index;
        n = 1;
    }
    if (fetched) {
        *fetched = n;
    }
    return n == count ? ERR_ECO_SUCCESS : ECO_LAB1_ENUM_PARTIAL;
}

static int16_t ECOCALLMETHOD Skip(IEcoEnumConnections* me, uint32_t count) {
    CEcoLab1EnumConnections* e = (CEcoLab1EnumConnections*)me;
    if (!e) {
        return ERR_ECO_POINTER;
    }
    if (count > e->count - e->index) {
        e->index = e->count;
        return ECO_LAB1_ENUM_PARTIAL;
    }
    e->index += count;
    return ERR_ECO_SUCCESS;
}

static int16_t ECOCALLMETHOD Reset(IEcoEnumConnections* me) {
    if (!me) {
        return ERR_ECO_POINTER;
    }
    ((CEcoLab1EnumConnections*)me)->index = 0;
    return ERR_ECO_SUCCESS;
}

static int16_t ECOCALLMETHOD Clone(IEcoEnumConnections* me, IEcoEnumConnections** out) {
    CEcoLab1EnumConnections* e = (CEcoLab1EnumConnections*)me;
    int16_t result;
    if (!out) {
        return ERR_ECO_POINTER;
    }
    *out = 0;
    if (!e) {
        return ERR_ECO_POINTER;
    }
    result = EcoLab1EnumConnections(e->mem, &e->sink, out);
    if (!result) {
        ((CEcoLab1EnumConnections*)*out)->index = e->index;
    }
    return result;
}

static IEcoEnumConnectionsVTbl g_ConnectionsVTbl = {
    QueryInterface, AddRef, Release, Next, Skip, Reset, Clone
};

int16_t EcoLab1EnumConnections(IEcoMemoryAllocator1* mem,
    const EcoConnectionData* sink, IEcoEnumConnections** out) {
    CEcoLab1EnumConnections* e;
    if (!out) {
        return ERR_ECO_POINTER;
    }
    *out = 0;
    e = mem->pVTbl->Alloc(mem, sizeof(*e));
    if (!e) {
        return ERR_ECO_OUTOFMEMORY;
    }
    e->iface.pVTbl = &g_ConnectionsVTbl;
    e->refs = 1;
    e->mem = mem;
    e->count = sink->pUnk != 0;
    e->index = 0;
    mem->pVTbl->AddRef(mem);
    e->sink = *sink;
    if (e->sink.pUnk) {
        e->sink.pUnk->pVTbl->AddRef(e->sink.pUnk);
    }
    *out = &e->iface;
    return ERR_ECO_SUCCESS;
}
