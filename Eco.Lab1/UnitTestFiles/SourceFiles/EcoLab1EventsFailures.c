/*
 * <character encoding>UTF-8 with signature</character encoding>
 * <summary>Connection point allocation and cookie limit tests</summary>
 * <description>Inject one failed allocation into a private publisher instance.</description>
 * <reference>add-lab3-optimization-events</reference>
 * <author>Eco.Lab1 contributors</author>
 */
#include "CEcoLab1.h"
#include "IdEcoLab1.h"
#include "ErrEcoLab1.h"

typedef struct FaultMemory {
    IEcoMemoryAllocator1VTbl* vtbl;
    IEcoMemoryAllocator1* real;
    uint32_t refs;
    uint32_t live;
    uint32_t untilFailure;
} FaultMemory;

typedef struct CountingSink {
    IEcoLab1EventsVTbl* vtbl;
    uint32_t refs;
    uint32_t calls;
} CountingSink;

static uint32_t ECOCALLMETHOD MemAdd(IEcoMemoryAllocator1* me) {
    return ++((FaultMemory*)me)->refs;
}

static uint32_t ECOCALLMETHOD MemRelease(IEcoMemoryAllocator1* me) {
    return --((FaultMemory*)me)->refs;
}

static voidptr_t ECOCALLMETHOD MemAlloc(IEcoMemoryAllocator1* me, uint32_t size) {
    FaultMemory* mem = (FaultMemory*)me;
    voidptr_t block;
    if (mem->untilFailure && --mem->untilFailure == 0) {
        return 0;
    }
    block = mem->real->pVTbl->Alloc(mem->real, size);
    if (block) {
        ++mem->live;
    }
    return block;
}

static void ECOCALLMETHOD MemFree(IEcoMemoryAllocator1* me, voidptr_t block) {
    FaultMemory* mem = (FaultMemory*)me;
    if (block) {
        --mem->live;
        mem->real->pVTbl->Free(mem->real, block);
    }
}

static IEcoMemoryAllocator1VTbl g_faultMemory = {
    0, MemAdd, MemRelease, MemAlloc, MemFree, 0, 0, 0, 0, 0
};

static uint32_t ECOCALLMETHOD SinkAdd(IEcoLab1Events* me) {
    return ++((CountingSink*)me)->refs;
}

static uint32_t ECOCALLMETHOD SinkRelease(IEcoLab1Events* me) {
    return --((CountingSink*)me)->refs;
}

static int16_t ECOCALLMETHOD SinkQuery(IEcoLab1Events* me, const UGUID* iid,
    voidptr_t* out) {
    if (!out) {
        return ERR_ECO_POINTER;
    }
    *out = 0;
    if (!me || !iid) {
        return ERR_ECO_POINTER;
    }
    if (!IsEqualUGUID(iid, &IID_IEcoLab1Events) && !IsEqualUGUID(iid, &IID_IEcoUnknown)) {
        return ERR_ECO_NOINTERFACE;
    }
    SinkAdd(me);
    *out = me;
    return ERR_ECO_SUCCESS;
}

static int16_t ECOCALLMETHOD SinkStarted(IEcoLab1Events* me, IEcoUnknown* source,
    uint32_t count, const double_t* weights) {
    if (!me || !source || !count || !weights) {
        return ERR_ECO_POINTER;
    }
    ++((CountingSink*)me)->calls;
    return ERR_ECO_SUCCESS;
}

static int16_t ECOCALLMETHOD SinkStep(IEcoLab1Events* me, IEcoUnknown* source,
    uint32_t step, uint32_t count, const double_t* weights) {
    (void)step;
    return SinkStarted(me, source, count, weights);
}

static IEcoLab1EventsVTbl g_countingSink = {
    SinkQuery, SinkAdd, SinkRelease, SinkStarted, SinkStep
};

#define REQUIRE(condition, number) \
    do { if (!(condition)) { status = (number); goto Cleanup; } } while (0)

