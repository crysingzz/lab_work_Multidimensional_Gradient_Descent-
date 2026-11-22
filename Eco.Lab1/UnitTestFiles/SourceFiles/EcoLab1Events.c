/*
 * <character encoding>UTF-8 with signature</character encoding>
 * <summary>EcoLab1Events UnitTest</summary>
 * <description>Observe two publishers through four independent subscriptions.</description>
 * <reference>add-lab3-optimization-events</reference>
 * <author>Eco.Lab1 contributors</author>
 */
#include "IEcoSystem1.h"
#include "IEcoInterfaceBus1.h"
#include "IdEcoMemoryManager1.h"
#include "IdEcoFileSystemManagement1.h"
#include "IdEcoLab1.h"
#include "IEcoArtificialIntelligence.h"
#include "IEcoOptimizationTrace.h"
#include "IEcoLab1Events.h"
#include "IEcoConnectionPointContainer.h"
#include "IEcoEnumConnections.h"
#include "ErrEcoLab1.h"
#include "../HeaderFiles/EcoDemoText.h"

int16_t Lab3CheckFailures(IEcoUnknown* system);

#define REQUIRE(expr, code) do { if (!(expr)) { status = (code); goto cleanup; } } while (0)
#define DROP(p) do { if ((p) != 0) { (p)->pVTbl->Release(p); (p) = 0; } } while (0)
#define QI(p,iid,out) ((p)->pVTbl->QueryInterface((p), &(iid), (voidptr_t*)(out)))

typedef struct Publisher {
    IEcoArtificialIntelligence* ai;
    IEcoOptimizationTrace* trace;
    IEcoUnknown* identity;
    IEcoConnectionPoint* point;
    IEcoVector* initial;
    double_t start[2];
    double_t target[2];
    double_t rate;
    uint32_t lossCalls;
    int16_t lossError;
    uint32_t observerCalls;
    int16_t observerError;
    uint32_t lastEvent;
} Publisher;

typedef struct Observation {
    uint32_t publisher;
    uint32_t sink;
    uint32_t step;
    double_t weights[2];
} Observation;

typedef struct Demo {
    Publisher publishers[2];
    IEcoLab1Events* sinks[2];
    uint32_t cookies[2][2];
    uint32_t destroyed;
    Observation log[32];
    uint32_t entries;
} Demo;

typedef enum SinkAction {
    Pass, FailStart, FailStep, ReplaceOther, AddOther, RemoveSelf, Nested, DropSource
} SinkAction;

typedef struct ClientSink {
    IEcoLab1Events iface;
    uint32_t refs;
    IEcoMemoryAllocator1* memory;
    Demo* demo;
    uint32_t id;
    SinkAction action;
} ClientSink;

static int16_t ECOCALLMETHOD Loss(const double_t* w, uint32_t count,
    voidptr_t ctx, double_t* value) {
    Publisher* p = (Publisher*)ctx;
    double_t x, y;
    if (count != 2 || !w || !p || !value) {
        return ERR_ECO_POINTER;
    }
    ++p->lossCalls;
    x = w[0] - p->target[0];
    y = w[1] - p->target[1];
    *value = x*x + y*y;
    return p->lossError;
}

static bool_t Near(double_t a, double_t b) {
    double_t delta = a - b;
    if (delta < 0) {
        delta = -delta;
    }
    return delta <= 1e-8 + 1e-8 * (b < 0 ? -b : b);
}

static double_t Expected(Publisher* p, uint32_t step, uint32_t i) {
    double_t d = p->start[i] - p->target[i];
    while (step--) {
        d *= 1.0 - 2.0 * p->rate;
    }
    return p->target[i] + d;
}

static int16_t ECOCALLMETHOD Observer(const double_t* w, uint32_t n,
    uint32_t step, voidptr_t context) {
    Publisher* p = (Publisher*)context;
    if (!w || n != 2 || step != p->observerCalls++ || p->lastEvent != step ||
        !Near(w[0], Expected(p, step, 0)) || !Near(w[1], Expected(p, step, 1))) {
        return 74;
    }
    return p->observerError;
}

