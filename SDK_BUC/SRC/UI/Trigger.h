#ifndef __TRIGGRT_H
#define __TRIGGRT_H

#include "TIMER.h"
#include "stdio.h"
#include "SADC.h"
#include "_510PF.h"
#include "APP_CFG.h"
#include "UI_BUCCU[AHD].h"


//#define TRIGGER_CAM1 ((uwSADC_GetReport(SADC_CH1) > 456 && uwSADC_GetReport(SADC_CH1) < 576) || (uwSADC_GetReport(SADC_CH1) > 338 && uwSADC_GetReport(SADC_CH1) < 458))
//#define TRIGGER_CAM2 ((uwSADC_GetReport(SADC_CH1) > 583 && uwSADC_GetReport(SADC_CH1) < 703) || (uwSADC_GetReport(SADC_CH1) > 338 && uwSADC_GetReport(SADC_CH1) < 458))
//#define TRIGGER_CAM3 ((uwSADC_GetReport(SADC_CH2) > 456 && uwSADC_GetReport(SADC_CH2) < 576) || (uwSADC_GetReport(SADC_CH2) > 338 && uwSADC_GetReport(SADC_CH2) < 458))
//#define TRIGGER_CAM4 ((uwSADC_GetReport(SADC_CH2) > 583 && uwSADC_GetReport(SADC_CH2) < 703) || (uwSADC_GetReport(SADC_CH2) > 338 && uwSADC_GetReport(SADC_CH2) < 458))

#define TRIGGER_CAM1 ((uwSADC_GetReport(SADC_CH3) > 456 && uwSADC_GetReport(SADC_CH3) < 576) || (uwSADC_GetReport(SADC_CH3) > 338 && uwSADC_GetReport(SADC_CH3) < 458))
#define TRIGGER_CAM2 ((uwSADC_GetReport(SADC_CH3) > 583 && uwSADC_GetReport(SADC_CH3) < 703) || (uwSADC_GetReport(SADC_CH3) > 338 && uwSADC_GetReport(SADC_CH3) < 458))
#define TRIGGER_CAM3 ((uwSADC_GetReport(SADC_CH4) > 456 && uwSADC_GetReport(SADC_CH4) < 576) || (uwSADC_GetReport(SADC_CH4) > 338 && uwSADC_GetReport(SADC_CH4) < 458))
#define TRIGGER_CAM4 ((uwSADC_GetReport(SADC_CH4) > 583 && uwSADC_GetReport(SADC_CH4) < 703) || (uwSADC_GetReport(SADC_CH4) > 338 && uwSADC_GetReport(SADC_CH4) < 458))


typedef struct TRIGGER_INF_S
{
	UI_CamNum_t tUI_ViewSel;
	
}TRIGGER_EVENT_t;

extern TRIGGER_EVENT_t Trigger_View;
extern osMessageQId UI_EventQueue;

void Trigger_init(void);

#endif
