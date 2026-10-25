/* Fault injection for factory cleanup and unpublished results. */
#include "IEcoSystem1.h"
#include "IEcoInterfaceBus1.h"
#include "IEcoMemoryAllocator1.h"
#include "IdEcoMemoryManager1.h"
#include "IEcoCalculatorX.h"
#include "IEcoCalculatorY.h"
#include "IdEcoCalculators.h"
#include "IEcoLab1.h"
#include "IdEcoLab1.h"
#include "IEcoLab2.h"
#include "IdEcoLab2.h"

typedef struct FailureSystem {
    IEcoSystem1VTbl* pVTbl;
    uint32_t refs;
    uint32_t denyBus;
} FailureSystem;
typedef struct FailureBus {
    IEcoInterfaceBus1VTbl* pVTbl;
    uint32_t refs;
    uint32_t denyMemory;
} FailureBus;
typedef struct FailureMemory {
    IEcoMemoryAllocator1VTbl* pVTbl;
    uint32_t refs;
} FailureMemory;

static FailureBus g_bus;
static FailureMemory g_memory;

static uint32_t ECOCALLMETHOD SystemAdd(IEcoSystem1* me) {
    return ++((FailureSystem*)me)->refs;
}
static uint32_t ECOCALLMETHOD SystemRelease(IEcoSystem1* me) {
    return --((FailureSystem*)me)->refs;
}
static int16_t ECOCALLMETHOD SystemQuery(IEcoSystem1* me,
    const UGUID* iid, voidptr_t* out) {
    if (out != 0) *out = 0;
    if (me == 0 || iid == 0 || out == 0) return ERR_ECO_POINTER;
    if (IsEqualUGUID(iid, &GID_IEcoSystem) ||
        IsEqualUGUID(iid, &IID_IEcoUnknown)) {
        *out = me;
        SystemAdd(me);
        return ERR_ECO_SUCCESS;
    }
    if (IsEqualUGUID(iid, &IID_IEcoInterfaceBus1) &&
        !((FailureSystem*)me)->denyBus) {
        *out = &g_bus;
        ++g_bus.refs;
        return ERR_ECO_SUCCESS;
    }
    return ERR_ECO_NOINTERFACE;
}
static uint32_t ECOCALLMETHOD BusAdd(IEcoInterfaceBus1* me) {
    return ++((FailureBus*)me)->refs;
}
static uint32_t ECOCALLMETHOD BusRelease(IEcoInterfaceBus1* me) {
    return --((FailureBus*)me)->refs;
}
static int16_t ECOCALLMETHOD BusQuery(IEcoInterfaceBus1* me,
    const UGUID* iid, voidptr_t* out) {
    if (out != 0) *out = 0;
    if (me == 0 || iid == 0 || out == 0) return ERR_ECO_POINTER;
    return ERR_ECO_NOINTERFACE;
}
static int16_t ECOCALLMETHOD BusComponent(IEcoInterfaceBus1* me,
    const UGUID* cid, IEcoUnknown* outer, const UGUID* iid, voidptr_t* out) {
    (void)outer;
    if (out != 0) *out = 0;
    if (me == 0 || cid == 0 || iid == 0 || out == 0) return ERR_ECO_POINTER;
    if (!((FailureBus*)me)->denyMemory &&
        IsEqualUGUID(cid, &CID_EcoMemoryManager1) &&
        IsEqualUGUID(iid, &IID_IEcoMemoryAllocator1)) {
        *out = &g_memory;
        ++g_memory.refs;
        return ERR_ECO_SUCCESS;
    }
    return ERR_ECO_COMPONENT_NOTFOUND;
}
static uint32_t ECOCALLMETHOD MemoryAdd(IEcoMemoryAllocator1* me) {
    return ++((FailureMemory*)me)->refs;
}
static uint32_t ECOCALLMETHOD MemoryRelease(IEcoMemoryAllocator1* me) {
    return --((FailureMemory*)me)->refs;
}
static voidptr_t ECOCALLMETHOD MemoryAlloc(IEcoMemoryAllocator1* me,
    uint32_t size) {
    (void)me;
    (void)size;
    return 0;
}

static IEcoSystem1VTbl g_systemVTbl = {
    SystemQuery, SystemAdd, SystemRelease, 0, 0
};
static IEcoInterfaceBus1VTbl g_busVTbl = {
    BusQuery, BusAdd, BusRelease, 0, 0, 0, 0, BusComponent
};
static IEcoMemoryAllocator1VTbl g_memoryVTbl = {
    0, MemoryAdd, MemoryRelease, MemoryAlloc, 0, 0, 0, 0, 0, 0
};

