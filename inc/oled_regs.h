#ifndef OLED_REGS_H
#define OLED_REGS_H

#define OLED_BUS_ADDR				0x3C

#define OLED_CTRL_CMD				0x00	//commands
#define OLED_CTRL_DATA				0x40	//data, pixels

#define OLED_CHARGE_PUMP			0x8D
#define OLED_CHARGE_PUMP_ON			0x14
#define OLED_DISPLAY_ON				0xAF
#define OLED_DISPLAY_OFF			0xAE
#define OLED_ALL_PIXELS_ON			0xA5
#define OLED_SHOW_RAM				0xA4
#define OLED_SEGMENT_REMAP			0xA1
#define OLED_COM_SCAN_DIRECTION		0xC8


#define OLED_ADDR_MODE				0x20
#define OLED_SET_COLUMNS			0x21
#define OLED_SET_PAGES				0x22

#endif