static int16_t Run(Publisher* p, uint32_t limit, double_t tolerance,
    bool_t observed, int16_t expectedStatus, uint32_t expectedUpdates) {
    IEcoVector* out = 0;
    uint32_t updates = 99, i;
    bool_t converged = 1;
    double_t loss = -1.0, w, d, wantLoss = 0.0;
    int16_t rc, status = 0;
    if (observed) {
        rc = p->trace->pVTbl->OptimizeObserved(p->trace,p->initial,Loss,p,p->rate,
            limit,1e-5,tolerance,Observer,p,&out,&updates,&converged,&loss);
    } else {
        rc = p->ai->pVTbl->Optimize(p->ai,p->initial,Loss,p,p->rate,limit,
            1e-5,tolerance,&out,&updates,&converged,&loss);
    }
    REQUIRE(rc == expectedStatus, 75);
    for (i = 0; i < 2; ++i) {
        REQUIRE(p->initial->pVTbl->GetValue(p->initial, i, &w) == 0 &&
            w == p->start[i], 76);
    }
    if (rc != 0) {
        REQUIRE(!out && !updates && !converged && loss == 0.0, 77);
    } else {
        REQUIRE(out && updates == expectedUpdates &&
            (!!converged == (expectedUpdates < limit)), 78);
        for (i = 0; i < 2; ++i) {
            double_t expected = Expected(p, updates, i);
            REQUIRE(out->pVTbl->GetValue(out,i,&w) == 0 && Near(w,expected),79);
            d = expected - p->target[i];
            wantLoss += d*d;
        }
        REQUIRE(Near(loss,wantLoss), 80);
    }
cleanup:
    DROP(out);
    return status;
}

static uint32_t ECOCALLMETHOD SinkAdd(IEcoLab1Events* me) {
    return me ? ++((ClientSink*)me)->refs : 0;
}
static uint32_t ECOCALLMETHOD SinkRelease(IEcoLab1Events* me) {
    ClientSink* s = (ClientSink*)me;
    IEcoMemoryAllocator1* mem;
    if (!s || !s->refs) {
        return 0;
    }
    if (--s->refs) {
        return s->refs;
    }
    ++s->demo->destroyed;
    mem = s->memory;
    mem->pVTbl->Free(mem,s);
    DROP(mem);
    return 0;
}
static int16_t ECOCALLMETHOD SinkQuery(IEcoLab1Events* me, const UGUID* id,
    voidptr_t* out) {
    if (out) {
        *out = 0;
    }
    if (!me || !id || !out) {
        return ERR_ECO_POINTER;
    }
    if (!IsEqualUGUID(id,&IID_IEcoLab1Events) && !IsEqualUGUID(id,&IID_IEcoUnknown)) {
        return ERR_ECO_NOINTERFACE;
    }
    *out = me;
    SinkAdd(me);
    return 0;
}

static int16_t Subscribe(Demo* d,uint32_t p,uint32_t s) {
    IEcoUnknown* u = 0;
    IEcoConnectionPoint* point = d->publishers[p].point;
    int16_t rc = QI(d->sinks[s], IID_IEcoUnknown, &u);
    if (rc == 0 && u) {
        rc = point->pVTbl->Advise(point,u,&d->cookies[p][s]);
    }
    else if (rc == 0) rc = ERR_ECO_UNEXPECTED;
    DROP(u);
    return rc;
}
static int16_t Disconnect(Demo* d,uint32_t p,uint32_t s) {
    IEcoConnectionPoint* point = d->publishers[p].point;
    int16_t rc = point->pVTbl->Unadvise(point,d->cookies[p][s]);
    if (!rc) {
        d->cookies[p][s] = 0;
    }
    return rc;
}

static int16_t Receive(ClientSink* s, IEcoUnknown* source,uint32_t step,
    uint32_t n,const double_t* weights) {
    Demo* d = s->demo;
    uint32_t pi = source == d->publishers[0].identity ? 0 : 1;
    Publisher* p = &d->publishers[pi];
    Observation* e;
    int16_t rc;
    if (source != p->identity || !source || n != 2 || !weights || d->entries >= 32) {
        return 81;
    }
    p->lastEvent = step;
    e = &d->log[d->entries++];
    e->publisher = pi;
    e->sink = s->id;
    e->step = step;
    e->weights[0] = weights[0];
    e->weights[1] = weights[1];
    if ((s->action == FailStart && step == 0) || (s->action == FailStep && step == 2)) {
        return 1701;
    }
    if (!step && s->action == ReplaceOther) {
        s->action = AddOther;
        return Disconnect(d,pi,1);
    }
    if (step == 1 && s->action == AddOther) {
        s->action = Pass;
        return Subscribe(d,pi,1);
    }
    if (!step && s->action == RemoveSelf) {
        s->action = Pass;
        return Disconnect(d,pi,s->id);
    }
    if (!step && s->action == Nested) {
        s->action = Pass;
        rc = Run(p,1,0,0,ERR_ECOLAB1_OPTIMIZATION_ACTIVE,0);
        return rc ? rc : Run(&d->publishers[1-pi],1,0,0,0,1);
    }
    if (!step && s->action == DropSource) {
        s->action = Pass;
        DROP(p->trace);
        DROP(p->ai);
        DROP(p->point);
        DROP(p->identity);
    }
    return 0;
}

