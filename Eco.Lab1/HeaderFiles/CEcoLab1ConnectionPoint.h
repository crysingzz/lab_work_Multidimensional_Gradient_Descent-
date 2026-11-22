/*
 * <character encoding>UTF-8 with signature</character encoding>
 * <summary>CEcoLab1ConnectionPoint</summary>
 * <description>Private per-publisher connection point and subscription state.</description>
 * <reference>add-lab3-optimization-events</reference>
 * <author>Eco.Lab1 contributors</author>
 */
#ifndef CECO_LAB1_CONNECTION_POINT_H
#define CECO_LAB1_CONNECTION_POINT_H
/* Eco Core repeats identical forward typedefs across its public C89 headers. */
#ifdef __clang__
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wtypedef-redefinition"
#endif
#include "IEcoConnectionPointContainer.h"
#include "IEcoEnumConnections.h"
#ifdef __clang__
#pragma clang diagnostic pop
#endif
#include "IEcoLab1Events.h"

typedef struct Subscription {
    struct Subscription* next;
    IEcoLab1Events* sink;
    uint32_t cookie;
} Subscription;

typedef struct EcoEventState {
    IEcoConnectionPointContainer container;
    IEcoConnectionPoint point;
    Subscription* first;
    uint32_t lastCookie;
} EcoEventState;
struct CEcoLab1_9907DB59;
void EcoEventsInit(struct CEcoLab1_9907DB59* owner);
void EcoEventsClear(struct CEcoLab1_9907DB59* owner);
int16_t EcoEventsFire(struct CEcoLab1_9907DB59* owner, uint32_t step,
    uint32_t count, const double_t* weights);
#endif
