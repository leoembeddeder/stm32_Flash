#ifndef FLASHPROM_H_
#define FLASHPROM_H_

#include "main.h"
#include "string.h"
#include "stdio.h"

#define FlashSize 0x800


#define STARTADDR ((uint32_t)0x0801F800)         // 指定页面开头的地址，用作 EEPROM 的存储区将从该地址开始 指定了页面 No126，即将使用页面 126 和 127
//#define ENDMEMORY ((uint32_t)0x0801FC00 + 1024)  // 最后一页的地址加上它的大小，也就是说，它是 flash 最后一个单元格的地址。当搜索空闲空间到达此地址时，所有内存将被清除，写入将进入一个新的循环。

#define ENDMEMORY (STARTADDR + FlashSize*1 + FlashSize)



typedef	struct
  {
	uint8_t Parameter1;	// 1 byte
	uint16_t Parameter2;	// 1 byte
	uint8_t Parameter3;	// 2 byte
	uint8_t Parameter4;	// 4 byte
    uint8_t Parameter5;
	uint8_t Parameter6;
	uint8_t Parameter7;
	uint8_t Parameter8;
	uint16_t RES;
							// 8 byte = 2  32-bits words.  It's - OK
							// !!! Full size (bytes) must be a multiple of 4 !!!
  } tpSettings;



extern tpSettings settings;


extern tpSettings RDsettings;



#define SETTINGS_WORDS sizeof(tpSettings)/2


#define buffsize sizeof(tpSettings)


#define PAGES 2                                  // 要清理的页数
#define BUFFSIZE SETTINGS_WORDS                  // 将存储的数据堆叠到数组中并写入闪存。在这种情况下，数组大小由五个元素组成，四个元素用于有用data 的 ID 和 ID 的 ID 值，在最后一个 ID 中，您需要写入 0。也就是说，数组的大小必须根据有效负载的数量加上零的单元格来指定
#define DATAWIDTH 2                              // 是缓冲区元素的大小。如果是 16 位，2，如果是 32 位，4
#define WIDTHWRITE FLASH_TYPEPROGRAM_HALFWORD    // 函数中写入的参数。如果缓冲区元素是 16 位的，则保持原样，如果它是 32 位的，则定义FLASH_TYPEPROGRAM_WORD
#define DEBUG 1

typedef uint16_t myBuf_t;                        // 如果缓冲区元素是 16 位，则保持原样，如果是 32 位，则将 uint16_t 更改为 uint32_t


void erase_flash(void);
uint32_t flash_search_adress(uint32_t address, uint16_t cnt);
void write_to_flash(myBuf_t *buff);
void read_last_data_in_flash(myBuf_t *buff);

#endif /* FLASHPROM_H_ */