static int16_t ECOCALLMETHOD Started(IEcoLab1Events* me,IEcoUnknown* source,
    uint32_t n,const double_t* w) {
    return me ? Receive((ClientSink*)me,source,0,n,w) : ERR_ECO_POINTER;
}
static int16_t ECOCALLMETHOD Completed(IEcoLab1Events* me,IEcoUnknown* source,
    uint32_t step,uint32_t n,const double_t* w) {
    if (!me || !step) {
        return ERR_ECO_INVALIDARG;
    }
    return Receive((ClientSink*)me,source,step,n,w);
}
static IEcoLab1EventsVTbl SinkMethods = {SinkQuery,SinkAdd,SinkRelease,Started,Completed};

static int16_t MakeSink(Demo* d, IEcoMemoryAllocator1* mem, uint32_t i) {
    ClientSink* s = (ClientSink*)mem->pVTbl->Alloc(mem,sizeof(ClientSink));
    if (!s) {
        return ERR_ECO_OUTOFMEMORY;
    }
    s->iface.pVTbl = &SinkMethods;
    s->refs = 1;
    s->memory = mem;
    mem->pVTbl->AddRef(mem);
    s->demo = d;
    s->id = i;
    s->action = Pass;
    d->sinks[i] = &s->iface;
    return 0;
}

static int16_t CheckInterface(IEcoUnknown* object, const UGUID* iid) {
    IEcoUnknown* queried = 0;
    IEcoUnknown* identity = 0;
    IEcoUnknown* queriedIdentity = 0;
    int16_t status = 0;
    REQUIRE(QI(object, IID_IEcoUnknown, &identity) == 0 && identity, 181);
    REQUIRE(object->pVTbl->QueryInterface(object, iid, (voidptr_t*)&queried) == 0 &&
        queried, 182);
    REQUIRE(QI(queried, IID_IEcoUnknown, &queriedIdentity) == 0 &&
        queriedIdentity == identity, 183);
    DROP(queried);
    REQUIRE(QI(object, IID_IEcoVector, &queried) == ERR_ECO_NOINTERFACE && !queried, 184);
cleanup:
    DROP(queriedIdentity);
    DROP(queried);
    DROP(identity);
    return status;
}

static int16_t CheckPublisherInterfaces(IEcoUnknown* identity) {
    static const UGUID* const interfaces[] = {
        &IID_IEcoLab1, &IID_IEcoArtificialIntelligence, &IID_IEcoOptimizationTrace,
        &IID_IEcoConnectionPointContainer, &IID_IEcoUnknown
    };
    IEcoUnknown* current = 0;
    uint32_t source, target;
    int16_t status = 0;
    for (source = 0; source < sizeof(interfaces) / sizeof(interfaces[0]); ++source) {
        REQUIRE(identity->pVTbl->QueryInterface(identity, interfaces[source],
            (voidptr_t*)&current) == 0 && current, 185);
        for (target = 0; target < sizeof(interfaces) / sizeof(interfaces[0]); ++target) {
            status = CheckInterface(current, interfaces[target]);
            if (status) {
                goto cleanup;
            }
        }
        DROP(current);
    }
cleanup:
    DROP(current);
    return status;
}

static int16_t CheckPoints(IEcoEnumConnectionPoints* points) {
    IEcoEnumConnectionPoints* clone = 0;
    IEcoConnectionPoint* slots[2] = {0, 0};
    uint32_t fetched = 2;
    int16_t status = 0;
    REQUIRE(CheckInterface((IEcoUnknown*)points, &IID_IEcoEnumConnectionPoints) == 0, 186);
    REQUIRE(points->pVTbl->Next(points, 0, 0, &fetched) == 0 && !fetched, 187);
    REQUIRE(points->pVTbl->Next(points, 2, slots, 0) == ERR_ECO_POINTER, 188);
    REQUIRE(points->pVTbl->Clone(points, &clone) == 0 && clone, 189);
    REQUIRE(clone->pVTbl->Skip(clone, 1) == 0 &&
        clone->pVTbl->Skip(clone, 1) == ECO_LAB1_ENUM_PARTIAL, 190);
    REQUIRE(points->pVTbl->Next(points, 2, slots, &fetched) == ECO_LAB1_ENUM_PARTIAL &&
        fetched == 1 && slots[0] && !slots[1], 191);
    REQUIRE(CheckInterface((IEcoUnknown*)slots[0], &IID_IEcoConnectionPoint) == 0, 192);
    DROP(slots[0]);
    REQUIRE(clone->pVTbl->Reset(clone) == 0 && clone->pVTbl->Next(clone, 1, slots, 0) == 0 &&
        slots[0], 193);
    REQUIRE(points->pVTbl->Reset(points) == 0, 194);
cleanup:
    DROP(slots[0]);
    DROP(slots[1]);
    DROP(clone);
    return status;
}

