#include "sensores.h"
#include <WiFi.h>

#define ESP_RX_PIN 14 /* TX del lpc */
#define ESP_TX_PIN 15 /* RX ""  ""  */
#define TRAMA_TAM 30
#define BAUDRATE_UART 9600
#define LED_FLASH_PIN 4
/* Tipo de trama:
 * [u=123,ax=456,ay=789,az=123]
 * Donde el primer valor es distancia del sensor ultrasónico en mm,
 * y los siguientes 3 son aceleración en X-Y-Z en m/s^2.
 * Se transmiten datos binarios.
 */

typedef enum trama_e 
{
	INICIO_TRAMA = '[',
	FIN_TRAMA = ']'
} trama_t;

static const uint16_t TCP_PORT = 3333;
static HardwareSerial LPCSerial(2);
static WiFiServer tcpServer(TCP_PORT);
static WiFiClient tcpClient;
static uint8_t tramaBuffer[TRAMA_TAM];
static uint8_t tramaIndex = 0;

static bool leerLineaUART( uint16_t *outUltrasonido, float *outAcelerometroX, float *outAcelerometroY, float *outAcelerometroZ )
{
    uint8_t 	c; 
    uint16_t 	distancia;
    float 		aceleracion_x; 
    float 		aceleracion_y; 
    float 		aceleracion_z; 
    //uint8_t ay_B0, ay_B1; 

    while (LPCSerial.available() > 0) 
    {
        c = LPCSerial.read();

        if (tramaIndex == 0) 
        {
            if (c == trama_t::INICIO_TRAMA) 
                tramaBuffer[tramaIndex++] = c;
        }else{
			tramaBuffer[tramaIndex++] = c;
			
			if (tramaIndex == TRAMA_TAM) 
            {
				tramaIndex = 0;
				if (tramaBuffer[29] == trama_t::FIN_TRAMA) 
                {
					distancia  	= ((uint16_t)tramaBuffer[4] << 8) | tramaBuffer[3];
					aceleracion_x = (float)( ((int32_t)tramaBuffer[12] << 3*8) | ((int32_t)tramaBuffer[11] << 2*8) | ((int32_t)tramaBuffer[10] << 8) | (int32_t)tramaBuffer[9] );
					aceleracion_y = (float)( ((int32_t)tramaBuffer[20] << 3*8) | ((int32_t)tramaBuffer[19] << 2*8) | ((int32_t)tramaBuffer[18] << 8) | (int32_t)tramaBuffer[17] );
					aceleracion_z = (float)( ((int32_t)tramaBuffer[28] << 3*8) | ((int32_t)tramaBuffer[27] << 2*8) | ((int32_t)tramaBuffer[26] << 8) | (int32_t)tramaBuffer[25] );

					*outUltrasonido = distancia;
					*outAcelerometroX = aceleracion_x;
					*outAcelerometroY = aceleracion_y;
					*outAcelerometroZ = aceleracion_z;
					return true;
				}
			}
		}		
    }
    return false;
}

void iniciarSensorUART()
{
    pinMode(ESP_RX_PIN, INPUT_PULLUP);   /* evita ruido cuando no hay nada conectado */
    pinMode(LED_FLASH_PIN, OUTPUT);
    digitalWrite(LED_FLASH_PIN, LOW);
    LPCSerial.begin(BAUDRATE_UART, SERIAL_8N1, ESP_RX_PIN, ESP_TX_PIN);
    tcpServer.begin();
    tcpServer.setNoDelay(true);
}

void procesarSensoresUART()
{
    char json[120];
    uint16_t ultrasonido; 
    float acelerometro_x;
    float acelerometro_y;
    float acelerometro_z;

    if (tcpServer.hasClient()) 
    {
        if (!tcpClient || !tcpClient.connected()) 
        {
            tcpClient = tcpServer.accept();
            tcpClient.setNoDelay(true);
            Serial.println("[TCP] Cliente Qt conectado");
        }
    }

    if (leerLineaUART(&ultrasonido, &acelerometro_x, &acelerometro_y, &acelerometro_z)) 
    {
        /* Formato JSON:
        * {"ultrasonido":<valor_u>,"acel_x":<valor_a_x>,"acel_y":<valor_a_y>,"acel_z":<valor_a_z>}\n
         */
        //snprintf(json, sizeof(json), "{\"accel\":%d,\"ultra\":%d,\"motor\":%d}\n", accel, ultra, motor);
        snprintf(json, sizeof(json), "{\"ultrasonido\":%u,\"acel_x\":%4.2f,\"acel_y\":%4.2f,\"acel_z\":%4.2f}\n", ultrasonido, acelerometro_x, acelerometro_y, acelerometro_z);

        Serial.print("[DEBUG] \n");
        Serial.println(json);

        if (tcpClient && tcpClient.connected()) tcpClient.print(json);
    }
}

void mandarInstrucciones()
{
    uint8_t comando;

    if (tcpClient && tcpClient.connected())
    {
        while (tcpClient.available() > 0)
        {
            comando = tcpClient.read();

            if (comando == 'L')
            {
                digitalWrite(LED_FLASH_PIN, HIGH);   /* flash ON, no va al LPC */
            }
            else if (comando == 'l')
            {
                digitalWrite(LED_FLASH_PIN, LOW);    /* flash OFF, no va al LPC */
            }
            else
            {
                LPCSerial.write(comando);            /* el resto sigue al LPC */
            }

            Serial.print("[Qt->ESP] ");
            Serial.println((char)comando);
        }
    }
}

/*

void debugHexUART() 
{
    while (LPCSerial.available() > 0)
    {
        uint8_t c = LPCSerial.read();
        if (c < 0x10) Serial.print('0');
        Serial.print(c, HEX);
        Serial.print(' ');
    }
}

*/
