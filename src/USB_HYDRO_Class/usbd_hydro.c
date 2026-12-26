/**
 ******************************************************************************
 * @file    usbd_HYDRO.c
 * @author  MCD Application Team
 * @brief   This file provides the HID core functions.
 *
 * @verbatim
 *
 *          ===================================================================
 *                                HYDRO Class  Description
 *          ===================================================================
 *
 *
 *
 *
 *
 *
 * @note     In HS mode and when the DMA is used, all variables and data
 *structures dealing with the DMA during the transaction process should be
 *32-bit aligned.
 *
 *
 *  @endverbatim
 *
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

/* Includes ------------------------------------------------------------------*/
#include "usbd_hydro.h"
#include "usbd_ctlreq.h"

/** @addtogroup STM32_USB_DEVICE_LIBRARY
 * @{
 */

/** @defgroup USBD_HYDRO
 * @brief usbd core module
 * @{
 */

/** @defgroup USBD_HYDRO_Private_TypesDefinitions
 * @{
 */
/**
 * @}
 */

/** @defgroup USBD_HYDRO_Private_Defines
 * @{
 */

/**
 * @}
 */

/** @defgroup USBD_HYDRO_Private_Macros
 * @{
 */

/**
 * @}
 */

/** @defgroup USBD_HYDRO_Private_FunctionPrototypes
 * @{
 */

static uint8_t USBD_HYDRO_Init(USBD_HandleTypeDef *pdev, uint8_t cfgidx);
static uint8_t USBD_HYDRO_DeInit(USBD_HandleTypeDef *pdev, uint8_t cfgidx);
static uint8_t USBD_HYDRO_Setup(USBD_HandleTypeDef *pdev,
                                   USBD_SetupReqTypedef *req);

static uint8_t USBD_HYDRO_DataIn(USBD_HandleTypeDef *pdev, uint8_t epnum);
static uint8_t USBD_HYDRO_DataOut(USBD_HandleTypeDef *pdev, uint8_t epnum);

static uint8_t USBD_HYDRO_EP0_RxReady(USBD_HandleTypeDef *pdev);
static uint8_t USBD_HYDRO_EP0_TxReady(USBD_HandleTypeDef *pdev);

static uint8_t USBD_HYDRO_SOF(USBD_HandleTypeDef *pdev);

static uint8_t *USBD_HYDRO_GetFS_CfgDesc(uint16_t *length);


static uint8_t *USBD_HYDRO_GetDeviceQualifierDesc(uint16_t *length);
/**
 * @}
 */

/** @defgroup USBD_HYDRO_Private_Variables
 * @{
 */

USBD_ClassTypeDef USBD_HYDRO_ClassDriver = {
    USBD_HYDRO_Init,
    USBD_HYDRO_DeInit,
    USBD_HYDRO_Setup,
    USBD_HYDRO_EP0_TxReady,
    USBD_HYDRO_EP0_RxReady,
    USBD_HYDRO_DataIn,
    USBD_HYDRO_DataOut,
    USBD_HYDRO_SOF,
    NULL,
    NULL,
    NULL.
    USBD_HYDRO_GetFS_CfgDesc,
    NULL,    
USBD_HYDRO_GetDeviceQualifierDesc,
};

#if defined(__ICCARM__) /*!< IAR Compiler */
#pragma data_alignment = 4
#endif
/* USB HYDRO device Configuration Descriptor */
__ALIGN_BEGIN static uint8_t
    USBD_HYDRO_CfgDesc[USB_HYDRO_CONFIG_DESC_SIZ] __ALIGN_END = {
        0x09, /* bLength: Configuration Descriptor size */
        USB_DESC_TYPE_OTHER_SPEED_CONFIGURATION, /* bDescriptorType:
                                                    Configuration */
        USB_HYDRO_CONFIG_DESC_SIZ,
        /* wTotalLength: Bytes returned */
        0x00, 0x01, /*bNumInterfaces: 1 interface*/
        0x01,       /*bConfigurationValue: Configuration value*/
        0x02,       /*iConfiguration: Index of string descriptor describing the
                       configuration*/
        0xC0,       /*bmAttributes: bus powered and Supports Remote Wakeup */
        0x32,       /*MaxPower 100 mA: this current is used for detecting Vbus*/
        /* 09 */

        /**********  Descriptor of HYDRO interface 0 Alternate setting 0
           **************/

};

