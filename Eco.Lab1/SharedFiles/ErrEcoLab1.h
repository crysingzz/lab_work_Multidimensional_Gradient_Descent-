/*
 * <character encoding>
 *   Cyrillic (UTF-8 with signature) - Codepage 65001
 * </character encoding>
 *
 * <summary>
 *   IdEcoLab1
 * </summary>
 *
 * <description>
 *   This heading describes the error codes.
 * </description>
 *
 * <reference>
 *
 * </reference>
 *
 * <author>
 *   Copyright (c) 2026 . All rights reserved.
 * </author>
 *
 */

#ifndef __ERR_ECOLAB1_H__
#define __ERR_ECOLAB1_H__

/*
 * <error code>
 *   ERR_ECOLAB1_REQ_COMP_LIST
 * </error code>
 *
 * <description>
 *   A component EcoList1 for working with a list is required. 
 * </description>
 *
 * <CID>
 *   CID_EcoList1 = {53884AFC-93C4-48EC-AA92-9C8D3A562281}
 * </CID>
 */
#define ERR_ECOLAB1_REQ_COMP_LIST 1001

/* Invalid scalar parameter, zero dimension or allocation-size overflow. */
#define ERR_ECOLAB1_INVALID_ARGUMENT 1101
/* Vector index is outside [0, count). */
#define ERR_ECOLAB1_INDEX_OUT_OF_RANGE 1102
/* A weight, loss or arithmetic result is NaN or infinite. */
#define ERR_ECOLAB1_NONFINITE 1103
/* A finite-difference probe or denominator cannot be represented. */
#define ERR_ECOLAB1_NUMERIC_ERROR 1104
#define ERR_ECOLAB1_OPTIMIZATION_ACTIVE 1110
#define ERR_ECOLAB1_COOKIE_EXHAUSTED 1111
#define ECO_LAB1_ENUM_PARTIAL 1


#endif /* __ERR_ECOLAB1_H__ */
