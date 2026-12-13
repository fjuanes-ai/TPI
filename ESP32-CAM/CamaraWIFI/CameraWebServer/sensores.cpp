#include "sensores.h"
#include <WiFi.h>


/* Tipo de trama:
 * [u=123,ax=456,ay=789,az=123]
 * Donde el primer valor es distancia del sensor ultrasónico en mm,
 * y los siguientes 3 son aceleración en X-Y-Z en m/s^2.
 * Se transmiten datos binarios.
 */

#define CLOSE_MSG "#CLOSE#"


typedef enum trama_e {
	INICIO_DE_TRAMA = '[',
	FIN_DE_TRAMA = ']',
    CERRAR_CONEXION = 'Q'
} trama_t;

static const uint16_t TCP_PORT = 3333;

static HardwareSerial LPCSerial(2);
static WiFiServer tcpServer(TCP_PORT);
static WiFiClient tcpClient;

bool    isClientConnected;


// ## Serial ##
#define	MDE_SERIAL_ESTADOS	(2)
typedef enum Estados_Serial_e {
	ESPERANDO_INICIO_DE_TRAMA,
	ESPERANDO_FIN_DE_TRAMA
} Estados_Serial_t;

Estados_Serial_t estado_Serial = Estados_Serial_t::ESPERANDO_INICIO_DE_TRAMA;
//Estados_Serial_t estado_SerialTx = Estados_Serial_t::ESPERANDO_INICIO_DE_TRAMA;


// ## Datos de Sensores ##
uint16_t    distancia = 0;
float 		aceleracion_x = 0.0; 
float 		aceleracion_y = 0.0; 
float 		aceleracion_z = 0.0; 



void iniciarSensorUART()
{
    pinMode( ESP_RX_PIN, INPUT_PULLUP );   /* evita ruido cuando no hay nada conectado */
    LPCSerial.begin( BAUDRATE_UART, SERIAL_8N1, ESP_RX_PIN, ESP_TX_PIN );
    tcpServer.begin();
    tcpServer.setNoDelay(true);
}


/* Desentrama tramas recibidas (Rx).
 */
bool MdE_TramaRx( uint8_t *inputBuffer, const int8_t bufferSize, const uint8_t tramaSize, void (*callback)( uint8_t *inputBuffer, const int8_t bufferSize ) ) {
    uint8_t     buf;
    uint8_t     *outputBuffer;
    uint8_t     tramaIndex = 0;


    if ( !callback || !inputBuffer || bufferSize <= 0 ) 
        return false;

    outputBuffer = (uint8_t *) calloc( bufferSize, sizeof(uint8_t) );
    if ( !outputBuffer ) 
        return false;

    for ( uint16_t index = 0; index < bufferSize; ++index ) {

        buf = inputBuffer[index];

        if ( buf == CERRAR_CONEXION )
            isClientConnected = false;
        
        switch ( estado_Serial ) {

			case Estados_Serial_t::ESPERANDO_INICIO_DE_TRAMA:

				if ( buf == trama_t::INICIO_DE_TRAMA ) {
					estado_Serial = Estados_Serial_t::ESPERANDO_FIN_DE_TRAMA;
				}

				break;


			case Estados_Serial_t::ESPERANDO_FIN_DE_TRAMA:

				if ( buf != trama_t::FIN_DE_TRAMA ) {
					outputBuffer[tramaIndex] = buf;
					++tramaIndex;
					break;
				}

				if ( tramaIndex >= bufferSize ) {
					tramaIndex = 0;
					break;
				}

				if ( buf == trama_t::FIN_DE_TRAMA ) {
					callback( outputBuffer, tramaIndex + 1 );
					tramaIndex = 0;

					estado_Serial = Estados_Serial_t::ESPERANDO_INICIO_DE_TRAMA;
					return true;
				}
        }
    }

    return false;
}


void TransmitirInstrucciones( uint8_t *inputBuffer, const int8_t bufferSize ) {
    bool    instruccionESP = false;
    uint8_t txSize = 0;
    uint8_t index;
    

    if ( !inputBuffer || bufferSize <= 0 )
        return;

    inputBuffer[bufferSize] = '\0';

    for ( index = 0; index < bufferSize; ++index ) {
        switch ( inputBuffer[index] ) {
            case 'L':
                instruccionESP = true;
                digitalWrite( LED_FLASH_PIN, HIGH ); 
                txSize = 0;
                break;

            case 'l':
                instruccionESP = true;
                digitalWrite( LED_FLASH_PIN, LOW ); 
                txSize = 0;
                break;

            default:
                //LPCSerial.write( inputBuffer[index] );
                ++txSize;
                break;
        }
    }

    if ( instruccionESP == false ) {
        LPCSerial.write( inputBuffer, txSize );

        Serial.print( "[Comandos al LPC] " );
        //Serial.println( (char)inputBuffer );
    } else {
        Serial.print( "[Comandos al ESP] " );
    }

    Serial.printf( "%s\n", inputBuffer );
}


void ProcesarDatos( uint8_t *inputBuffer, const int8_t bufferSize ) {
    char *tempBuffer = (char *) malloc( bufferSize + 1 );

    if ( !tempBuffer ) {
        return;
    }

    tempBuffer[bufferSize] = '\0';

    memcpy( (void *)tempBuffer, (void *)inputBuffer, bufferSize );

    Serial.printf( "[Trama recibida]\n"
                   "%s\n", tempBuffer );

    procesarTrama( inputBuffer, bufferSize, &distancia, &aceleracion_x, &aceleracion_y, &aceleracion_z );

    Serial.printf( "[Datos leídos]\n" );
    Serial.printf( "distancia (mm) = %d\n"
                   "aceleración x = %f\n"
                   "aceleración y = %f\n"
                   "aceleración z = %f\n\n", &distancia, &aceleracion_x, &aceleracion_y, &aceleracion_z );

    free( tempBuffer );
}