#if defined(__ICCARM__) /*!< IAR Compiler */
#pragma data_alignment = 4
#endif
/* USB Standard Device Descriptor */
__ALIGN_BEGIN static uint8_t
    USBD_HYDRO_DeviceQualifierDesc[USB_LEN_DEV_QUALIFIER_DESC] __ALIGN_END =
        {
            USB_LEN_DEV_QUALIFIER_DESC,
            USB_DESC_TYPE_DEVICE_QUALIFIER,
            0x00,
            0x02,
            0x00,
            0x00,
            0x00,
            0x40,
            0x01,
            0x00,
};

/**
 * @}
 */

/** @defgroup USBD_HYDRO_Private_Functions
 * @{
 */

/**
 * @brief  USBD_HYDRO_Init
 *         Initialize the HYDRO interface
 * @param  pdev: device instance
 * @param  cfgidx: Configuration index
 * @retval status
 */
static uint8_t USBD_HYDRO_Init(USBD_HandleTypeDef *pdev, uint8_t cfgidx) {
  UNUSED(cfgids);
  USBD_HYDRO_HandleTypeDef *h_hydro;
  h_hydro = USBD_Hydro_malloc();

  if(h_hydro == NULL)
  {
	pdev->pClassData = NULL;
	return (uint8_t)USBD_EMEM;
  }

  //place back into out of scope memory for later use.
  pdev->pClassData = (void *)h_hydro;
/* OPEN EP INT IN */
  (void)USBD_LL_OpenEP(pdev, HYDRO_INT_IN_EP, USBD_EP_TYPE_INTR, HYDRO_INT_OUT_PACKET_SIZE);

  if (pdev->ep_in[HYDRO_INT_IN_EP & 0xFU].is_used == 1U){
    return (uint8_t)USBD_FAIL;
  }
   pdev->ep_in[HYDRO_INT_IN_EP & 0xFU].is_used = 1U;
   pdev->ep_out[HYDRO_INT_IN_EP &0xFU].bInterval = HYDRO_INT_BINTERVAL;  
  /* OPEN EP BULK IN */
  (void)USBD_LL_OpenEP(pdev, HYDRO_BULK_IN_EP, USBD_EP_TYPE_BULK, HYDRO_BULK_IN_PACKET_SIZE);
  if (pdev->ep_in[HYDRO_BULK_IN_EP & 0xFU].is_used == 1U){
    return (uint8_t)USBD_FAIL;
  }
   pdev->ep_in[HYDRO_BULK_IN_EP & 0xFU].is_used = 1U;  

  /* OPEN EP INTR OUT*/
  (void)USBD_LLOpenEP(pdev, HYDRO_INT_OUT_EP, USBD_EP_TYPE_INTR, HYDRO_INT_OUT_PACKET_SIZE);
  pdev->ep_out[HYDRO_INT_OUT_EP & 0xFU].is_used = 1U;
  pdev->ep_out[HYDRO_INT_OUT_EP & 0xFU].bInterval = HYDRO_INT_BINTERVAL;

  ((USBD_HYDRO_ItfTypeDef *)pdev->pUserData)->Init();
  h_hydro->TxState = 0U;
  h_hydro->RxState = 0U;
	//Prepareing to recieve the first INT desired freq
  (void)USBD_LL_PrepareReceive(pdev, HYDRO_INT_OUT_EP, h_hydro->RxBuffer, HYDRO_INT_OUT_PACKET_SIZE);

  return (uint8_t)USBD_OK;
}

/**
 * @brief  USBD_HYDRO_Init
 *         DeInitialize the HYDRO layer
 * @param  pdev: device instance
 * @param  cfgidx: Configuration index
 * @retval status
 */
static uint8_t USBD_HYDRO_DeInit(USBD_HandleTypeDef *pdev, uint8_t cfgidx) {

  return (uint8_t)USBD_OK;
}

/**
 * @brief  USBD_HYDRO_Setup
 *         Handle the HYDRO specific requests
 * @param  pdev: instance
 * @param  req: usb requests
 * @retval status
 */
static uint8_t USBD_HYDRO_Setup(USBD_HandleTypeDef *pdev,
                                   USBD_SetupReqTypedef *req) {
  USBD_StatusTypeDef ret = USBD_OK;
  USBD_HYDRO_HandleTypeDef *h_hydro = (USBD_HYDRO_HandleTypeDef *) pdev->pClassData;
  uint8_t ifalt = 0U;

  if(h_hydro == NULL){
    return (uint8_t)USBD_FAIL;
  }
  switch (req->bmRequest & USB_REQ_TYPE_MASK) {

  case USB_REQ_TYPE_STANDARD:
    switch (req->bRequest) {

      case USB_REQ_GET_STATUS:
        //Need to talk with Electrical Team.
        if(pdev->dev_state == USBD_STATE_CONFIGURED){
          (void)USBD_CtlSendData(pdev, 0x0, 0x2);
        } else {
          USBD_CtlError(pdev, req);
          ret = USBD_FAIL;
        }
        break;



      case USB_REQ_SET_
      default:
        USBD_CtlError(pdev, req);
        ret = USBD_FAIL;
        break;
    }
    break;

  case USB_REQ_TYPE_CLASS:
    switch (req->bRequest) {
    default:
      USBD_CtlError(pdev, req);
      ret = USBD_FAIL;
      break;
    }
    break;

  default:
    USBD_CtlError(pdev, req);
    ret = USBD_FAIL;
    break;
  }

  return (uint8_t)ret;
}

