#ifndef _SELFBUILD_CORRECT_SENSOR_H
#define _SELFBUILD_CORRECT_SENSOR_H

#include "headfile.h"

/* Flash-page addresses are board-specific and intentionally not published.
 * Define FLASH_SAVE_MCP41_1 ... FLASH_SAVE_MCP41_5 in your private platform layer.
 */
#ifndef FLASH_SAVE_MCP41_1
#error "Define FLASH_SAVE_MCP41_1 in your board configuration."
#endif
#ifndef FLASH_SAVE_MCP41_2
#error "Define FLASH_SAVE_MCP41_2 in your board configuration."
#endif
#ifndef FLASH_SAVE_MCP41_3
#error "Define FLASH_SAVE_MCP41_3 in your board configuration."
#endif
#ifndef FLASH_SAVE_MCP41_4
#error "Define FLASH_SAVE_MCP41_4 in your board configuration."
#endif
#ifndef FLASH_SAVE_MCP41_5
#error "Define FLASH_SAVE_MCP41_5 in your board configuration."
#endif


#define ADC_R_R_Min_8bit 100//五电感最小值
#define ADC_R_Min_8bit   70
#define ADC_M_Min_8bit  100
#define ADC_L_Min_8bit   70
#define ADC_L_L_Min_8bit 100
//#define ADC_M2_Min_8bit   100

extern void Correct_Sensor(void);
extern void Normalized_MCP41(void);
extern void Correct_CCD(void);
extern void Normalized_CCD(void);


#endif
