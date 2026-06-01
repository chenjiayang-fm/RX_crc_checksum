#include "Trigger.h"

//static UI_Event_t Trigger_Event;

TRIGGER_EVENT_t Trigger_View;

static uint8_t ubPriority[4] = {0,1,2,3};

static void TriggerCheck_Thread(void const *argument)
{
	uint8_t TriggerCheckQue[4];//存优先级0~3对应的tx序号,
	uint8_t TriggerSta[4];	//触发线状态
	uint8_t TriggerDisplay[4];
	uint8_t ZoomTriggerFlag[4] = {0};
	static uint8_t FootSwitchlongCount = 0;
	uint16_t i;
	
	while(1)
	{
		osSemaphoreWait(osUI_CuTriggerCtr, osWaitForever);
		if(tUI_CuSetting.IconSts.ubShowPairLogoFlag == FALSE)
		{
			//优先级0~4对应的tx序号存在TriggerCheckQue[i]中
			for(i = 0;i < 4;i++)
				TriggerCheckQue[ubPriority[i]] = i;
			TriggerSta[0] = TRIGGER_CAM1;
			TriggerSta[1] = TRIGGER_CAM2;
			TriggerSta[2] = TRIGGER_CAM3;
			TriggerSta[3] = TRIGGER_CAM4;

//			printf("SADC_CH3 = %d, SADC_CH4 = %d\n", uwSADC_GetReport(SADC_CH3), uwSADC_GetReport(SADC_CH4));

//			printf("TriggerSta[0] = %d, [1] = %d, [2] = %d, [3] = %d\n", TriggerSta[0], TriggerSta[1], TriggerSta[2], TriggerSta[3]);

			TriggerDisplay[0] = CAM1;
			TriggerDisplay[1] = CAM2;
			TriggerDisplay[2] = CAM3;
			TriggerDisplay[3] = CAM4;
			
			for(i = 0;i < 4;i++)
			{
				if(TriggerSta[TriggerCheckQue[i]])//有触发
				{	
					if(TriggerDisplay[TriggerCheckQue[i]] == CAM1)
						{
							if(FootSwitchlongCount == 0)
							{
								printf("pelco_in\n");
								tTWC_Send(TWC_STA1, TWC_PELCO, (uint8_t *)&pelco_in[0], 7, 8);
							}
							FootSwitchlongCount++;
							if(FootSwitchlongCount >= 25)
							{
								FootSwitchlongCount = 0;
							}
							ZoomTriggerFlag[TriggerCheckQue[i]] = TRUE;
						}
						else if(TriggerDisplay[TriggerCheckQue[i]] == CAM4)
						{
							if(FootSwitchlongCount == 0)
							{
								printf("pelco_out\n");
								tTWC_Send(TWC_STA1, TWC_PELCO, (uint8_t *)&pelco_out[0], 7, 8);
							}
							FootSwitchlongCount++;
							if(FootSwitchlongCount >= 25)
							{
								FootSwitchlongCount = 0;
							}
							ZoomTriggerFlag[TriggerCheckQue[i]] = TRUE;
						}
						break;
				}
				else
				{
					if(ZoomTriggerFlag[TriggerCheckQue[i]])
					{
						printf("pelco_stop\n");
						ZoomTriggerFlag[TriggerCheckQue[i]] = FALSE;
						tTWC_Send(TWC_STA1, TWC_PELCO, (uint8_t *)&pelco_stop[0], 7, 8);
						FootSwitchlongCount = 0;
					}
				}
			}

		}
		osSemaphoreRelease(osUI_CuTriggerCtr);
		osDelay(50);
	}

}
//-----------------------------------------------------------------------
void Trigger_init(void)
{
	//初始化两个AD
	SADC_SetPinMode(SADC_CH3, SADC_PIN_ANALOG_INPUT_MODE);
	SADC_SetPinMode(SADC_CH4, SADC_PIN_ANALOG_INPUT_MODE);
	SADC_Enable();
	osDelay(500);//等待AD值稳定
	osThreadDef(TriggerCheck_Thread, TriggerCheck_Thread, osPriorityBelowNormal, 1, 1024);
	if(osThreadCreate(osThread(TriggerCheck_Thread), NULL) == NULL)
	{
			printd(DBG_ErrorLvl, "Create TouchCheck_Thread fail!\n");
			while(1);
	}	
	printf("Trigger_init\n");
}