static int16_t Configure(Publisher* p, IEcoInterfaceBus1* bus, uint32_t id) {
    IEcoConnectionPointContainer* container = 0;
    IEcoEnumConnectionPoints* points = 0;
    IEcoConnectionPoint* found = 0;
    IEcoUnknown* identity = 0;
    UGUID iid;
    uint32_t fetched;
    int16_t status = 0;
    REQUIRE(bus->pVTbl->QueryComponent(bus,&CID_EcoLab1,0,
        &IID_IEcoConnectionPointContainer,(voidptr_t*)&container) == 0 && container,82);
    REQUIRE(QI(container,IID_IEcoArtificialIntelligence,&p->ai) == 0 && p->ai,83);
    REQUIRE(QI(p->ai,IID_IEcoOptimizationTrace,&p->trace) == 0 && p->trace,84);
    REQUIRE(QI(container,IID_IEcoUnknown,&p->identity) == 0 && p->identity,85);
    REQUIRE(CheckPublisherInterfaces(p->identity) == 0, 195);
    REQUIRE(QI(p->trace,IID_IEcoUnknown,&identity) == 0 && identity == p->identity,86);
    DROP(identity);
    REQUIRE(QI(container,IID_IEcoLab1Events,&identity) == ERR_ECO_NOINTERFACE && !identity,87);
    REQUIRE(container->pVTbl->FindConnectionPoint(container,&IID_IEcoLab1,&found)
        == ERR_ECO_NOINTERFACE && !found,88);
    REQUIRE(container->pVTbl->FindConnectionPoint(container,&IID_IEcoLab1Events,&p->point)
        == 0 && p->point,89);
    REQUIRE(container->pVTbl->EnumConnectionPoints(container,&points) == 0 && points,90);
    REQUIRE(CheckPoints(points) == 0, 196);
    REQUIRE(points->pVTbl->Next(points,1,&found,0) == 0 && found,91);
    REQUIRE(found->pVTbl->GetConnectionInterface(found,&iid) == 0 &&
        IsEqualUGUID(&iid,&IID_IEcoLab1Events),92);
    DROP(found);
    REQUIRE(points->pVTbl->Next(points,1,&found,&fetched) == ECO_LAB1_ENUM_PARTIAL &&
        !found && !fetched,93);
    DROP(container);
    REQUIRE(p->point->pVTbl->GetConnectionPointContainer(p->point,&container) == 0 &&
        container && QI(container,IID_IEcoUnknown,&identity) == 0 &&
        identity == p->identity,94);
    p->start[0] = id ? -2 : 3;
    p->start[1] = id ? 4 : 1;
    p->target[0] = id ? 0 : 1;
    p->target[1] = id ? 2 : -1;
    p->rate = id ? 0.2 : 0.1;
    REQUIRE(p->ai->pVTbl->CreateVector(p->ai,2,p->start,&p->initial) == 0 &&
        p->initial,95);
cleanup:
    DROP(identity);
    DROP(found);
    DROP(points);
    DROP(container);
    return status;
}

