/*
 * <character encoding>UTF-8 with signature</character encoding>
 * <summary>EcoCalculatorTestRegistry</summary>
 * <description>Register project calculator factories for console clients.</description>
 * <reference>implement-lab2-acom-composition</reference>
 * <author>Eco.Lab2 contributors</author>
 */

#ifndef __ECO_CALCULATOR_TEST_REGISTRY_H__
#define __ECO_CALCULATOR_TEST_REGISTRY_H__

#include "IEcoInterfaceBus1.h"
#include "IdEcoCalculators.h"

static int16_t EcoRegisterTestCalculators(IEcoInterfaceBus1* pIBus) {
    int16_t result;
    if (pIBus == 0) {
        return ERR_ECO_POINTER;
    }
    result = pIBus->pVTbl->RegisterComponent(pIBus, &CID_EcoCalculatorA,
        (IEcoUnknown*)GetIEcoComponentFactoryPtr_C209FA4D8F9F4EEC8E64402D524A7269);
    if (result != ERR_ECO_SUCCESS) {
        return result;
    }
    result = pIBus->pVTbl->RegisterComponent(pIBus, &CID_EcoCalculatorD,
        (IEcoUnknown*)GetIEcoComponentFactoryPtr_000F84EDD5364A7B84E3FA96608FC2DA);
    if (result != ERR_ECO_SUCCESS) {
        return result;
    }
    result = pIBus->pVTbl->RegisterComponent(pIBus, &CID_EcoCalculatorC,
        (IEcoUnknown*)GetIEcoComponentFactoryPtr_D995D3079C0C4080BD3E8261BE5CD1FB);
    if (result != ERR_ECO_SUCCESS) {
        return result;
    }
    result = pIBus->pVTbl->RegisterComponent(pIBus, &CID_EcoCalculatorE,
        (IEcoUnknown*)GetIEcoComponentFactoryPtr_1D0111DEF39F43B5AC5DF26631C3F5E5);
    if (result != ERR_ECO_SUCCESS) {
        return result;
    }
    return pIBus->pVTbl->RegisterComponent(pIBus, &CID_EcoCalculatorB,
        (IEcoUnknown*)GetIEcoComponentFactoryPtr_608CE31B7B5348E19B53A4F48E4C142D);
}

#endif