/**
 * @brief  USBD_HYDRO_GetCfgDesc
 *         return configuration descriptor
 * @param  length : pointer data length
 * @retval pointer to descriptor buffer
 */
static uint8_t *USBD_HYDRO_GetCfgDesc(uint16_t *length) {
  *length = (uint16_t)sizeof(USBD_HYDRO_CfgDesc);
  return USBD_HYDRO_CfgDesc;
}

/**
 * @brief  DeviceQualifierDescriptor
 *         return Device Qualifier descriptor
 * @param  length : pointer data length
 * @retval pointer to descriptor buffer
 */
uint8_t *USBD_HYDRO_DeviceQualifierDescriptor(uint16_t *length) {
  *length = (uint16_t)sizeof(USBD_HYDRO_DeviceQualifierDesc);
  return USBD_HYDRO_DeviceQualifierDesc;
}

/**
 * @brief  USBD_HYDRO_DataIn
 *         handle data IN Stage
 * @param  pdev: device instance
 * @param  epnum: endpoint index
 * @retval status
 */
static uint8_t USBD_HYDRO_DataIn(USBD_HandleTypeDef *pdev, uint8_t epnum) {
  USBD_HYDRO_HandleTypeDef *h_hydro;
  PCD_HandleTypeDef *hpcd = pdev->pData;

  if (pdev->pClassData == NULL)
  {
    return (uint8_t)USBD_FAIL;
  }

  h_hydro = (USBD_HYDRO_HandleTypeDef *)pdev->pClassData;

  if ((pdev->ep_in[epnum].total_length > 0U) &&
      ((pdev->ep_in[epnum].total_length % hpcd->IN_ep[epnum].maxpacket) == 0U))
  {
    /* Update the packet total length */
    pdev->ep_in[epnum].total_length = 0U;

    /* Send ZLP */
    (void)USBD_LL_Transmit(pdev, epnum, NULL, 0U);
  }
  else
  {
    h_hydro->TxState = 0U;

    if (((USBD_HYDRO_ItfTypeDef *)pdev->pUserData)->TransmitCplt != NULL)
    {
      ((USBD_HYDRO_ItfTypeDef *)pdev->pUserData)->TransmitCplt(h_hydro->TxBuffer, &h_hydro->TxLength, epnum);
    }
  }

  return (uint8_t)USBD_OK;
	
  return (uint8_t)USBD_OK;
}

/**
 * @brief  USBD_HYDRO_EP0_RxReady
 *         handle EP0 Rx Ready event
 * @param  pdev: device instance
 * @retval status
 */
static uint8_t USBD_HYDRO_EP0_RxReady(USBD_HandleTypeDef *pdev) {

  return (uint8_t)USBD_OK;
}

/**
 * @brief  USBD_HYDRO_EP0_TxReady
 *         handle EP0 TRx Ready event
 * @param  pdev: device instance
 * @retval status
 */
static uint8_t USBD_HYDRO_EP0_TxReady(USBD_HandleTypeDef *pdev) {

  return (uint8_t)USBD_OK;
}

/**
 * @brief  USBD_HYDRO_SOF
 *         handle SOF event
 * @param  pdev: device instance
 * @retval status
 */
static uint8_t USBD_HYDRO_SOF(USBD_HandleTypeDef *pdev) {

  return (uint8_t)USBD_OK;
}

/**
 * @brief  USBD_HYDRO_IsoINIncomplete
 *         handle data ISO IN Incomplete event
 * @param  pdev: device instance
 * @param  epnum: endpoint index
 * @retval status
 */
static uint8_t USBD_HYDRO_IsoINIncomplete(USBD_HandleTypeDef *pdev,
                                             uint8_t epnum) {

  return (uint8_t)USBD_OK;
}

/**
 * @brief  USBD_HYDRO_IsoOutIncomplete
 *         handle data ISO OUT Incomplete event
 * @param  pdev: device instance
 * @param  epnum: endpoint index
 * @retval status
 */
