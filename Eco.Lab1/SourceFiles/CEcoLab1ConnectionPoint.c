/*
 * <character encoding>UTF-8 with signature</character encoding>
 * <summary>Gradient descent connection point and snapshot enumerators</summary>
 * <description>Ordered subscriptions with strong references and independent enumeration cursors.</description>
 * <author>Eco.Lab1 contributors</author>
 * <reference>add-lab3-optimization-events</reference>
 */
#include "CEcoLab1.h"
#include "ErrEcoLab1.h"
#include <stddef.h>

typedef CEcoLab1_9907DB59 Publisher;

static Publisher* containerOwner(IEcoConnectionPointContainer* me) {
    return (Publisher*)((byte_t*)me - offsetof(Publisher, m_events.container));
}

static Publisher* pointOwner(IEcoConnectionPoint* me) {
    return (Publisher*)((byte_t*)me - offsetof(Publisher, m_events.point));
}

static int16_t ECOCALLMETHOD containerQuery(IEcoConnectionPointContainer* me,
    const UGUID* iid, voidptr_t* out) {
    IEcoLab1* owner = me ? (IEcoLab1*)containerOwner(me) : 0;
    if (!owner) {
        if (out) {
            *out = 0;
        }
        return ERR_ECO_POINTER;
    }
    return owner->pVTbl->QueryInterface(owner, iid, out);
}

static int16_t ECOCALLMETHOD pointQuery(IEcoConnectionPoint* me,
    const UGUID* iid, voidptr_t* out) {
    if (out) {
        *out = 0;
    }
    if (!me || !iid || !out) {
        return ERR_ECO_POINTER;
    }
    if (!IsEqualUGUID(iid, &IID_IEcoConnectionPoint) &&
        !IsEqualUGUID(iid, &IID_IEcoUnknown)) {
        return ERR_ECO_NOINTERFACE;
    }
    me->pVTbl->AddRef(me);
    *out = me;
    return ERR_ECO_SUCCESS;
}

static int16_t ECOCALLMETHOD getIID(IEcoConnectionPoint* me, UGUID* out) {
    if (!me || !out) {
        return ERR_ECO_POINTER;
    }
    *out = IID_IEcoLab1Events;
    return ERR_ECO_SUCCESS;
}

static int16_t ECOCALLMETHOD getContainer(IEcoConnectionPoint* me,
    IEcoConnectionPointContainer** out) {
    IEcoLab1* owner;
    voidptr_t result = 0;
    int16_t status;
    if (out) {
        *out = 0;
    }
    if (!me || !out) {
        return ERR_ECO_POINTER;
    }
    owner = (IEcoLab1*)pointOwner(me);
    status = owner->pVTbl->QueryInterface(owner, &IID_IEcoConnectionPointContainer, &result);
    *out = result;
    return status;
}

static int16_t ECOCALLMETHOD findPoint(IEcoConnectionPointContainer* me,
    const UGUID* iid, IEcoConnectionPoint** out) {
    if (out) {
        *out = 0;
    }
    if (!me || !iid || !out) {
        return ERR_ECO_POINTER;
    }
    if (!IsEqualUGUID(iid, &IID_IEcoLab1Events)) {
        return ERR_ECO_NOINTERFACE;
    }
    *out = &containerOwner(me)->m_events.point;
    (*out)->pVTbl->AddRef(*out);
    return ERR_ECO_SUCCESS;
}

static int16_t ECOCALLMETHOD advise(IEcoConnectionPoint* me, IEcoUnknown* unk,
    uint32_t* cookie) {
    Publisher* owner;
    IEcoLab1Events* sink;
    voidptr_t result = 0;
    Subscription* sub;
    Subscription** tail;
    int16_t status;
    if (cookie) {
        *cookie = 0;
    }
    if (!me || !unk || !cookie) {
        return ERR_ECO_POINTER;
    }
    owner = pointOwner(me);
    status = unk->pVTbl->QueryInterface(unk, &IID_IEcoLab1Events, &result);
    sink = result;
    if (status) {
        return status;
    }
    if (!sink) {
        return ERR_ECO_UNEXPECTED;
    }
    if (owner->m_events.lastCookie == (uint32_t)-1) {
        sink->pVTbl->Release(sink);
        return ERR_ECOLAB1_COOKIE_EXHAUSTED;
    }
    sub = owner->m_pIMem->pVTbl->Alloc(owner->m_pIMem, sizeof(*sub));
    if (!sub) {
        sink->pVTbl->Release(sink);
        return ERR_ECO_OUTOFMEMORY;
    }
    sub->next = 0;
    sub->cookie = ++owner->m_events.lastCookie;
    sub->sink = sink;
    tail = &owner->m_events.first;
    while (*tail) {
        tail = &(*tail)->next;
    }
    *tail = sub;
    *cookie = sub->cookie;
    return ERR_ECO_SUCCESS;
}

