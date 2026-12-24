#include "usbd_hydro_if.h"
#include "usbd_hydro.h"


/* Create buffer for reception and transmission           */
/* It's up to user to redefine and/or remove those define */
/** Received data over USB are stored in this buffer      */
uint8_t UserRxBufferFS[APP_RX_DATA_SIZE];

/** Data to send over USB HYDRO are stored in this buffer   */
uint8_t UserTxBufferFS[APP_TX_DATA_SIZE];

extern USBD_HandleTypeDef hUsbDeviceFs;

static int8_t HYDRO_Init_FS(void);
static int8_t HYDRO_DeInit_FS(void);
static int8_t HYDRO_Control_FS(uint8_t cmd, uint8_t *pbuf, uint16_t length);
static int8_t HYDRO_Receive_FS(uint8_t *pbuf, uint32_t *Len);
static int8_t HYDRO_TransmitCplt_FS(uint8_t *pbuf, uint32_t *Len, uint8_t epnum);

USBD_HYDRO_ItfTypeDef USBD_Interface_fops_FS = {HYDRO_Init_FS, HYDRO_DeInit_FS,
                                              HYDRO_Control_FS, HYDRO_Receive_FS,
                                              HYDRO_TransmitCplt_FS};

static int8_t HYDRO_Init_FS(void)
{
	USBD_HYDRO_HandleTypeDef *h_hydro = (USBD_HYDRO_HandleTypeDef *)(&hUsbDeviceFs)->pClassData;

}