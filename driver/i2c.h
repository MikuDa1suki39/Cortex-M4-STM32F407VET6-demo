#ifndef _I2C_H
#define _I2C_H

void at24ci2c_init(void);
bool at24ci2c_write(uint16_t deviceaddress, uint16_t ramaddress, uint8_t data[], uint32_t length);
bool at24ci2c_read(uint16_t deviceaddress, uint16_t ramaddress, uint8_t data[], uint32_t length);

#endif // ! _I2C_H