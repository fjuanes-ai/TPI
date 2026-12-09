#pragma once
#include <Arduino.h>

#define ESP_RX_PIN 14 /* TX del LPC */
#define ESP_TX_PIN 15 /* RX ""  ""  */
//#define TRAMA_TAM 7	//old
#define TRAMA_TAM 30
#define COMANDO_TAM 3
#define BAUDRATE_UART 9600
#define LED_FLASH_PIN 4
#define ESP_LED 33 

void iniciarSensorUART();       /*  configura LPCSerial y el TcpServer  */
void procesarSensoresUART();    /*  llamar en loop()  */
void mandarInstrucciones();