static int16_t CheckFactory(IEcoComponentFactory* factory,
    IEcoUnknown* system, const UGUID* iid, int16_t expected) {
    voidptr_t out = system;
    int16_t result = factory->pVTbl->Alloc(factory, system, 0, iid, &out);
    return result == expected && out == 0 ? ERR_ECO_SUCCESS : 301;
}

int16_t Lab2CheckFailurePaths(IEcoUnknown* realSystem) {
    FailureSystem system;
    IEcoComponentFactory* factories[7];
    const UGUID* iids[7];
    uint32_t i;
    int16_t result;
    system.pVTbl = &g_systemVTbl;
    system.refs = 1;
    system.denyBus = 0;
    g_bus.pVTbl = &g_busVTbl;
    g_bus.refs = 1;
    g_bus.denyMemory = 0;
    g_memory.pVTbl = &g_memoryVTbl;
    g_memory.refs = 1;
    factories[0] = GetIEcoComponentFactoryPtr_C209FA4D8F9F4EEC8E64402D524A7269;
    factories[1] = GetIEcoComponentFactoryPtr_608CE31B7B5348E19B53A4F48E4C142D;
    factories[2] = GetIEcoComponentFactoryPtr_D995D3079C0C4080BD3E8261BE5CD1FB;
    factories[3] = GetIEcoComponentFactoryPtr_000F84EDD5364A7B84E3FA96608FC2DA;
    factories[4] = GetIEcoComponentFactoryPtr_1D0111DEF39F43B5AC5DF26631C3F5E5;
    factories[5] = GetIEcoComponentFactoryPtr_72A5C4F19CE74A6B8F1EEE6C9907DB59;
    factories[6] = GetIEcoComponentFactoryPtr_2BB68F6177A740D7AB398FC81A61B89E;
    iids[0] = &IID_IEcoCalculatorX;
    iids[1] = &IID_IEcoCalculatorX;
    iids[2] = &IID_IEcoCalculatorX;
    iids[3] = &IID_IEcoCalculatorY;
    iids[4] = &IID_IEcoCalculatorY;
    iids[5] = &IID_IEcoLab1;
    iids[6] = &IID_IEcoLab2;
    for (i = 0; i < 7; ++i) {
        result = CheckFactory(factories[i], (IEcoUnknown*)&system,
            iids[i], ERR_ECO_OUTOFMEMORY);
        if (result != ERR_ECO_SUCCESS || system.refs != 1 ||
            g_bus.refs != 1 || g_memory.refs != 1) return 302;
    }
    g_bus.denyMemory = 1;
    for (i = 0; i < 7; ++i) {
        result = CheckFactory(factories[i], (IEcoUnknown*)&system,
            iids[i], ERR_ECO_COMPONENT_NOTFOUND);
        if (result != ERR_ECO_SUCCESS || system.refs != 1 ||
            g_bus.refs != 1 || g_memory.refs != 1) return 303;
    }
    system.denyBus = 1;
    for (i = 0; i < 7; ++i) {
        result = CheckFactory(factories[i], (IEcoUnknown*)&system,
            iids[i], ERR_ECO_NOINTERFACE);
        if (result != ERR_ECO_SUCCESS || system.refs != 1 ||
            g_bus.refs != 1 || g_memory.refs != 1) return 304;
    }
    result = CheckFactory(factories[2], realSystem,
        &IID_IEcoCalculatorX, ERR_ECO_COMPONENT_NOTFOUND);
    if (result != ERR_ECO_SUCCESS) return 305;
    result = CheckFactory(factories[4], realSystem,
        &IID_IEcoCalculatorY, ERR_ECO_COMPONENT_NOTFOUND);
    if (result != ERR_ECO_SUCCESS) return 306;
    result = CheckFactory(factories[3], realSystem,
        &IID_IEcoCalculatorY, ERR_ECO_COMPONENT_NOTFOUND);
    if (result != ERR_ECO_SUCCESS) return 307;
    result = CheckFactory(factories[5], realSystem,
        &IID_IEcoLab1, ERR_ECO_COMPONENT_NOTFOUND);
    if (result != ERR_ECO_SUCCESS) return 308;
    result = CheckFactory(factories[6], realSystem,
        &IID_IEcoLab2, ERR_ECO_COMPONENT_NOTFOUND);
    if (result != ERR_ECO_SUCCESS) return 309;
    return ERR_ECO_SUCCESS;
}