static int16_t CheckEnum(Demo* d) {
    IEcoConnectionPoint* point = d->publishers[0].point;
    IEcoEnumConnections* it = 0;
    IEcoEnumConnections* clone = 0;
    IEcoEnumConnections* withExtra = 0;
    IEcoUnknown* u = 0;
    EcoConnectionData records[3];
    uint32_t i, fetched = 0, extra = 0;
    int16_t status = 0;
    for (i=0; i<3; ++i) {
        records[i].pUnk = 0;
    }
    REQUIRE(point->pVTbl->EnumConnections(point,&it) == 0 && it,96);
    REQUIRE(CheckInterface((IEcoUnknown*)it, &IID_IEcoEnumConnections) == 0, 197);
    REQUIRE(it->pVTbl->Next(it,2,records,0) == ERR_ECO_POINTER,97);
    REQUIRE(it->pVTbl->Next(it,0,0,&fetched) == 0 && fetched == 0,98);
    REQUIRE(it->pVTbl->Next(it,3,records,&fetched) == ECO_LAB1_ENUM_PARTIAL &&
        fetched == 2 && !records[2].pUnk && !records[2].cCookie,99);
    for (i=0; i<2; ++i) {
        REQUIRE(QI(d->sinks[i],IID_IEcoUnknown,&u) == 0 && u,100);
        REQUIRE(records[i].cCookie == d->cookies[0][i] && records[i].pUnk == u,101);
        DROP(u);
        DROP(records[i].pUnk);
    }
    REQUIRE(it->pVTbl->Clone(it,&clone) == 0 && clone &&
        clone->pVTbl->Reset(clone) == 0 && clone->pVTbl->Skip(clone,1) == 0,102);
    REQUIRE(it->pVTbl->Next(it,1,records,0) == ECO_LAB1_ENUM_PARTIAL,103);
    REQUIRE(clone->pVTbl->Next(clone,1,records,0) == 0 &&
        records[0].cCookie == d->cookies[0][1],104);
    DROP(records[0].pUnk);
    REQUIRE(clone->pVTbl->Skip(clone,1) == ECO_LAB1_ENUM_PARTIAL,105);
    REQUIRE(point->pVTbl->Advise(point,d->publishers[0].identity,&extra)
        == ERR_ECO_NOINTERFACE && !extra,106);
    REQUIRE(point->pVTbl->Advise(point,0,&extra) == ERR_ECO_POINTER && !extra,107);
    REQUIRE(point->pVTbl->Unadvise(point,0) == ERR_ECO_INVALIDARG,108);
    REQUIRE(QI(d->sinks[0],IID_IEcoUnknown,&u) == 0 && u,109);
    REQUIRE(point->pVTbl->Advise(point,u,&extra) == 0 && extra &&
        extra != d->cookies[0][0] && extra != d->cookies[0][1],110);
    REQUIRE(point->pVTbl->EnumConnections(point, &withExtra) == 0 && withExtra, 199);
    d->entries = 0;
    REQUIRE(Run(&d->publishers[0],1,100,0,0,0) == 0 && d->entries == 3 &&
        d->log[0].sink == 0 && d->log[1].sink == 1 && d->log[2].sink == 0,111);
    REQUIRE(point->pVTbl->Unadvise(point,extra) == 0 &&
        point->pVTbl->Unadvise(point,extra) == ERR_ECO_INVALIDARG,112);
    REQUIRE(withExtra->pVTbl->Skip(withExtra, 2) == 0 &&
        withExtra->pVTbl->Next(withExtra, 1, records, 0) == 0 &&
        records[0].cCookie == extra && records[0].pUnk == u, 200);
    extra = 0;
cleanup:
    if (extra) {
        point->pVTbl->Unadvise(point,extra);
    }
    for (i=0; i<3; ++i) {
        DROP(records[i].pUnk);
    }
    DROP(u);
    DROP(withExtra);
    DROP(clone);
    DROP(it);
    return status;
}

#ifdef LAB3_TERMINAL_ANIMATION
#define SURFACE_COLUMNS 58
#define SURFACE_ROWS 17

/* Orthographic projection of a point on the quadratic loss surface. */
static void PlotSurfacePoint(volatile char_t canvas[SURFACE_ROWS][SURFACE_COLUMNS],
    double_t x, double_t y, char_t symbol) {
    double_t loss = x * x + y * y;
    int column = (int)(29.5 + 7.6 * x + 3.95 * y);
    int row = (int)(13.5 - 0.9 * x + 1.45 * y - 0.95 * loss);
    if (column >= 0 && column < SURFACE_COLUMNS && row >= 0 && row < SURFACE_ROWS) {
        canvas[row][column] = symbol;
    }
}

