/*
 * <кодировка символов>
 *   Cyrillic (UTF-8 with signature) - Codepage 65001
 * </кодировка символов>
 *
 * <сводка>
 *   CEcoLab1ConnectionPoint
 * </сводка>
 *
 * <описание>
 *   Данный исходный код описывает реализацию интерфейсов CEcoLab1ConnectionPoint
 * </описание>
 *
 * <автор>
 *   Copyright (c) 2016 Vladimir Bashev. All rights reserved.
 * </автор>
 *
 */

#include "CEcoLab1.h"
#include "CEcoLab1EnumConnections.h"
#include "IEcoLab1Events.h"
#include "ErrEcoCodes.h"
#include <stddef.h>

static CEcoLab1_9907DB59* Owner(IEcoConnectionPoint* me) {
    return (CEcoLab1_9907DB59*)((unsigned char*)me -
        offsetof(CEcoLab1_9907DB59, m_connectionPoint));
}

static uint32_t ECOCALLMETHOD AddRef(IEcoConnectionPoint* me) {
    IEcoArtificialIntelligence* owner;
    if (!me) {
        return 0;
    }
    owner = (IEcoArtificialIntelligence*)Owner(me);
    return owner->pVTbl->AddRef(owner);
}

static uint32_t ECOCALLMETHOD Release(IEcoConnectionPoint* me) {
    IEcoArtificialIntelligence* owner;
    if (!me) {
        return 0;
    }
    owner = (IEcoArtificialIntelligence*)Owner(me);
    return owner->pVTbl->Release(owner);
}

static int16_t ECOCALLMETHOD QueryInterface(IEcoConnectionPoint* me,
    const UGUID* iid, voidptr_t* out) {
    if (!out) {
        return ERR_ECO_POINTER;
    }
    *out = 0;
    if (!me || !iid) {
        return ERR_ECO_POINTER;
    }
    if (!IsEqualUGUID(iid, &IID_IEcoConnectionPoint) &&
        !IsEqualUGUID(iid, &IID_IEcoUnknown)) {
        return ERR_ECO_NOINTERFACE;
    }
    *out = me;
    AddRef(me);
    return ERR_ECO_SUCCESS;
}

static int16_t ECOCALLMETHOD GetConnectionInterface(IEcoConnectionPoint* me, UGUID* iid) {
    if (!me || !iid) {
        return ERR_ECO_POINTER;
    }
    *iid = IID_IEcoLab1Events;
    return ERR_ECO_SUCCESS;
}

static int16_t ECOCALLMETHOD GetConnectionPointContainer(IEcoConnectionPoint* me,
    IEcoConnectionPointContainer** out) {
    IEcoArtificialIntelligence* owner;
    if (!out) {
        return ERR_ECO_POINTER;
    }
    *out = 0;
    if (!me) {
        return ERR_ECO_POINTER;
    }
    owner = (IEcoArtificialIntelligence*)Owner(me);
    return owner->pVTbl->QueryInterface(owner, &IID_IEcoConnectionPointContainer,
        (voidptr_t*)out);
}

static int16_t ECOCALLMETHOD Advise(IEcoConnectionPoint* me, IEcoUnknown* sink,
    uint32_t* cookie) {
    CEcoLab1ConnectionPoint* p = (CEcoLab1ConnectionPoint*)me;
    IEcoLab1Events* events = 0;
    int16_t result;
    if (!cookie) {
        return ERR_ECO_POINTER;
    }
    *cookie = 0;
    if (!me || !sink) {
        return ERR_ECO_POINTER;
    }
    if (p->sink.pUnk || p->sink.cCookie == (uint32_t)-1) {
        return ERR_ECO_FAIL;
    }
    result = sink->pVTbl->QueryInterface(sink, &IID_IEcoLab1Events, (voidptr_t*)&events);
    if (result || !events) {
        return result ? result : ERR_ECO_NOINTERFACE;
    }
    p->sink.pUnk = (IEcoUnknown*)events;
    *cookie = ++p->sink.cCookie;
    return ERR_ECO_SUCCESS;
}

static int16_t ECOCALLMETHOD Unadvise(IEcoConnectionPoint* me, uint32_t cookie) {
    CEcoLab1ConnectionPoint* p = (CEcoLab1ConnectionPoint*)me;
    IEcoUnknown* sink;
    if (!me) {
        return ERR_ECO_POINTER;
    }
    if (!p->sink.pUnk || cookie != p->sink.cCookie) {
        return ERR_ECO_VALUE_NOT_FOUND;
    }
    sink = p->sink.pUnk;
    p->sink.pUnk = 0;
    sink->pVTbl->Release(sink);
    return ERR_ECO_SUCCESS;
}

static int16_t ECOCALLMETHOD EnumConnections(IEcoConnectionPoint* me,
    IEcoEnumConnections** out) {
    CEcoLab1ConnectionPoint* p = (CEcoLab1ConnectionPoint*)me;
    if (!out) {
        return ERR_ECO_POINTER;
    }
    *out = 0;
    if (!me) {
        return ERR_ECO_POINTER;
    }
    return EcoLab1EnumConnections(Owner(me)->m_pIMem, &p->sink, out);
}

IEcoConnectionPointVTbl g_EcoLab1ConnectionPointVTbl = {
    QueryInterface, AddRef, Release, GetConnectionInterface,
    GetConnectionPointContainer, Advise, Unadvise, EnumConnections
};