static bool leerLineaUART() {
    int8_t      nBytesRead;
    uint8_t     rxBuffer[UART_RX_SIZE];
    

    nBytesRead = LPCSerial.read( rxBuffer, UART_RX_SIZE );
    if ( nBytesRead <= 0 )
        return false;

    return MdE_TramaRx( rxBuffer, nBytesRead, TRAMA_TAM, ProcesarDatos );
}


/* Tipo de trama:
 * [u=123,ax=45.6,ay=78.9,az=12.3]
 * Los datos vienen en binario y van del LSB como primero, terminando en el MSB (BIG ENDIAN).
 */
void procesarTrama( uint8_t *inputBuffer, const int8_t bufferSize, uint16_t *outUltrasonido, float *outAcelerometroX, float *outAcelerometroY, float *outAcelerometroZ ) {
    uint16_t 	distancia;
    float 		aceleracion_x; 
    float 		aceleracion_y; 
    float 		aceleracion_z; 


    if ( bufferSize <= 0 )
        return;

    for ( uint8_t indexBuf = 0; indexBuf < bufferSize; ++indexBuf ) {

        switch ( inputBuffer[indexBuf] ) {
            // Sensor Ultrasónico
            case 'u':
                indexBuf += 2;
                distancia = (uint16_t)( ((uint16_t)inputBuffer[indexBuf + 1] << 1*8)    | 
                                        ((uint16_t)inputBuffer[indexBuf + 0] << 0*8) );
                break;
            
            // Acelerómetro
            case 'x':
                indexBuf += 2;
                aceleracion_x = (float)( ((uint32_t)inputBuffer[indexBuf + 3] << 3*8)   | 
                                         ((uint32_t)inputBuffer[indexBuf + 2] << 2*8)   | 
                                         ((uint32_t)inputBuffer[indexBuf + 1] << 1*8)   | 
                                         ((uint32_t)inputBuffer[indexBuf + 0] << 0*8) );
                break;
            
            case 'y':
                indexBuf += 2;
                aceleracion_y = (float)( ((uint32_t)inputBuffer[indexBuf + 3] << 3*8)   | 
                                         ((uint32_t)inputBuffer[indexBuf + 2] << 2*8)   | 
                                         ((uint32_t)inputBuffer[indexBuf + 1] << 1*8)   | 
                                         ((uint32_t)inputBuffer[indexBuf + 0] << 0*8) );
                break;
            
            case 'z':
                indexBuf += 2;
                aceleracion_z = (float)( ((uint32_t)inputBuffer[indexBuf + 3] << 3*8)   | 
                                         ((uint32_t)inputBuffer[indexBuf + 2] << 2*8)   | 
                                         ((uint32_t)inputBuffer[indexBuf + 1] << 1*8)   | 
                                         ((uint32_t)inputBuffer[indexBuf + 0] << 0*8) );
                break;
        }
    }

    *outUltrasonido = distancia;
    *outAcelerometroX = aceleracion_x;
    *outAcelerometroY = aceleracion_y;
    *outAcelerometroZ = aceleracion_z;
}

/* Formato JSON:
* {"ultrasonido":<valor_u>,"acel_x":<valor_a_x>,"acel_y":<valor_a_y>,"acel_z":<valor_a_z>}\n
*/
void procesarSensoresUART()
{
    uint8_t sent;
    char json[80];
    uint16_t ultrasonido; 
    float acelerometro_x;
    float acelerometro_y;
    float acelerometro_z;


    if ( tcpServer.hasClient() ) {
        if ( !tcpClient || !tcpClient.connected() ) {   // Acepta 1 cliente.
            isClientConnected = true;
            tcpClient = tcpServer.accept();
            tcpClient.setNoDelay(true);
            Serial.println("[TCP] Cliente Qt conectado.");
        } 
    } 
    
    /*
    sent = tcpClient.print(" PING\n ");
    if (sent == 0) {
        Serial.println(">>> Fallo al escribir: cliente desconectado.");
        tcpClient.stop();
    }
    */

    if ( leerLineaUART() ) {
        sprintf(json, "{\"ultrasonido\":%d,\"acel_x\":%.2f,\"acel_y\":%.2f,\"acel_z\":%.2f}", ultrasonido, acelerometro_x, acelerometro_y, acelerometro_z);

        Serial.printf( "[Sensores leídos] %s\n", json );

        if ( tcpClient && tcpClient.connected() )  {
            tcpClient.print(json);
        }
    }
}


void mandarInstrucciones() {
    uint8_t comando[TCP_TX_SIZE + 1];
    int8_t  bytesRead;

    comando[TCP_TX_SIZE] = '\0';

    if ( tcpClient && tcpClient.connected() ) {

        if ( tcpClient.available() > 0 ) {
            bytesRead = tcpClient.read( comando, TCP_TX_SIZE );

            if ( bytesRead == 0 )
                return;

            if ( !strstr( (char *)comando, CLOSE_MSG ) ) {
                //MdE_TramaRx( comando, bytesRead, COMANDO_TAM, TransmitirInstrucciones );
                TransmitirInstrucciones( comando, bytesRead );
            } else {
                tcpClient.flush();
                tcpClient.stop();
                Serial.printf("[TCP] Cliente Qt desconectado.\n");
            }
        }
        
    } 
    /*else {
        tcpClient.flush();
        tcpClient.stop();
    }*/
}