static void removeSubscription(Publisher* owner, Subscription** link) {
    Subscription* sub = *link;
    IEcoLab1Events* sink = sub->sink;
    *link = sub->next;
    owner->m_pIMem->pVTbl->Free(owner->m_pIMem, sub);
    sink->pVTbl->Release(sink);
}

static int16_t ECOCALLMETHOD unadvise(IEcoConnectionPoint* me, uint32_t cookie) {
    Publisher* owner;
    Subscription** link;
    if (!me) {
        return ERR_ECO_POINTER;
    }
    owner = pointOwner(me);
    for (link = &owner->m_events.first; *link; link = &(*link)->next) {
        if ((*link)->cookie == cookie) {
            removeSubscription(owner, link);
            return ERR_ECO_SUCCESS;
        }
    }
    return ERR_ECO_INVALIDARG;
}

void EcoEventsClear(Publisher* owner) {
    while (owner->m_events.first) {
        removeSubscription(owner, &owner->m_events.first);
    }
}

typedef struct Snapshot {
    uint32_t refs;
    uint32_t count;
    IEcoConnectionPoint* point;
    EcoConnectionData* items;
} Snapshot;

/* Clones share the immutable snapshot, but advance their own cursor. */
typedef struct Cursor {
    union {
        IEcoEnumConnections connections;
        IEcoEnumConnectionPoints points;
    } table;
    IEcoMemoryAllocator1* mem;
    Snapshot* snapshot;
    uint32_t refs;
    uint32_t index;
} Cursor;

static IEcoEnumConnectionsVTbl connectionsTable;
static IEcoEnumConnectionPointsVTbl pointsTable;

static int16_t newCursor(IEcoMemoryAllocator1* mem, Snapshot* snapshot,
    uint32_t index, Cursor** out) {
    Cursor* cursor = mem->pVTbl->Alloc(mem, sizeof(*cursor));
    if (!cursor) {
        return ERR_ECO_OUTOFMEMORY;
    }
    if (snapshot->point) {
        cursor->table.points.pVTbl = &pointsTable;
    }
    else {
        cursor->table.connections.pVTbl = &connectionsTable;
    }
    cursor->index = index;
    cursor->refs = 1;
    cursor->snapshot = snapshot;
    ++snapshot->refs;
    cursor->mem = mem;
    mem->pVTbl->AddRef(mem);
    *out = cursor;
    return ERR_ECO_SUCCESS;
}

static void freeSnapshot(IEcoMemoryAllocator1* mem, Snapshot* snap) {
    uint32_t i;
    if (snap->point) {
        snap->point->pVTbl->Release(snap->point);
    }
    else {
        for (i = 0; i < snap->count; ++i) {
            IEcoUnknown* sink = snap->items[i].pUnk;
            sink->pVTbl->Release(sink);
        }
    }
    mem->pVTbl->Free(mem, snap);
}