/* Draw one frame from a validated event. Form feed separates frames for the terminal player. */
static void AppendSurfaceFrame(DemoText* text, const Observation* event,
    const double_t* target) {
    /* Volatile keeps Clang from replacing initialization with a libc memset. */
    volatile char_t canvas[SURFACE_ROWS][SURFACE_COLUMNS];
    double_t x = event->weights[0] - target[0];
    double_t y = event->weights[1] - target[1];
    int row, column, end, u, v;
    for (row = 0; row < SURFACE_ROWS; ++row) {
        for (column = 0; column < SURFACE_COLUMNS; ++column) {
            canvas[row][column] = ' ';
        }
    }
    for (u = -18; u <= 18; ++u) {
        for (v = -18; v <= 18; ++v) {
            if (u * u + v * v <= 18 * 18 && (u % 6 == 0 || v % 6 == 0)) {
                PlotSurfacePoint(canvas, u / 6.0, v / 6.0, '.');
            }
        }
    }
    PlotSurfacePoint(canvas, 0, 0, '+');
    PlotSurfacePoint(canvas, x, y, '@');
    AppendText(text, "P");
    AppendUnsigned(text, event->publisher + 1);
    AppendText(text, event->step ? " | Step " : " | Start ");
    AppendUnsigned(text, event->step);
    AppendText(text, " | Loss = ");
    AppendFixed6(text, x * x + y * y);
    AppendChar(text, '\n');
    for (row = 0; row < SURFACE_ROWS; ++row) {
        end = SURFACE_COLUMNS;
        while (end > 0 && canvas[row][end - 1] == ' ') {
            --end;
        }
        for (column = 0; column < end; ++column) {
            AppendChar(text, canvas[row][column]);
        }
        AppendChar(text, '\n');
    }
    AppendText(text, "w1=");
    AppendFixed6(text, event->weights[0]);
    AppendText(text, "  w2=");
    AppendFixed6(text, event->weights[1]);
    AppendText(text, "   @ current   + minimum\n\f\n");
}
#endif

static int16_t VerifyLog(Demo* d, DemoText* text, bool_t partial) {
    uint32_t p, s, step, j, entry = 0;
#ifndef LAB3_TERMINAL_ANIMATION
    AppendText(text, partial ? "After disconnecting P1 -> S1\n" : "Four subscriptions\n");
#endif
    for (p = 0; p < 2; ++p) {
        for (step = 0; step <= 3; ++step) {
            for (s = 0; s < 2; ++s) {
                Observation* event;
                if (partial && p==0 && s==0) {
                    continue;
                }
                if (entry >= d->entries) {
                    return 113;
                }
                event = &d->log[entry++];
                if (event->publisher != p || event->step != step || event->sink != s) {
                    return 114;
                }
                for (j=0; j<2; ++j) {
                    double_t expected = Expected(&d->publishers[p],step,j);
#ifdef LAB3_NEGATIVE_CONTROL
                    if (!partial && !p && s==1 && step==2 && !j) {
                        expected += 0.25;
                    }
#endif
                    if (!Near(event->weights[j],expected)) {
                        return 73;
                    }
                }
#ifdef LAB3_TERMINAL_ANIMATION
                if (!partial && s == 1) {
                    AppendSurfaceFrame(text, event, d->publishers[p].target);
                }
#else
                AppendText(text, "P");
                AppendUnsigned(text, p + 1);
                AppendText(text, " -> S");
                AppendUnsigned(text, s + 1);
                AppendText(text, step ? " Step " : " Started ");
                AppendUnsigned(text, step);
                AppendText(text, "  w=(");
                AppendFixed6(text, event->weights[0]);
                AppendText(text, ", ");
                AppendFixed6(text, event->weights[1]);
                AppendText(text, ")\n");
#endif
            }
        }
    }
    return (entry == d->entries && !text->failed) ? 0 : 115;
}

static int16_t Matrix(Demo* d, DemoText* text) {
    uint32_t i, s, baseline[2];
    IEcoEnumConnections* empty = 0;
    EcoConnectionData record = {0, 0};
    uint32_t fetched;
    int16_t status = 0;
    REQUIRE(d->publishers[0].point->pVTbl->EnumConnections(d->publishers[0].point,
        &empty) == 0 && empty, 201);
    REQUIRE(empty->pVTbl->Next(empty, 1, &record, &fetched) == ECO_LAB1_ENUM_PARTIAL &&
        !fetched && !record.pUnk && !record.cCookie, 202);
    DROP(empty);
    for (i=0; i<2; ++i) {
        REQUIRE(Run(&d->publishers[i],3,0,0,0,3)==0 && !d->entries,116);
        REQUIRE(CheckInterface((IEcoUnknown*)d->sinks[i], &IID_IEcoLab1Events) == 0, 198);
        baseline[i] = d->publishers[i].lossCalls;
        REQUIRE(baseline[i] == 13,117);
        for (s=0; s<2; ++s) {
            REQUIRE(Subscribe(d,i,s)==0 && d->cookies[i][s],118);
        }
    }
    REQUIRE(CheckEnum(d)==0,119);
    d->entries = 0;
    for (i=0; i<2; ++i) {
        Publisher* p = &d->publishers[i];
        p->lossCalls = 0;
        p->observerCalls = 0;
        p->lastEvent = 999;
        REQUIRE(Run(p,3,0,i==1,0,3)==0 && p->lossCalls == baseline[i] &&
            p->observerCalls == (i ? 4u : 0u),120);
    }
    status = VerifyLog(d,text,0);
    if (status) {
        goto cleanup;
    }
    REQUIRE(Disconnect(d,0,0)==0,121);
    d->entries = 0;
    for (i=0; i<2; ++i) {
        REQUIRE(Run(&d->publishers[i],3,0,0,0,3)==0,122);
    }
    status = VerifyLog(d,text,1);
    if (status) {
        goto cleanup;
    }
    REQUIRE(Disconnect(d, 0, 1) == 0 && Disconnect(d, 1, 0) == 0 &&
        Disconnect(d, 1, 1) == 0, 123);
    DROP(d->sinks[0]);
    DROP(d->sinks[1]);
    REQUIRE(d->destroyed == 2, 203);
    d->destroyed = 0;
cleanup:
    DROP(empty);
    DROP(record.pUnk);
    return status;
}

