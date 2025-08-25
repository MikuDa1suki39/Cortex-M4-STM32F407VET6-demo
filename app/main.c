#include "main.h"

#define EEPROM_SN_OFFSET 0
#define EEPROM_BOOT_COUNT 30

int main()
{
	at24ci2c_init();
	usart_init();

	const char default_sn[] = "mhdev_1234567890";
	char sn[17];

	if (at24c_ramdom_read(EEPROM_SN_OFFSET, (uint8_t *)sn, 17))
	{
		if (memcmp(default_sn, sn, 6) == 0)
		{
			printf("board sn:%s\r\n", sn);
		}
		else
		{
			printf("[WARN] eeprom rewrite default sn:%s\r\n", default_sn);
			if (!at24c_ramdom_write(EEPROM_SN_OFFSET, (uint8_t *)default_sn, 17))
			{
				printf("[ERROR] eeprom write default sn failed\r\n");
			}
		}
	}
	else
	{
		printf("[ERROR] eeprom read sn failed\r\n");
	}

	union
	{
		uint32_t value;
		uint8_t data[4];
	} boot_count;

	if (at24c_ramdom_read(EEPROM_BOOT_COUNT, boot_count.data, sizeof(boot_count)))
	{
		if (boot_count.value < 100 * 1000)
		{
			boot_count.value++;
		}
		else
		{
			boot_count.value = 0;
		}
		printf("boot count: %u\r\n", boot_count.value);

		if (!at24c_ramdom_write(EEPROM_BOOT_COUNT, boot_count.data, sizeof(boot_count)))
		{
			printf("[ERROR] eeprom write boot count failed\r\n");
		}
	}
	else
	{
		printf("[ERROR] eeprom read boot count failed\r\n");
	}

	while (1)
	{
	}
}