/* Only this internal fixture substitutes the allocator and seeds the cookie boundary. */
int16_t Lab3CheckFailures(IEcoUnknown* system) {
    IEcoComponentFactory* factory = GetIEcoComponentFactoryPtr_72A5C4F19CE74A6B8F1EEE6C9907DB59;
    IEcoLab1* lab = 0;
    CEcoLab1_9907DB59* owner;
    IEcoConnectionPointContainer* container = 0;
    IEcoConnectionPoint* cp = 0;
    IEcoEnumConnectionPoints* points = 0;
    IEcoEnumConnectionPoints* pointsClone = 0;
    IEcoEnumConnections* subs = 0;
    IEcoEnumConnections* subsClone = 0;
    CountingSink sink = { &g_countingSink, 1, 0 };
    FaultMemory mem = { &g_faultMemory, 0, 1, 0, 0 };
    uint32_t fault, cookie, lastCookie = 0;
    double_t weight = 3;
    int16_t status, result;

    status = factory->pVTbl->Alloc(factory, system, 0, &IID_IEcoLab1, (voidptr_t*)&lab);
    if (status || !lab) {
        return status ? status : ERR_ECO_UNEXPECTED;
    }
    owner = (CEcoLab1_9907DB59*)lab;
    mem.real = owner->m_pIMem;
    owner->m_pIMem = (IEcoMemoryAllocator1*)&mem;
    result = lab->pVTbl->QueryInterface(lab, &IID_IEcoConnectionPointContainer, (voidptr_t*)&container);
    REQUIRE(!result && container, 151);
    result = container->pVTbl->FindConnectionPoint(container, &IID_IEcoLab1Events, &cp);
    REQUIRE(!result && cp, 152);

    mem.untilFailure = 1;
    result = EcoEventsFire(owner, 0, 1, &weight);
    REQUIRE(!result && mem.untilFailure == 1 && !mem.live && !sink.calls, 168);

    owner->m_events.lastCookie = (uint32_t)-2;
    mem.untilFailure = 1;
    cookie = 9;
    result = cp->pVTbl->Advise(cp, (IEcoUnknown*)&sink, &cookie);
    REQUIRE(result == ERR_ECO_OUTOFMEMORY && !cookie && sink.refs == 1 && !mem.live, 153);
    result = cp->pVTbl->Advise(cp, (IEcoUnknown*)&sink, &lastCookie);
    REQUIRE(!result && lastCookie == (uint32_t)-1 && sink.refs == 2, 154);
    result = cp->pVTbl->Advise(cp, (IEcoUnknown*)&sink, &cookie);
    REQUIRE(result == ERR_ECOLAB1_COOKIE_EXHAUSTED && !cookie && sink.refs == 2, 155);

    /* First allocation creates the immutable snapshot, second its independent cursor. */
    for (fault = 1; fault <= 2; ++fault) {
        mem.untilFailure = fault;
        result = cp->pVTbl->EnumConnections(cp, &subs);
        REQUIRE(result == ERR_ECO_OUTOFMEMORY && !subs && mem.live == 1 && sink.refs == 2, 156);
        mem.untilFailure = fault;
        result = container->pVTbl->EnumConnectionPoints(container, &points);
        REQUIRE(result == ERR_ECO_OUTOFMEMORY && !points && mem.live == 1, 157);
        mem.untilFailure = fault;
        result = EcoEventsFire(owner, 0, 1, &weight);
        REQUIRE(result == ERR_ECO_OUTOFMEMORY && !sink.calls && mem.live == 1 && sink.refs == 2, 158);
    }
    result = cp->pVTbl->EnumConnections(cp, &subs);
    REQUIRE(!result && subs, 159);
    mem.untilFailure = 1;
    result = subs->pVTbl->Clone(subs, &subsClone);
    REQUIRE(result == ERR_ECO_OUTOFMEMORY && !subsClone, 160);
    subs->pVTbl->Release(subs);
    subs = 0;
    result = container->pVTbl->EnumConnectionPoints(container, &points);
    REQUIRE(!result && points, 161);
    mem.untilFailure = 1;
    result = points->pVTbl->Clone(points, &pointsClone);
    REQUIRE(result == ERR_ECO_OUTOFMEMORY && !pointsClone, 162);
    points->pVTbl->Release(points);
    points = 0;
    result = EcoEventsFire(owner, 0, 1, &weight);
    REQUIRE(!result && sink.calls == 1 && sink.refs == 2 && mem.live == 1, 163);
    result = cp->pVTbl->Unadvise(cp, lastCookie);
    REQUIRE(!result, 164);
    lastCookie = 0;
    result = cp->pVTbl->Advise(cp, (IEcoUnknown*)&sink, &cookie);
    REQUIRE(result == ERR_ECOLAB1_COOKIE_EXHAUSTED && !cookie && sink.refs == 1, 165);

Cleanup:
    if (pointsClone) {
        pointsClone->pVTbl->Release(pointsClone);
    }
    if (subsClone) {
        subsClone->pVTbl->Release(subsClone);
    }
    if (points) {
        points->pVTbl->Release(points);
    }
    if (subs) {
        subs->pVTbl->Release(subs);
    }
    if (lastCookie && cp) {
        cp->pVTbl->Unadvise(cp, lastCookie);
    }
    if (cp) {
        cp->pVTbl->Release(cp);
    }
    if (container) {
        container->pVTbl->Release(container);
    }
    if (mem.live || mem.refs != 1 || sink.refs != 1) {
        status = 166;
    }
    owner->m_pIMem = mem.real;
    if (lab->pVTbl->Release(lab) != 0) {
        status = 167;
    }
    return status;
}
