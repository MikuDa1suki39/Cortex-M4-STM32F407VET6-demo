#include "main.h"

int main(void)
{
	borad_func_init();

	welcome_page_display();

	wifi_init();
	wifi_page_display();
	wifi_wait_connet();

	main_loop_init();
	main_page_display();
	while (1)
	{
		main_loop();
	}
}