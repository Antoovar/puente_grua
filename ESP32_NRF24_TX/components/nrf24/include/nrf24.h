
#ifndef NRF24_H
#define NRF24_H

#include <driver/spi_master.h>

void nrf24_init(spi_device_handle_t spi);
void nrf24_set_tx_mode(void);
void nrf24_set_rx_mode(void);
bool nrf24_send(uint8_t *data, size_t len);
bool nrf24_receive(uint8_t *data, size_t len);

#endif // NRF24_H
