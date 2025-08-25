#ifndef _AT24CXX_I2C_H
#define _AT24CXX_I2C_H

void at24c_init(void);
bool at24c_page_write(uint32_t ramaddress, uint8_t data[], uint32_t length);
bool at24c_page_read(uint32_t ramaddress, uint8_t data[], uint32_t length);

#endif // ! _AHT24CXX_I2C_H