/* Capture references before any event delivery can change the live subscription list. */
static int16_t makeEnum(Publisher* owner, IEcoConnectionPoint* point, Cursor** out) {
    Subscription* sub;
    uint32_t count = 0;
    uint32_t bytes;
    Snapshot* snap;
    int16_t status = ERR_ECO_SUCCESS;
    IEcoMemoryAllocator1* mem = owner->m_pIMem;
    if (!point) {
        for (sub = owner->m_events.first; sub; sub = sub->next) {
            ++count;
        }
    }
    if (count > ((uint32_t)-1 - sizeof(Snapshot)) / sizeof(EcoConnectionData)) {
        return ERR_ECO_OUTOFMEMORY;
    }
    bytes = sizeof(Snapshot) + count * sizeof(EcoConnectionData);
    snap = mem->pVTbl->Alloc(mem, bytes);
    if (!snap) {
        return ERR_ECO_OUTOFMEMORY;
    }
    /* The allocator returns one aligned block for the header and its entries. */
    snap->items = (EcoConnectionData*)(snap + 1);
    snap->refs = 0;
    snap->count = 0;
    snap->point = point;
    if (point) {
        point->pVTbl->AddRef(point);
        snap->count = 1;
    }
    else {
        for (sub = owner->m_events.first; sub; sub = sub->next) {
            EcoConnectionData* item = &snap->items[snap->count];
            voidptr_t result = 0;
            status = sub->sink->pVTbl->QueryInterface(sub->sink, &IID_IEcoUnknown, &result);
            if (status || !result) {
                freeSnapshot(mem, snap);
                return status ? status : ERR_ECO_UNEXPECTED;
            }
            item->cCookie = sub->cookie;
            item->pUnk = result;
            ++snap->count;
        }
    }
    status = newCursor(mem, snap, 0, out);
    if (status) {
        freeSnapshot(mem, snap);
    }
    return status;
}

static int16_t ECOCALLMETHOD enumConnections(IEcoConnectionPoint* me,
    IEcoEnumConnections** out) {
    Cursor* cursor = 0;
    int16_t status;
    if (out) {
        *out = 0;
    }
    if (!me || !out) {
        return ERR_ECO_POINTER;
    }
    status = makeEnum(pointOwner(me), 0, &cursor);
    *out = (IEcoEnumConnections*)cursor;
    return status;
}

static int16_t ECOCALLMETHOD enumPoints(IEcoConnectionPointContainer* me,
    IEcoEnumConnectionPoints** out) {
    Cursor* cursor = 0;
    Publisher* owner;
    int16_t status;
    if (out) {
        *out = 0;
    }
    if (!me || !out) {
        return ERR_ECO_POINTER;
    }
    owner = containerOwner(me);
    status = makeEnum(owner, &owner->m_events.point, &cursor);
    *out = (IEcoEnumConnectionPoints*)cursor;
    return status;
}

static uint32_t releaseCursor(Cursor* cursor) {
    IEcoMemoryAllocator1* mem = cursor->mem;
    uint32_t refs = --cursor->refs;
    if (!refs) {
        if (--cursor->snapshot->refs == 0) {
            freeSnapshot(mem, cursor->snapshot);
        }
        mem->pVTbl->Free(mem, cursor);
        mem->pVTbl->Release(mem);
    }
    return refs;
}

static int16_t ECOCALLMETHOD nextConnections(IEcoEnumConnections* me, uint32_t n,
    EcoConnectionData* out, uint32_t* fetched) {
    Cursor* cursor = (Cursor*)me;
    uint32_t i;
    /* Keep unused ABI outputs clear without an implicit libc memset. */
    volatile EcoConnectionData* slots = out;
    if (fetched) {
        *fetched = 0;
    }
    if (!me || (n && !out) || (n > 1 && !fetched)) {
        return ERR_ECO_POINTER;
    }
    for (i = 0; i < n && i < cursor->snapshot->count - cursor->index; ++i) {
        EcoConnectionData* item = &cursor->snapshot->items[cursor->index + i];
        item->pUnk->pVTbl->AddRef(item->pUnk);
        out[i].pUnk = item->pUnk;
        out[i].cCookie = item->cCookie;
    }
    cursor->index += i;
    if (fetched) {
        *fetched = i;
    }
    if (i == n) {
        return ERR_ECO_SUCCESS;
    }
    for (; i < n; ++i) {
        slots[i].pUnk = 0;
        slots[i].cCookie = 0;
    }
    return ECO_LAB1_ENUM_PARTIAL;
}

