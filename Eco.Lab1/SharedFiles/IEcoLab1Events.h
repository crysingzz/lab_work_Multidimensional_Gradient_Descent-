/*
 * <character encoding>UTF-8 with signature</character encoding>
 * <summary>IEcoLab1Events</summary>
 * <description>Synchronous notifications from the gradient descent publisher.</description>
 * <reference>add-lab3-optimization-events</reference>
 * <author>Eco.Lab1 contributors</author>
 */
#ifndef IECO_LAB1_EVENTS_H
#define IECO_LAB1_EVENTS_H
#include "IEcoBase1.h"

/* IID = {73466ACF-D0DA-4D06-B3C0-2E4169A0164A} */
static const UGUID IID_IEcoLab1Events = {0x01, 0x10,
    {0x73,0x46,0x6A,0xCF,0xD0,0xDA,0x4D,0x06,0xB3,0xC0,0x2E,0x41,0x69,0xA0,0x16,0x4A}};
typedef struct IEcoLab1Events IEcoLab1Events;
typedef struct IEcoLab1EventsVTbl {
    int16_t (ECOCALLMETHOD *QueryInterface)(/* in */ IEcoLab1Events* me, /* in */ const UGUID* iid, /* out */ voidptr_t* ppv);
    uint32_t (ECOCALLMETHOD *AddRef)(/* in */ IEcoLab1Events* me);
    uint32_t (ECOCALLMETHOD *Release)(/* in */ IEcoLab1Events* me);
    /* Source and weights are borrowed until the handler returns. */
    int16_t (ECOCALLMETHOD *OnOptimizationStarted)(/* in */ IEcoLab1Events* me, /* in */ IEcoUnknown* source,
        /* in */ uint32_t count, /* in */ const double_t* weights);
    int16_t (ECOCALLMETHOD *OnIterationCompleted)(/* in */ IEcoLab1Events* me, /* in */ IEcoUnknown* source,
        /* in */ uint32_t completedUpdates, /* in */ uint32_t count, /* in */ const double_t* weights);
} IEcoLab1EventsVTbl;
struct IEcoLab1Events { IEcoLab1EventsVTbl* pVTbl; };
#endif
