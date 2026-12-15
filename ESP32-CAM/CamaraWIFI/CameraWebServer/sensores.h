#pragma once
#include <Arduino.h>
#include "wifi_app.h"
#include "protocoloSerial.h"

#define ESP_RX_PIN    14 /* TX del LPC */
#define ESP_TX_PIN    15 /* RX ""  ""  */
#define LED_FLASH_PIN 4
#define ESP_LED       33 
#define BAUDRATE_UART 9600
#define UART_RX_SIZE  (uint32_t)(3*TAM_TRAMA_SENSORES_TX)
#define TCP_TX_SIZE   (uint32_t)(3*COMANDO_TAM)
//#define TRAMA_TAM   7	//old
//#define TRAMA_TAM     TAM_TRAMA_SENSORES_TX
//#define COMANDO_TAM   3

void iniciarSensorUART();       /*  configura LPCSerial y el TcpServer  */
void procesarSensoresUART();    /*  llamar en loop()  */
bool leerLineaUART();
void mandarInstrucciones();
void TransmitirInstrucciones( uint8_t *inputBuffer, const int8_t bufferSize );
void procesarTrama( uint8_t *inputBuffer, int8_t bufferSize, uint16_t *outUltrasonido, float *outAcelerometroX, float *outAcelerometroY, float *outAcelerometroZ );
void ProcesarDatos( uint8_t *inputBuffer, const int8_t bufferSize );
bool MdE_TramaRx( uint8_t *inputBuffer, const int8_t bufferSize, const uint8_t tramaSize, void (*callback)( uint8_t *inputBuffer, const int8_t bufferSize ) );