static int16_t CheckCallbacks(Demo* d) {
    Publisher* p = &d->publishers[0];
    ClientSink* s = (ClientSink*)d->sinks[0];
    int16_t status = 0;
    d->entries = 0;
    REQUIRE(Run(p,0,0,0,ERR_ECOLAB1_INVALID_ARGUMENT,0)==0 && !d->entries,124);
    s->action = FailStart;
    p->lossCalls = p->observerCalls = 0;
    REQUIRE(Run(p,3,0,1,1701,0)==0 && d->entries == 1 &&
        !p->lossCalls && !p->observerCalls,125);
    s->action = FailStep;
    d->entries = 0;
    REQUIRE(Run(p,3,0,1,1701,0)==0 && d->entries == 5 &&
        d->log[4].step == 2 && d->log[4].sink == 0 && p->observerCalls == 2,126);
    s->action = Pass;
    p->observerError = 1711;
    p->observerCalls = 0;
    d->entries = 0;
    REQUIRE(Run(p,3,0,1,1711,0)==0 && d->entries == 2 &&
        p->observerCalls == 1,127);
    p->observerError = 0;
    p->lossError = 1712;
    d->entries = 0;
    REQUIRE(Run(p,3,0,0,1712,0)==0 && d->entries == 2,128);
    p->lossError = 0;
    s->action = Nested;
    d->entries = 0;
    REQUIRE(Run(p,1,0,0,0,1)==0 && d->entries == 8,129);
    s->action = ReplaceOther;
    d->entries = 0;
    REQUIRE(Run(p,2,0,0,0,2)==0 && d->entries == 5,130);
    REQUIRE(d->log[1].sink == 1 && d->log[1].step == 0 &&
        d->log[2].sink == 0 && d->log[2].step == 1 &&
        d->log[3].step == 2 && d->log[4].sink == 1 && d->log[4].step == 2,131);
    s->action = RemoveSelf;
    d->entries = 0;
    REQUIRE(Run(p,2,0,0,0,2)==0 && d->entries == 4 &&
        d->log[0].sink == 0 && d->log[1].sink == 1 &&
        d->log[2].sink == 1 && d->log[3].sink == 1,132);
cleanup:
    return status;
}

static int16_t WriteReport(IEcoInterfaceBus1* bus, DemoText* text) {
    IEcoFileSystemManagement1* fs = 0;
    IEcoFileManager1* manager = 0;
    IEcoFile1* file = 0;
    uint32_t size = text->length;
    int16_t status = 0;
    REQUIRE(bus->pVTbl->QueryComponent(bus,&CID_EcoFileSystemManagement1,0,
        &IID_IEcoFileSystemManagement1,(voidptr_t*)&fs)==0 && fs,133);
    manager = fs->pVTbl->get_FileManager(fs);
    REQUIRE(manager,134);
    file = manager->pVTbl->Create(manager,"Lab3-events.txt");
    REQUIRE(file && file->pVTbl->Write(file,text->data,&size)==0 &&
        size == text->length,135);
cleanup:
    DROP(file);
    DROP(manager);
    DROP(fs);
    return status;
}

