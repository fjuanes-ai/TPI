#include "sensores.h"
#include <WiFi.h>


/* Tipo de trama:
 * [u=123,ax=456,ay=789,az=123]
 * Donde el primer valor es distancia del sensor ultrasónico en mm,
 * y los siguientes 3 son aceleración en X-Y-Z en m/s^2.
 * Se transmiten datos binarios.
 */

typedef enum trama_e {
	INICIO_TRAMA = '[',
	FIN_TRAMA = ']'
} trama_t;

static const uint16_t TCP_PORT = 3333;

static HardwareSerial LPCSerial(2);
static WiFiServer tcpServer(TCP_PORT);
static WiFiClient tcpClient;
static char tramaBuffer[TRAMA_TAM];
static uint8_t tramaIndex = 0;

static bool leerLineaUART( uint16_t *outUltrasonido, float *outAcelerometroX, float *outAcelerometroY, float *outAcelerometroZ )
{
    uint8_t 	c; 
    uint16_t 	distancia;
    float 		aceleracion_x; 
    float 		aceleracion_y; 
    float 		aceleracion_z; 
    //uint8_t ay_B0, ay_B1; 

    while (LPCSerial.available() > 0) {
        c = LPCSerial.read();

        if (tramaIndex == 0) {
            if (c == trama_t::INICIO_TRAMA) 
                tramaBuffer[tramaIndex++] = c;
        } else {
			tramaBuffer[tramaIndex++] = c;
			
			if (tramaIndex == TRAMA_TAM) {
				tramaIndex = 0;
				if (tramaBuffer[6] == trama_t::FIN_TRAMA) {
					distancia  	= ((uint16_t)tramaBuffer[4] << 8) | tramaBuffer[3];
					aceleracion_x = (float)( ((uint32_t)tramaBuffer[12] << 3*8) | ((uint32_t)tramaBuffer[11] << 2*8) | ((uint32_t)tramaBuffer[10] << 8) | (uint32_t)tramaBuffer[9] );
					aceleracion_y = (float)( ((uint32_t)tramaBuffer[20] << 3*8) | ((uint32_t)tramaBuffer[19] << 2*8) | ((uint32_t)tramaBuffer[18] << 8) | (uint32_t)tramaBuffer[17] );
					aceleracion_z = (float)( ((uint32_t)tramaBuffer[28] << 3*8) | ((uint32_t)tramaBuffer[27] << 2*8) | ((uint32_t)tramaBuffer[26] << 8) | (uint32_t)tramaBuffer[25] );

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
    pinMode( ESP_RX_PIN, INPUT_PULLUP );   /* evita ruido cuando no hay nada conectado */
    LPCSerial.begin( BAUDRATE_UART, SERIAL_8N1, ESP_RX_PIN, ESP_TX_PIN );
    tcpServer.begin();
    tcpServer.setNoDelay(true);
}

void procesarSensoresUART()
{
    char json[80];
    uint16_t ultrasonido; 
    float acelerometro_x;
    float acelerometro_y;
    float acelerometro_z;

    if (tcpServer.hasClient()) {
        if (!tcpClient || !tcpClient.connected()) {
            tcpClient = tcpServer.accept();
            tcpClient.setNoDelay(true);
            Serial.println("[TCP] Cliente Qt conectado.");
        } else {
            Serial.println("[TCP] Cliente Qt desconectado.");
        }
    }

    if (leerLineaUART(&ultrasonido, &acelerometro_x, &acelerometro_y, &acelerometro_z)) {
/* Formato JSON:
 * {"ultrasonido":<valor_u>,"acel_x":<valor_a_x>,"acel_y":<valor_a_y>,"acel_z":<valor_a_z>}\n
 */
        //snprintf(json, sizeof(json), "{\"accel\":%d,\"ultra\":%d,\"motor\":%d}\n", accel, ultra, motor);
        snprintf(json, sizeof(json), "{\"ultrasonido\":%d,\"acel_x\":%.2f,\"acel_y\":%.2f,\"acel_z\":%.2f}\n\0", ultrasonido, acelerometro_x, acelerometro_y, acelerometro_z);

        Serial.print("[Sensores leídos] \n");
        Serial.println( json );
        Serial.printf( "%s", json );

        if (tcpClient && tcpClient.connected()) tcpClient.print(json);
    }
}


void mandarInstrucciones() {
    //uint8_t comando;
    uint8_t comando[COMANDO_TAM + 1];
    bool    instruccionESP;

    comando[COMANDO_TAM] = '\0';

    if ( tcpClient && tcpClient.connected() ) {
        while ( tcpClient.available() > 0 ) {
            instruccionESP = false;

            //comando = tcpClient.read();
            tcpClient.read( comando, COMANDO_TAM );

            for ( uint8_t index = 0; index < COMANDO_TAM; ++index ) {
                switch ( comando[index] ) {
                    case 'L':
                        instruccionESP = true;
                        digitalWrite( LED_FLASH_PIN, HIGH ); 
                    break;

                    case 'l':
                        instruccionESP = true;
                        digitalWrite( LED_FLASH_PIN, LOW ); 
                    break;

                    default:
                      //LPCSerial.write( comando[index] );
                    break;
                }
            }

            if ( instruccionESP == false ) {
                LPCSerial.write( comando, COMANDO_TAM );
            }

            /*
            if (comando == 'L')
            {
                digitalWrite( LED_FLASH_PIN, HIGH );  
            }
            else if (comando == 'l')
            {
                digitalWrite( LED_FLASH_PIN, LOW );  
            }
            else
            {
                LPCSerial.write( comando );            
            }
            */

            Serial.print( "[Comandos al LPC] " );
            //Serial.println( (char)comando );
            Serial.printf( "%s\n", comando );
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
