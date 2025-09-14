#ifndef __APP_H__
#define __APP_H__

#define APP_VERSION "v1.0"
#define WIFI_SSID "LastOrder"
#define WIFI_PASSWD "sbsbsb940"

void wifi_init(void);
void wifi_wait_connet(void);

void main_loop_init(void);
void main_loop(void);

#endif /* __APP_H__ */