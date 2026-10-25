/*
 * <character encoding>UTF-8 with signature</character encoding>
 * <summary>IdEcoCalculators</summary>
 * <description>Identifiers and static factories of calculator components A-E.</description>
 * <reference>implement-lab2-acom-composition</reference>
 * <author>Eco.Lab2 contributors</author>
 */

#ifndef __ID_ECO_CALCULATORS_H__
#define __ID_ECO_CALCULATORS_H__

#include "IEcoBase1.h"

/* EcoCalculatorA CID = {C209FA4D-8F9F-4EEC-8E64-402D524A7269} */
static const UGUID CID_EcoCalculatorA = {0x01, 0x10,
    {0xC2, 0x09, 0xFA, 0x4D, 0x8F, 0x9F, 0x4E, 0xEC,
     0x8E, 0x64, 0x40, 0x2D, 0x52, 0x4A, 0x72, 0x69}};
/* EcoCalculatorB CID = {608CE31B-7B53-48E1-9B53-A4F48E4C142D} */
static const UGUID CID_EcoCalculatorB = {0x01, 0x10,
    {0x60, 0x8C, 0xE3, 0x1B, 0x7B, 0x53, 0x48, 0xE1,
     0x9B, 0x53, 0xA4, 0xF4, 0x8E, 0x4C, 0x14, 0x2D}};
/* EcoCalculatorC CID = {D995D307-9C0C-4080-BD3E-8261BE5CD1FB} */
static const UGUID CID_EcoCalculatorC = {0x01, 0x10,
    {0xD9, 0x95, 0xD3, 0x07, 0x9C, 0x0C, 0x40, 0x80,
     0xBD, 0x3E, 0x82, 0x61, 0xBE, 0x5C, 0xD1, 0xFB}};
/* EcoCalculatorD CID = {000F84ED-D536-4A7B-84E3-FA96608FC2DA} */
static const UGUID CID_EcoCalculatorD = {0x01, 0x10,
    {0x00, 0x0F, 0x84, 0xED, 0xD5, 0x36, 0x4A, 0x7B,
     0x84, 0xE3, 0xFA, 0x96, 0x60, 0x8F, 0xC2, 0xDA}};
/* EcoCalculatorE CID = {1D0111DE-F39F-43B5-AC5D-F26631C3F5E5} */
static const UGUID CID_EcoCalculatorE = {0x01, 0x10,
    {0x1D, 0x01, 0x11, 0xDE, 0xF3, 0x9F, 0x43, 0xB5,
     0xAC, 0x5D, 0xF2, 0x66, 0x31, 0xC3, 0xF5, 0xE5}};

extern IEcoComponentFactory* GetIEcoComponentFactoryPtr_C209FA4D8F9F4EEC8E64402D524A7269;
extern IEcoComponentFactory* GetIEcoComponentFactoryPtr_608CE31B7B5348E19B53A4F48E4C142D;
extern IEcoComponentFactory* GetIEcoComponentFactoryPtr_D995D3079C0C4080BD3E8261BE5CD1FB;
extern IEcoComponentFactory* GetIEcoComponentFactoryPtr_000F84EDD5364A7B84E3FA96608FC2DA;
extern IEcoComponentFactory* GetIEcoComponentFactoryPtr_1D0111DEF39F43B5AC5DF26631C3F5E5;

#endif