/* Drop client ownership before dispatch, then keep only a snapshot across teardown. */
static int16_t CheckLifetime(Demo* d) {
    Publisher* p = &d->publishers[0];
    Publisher* other = &d->publishers[1];
    IEcoEnumConnections* snapshot = 0;
    IEcoEnumConnectionPoints* points = 0;
    IEcoConnectionPointContainer* container = 0;
    IEcoConnectionPoint* point = 0;
    IEcoUnknown* unknown = 0;
    EcoConnectionData record;
    uint32_t cookie;
    int16_t status = 0;
    record.pUnk = 0;
    REQUIRE(Disconnect(d,1,0)==0 && Disconnect(d,1,1)==0,136);
    DROP(d->sinks[0]);
    REQUIRE(d->destroyed == 1,137);
    REQUIRE(p->point->pVTbl->EnumConnections(p->point,&snapshot)==0 && snapshot,138);
    cookie = d->cookies[0][1];
    ((ClientSink*)d->sinks[1])->action = DropSource;
    DROP(d->sinks[1]);
    d->entries = 0;
    REQUIRE(Run(p,1,100,0,0,0)==0 && d->entries == 1 && d->log[0].sink == 1,139);
    d->cookies[0][1] = 0;
    REQUIRE(snapshot->pVTbl->Next(snapshot,1,&record,0)==0 &&
        record.cCookie == cookie && record.pUnk && d->destroyed == 1,140);
    DROP(snapshot);
    REQUIRE(d->destroyed == 1,141);
    DROP(record.pUnk);
    REQUIRE(d->destroyed == 2,142);

    REQUIRE(other->point->pVTbl->GetConnectionPointContainer(other->point,&container)==0 &&
        container && container->pVTbl->EnumConnectionPoints(container,&points)==0 && points,143);
    DROP(container);
    DROP(other->ai);
    DROP(other->trace);
    DROP(other->point);
    DROP(other->identity);
    REQUIRE(points->pVTbl->Next(points,1,&point,0)==0 && point,144);
    DROP(points);
    REQUIRE(point->pVTbl->GetConnectionPointContainer(point,&container)==0 &&
        container && QI(container,IID_IEcoUnknown,&unknown)==0 && unknown,145);
cleanup:
    DROP(record.pUnk);
    DROP(snapshot);
    DROP(points);
    DROP(container);
    DROP(point);
    DROP(unknown);
    return status;
}

int16_t EcoMain(IEcoUnknown* system) {
    Demo d;
    DemoText text;
    IEcoSystem1* sys = 0;
    IEcoInterfaceBus1* bus = 0;
    IEcoMemoryAllocator1* mem = 0;
    uint32_t p,s;
    bool_t initialized = 0;
    int16_t status = Lab3CheckFailures(system);
    if (status) {
        return status;
    }
    REQUIRE(system && QI(system,GID_IEcoSystem,&sys)==0 && sys,146);
    REQUIRE(QI(sys,IID_IEcoInterfaceBus1,&bus)==0 && bus,147);
    REQUIRE(bus->pVTbl->RegisterComponent(bus,&CID_EcoLab1,
        (IEcoUnknown*)GetIEcoComponentFactoryPtr_72A5C4F19CE74A6B8F1EEE6C9907DB59)==0,148);
    REQUIRE(bus->pVTbl->QueryComponent(bus,&CID_EcoMemoryManager1,0,
        &IID_IEcoMemoryAllocator1,(voidptr_t*)&mem)==0 && mem,149);
    REQUIRE(mem->pVTbl->Fill(mem,&d,0,sizeof(d)) == &d,150);
    initialized = 1;
    text.length = 0;
    text.failed = 0;
    for (p=0;p<2;++p) {
        status = Configure(&d.publishers[p],bus,p);
        if (status) {
            goto cleanup;
        }
        status = MakeSink(&d,mem,p);
        if (status) {
            goto cleanup;
        }
    }
    REQUIRE(d.publishers[0].identity != d.publishers[1].identity,151);
    status = Matrix(&d,&text);
    if (status) {
        goto cleanup;
    }
    for (s = 0; s < 2; ++s) {
        status = MakeSink(&d, mem, s);
        if (status) {
            goto cleanup;
        }
    }
    for (p = 0; p < 2; ++p) {
        for (s = 0; s < 2; ++s) {
            status = Subscribe(&d, p, s);
            if (status) {
                goto cleanup;
            }
        }
    }
    status = CheckCallbacks(&d);
    if (!status) {
        status = CheckLifetime(&d);
    }
    if (!status) {
        status = WriteReport(bus,&text);
    }
cleanup:
    if (initialized) {
        for (p=0;p<2;++p) {
            for (s=0;s<2;++s) {
                if (d.cookies[p][s] && d.publishers[p].point) {
                    Disconnect(&d,p,s);
                }
            }
            DROP(d.publishers[p].initial);
            DROP(d.publishers[p].point);
            DROP(d.publishers[p].identity);
            DROP(d.publishers[p].trace);
            DROP(d.publishers[p].ai);
            DROP(d.sinks[p]);
        }
    }
    DROP(mem);
    DROP(bus);
    DROP(sys);
    return status;
}