static int16_t ECOCALLMETHOD nextPoints(IEcoEnumConnectionPoints* me, uint32_t n,
    IEcoConnectionPoint** out, uint32_t* fetched) {
    Cursor* cursor = (Cursor*)me;
    uint32_t i;
    IEcoConnectionPoint* volatile* slots = out;
    if (fetched) {
        *fetched = 0;
    }
    if (!me || (n && !out) || (n > 1 && !fetched)) {
        return ERR_ECO_POINTER;
    }
    for (i = 0; i < n; ++i) {
        slots[i] = 0;
    }
    if (n && !cursor->index) {
        *out = cursor->snapshot->point;
        (*out)->pVTbl->AddRef(*out);
        ++cursor->index;
        if (fetched) {
            *fetched = 1;
        }
        --n;
    }
    return n ? ECO_LAB1_ENUM_PARTIAL : ERR_ECO_SUCCESS;
}

static uint32_t ECOCALLMETHOD containerAddRef(IEcoConnectionPointContainer* me) {
    IEcoLab1* owner = me ? (IEcoLab1*)containerOwner(me) : 0;
    return owner ? owner->pVTbl->AddRef(owner) : 0;
}

static uint32_t ECOCALLMETHOD containerRelease(IEcoConnectionPointContainer* me) {
    IEcoLab1* owner = me ? (IEcoLab1*)containerOwner(me) : 0;
    return owner ? owner->pVTbl->Release(owner) : 0;
}

static uint32_t ECOCALLMETHOD pointAddRef(IEcoConnectionPoint* me) {
    IEcoLab1* owner = me ? (IEcoLab1*)pointOwner(me) : 0;
    return owner ? owner->pVTbl->AddRef(owner) : 0;
}

static uint32_t ECOCALLMETHOD pointRelease(IEcoConnectionPoint* me) {
    IEcoLab1* owner = me ? (IEcoLab1*)pointOwner(me) : 0;
    return owner ? owner->pVTbl->Release(owner) : 0;
}

static int16_t ECOCALLMETHOD queryPoints(IEcoEnumConnectionPoints* me,
    const UGUID* iid, voidptr_t* out) {
    if (out) {
        *out = 0;
    }
    if (!me || !iid || !out) {
        return ERR_ECO_POINTER;
    }
    if (!IsEqualUGUID(iid, &IID_IEcoUnknown) && !IsEqualUGUID(iid, &IID_IEcoEnumConnectionPoints)) {
        return ERR_ECO_NOINTERFACE;
    }
    *out = me;
    me->pVTbl->AddRef(me);
    return ERR_ECO_SUCCESS;
}

static uint32_t ECOCALLMETHOD addPoints(IEcoEnumConnectionPoints* me) {
    return me ? ++((Cursor*)me)->refs : 0;
}

static uint32_t ECOCALLMETHOD releasePoints(IEcoEnumConnectionPoints* me) {
    return me ? releaseCursor((Cursor*)me) : 0;
}

static int16_t ECOCALLMETHOD skipPoints(IEcoEnumConnectionPoints* me, uint32_t n) {
    Cursor* cursor = (Cursor*)me;
    if (!me) {
        return ERR_ECO_POINTER;
    }
    if (n > cursor->snapshot->count - cursor->index) {
        cursor->index = cursor->snapshot->count;
        return ECO_LAB1_ENUM_PARTIAL;
    }
    cursor->index += n;
    return ERR_ECO_SUCCESS;
}

static int16_t ECOCALLMETHOD resetPoints(IEcoEnumConnectionPoints* me) {
    if (!me) {
        return ERR_ECO_POINTER;
    }
    ((Cursor*)me)->index = 0;
    return ERR_ECO_SUCCESS;
}

static int16_t ECOCALLMETHOD clonePoints(IEcoEnumConnectionPoints* me,
    IEcoEnumConnectionPoints** out) {
    Cursor* cursor = (Cursor*)me;
    Cursor* copy = 0;
    int16_t status;
    if (out) {
        *out = 0;
    }
    if (!me || !out) {
        return ERR_ECO_POINTER;
    }
    status = newCursor(cursor->mem, cursor->snapshot, cursor->index, &copy);
    *out = (IEcoEnumConnectionPoints*)copy;
    return status;
}

static IEcoEnumConnectionPointsVTbl pointsTable = {
    queryPoints, addPoints, releasePoints, nextPoints, skipPoints, resetPoints, clonePoints
};

