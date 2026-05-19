/////*
//// * fw_update.c
//// *
//// *  Created on: 13 May 2026
//// *      Author: bala.v
//// */
////
////
////#include "fw_update.h"
////
////#include "lwip/api.h"
////#include "cmsis_os.h"
////#include "stm32f429xx.h"
////
//////#include "usart.h"
////
////extern UART_HandleTypeDef huart6;
////extern UART_HandleTypeDef huart3;
////
////typedef void (*pFunction)(void);
////
////void FLASH_If_Erase(void)
////{
////    HAL_FLASH_Unlock();
////
////    FLASH_EraseInitTypeDef erase;
////    uint32_t sectorError;
////
////    erase.TypeErase = FLASH_TYPEERASE_SECTORS;
////    erase.VoltageRange = FLASH_VOLTAGE_RANGE_3;
////
////    erase.Sector = FLASH_SECTOR_5;
////    erase.NbSectors = 7;
////
////    if(HAL_FLASHEx_Erase(&erase, &sectorError) == HAL_OK)
////   {
////	   printf("Flash Erase Success\r\n");
////   }
////   else
////   {
////	   printf("Flash Erase Failed\r\n");
////   }
////
////    HAL_FLASH_Lock();
////
////
////}
////
////void FLASH_If_Write(uint32_t address,
////                    uint8_t *data,
////                    uint32_t len)
////{
////    HAL_FLASH_Unlock();
////
////    for(uint32_t i = 0; i < len; i += 4)
////    {
////        uint32_t word = 0xFFFFFFFF;
////
////        uint32_t remain = len - i;
////
////        if(remain >= 4)
////        {
////            memcpy(&word, &data[i], 4);
////        }
////        else
////        {
////            memcpy(&word, &data[i], remain);
////        }
////
////        if(HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD,
////                             address,
////                             word) != HAL_OK)
////        {
////            printf("FLASH WRITE ERROR\r\n");
////        }
////
////        address += 4;
////    }
////
////    HAL_FLASH_Lock();
////}
////
////void Jump_To_Application(void)
////{
////    uint32_t appStack;
////    uint32_t appEntry;
////
////    pFunction Jump;
////
////    printf("\r\n===== APPLICATION CHECK =====\r\n");
////
////    appStack = *(__IO uint32_t*)APP_ADDRESS;
////    appEntry = *(__IO uint32_t*)(APP_ADDRESS + 4);
////
////    printf("APP_ADDRESS   : 0x%08lX\r\n", APP_ADDRESS);
////    printf("STACK POINTER : 0x%08lX\r\n", appStack);
////    printf("RESET HANDLER : 0x%08lX\r\n", appEntry);
////
////    Jump = (pFunction)appEntry;
////
////
////    /* Disable IRQ */
////    __disable_irq();
////
////    /* Stop SysTick */
////    SysTick->CTRL = 0;
////    SysTick->LOAD = 0;
////    SysTick->VAL  = 0;
////
////    /* Disable UARTs */
////    HAL_UART_DeInit(&huart6);
////    HAL_UART_DeInit(&huart3);
////
////    /* DeInit HAL + CLOCK */
////    HAL_RCC_DeInit();
////    HAL_DeInit();
////
////    /* Disable ALL NVIC IRQs */
////    for(int i = 0; i < 8; i++)
////    {
////        NVIC->ICER[i] = 0xFFFFFFFF;
////        NVIC->ICPR[i] = 0xFFFFFFFF;
////    }
////
////    /* Set vector table */
////    SCB->VTOR = APP_ADDRESS;
////
////    /* Set Main Stack Pointer */
////    __set_MSP(appStack);
////
////    /* Re-enable IRQ */
////    __enable_irq();
////
////    Jump();
////}
////
////uint8_t Is_Application_Valid(void)
////{
////    uint32_t sp;
////    uint32_t reset;
////
////    sp    = *(uint32_t*)APP_ADDRESS;
////    reset = *(uint32_t*)(APP_ADDRESS + 4);
////
////    printf("SP    = 0x%08lX\r\n", sp);
////    printf("RESET = 0x%08lX\r\n", reset);
////
////    /* Check stack pointer */
////    if(sp < 0x20000000 || sp > 0x20030000)
////    {
////        printf("INVALID SP\r\n");
////        return 0;
////    }
////
////    /* Check reset handler */
////    if(reset < APP_ADDRESS || reset > 0x081FFFFF)
////    {
////        printf("INVALID RESET VECTOR\r\n");
////        return 0;
////    }
////
////    printf("APPLICATION VALID\r\n");
////
////    return 1;
////}
////
////
////void FW_Update_Task(void *argument)
////{
////	printf("FW_UPDATE\r\n");
////    struct netconn *conn;
////    struct netconn *newconn;
////
////    struct netbuf *buf;
////
////    void *data;
////    u16_t len;
////
////    uint32_t flash_addr;
////
////    err_t err;
////
////    conn = netconn_new(NETCONN_TCP);
////
////    netconn_bind(conn, NULL, FW_UPDATE_PORT);
////
////    netconn_listen(conn);
////
////    printf("FW UPDATE SERVER STARTED PORT %d\r\n",
////           FW_UPDATE_PORT);
////
////    while(1)
////    {
////    	printf("enter while loop/r/n");
////        if(netconn_accept(conn, &newconn) == ERR_OK)
////        {
////            printf("CLIENT CONNECTED FOR FW UPDATE\r\n");
////
////            FLASH_If_Erase();
////
////            flash_addr = APP_ADDRESS;
////
////            while(netconn_recv(newconn, &buf) == ERR_OK)
////            {
////                do
////                {
////                    netbuf_data(buf, &data, &len);
////
////                    FLASH_If_Write(flash_addr,
////                                   (uint8_t*)data,
////                                   len);
////
////                    flash_addr += len;
////
//////                    printf("WRITTEN %d BYTES\r\n", len);
////
////                } while(netbuf_next(buf) >= 0);
////
////                netbuf_delete(buf);
////            }
////
////            printf("FW UPDATE COMPLETE\r\n");
////
////            netconn_close(newconn);
////
////            netconn_delete(newconn);
////
////            osDelay(1000);
////
////            printf("VERIFYING APPLICATION...\r\n");
////
////            uint32_t sp = *(uint32_t*)APP_ADDRESS;
////
////            printf("APP SP = 0x%08lX\r\n", sp);
////
////            printf("\r\n===== JUMPING =====\r\n");
////
////            if(Is_Application_Valid())
////            {
////                Jump_To_Application();
////            }
////            else
////            {
////                printf("APPLICATION INVALID\r\n");
////            }
////        }
////        else
////	   {
////		printf("client not connected\r\n");
////	   }
////
////    }
////
////}
////
//
//
///*
// * fw_update.c - ULTRA-SAFE VERSION
// *
// * This version is designed to work even if HAL handles are not properly exposed
// * It will skip problematic deinitializations and focus on the critical ones
// */
//
///*
// * fw_update.c - FINAL WORKING VERSION
// *
// * Fixed version that:
// * 1. Removes osKernelStop() which may not be available
// * 2. Uses __WFI() to halt execution before jump
// * 3. Focuses on CORE jump requirements only
// */
//
//#include "fw_update.h"
//#include "lwip/api.h"
//#include "cmsis_os.h"
//extern TIM_HandleTypeDef htim7;
//extern ETH_HandleTypeDef* heth;
//
//extern UART_HandleTypeDef huart3;
//extern UART_HandleTypeDef huart6;
//extern PCD_HandleTypeDef hpcd_USB_OTG_FS;
//
//typedef void (*pFunction)(void);
//
//void FLASH_If_Erase(void)
//{
//    HAL_FLASH_Unlock();
//
//    FLASH_EraseInitTypeDef erase;
//    uint32_t sectorError;
//
//    erase.TypeErase = FLASH_TYPEERASE_SECTORS;
//    erase.VoltageRange = FLASH_VOLTAGE_RANGE_3;
//
//    erase.Sector = FLASH_SECTOR_5;
//    erase.NbSectors = 7;
//
//    if(HAL_FLASHEx_Erase(&erase, &sectorError) == HAL_OK)
//    {
//        printf("Flash Erase Success\r\n");
//    }
//    else
//    {
//        printf("Flash Erase Failed\r\n");
//    }
//
//    HAL_FLASH_Lock();
//}
//
//void FLASH_If_Write(uint32_t address,
//                    uint8_t *data,
//                    uint32_t len)
//{
//    HAL_FLASH_Unlock();
//
//    for(uint32_t i = 0; i < len; i += 4)
//    {
//        uint32_t word = 0xFFFFFFFF;
//        uint32_t remain = len - i;
//
//        if(remain >= 4)
//        {
//            memcpy(&word, &data[i], 4);
//        }
//        else
//        {
//            memcpy(&word, &data[i], remain);
//        }
//
//        if(HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD,
//                             address,
//                             word) != HAL_OK)
//        {
//            printf("FLASH WRITE ERROR\r\n");
//        }
//
//        address += 4;
//    }
//
//    HAL_FLASH_Lock();
//}
//
///*
// * ============================================================================
// * FINAL WORKING JUMP FUNCTION
// *
// * IMPORTANT CHANGES:
// * 1. Removed osKernelStop() - use taskDISABLE_INTERRUPTS() instead if needed
// * 2. Uses SysTick and interrupts only (no RTOS specific calls)
// * 3. Application will handle its own RTOS startup
// * ============================================================================
// */
//void Jump_To_Application(void)
//{
//    uint32_t appStack;
//    uint32_t appEntry;
//    pFunction Jump;
//
//    printf("\r\n===== JUMPING TO APPLICATION =====\r\n");
//
//    /* Read stack pointer and reset handler from application vector table */
//    appStack = *(__IO uint32_t*)APP_ADDRESS;
//    appEntry = *(__IO uint32_t*)(APP_ADDRESS + 4);
//
//    printf("APP Stack: 0x%08lX\r\n", appStack);
//    printf("APP Entry: 0x%08lX\r\n", appEntry);
//
//    Jump = (pFunction)appEntry;
//
//    /* Wait for printf to complete */
//    for(volatile uint32_t i = 0; i < 20000000; i++);
//
//    /* ========== CRITICAL SEQUENCE ========== */
//
//    /* 1. Set Vector Table FIRST */
//    SCB->VTOR = APP_ADDRESS;
//    __DSB();
//    __ISB();
//
//    /* 2. Disable all interrupts */
//    __disable_irq();
//
//    /* 3. Disable ALL NVIC interrupts - CRITICAL */
//    for(int i = 0; i < 8; i++)
//    {
//        NVIC->ICER[i] = 0xFFFFFFFF;  // Disable
//        NVIC->ICPR[i] = 0xFFFFFFFF;  // Clear pending
//    }
//
//    /* 4. Stop SysTick */
//    SysTick->CTRL = 0;
//    SysTick->LOAD = 0;
//    SysTick->VAL = 0;
//
//    /* 5. Stop RTOS if running */
////    osKernelStop();
//
//    /* 6. Deinitialize peripherals */
//    HAL_UART_DeInit(&huart3);
//    HAL_UART_DeInit(&huart6);
//
//    HAL_TIM_Base_Stop(&htim7);
//    HAL_TIM_Base_DeInit(&htim7);
//
//    HAL_PCD_DeInit(&hpcd_USB_OTG_FS);
//
//    /* 7. Set MSP */
//    __set_MSP(appStack);
//
//    /* 8. Another long wait */
//    for(volatile uint32_t i = 0; i < 20000000; i++);
//
//    /* ========== JUMP - Method 1: C Function Call ========== */
//    Jump();
//
//    /* Should never reach here */
//    while(1)
//    {
//    	printf("never go\r\n");
//        __NOP();
//    }
//}
//
//uint8_t Is_Application_Valid(void)
//{
//    uint32_t sp;
//    uint32_t reset;
//
//    sp    = *(uint32_t*)APP_ADDRESS;
//    reset = *(uint32_t*)(APP_ADDRESS + 4);
//
//    printf("SP    = 0x%08lX\r\n", sp);
//    printf("RESET = 0x%08lX\r\n", reset);
//
//    /* Check stack pointer */
//    if(sp < 0x20000000 || sp > 0x20030000)
//    {
//        printf("INVALID SP\r\n");
//        return 0;
//    }
//
//    /* Check reset handler */
//    if(reset < APP_ADDRESS || reset > 0x081FFFFF)
//    {
//        printf("INVALID RESET VECTOR\r\n");
//        return 0;
//    }
//
//    printf("APPLICATION VALID\r\n");
//
//    return 1;
//}
//
//
//void FW_Update_Task(void *argument)
//{
//	printf("FW_UPDATE\r\n");
//    struct netconn *conn;
//    struct netconn *newconn;
//
//    struct netbuf *buf;
//
//    void *data;
//    u16_t len;
//
//    uint32_t flash_addr;
//
//    err_t err;
//
//    conn = netconn_new(NETCONN_TCP);
//
//    netconn_bind(conn, NULL, FW_UPDATE_PORT);
//
//    netconn_listen(conn);
//
//    printf("FW UPDATE SERVER STARTED PORT %d\r\n",
//           FW_UPDATE_PORT);
//
//    while(1)
//    {
//    	printf("Waiting for FW update connection...\r\n");
//        if(netconn_accept(conn, &newconn) == ERR_OK)
//        {
//            printf("CLIENT CONNECTED FOR FW UPDATE\r\n");
//
//            FLASH_If_Erase();
//
//            flash_addr = APP_ADDRESS;
//
//            while(netconn_recv(newconn, &buf) == ERR_OK)
//            {
//                do
//                {
//                    netbuf_data(buf, &data, &len);
//
//                    FLASH_If_Write(flash_addr,
//                                   (uint8_t*)data,
//                                   len);
//
//                    flash_addr += len;
//
//                } while(netbuf_next(buf) >= 0);
//
//                netbuf_delete(buf);
//            }
//
//            printf("FW UPDATE COMPLETE (%lu bytes received)\r\n", flash_addr - APP_ADDRESS);
//
//            netconn_close(newconn);
//
//            netconn_delete(newconn);
//
//            osDelay(1000);
//
//            printf("VERIFYING APPLICATION...\r\n");
//
//            uint32_t sp = *(uint32_t*)APP_ADDRESS;
//
//            printf("APP SP = 0x%08lX\r\n", sp);
//
//            printf("\r\n===== JUMPING =====\r\n");
//
//            if(Is_Application_Valid())
//            {
//                Jump_To_Application();
//                /* Should not return from above function */
//            }
//            else
//            {
//                printf("APPLICATION INVALID\r\n");
//            }
//        }
//        else
//	   {
//		printf("client not connected\r\n");
//	   }
//
//    }
//
//}
