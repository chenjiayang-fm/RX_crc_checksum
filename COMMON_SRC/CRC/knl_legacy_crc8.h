/*
 * Portable receiver-side clone for SN93700 legacy packet CRC.
 *
 * This interface is intended to replace the receiver-side use of:
 *   ubCrc8Cal = ubKNL_TransmitCRC8(ulTemp, ulCrcCalSz);
 *   if(ubCrc8InPkt == ubCrc8Cal) ...
 *
 * The shipped firmware uses a weak legacy CRC path. Keep TX and RX compatible:
 * do not replace old products with a standard CRC8 unless both sides change.
 */
#ifndef KNL_LEGACY_CRC8_H
#define KNL_LEGACY_CRC8_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Default model:
 * - 8-bit CRC width, matching CRC_ORDER = 7 in the SONiX CRC API.
 * - Polynomial low byte from CRC_P_16(0xA001), used LSB-first.
 * - init = 0, xorout = 0.
 *
 * If field validation shows a different equivalent software model, only adjust
 * these macros. The public receive-side interface below remains unchanged.
 */
#ifndef KNL_LEGACY_CRC8_LSB_FIRST
#define KNL_LEGACY_CRC8_LSB_FIRST 1u
#endif

#ifndef KNL_LEGACY_CRC8_POLY
#define KNL_LEGACY_CRC8_POLY      0x01u
#endif

#ifndef KNL_LEGACY_CRC8_INIT
#define KNL_LEGACY_CRC8_INIT      0x00u
#endif

#ifndef KNL_LEGACY_CRC8_XOROUT
#define KNL_LEGACY_CRC8_XOROUT    0x00u
#endif

uint8_t KNL_LegacyCrc8Calc(const uint8_t *pData, uint32_t ulLen);
uint8_t KNL_LegacyCrc8Check(const uint8_t *pData, uint32_t ulLen, uint8_t ubPktCrc);

/*
 * Compatibility wrapper for 32-bit MCU projects that want the old SDK symbol.
 * On 64-bit PC tools, prefer KNL_LegacyCrc8Calc() because a pointer may not fit
 * in uint32_t.
 */
#if !defined(KNL_LEGACY_CRC8_NO_ADDR_WRAPPER)
uint8_t ubKNL_TransmitCRC8_Test(uint32_t ulData_Addr, uint32_t ulData_Len);
#endif

#ifdef __cplusplus
}
#endif

#endif
