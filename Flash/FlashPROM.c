#include "FlashPROM.h"

extern CRC_HandleTypeDef hcrc;
extern UART_HandleTypeDef huart1;
extern uint32_t res_addr;


////////////////////////   /////////////////////////////
void erase_flash(void)
{
	static FLASH_EraseInitTypeDef EraseInitStruct;     //

	EraseInitStruct.TypeErase = FLASH_TYPEERASE_PAGES; // 
	EraseInitStruct.PageAddress = STARTADDR;
	EraseInitStruct.NbPages = PAGES;
	//EraseInitStruct.Banks = FLASH_BANK_1; // FLASH_BANK_2
	uint32_t page_error = 0; // 
	HAL_FLASH_Unlock(); // 

	if(HAL_FLASHEx_Erase(&EraseInitStruct, &page_error) != HAL_OK)
	{
		uint32_t er = HAL_FLASH_GetError();
		printf("ER %lu\n", er);
	}
	else
	{
		printf("Erase OK-----------------------------------------------------\r\n");
	}

	HAL_FLASH_Lock();
}

//////////////////////// ПОИСК СВОБОДНЫХ ЯЧЕЕК /////////////////////////////
uint32_t flash_search_adress(uint32_t address, uint16_t cnt)
{
	uint16_t count_byte = cnt;

	while(count_byte)
	{
		if(0xFF == *(uint8_t*)address++) count_byte--;
		else count_byte = cnt;

		if(address == ENDMEMORY - 1) // 
		{
			erase_flash();        // 
			printf("New cicle---------------------------------------------------\r\n");
			return STARTADDR;     //
		}
	}

	return address -= cnt;
}

////////////////////////   /////////////////////////////
void write_to_flash(myBuf_t *buff)
{
	res_addr = flash_search_adress(res_addr, BUFFSIZE * DATAWIDTH); // 
	printf("res_addr = --------------------------------------------------   0x%x\r\n",res_addr);

	////////////////////////  ////////////////////////////
	HAL_FLASH_Unlock(); // 

	for(uint16_t i = 0; i < BUFFSIZE; i++)
	{
		if(HAL_FLASH_Program(WIDTHWRITE, res_addr, buff[i]) != HAL_OK)
		{
			uint32_t er = HAL_FLASH_GetError();
			printf("ER %lu\n", er);
		}

		res_addr = res_addr + DATAWIDTH;
	}

	HAL_FLASH_Lock(); // 

	////////////////////////  ////////////////////////
	uint32_t crcbuff[BUFFSIZE] = {0,};

	for(uint16_t i = 0; i < BUFFSIZE; i++) crcbuff[i] = (uint32_t)buff[i]; // 
	uint32_t sum1 = HAL_CRC_Calculate(&hcrc, (uint32_t*)crcbuff, BUFFSIZE); // 

	buff[0] = 0;
	read_last_data_in_flash(buff); // 

	for(uint16_t i = 0; i < BUFFSIZE; i++) crcbuff[i] = (uint32_t)buff[i];

	uint32_t sum2 = HAL_CRC_Calculate(&hcrc, (uint32_t*)crcbuff, BUFFSIZE); // 

	printf("The check numbers are %lu %lu\r\n", sum1, sum2);

	if(sum1 != sum2) // 
	{
		printf("Write buff ERROR \r\n");
		return;
	}
	//////////////////////// конец проверки записанного ////////////////////////

	printf("Write buff OK \r\n");
}

////////////////////////  /////////////////////////////
void read_last_data_in_flash(myBuf_t *buff)
{
	if(res_addr == STARTADDR)
	{
		printf("Flash empty             ------------------    \r\n");
		return;
	}

	uint32_t adr = res_addr - BUFFSIZE * DATAWIDTH; // 
	printf("The address for reading the latest flash data is:              ------------------   0x%x\r\n",adr);

	for(uint16_t i = 0; i < BUFFSIZE; i++)
	{
		buff[i] = *(myBuf_t*)adr; // 
		adr = adr + DATAWIDTH;
	}
}
