/**
 ******************************************************************************
 * @file    usbd_HYDRO.h
 * @author  Tanishq Dwivedi
 * @brief   Header file for the usbd_HYDRO_core.c file.
 ******************************************************************************
 * @attention
 *
 * <h2><center>&copy; Copyright (c) 2015 STMicroelectronics.
 * All rights reserved.</center></h2>
 *
 * This software component is licensed by ST under Ultimate Liberty license
 * SLA0044, the "License"; You may not use this file except in compliance with
 * the License. You may obtain a copy of the License at:
 *                      www.st.com/SLA0044
 *
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __USB_HYDRO_CORE_H
#define __USB_HYDRO_CORE_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "usbd_ioreq.h"

/** @addtogroup STM32_USB_DEVICE_LIBRARY
 * @{
 */

/** @defgroup usbd_hydro
 * @brief This file is the header file for usbd_hydro.c
 * @{
 */

/** @defgroup USBD_hydro_Exported_Defines
 * @{
 */
#define HYDRO_BULK_IN_EP		0x81U //EP1 for Bulk ping data IN 
#define HYDRO_INT_OUT_EP		0x02U //Frequency command 
#define HYDRO_INT_IN_EP			0x82U // First data 

#define HYDRO_INT_BINTERVAL 	0x50U

#define HYDRO_BULK_MAX_PACKET_SIZE 		64U
#define HYDRO_INT_MAX_PACKET_SIZE		64U

#define HYDRO_BULK_IN_PACKET_SIZE 		HYDRO_BULK_MAX_PACKET_SIZE
#define HYDRO_INT_OUT_PACKET_SIZE		HYDRO_INT_MAX_PACKET_SIZE


#define HYDRO_EPIN_ADDR 0x81U
#define HYDRO_EPIN_SIZE 0x10U

#define USB_HYDRO_CONFIG_DESC_SIZ 64U

/**
 * @}
 */

/** @defgroup USBD_CORE_Exported_TypesDefinitions
 * @{
 */

/**
 * @}
 */
typedef struct {
  uint32_t bitrate;
  uint8_t format;
  uint8_t paritytype;
  uint8_t datatype;
} USBD_HYDRO_LineCodingTypeDef;

typedef struct _USBD_HYDRO_Itf {
  int8_t (*Init)(void);
  int8_t (*DeInit)(void);
  int8_t (*Control)(uint8_t cmd, uint8_t *pbuf, uint16_t length);
  int8_t (*Receive)(uint8_t *Buf, uint32_t *Len);
  int8_t (*TransmitCplt)(uint8_t *Buf, uint32_t *Len, uint8_t epnum);
} USBD_HYDRO_ItfTypeDef;

typedef struct {
  uint32_t data[HYDRO_BULK_IN_PACKET_SIZE / 4U]; /* Force 32bits alignment */
  uint8_t CmdOpCode;
  uint8_t CmdLength;
  uint8_t *RxBuffer;
  uint8_t *TxBuffer;
  uint32_t RxLength;
  uint32_t TxLength;

  __IO uint32_t TxState;
  __IO uint32_t RxState;
} USBD_HYDRO_HandleTypeDef;

typedef struct{
	uint8_t cmd;
	uint8_t seq;
	uint16_t length;
	float freq_khz;
} USBD_HYDRO_INT_OUT_MSG_TYPE_DEF;

typedef enum 
{
    HYDRO_CMD_SET_FREQ = 0U,
    HYDRO_CMD_CONTINUE,
    HYDRO_CMD_STOP,
} HYDRO_CMD_TypeDef;

#define HYDRO_ADDR_FREQ_KHZ	4
typedef struct {
	float UDV[3];
	uint8_t seq;
} USBD_HYDRO_IN_MSG_TYPE_DEF;

/** @defgroup USBD_CORE_Exported_Macros
 * @{
 */

/**
 * @}
 */

/** @defgroup USBD_CORE_Exported_Variables
 * @{
 */

extern USBD_ClassTypeDef USBD_HYDRO_ClassDriver;
#define USBD_HYDRO_CLASS &USBD_HYDRO_ClassDriver
/**
 * @}
 */

/** @defgroup USB_CORE_Exported_Functions
 * @{
 */
/**
 * @}
 */
uint8_t USBD_HYDRO_RegisterInterface(USBD_HandleTypeDef *pdev,
                                   USBD_HYDRO_ItfTypeDef *fops);

uint8_t USBD_HYDRO_SetTxBuffer(USBD_HandleTypeDef *pdev, uint8_t *pbuff,
                             uint32_t length);

uint8_t USBD_HYDRO_SetRxBuffer(USBD_HandleTypeDef *pdev, uint8_t *pbuff);
uint8_t USBD_HYDRO_INT_ReceivePacket(USBD_HandleTypeDef *pdev);
uint8_t USBD_HYDRO_BULK_TransmitPacket(USBD_HandleTypeDef *pdev);
uint8_t USBD_HYDRO_INT_TransmitPacket(USBD_HandleTypeDef *pdev);

typedef struct {
}

#ifdef __cplusplus
}
#endif

#endif /* __USB_HYDRO_CORE_H */
/**
 * @}
 */

/**
 * @}
 */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
