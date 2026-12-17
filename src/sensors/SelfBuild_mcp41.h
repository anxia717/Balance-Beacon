/*!
 * @file       mcp41.h
 * @brief      mcp41数字电位器函数实现(带OLED版本)
 * @author     llm
 */
#ifndef __SELFBUILD_MCP41_H
#define __SELFBUILD_MCP41_H

#include "headfile.h"

/* Board-specific pin mapping is intentionally external to this repository.
 * Define MCP41_SCK and MCP41_SDA in your private board configuration.
 */
#ifndef MCP41_SCK
#error "Define MCP41_SCK in your board configuration."
#endif
#ifndef MCP41_SDA
#error "Define MCP41_SDA in your board configuration."
#endif
#define SPI_MCP41_SCKL	gpio_set(MCP41_SCK, 0)
#define SPI_MCP41_SCKH	gpio_set(MCP41_SCK, 1)
#define SPI_MCP41_SDAL	gpio_set(MCP41_SDA, 0)
#define SPI_MCP41_SDAH	gpio_set(MCP41_SDA, 1)


void MCP41_Init(void);
void MCP41_SetCmd(uint8 Set_Num ,uint8 data);
uint8 MCP41_SetValue(uint8 Set_Num, uint8 Ask_Value);

#endif
