#include "main.h"

static void main_init(void *parameter)
{
	borad_func_init();

	ui_init();

	welcome_page_display();

	printf("current app version:v1.0\n");

	wifi_init();
	wifi_page_display();
	wifi_wait_connet();

	main_page_display();
	main_loop_init();

	vTaskDelete(NULL);
}

int main(void)
{
	board_init();

	workqueue_init();

	xTaskCreate(main_init, "main_init", 1024, NULL, 9, NULL);

	vTaskStartScheduler();
	while (1)
	{
		;
	}
}