static int16_t ECOCALLMETHOD queryConnections(IEcoEnumConnections* me,
    const UGUID* iid, voidptr_t* out) {
    if (out) {
        *out = 0;
    }
    if (!me || !iid || !out) {
        return ERR_ECO_POINTER;
    }
    if (!IsEqualUGUID(iid, &IID_IEcoUnknown) && !IsEqualUGUID(iid, &IID_IEcoEnumConnections)) {
        return ERR_ECO_NOINTERFACE;
    }
    *out = me;
    me->pVTbl->AddRef(me);
    return ERR_ECO_SUCCESS;
}

static uint32_t ECOCALLMETHOD addConnections(IEcoEnumConnections* me) {
    return me ? ++((Cursor*)me)->refs : 0;
}

static uint32_t ECOCALLMETHOD releaseConnections(IEcoEnumConnections* me) {
    return me ? releaseCursor((Cursor*)me) : 0;
}

static int16_t ECOCALLMETHOD skipConnections(IEcoEnumConnections* me, uint32_t n) {
    Cursor* cursor = (Cursor*)me;
    if (!me) {
        return ERR_ECO_POINTER;
    }
    if (n > cursor->snapshot->count - cursor->index) {
        cursor->index = cursor->snapshot->count;
        return ECO_LAB1_ENUM_PARTIAL;
    }
    cursor->index += n;
    return ERR_ECO_SUCCESS;
}

static int16_t ECOCALLMETHOD resetConnections(IEcoEnumConnections* me) {
    if (!me) {
        return ERR_ECO_POINTER;
    }
    ((Cursor*)me)->index = 0;
    return ERR_ECO_SUCCESS;
}

static int16_t ECOCALLMETHOD cloneConnections(IEcoEnumConnections* me,
    IEcoEnumConnections** out) {
    Cursor* cursor = (Cursor*)me;
    Cursor* copy = 0;
    int16_t status;
    if (out) {
        *out = 0;
    }
    if (!me || !out) {
        return ERR_ECO_POINTER;
    }
    status = newCursor(cursor->mem, cursor->snapshot, cursor->index, &copy);
    *out = (IEcoEnumConnections*)copy;
    return status;
}

static IEcoEnumConnectionsVTbl connectionsTable = {
    queryConnections, addConnections, releaseConnections, nextConnections,
    skipConnections, resetConnections, cloneConnections
};

static IEcoConnectionPointContainerVTbl containerTable = {
    containerQuery, containerAddRef, containerRelease, enumPoints, findPoint
};
static IEcoConnectionPointVTbl pointTable = {
    pointQuery, pointAddRef, pointRelease, getIID, getContainer, advise, unadvise, enumConnections
};

void EcoEventsInit(Publisher* owner) {
    owner->m_events.container.pVTbl = &containerTable;
    owner->m_events.point.pVTbl = &pointTable;
    owner->m_events.first = 0;
    owner->m_events.lastCookie = 0;
}

int16_t EcoEventsFire(Publisher* owner, uint32_t step, uint32_t count,
    const double_t* weights) {
    IEcoEnumConnections* subscribers = 0;
    EcoConnectionData data;
    IEcoLab1Events* sink;
    voidptr_t result;
    int16_t status;
    if (!owner->m_events.first) {
        return ERR_ECO_SUCCESS;
    }
    status = enumConnections(&owner->m_events.point, &subscribers);
    if (status) {
        return status;
    }
    for (;;) {
        status = subscribers->pVTbl->Next(subscribers, 1, &data, 0);
        if (status == ECO_LAB1_ENUM_PARTIAL) {
            status = ERR_ECO_SUCCESS;
            break;
        }
        if (status) {
            break;
        }
        result = 0;
        status = data.pUnk->pVTbl->QueryInterface(data.pUnk, &IID_IEcoLab1Events, &result);
        sink = result;
        data.pUnk->pVTbl->Release(data.pUnk);
        if (status || !sink) {
            status = status ? status : ERR_ECO_UNEXPECTED;
            break;
        }
        if (step == 0) {
            status = sink->pVTbl->OnOptimizationStarted(sink, (IEcoUnknown*)owner,
                count, weights);
        }
        else {
            status = sink->pVTbl->OnIterationCompleted(sink, (IEcoUnknown*)owner,
                step, count, weights);
        }
        sink->pVTbl->Release(sink);
        if (status) {
            break;
        }
    }
    subscribers->pVTbl->Release(subscribers);
    return status;
}
