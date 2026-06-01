#include "knl_legacy_crc8.h"

uint8_t KNL_LegacyCrc8Calc(const uint8_t *pData, uint32_t ulLen)
{
	uint8_t ubCrc = (uint8_t)KNL_LEGACY_CRC8_INIT;
	uint32_t i;
	uint8_t ubBit;
	
	if((pData == 0) && (ulLen != 0))
		return 0;
	
	for(i = 0; i < ulLen; i++)
	{
		ubCrc ^= pData[i];
		for(ubBit = 0; ubBit < 8; ubBit++)
		{
#if (KNL_LEGACY_CRC8_LSB_FIRST == 1)
			if(ubCrc & 0x01u)
				ubCrc = (uint8_t)((ubCrc >> 1) ^ KNL_LEGACY_CRC8_POLY);
			else
				ubCrc = (uint8_t)(ubCrc >> 1);
#else
			if(ubCrc & 0x80u)
				ubCrc = (uint8_t)((ubCrc << 1) ^ KNL_LEGACY_CRC8_POLY);
			else
				ubCrc = (uint8_t)(ubCrc << 1);
#endif
		}
	}
	
	return (uint8_t)(ubCrc ^ KNL_LEGACY_CRC8_XOROUT);
}

uint8_t KNL_LegacyCrc8Check(const uint8_t *pData, uint32_t ulLen, uint8_t ubPktCrc)
{
	return (uint8_t)(ubPktCrc == KNL_LegacyCrc8Calc(pData, ulLen));
}

#if !defined(KNL_LEGACY_CRC8_NO_ADDR_WRAPPER)
uint8_t ubKNL_TransmitCRC8_Test(uint32_t ulData_Addr, uint32_t ulData_Len)
{
	return KNL_LegacyCrc8Calc((const uint8_t *)ulData_Addr, ulData_Len);
}
#endif
