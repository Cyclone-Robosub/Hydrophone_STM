// file : usbd_hydro_if.c
#include "usbd_hydro_if.h"
#include "usbd_hydro.h"
#include "Signal_to_UDV_Main.h"
#include "QLPF.h"
#include <string.h>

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
static uint8_t seq_receive = 0;
//INT OUT Receive Main function
static int8_t HYDRO_Receive_FS(uint8_t *Buf, uint32_t *Len)
{
	USBD_HYDRO_SetRxBuffer(&hUsbDeviceFS, &Buf[0]);
	if(*Len == HYDRO_INT_OUT_PACKET_SIZE)
	{
	 	switch(Buf[0]){
			case (HYDRO_CMD_SET_FREQ):
				if(seq_receive == (uint8_t)(Buf[1] - 1)){
				is_BULK_IN_ENABLED = false;
				should_start = true;
				memcpy(&fq_desired, &Buf[HYDRO_ADDR_FREQ_KHZ], sizeof(fq_desired));
				seq_receive++;
				}
			break;
			case(HYDRO_CMD_CONTINUE):
				if(seq_receive == (uint8_t)(Buf[1] - 1)){
				is_BULK_IN_ENABLED = true;
				seq_receive++;
				break;}
			case(HYDRO_CMD_STOP):
				if(seq_receive == (uint8_t)(Buf[1] - 1)){
				should_start = false;
				seq_receive++;
				break;}
		} 	
	}	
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