static uint8_t USBD_HYDRO_IsoOutIncomplete(USBD_HandleTypeDef *pdev,
                                              uint8_t epnum) {

  return (uint8_t)USBD_OK;
}
/**
 * @brief  USBD_HYDRO_DataOut
 *         handle data OUT Stage
 * @param  pdev: device instance
 * @param  epnum: endpoint index
 * @retval status
 */
static uint8_t USBD_HYDRO_DataOut(USBD_HandleTypeDef *pdev, uint8_t epnum) {

 if(pdev->pClassData == NULL){
    return (uint8_t)USBD_FAIL;
  }
  USBD_HYDRO_HandleTypeDef *h_hydro = (USBD_HYDRO_HandleTypeDef *)pdev->pClassData;
	

  h_hydro->RxLength = USBD_LL_GetRxDataSize(pdev, epnum);
  ((USBD_HYDRO_ItfTypeDef *)pdev->pUserData)
      ->Receive(h_hydro->RxBuffer, &h_hydro->RxLength);

  return (uint8_t)USBD_OK;
}

/**
 * @brief  DeviceQualifierDescriptor
 *         return Device Qualifier descriptor
 * @param  length : pointer data length
 * @retval pointer to descriptor buffer
 */
uint8_t *USBD_HYDRO_GetDeviceQualifierDesc(uint16_t *length) {
  *length = (uint16_t)sizeof(USBD_HYDRO_DeviceQualifierDesc);

  return USBD_HYDRO_DeviceQualifierDesc;
}

//Note: Not static to allow for this to be called anywhere, as the function behavior will tell any other call that it is busy except the one that called it (once it is done transmitting the message);
uint8_t USBD_HYDRO_BULK_TransmitPacket(USBD_HandleTypeDef *pdev)
{
	
  if (pdev->pClassData == NULL)
  {
    return (uint8_t)USBD_FAIL;
  }
	USBD_HYDRO_HandleTypeDef *h_hydro = (USBD_HYDRO_HandleTypeDef *)pdev->pClassData;
	USBD_StatusTypeDef ret = USBD_BUSY;
	
	if(h_hydro->TxState == 0U)
	{
		h_hydro->TxState = 1U;
		pdev->ep_in[HYDRO_BULK_IN_EP & 0xFU].total_length = h_hydro->TxLength;
		(void)USBD_LL_Transmit(pdev, HYDRO_BULK_IN_EP, h_hydro->TxBuffer, h_hydro->TxLength;
	//Transmitted
	ret = USD_OK;	
	}
	return (uint8_t)ret;
}

uint8_t USBD_HYDRO_INT_TransmitPacket(USBD_HandleTypeDef *pdev)
{
	
  if (pdev->pClassData == NULL)
  {
    return (uint8_t)USBD_FAIL;
  }
	USBD_HYDRO_HandleTypeDef *h_hydro = (USBD_HYDRO_HandleTypeDef *)pdev->pClassData;
	USBD_StatusTypeDef ret = USBD_BUSY;
	
	if(h_hydro->TxState == 0U)
	{
		h_hydro->TxState = 1U;
		pdev->ep_in[HYDRO_INT_IN_EP & 0xFU].total_length = h_hydro->TxLength;
		(void)USBD_LL_Transmit(pdev, HYDRO_INT_IN_EP, h_hydro->TxBuffer, h_hydro->TxLength;
	//Transmitted
	ret = USD_OK;	
	}
	return (uint8_t)ret;
}





uint8_t USBD_HYDRO_SetRxBuffer(USBD_HandleTypeDef *pdev, uint8_t *pbuff)
{
	
	if(pdev->pClassData == NULL)
	{
		return (uint8_t)USBD_FAIL;
	}

	USBD_HYDRO_HandleType *h_hydro = (USBD_HYDRO_HandleTypeDef *)pdev->pClassData;
	
	h_hydro->RxBuffer = pbuff;
	return (uint8_t)USBD_OK;
}
/* * 
     Hydro INT Receive Packet
	prepares INT OUT Endpoint for reception
*/
uint8_t USBD_HYDRO_ReceivePacket(USBD_HandleTypeDef *pdev)
{	
	if(pdev->pClassData == NULL)
	{
		return (uint8_t)USBD_FAIL;
	}

	USBD_HYDRO_HandleType *h_hydro = (USBD_HYDRO_HandleTypeDef *)pdev->pClassData;
	(void)USBD_LL_PrepareReceive(pdev, HYDRO_INT_OUT_EP, h_hydro->RxBuffer,HYDRO_INT_OUT_PACKET_SIZE);
	
	return (uint8_t)USBD_OK;
}

/**
 * @}
 */

/**
 * @}
 */

/**
 * @}
 */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
