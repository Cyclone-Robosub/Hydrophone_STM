// file : usbd_hydro_if.c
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
	USBD_HYDRO_SetTxBuffer(&hUsbDeviceFS, UserTxBufferFS, 0);
	USBD_HYDRO_Set_RxBuffer(&husbDeviceFS, UserRxBufferFS);
       return (USBD_OK);	
}
static int8_t HYDRO_DeInit_FS(void)
{
  /* USER CODE BEGIN 4 */
  return (USBD_OK);
  /* USER CODE END 4 */
}
static int8_t HYDRO_Receive_FS(uint8_t *Buf, uint32_t *Len)
{
	USBD_HYDRO_SetRXBuffer(&hUsbDeviceFS, &Buf[0]);
	USBD_HYDRO_ReceivePacket(&hUsbDeviceFS);
	return (USBD_OK);
}
static int8_t HYDRO_Transmit_Cplt_FS(uint8_t *pbuf, uint32_t *Len, uint8_t epnum){
UNUSED(Buf);
UNUSED(Len);
UNUSED(epnum);
return USBD_OK;
}
 

uint8_t HYDRO_BULK_Transmit_FS(uint8_t* Buf, uint16_t Len)
{
  uint8_t result = USBD_OK;
  /* USER CODE BEGIN 7 */
  USBD_HYDRO_HandleTypeDef *h_hydro = (USBD_HYDRO_HandleTypeDef*)hUsbDeviceFS.pClassData;
  if (h_hydro->TxState != 0){
    return USBD_BUSY;
  }
  USBD_HYDRO_SetTxBuffer(&hUsbDeviceFS, Buf, Len);
  result = USBD_HYDRO_BULK_TransmitPacket(&hUsbDeviceFS);
  /* USER CODE END 7 */
  return result;
}

uint8_t HYDRO_INT_Transmit_FS(uint8_t* Buf, uint16_t Len)
{

  uint8_t result = USBD_OK;
  /* USER CODE BEGIN 7 */
  USBD_HYDRO_HandleTypeDef *h_hydro = (USBD_HYDRO_HandleTypeDef*)hUsbDeviceFS.pClassData;
  if (h_hydro->TxState != 0){
    return USBD_BUSY;
  }
  USBD_HYDRO_SetTxBuffer(&hUsbDeviceFS, Buf, Len);
  result = USBD_HYDRO_INT_TransmitPacket(&hUsbDeviceFS);
  /* USER CODE END 7 */
  return result;
}
