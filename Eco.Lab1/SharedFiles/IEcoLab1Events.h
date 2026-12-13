#ifndef IECO_LAB1_EVENTS_H
#define IECO_LAB1_EVENTS_H

#include "IEcoBase1.h"

#ifndef __IID_IEcoLab1Events
static const UGUID IID_IEcoLab1Events = {0x01, 0x10, {0x06, 0xE0, 0x50, 0x86, 0xA7, 0xA3, 0x4F, 0x60, 0xA7, 0x49, 0x4A, 0xB4, 0xD9, 0x0B, 0x6D, 0x4A}};
#endif

typedef struct IEcoLab1Events* IEcoLab1EventsPtr_t;

typedef struct IEcoLab1VTblEvents {

    int16_t (ECOCALLMETHOD *QueryInterface )(IEcoLab1EventsPtr_t me, const UGUID* riid, voidptr_t* ppv);
    uint32_t (ECOCALLMETHOD *AddRef )(IEcoLab1EventsPtr_t me);
    uint32_t (ECOCALLMETHOD *Release )(IEcoLab1EventsPtr_t me);

    int16_t (ECOCALLMETHOD *OnIterationCompleted)(IEcoLab1EventsPtr_t me, uint32_t step, double_t weight);

} IEcoLab1VTblEvents, *IEcoLab1VTblEventsPtr_t;

interface IEcoLab1Events {
    struct IEcoLab1VTblEvents *pVTbl;
} IEcoLab1Events;

#endif
