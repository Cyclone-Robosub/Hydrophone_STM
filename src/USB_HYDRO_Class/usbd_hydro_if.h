#ifndef __USBD_HYDRO_IF_H__
#define __USBD_HYDRO_IF_H__
#ifdef __cplusplus
extern "C" {
#endif

#include "usbd_hydro.h"

#define APP_RX_DATA_SIZE 2048
#define APP_TX_DATA_SIZE 2048

extern USBD_HYDRO_ItfTypeDef USBD_Interface_fops_FS_hydro;
uint8_t HYDRO_BULK_Transmit_FS(uint8_t * Buf, uint16_t len);
uint8_t HYDRO_INT_Transmit_FS(uint8_t * Buf, uint16_t len);
#ifdef __cplusplus
}
#endif

#endif /* __USBD_HYDRO_IF_H__ */

