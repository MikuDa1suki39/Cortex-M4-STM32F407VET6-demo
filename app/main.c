#include "main.h"

#define EEROM_SN_OFFSET 0
#define EEROM_BOOT_COUNT 32

int main(void)
{
	board_init();
	usart_init();
	
	at24c_init();

	const char default_sn[] = "at24_1234";
	char sn[17];

	if (at24c_page_read(0, (uint8_t *)sn, 17))
	{
		if (memcmp(default_sn, sn, 5) == 0)
		{
			printf("board sn:%s\r\n", sn);
		}
		else
		{
			if (!at24c_page_write(EEROM_SN_OFFSET, (uint8_t *)default_sn, sizeof(default_sn)))
			{
				printf("writefail!\r\n");
			}
		}
	}
	else
	{
		printf("readfail!\r\n");
	}

	union
	{
		uint32_t value;
		uint8_t data[4];
	} boot_count;

	if (at24c_page_read(EEROM_BOOT_COUNT, boot_count.data, sizeof(boot_count)))
	{
		if (boot_count.value < 100 * 10000)
		{
			boot_count.value++;
		}
		else
		{
			boot_count.value = 0;
		}
		at24c_page_write(EEROM_BOOT_COUNT, boot_count.data, sizeof(boot_count));
		printf("boot count%s\r\n", boot_count.value);
	}
	else
	{
		printf("erromfail!\r\n");
	}
	
	while (1)
	{
	}
}