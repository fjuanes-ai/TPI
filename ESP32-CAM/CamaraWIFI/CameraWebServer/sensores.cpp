#include "sensores.h"
#include <WiFi.h>


/* Tipo de trama:
 * [u=123,ax=456,ay=789,az=123]
 * Donde el primer valor es distancia del sensor ultrasónico en mm,
 * y los siguientes 3 son aceleración en X-Y-Z en m/s^2.
 * Se transmiten datos binarios.
 */

#define CLOSE_MSG       "#CLOSE#"
#define MAX_JSON_BYTES  80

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



/* Formato JSON:
* {"ultrasonido":<valor_u>,"acel_x":<valor_a_x>,"acel_y":<valor_a_y>,"acel_z":<valor_a_z>}\n
*/
void procesarSensoresUART() {
    char json[MAX_JSON_BYTES];


    json[MAX_JSON_BYTES - 1] = '\0'; 


    if ( tcpServer.hasClient() ) {
        if ( !tcpClient || !tcpClient.connected() ) {   // Acepta 1 cliente.
            isClientConnected = true;
            tcpClient = tcpServer.accept();
            tcpClient.setNoDelay(true);
            Serial.println("[TCP] Cliente Qt conectado.");
        } 
    } 
    

    if ( leerLineaUART() ) {
        sprintf( json, "{\"ultrasonido\":%d,\"acel_x\":%.2f,\"acel_y\":%.2f,\"acel_z\":%.2f}", 
                 distancia, aceleracion_x, aceleracion_y, aceleracion_z );

        Serial.printf( "[Json final]\n" 
                       "%s\n", json );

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
                TransmitirInstrucciones( comando, bytesRead );
            } else {
                tcpClient.flush();
                tcpClient.stop();
                Serial.printf("[TCP] Cliente Qt desconectado.\n");
            }
        }  
    } 
}


bool leerLineaUART() {
    int8_t      nBytesRead;
    uint8_t     rxBuffer[UART_RX_SIZE];
    

    //Serial.printf( ">>> leerLineaUART()\n" );

    nBytesRead = LPCSerial.read( rxBuffer, UART_RX_SIZE );
    if ( nBytesRead <= 0 )
        return false;

    Serial.printf( "[Trama leída UART]\n" );
    for ( uint8_t index = 0; index < nBytesRead; ++index ) {
        if ( !isascii( rxBuffer[index] ) )
            Serial.printf( "%X", rxBuffer[index] );
        else 
            Serial.printf( "%c", rxBuffer[index] );
    }
    Serial.printf( "\n" );

    return MdE_TramaRx( rxBuffer, nBytesRead, TRAMA_TAM, ProcesarDatos );
}


void ProcesarDatos( uint8_t *inputBuffer, const int8_t bufferSize ) {

    Serial.printf( ">>> ProcesarDatos( inputBuffer = %p, bufferSize = %d )\n", inputBuffer, bufferSize );

    if ( bufferSize == 0 ) {
        return;
    }

    procesarTrama( inputBuffer, bufferSize, &distancia, &aceleracion_x, &aceleracion_y, &aceleracion_z );

    Serial.printf( "[Datos leídos]\n" );
    Serial.printf( "distancia (mm) = %d\n"
                   "aceleración x = %f\n"
                   "aceleración y = %f\n"
                   "aceleración z = %f\n\n", distancia, aceleracion_x, aceleracion_y, aceleracion_z );
}


/* Tipo de trama:
 * [u=1234,ax=45.6,ay=78.9,az=12.3]
 * Los datos vienen en binario y van del LSB como primero, terminando en el MSB (BIG ENDIAN).
 * Llega la trama a esta función sin los [].
 */
void procesarTrama( uint8_t *inputBuffer, const int8_t bufferSize, uint16_t *outUltrasonido, float *outAcelerometroX, float *outAcelerometroY, float *outAcelerometroZ ) {
    uint16_t 	distancia = 0;
    float 		aceleracion_x = 0.0; 
    float 		aceleracion_y = 0.0; 
    float 		aceleracion_z = 0.0;
    uint8_t     indexBuf = 0;
    //uint8_t     tmpIndex = 0; 
    bool        error = false;


    if ( bufferSize <= 0 || !inputBuffer || !outUltrasonido || !outAcelerometroX || !outAcelerometroY || !outAcelerometroZ )
        return;

    for ( indexBuf = 0; indexBuf + 1 < bufferSize; ++indexBuf ) {

        switch ( inputBuffer[indexBuf] ) {
            // Sensor Ultrasónico
            case CAR_ULTRASONIDO:
                if ( inputBuffer[indexBuf + 1] != IDENTIFICADOR || error ) {
                    error = true;
                    break;
                }

                indexBuf += 2;  // Pasa el identificador y llega a los bytes binarios de datos.

                for ( uint8_t tmpIndex = 0; tmpIndex < sizeof(uint16_t); ++tmpIndex ) {
                    if ( indexBuf + tmpIndex >= bufferSize ) {
                        error = true;
                        break;
                    } else {
                        ((uint8_t *)(&distancia))[tmpIndex] = inputBuffer[indexBuf + tmpIndex];
                    }
                }

                indexBuf += sizeof(uint16_t) - 1;   // Al final del for suma 1.

                break;
            
            // Acelerómetro
            case CAR_EJE_X:
                if ( inputBuffer[indexBuf + 1] != IDENTIFICADOR || error ) {
                    error = true;
                    break;
                }

                indexBuf += 2;  // Pasa el identificador y llega a los bytes binarios de datos.

                for ( uint8_t tmpIndex = 0; tmpIndex < sizeof(float); ++tmpIndex ) {
                    if ( indexBuf + tmpIndex >= bufferSize ) {
                        error = true;
                        break;
                    } else {
                        ((uint8_t *)(&aceleracion_x))[tmpIndex] = inputBuffer[indexBuf + tmpIndex];
                    }
                }

                indexBuf += sizeof(float) - 1;
                
                break;
            
            case CAR_EJE_Y:
                if ( inputBuffer[indexBuf + 1] != IDENTIFICADOR || error ) {
                    error = true;
                    break;
                }

                indexBuf += 2;  // Pasa el identificador y llega a los bytes binarios de datos.
                
                for ( uint8_t tmpIndex = 0; tmpIndex < sizeof(float); ++tmpIndex ) {
                    if ( indexBuf + tmpIndex >= bufferSize ) {
                        error = true;
                        break;
                    }

                    ((uint8_t *)(&aceleracion_y))[tmpIndex] = inputBuffer[indexBuf + tmpIndex];
                }

                indexBuf += sizeof(float) - 1;
                
                break;
            
            case CAR_EJE_Z:
                if ( inputBuffer[indexBuf + 1] != IDENTIFICADOR || error ) {
                    error = true;
                    break;
                }

                indexBuf += 2;  // Pasa el identificador y llega a los bytes binarios de datos.
                
                for ( uint8_t tmpIndex = 0; tmpIndex < sizeof(float); ++tmpIndex ) {
                    if ( indexBuf + tmpIndex >= bufferSize ) {
                        error = true;
                        break;
                    }

                    ((uint8_t *)(&aceleracion_z))[tmpIndex] = inputBuffer[indexBuf + tmpIndex];
                }

                indexBuf += sizeof(float) - 1;
                
                break;
        }
    }

    if ( error ) {
        *outUltrasonido = *outAcelerometroX = *outAcelerometroY = *outAcelerometroZ = 0;
    } else {
        *outUltrasonido = distancia;
        *outAcelerometroX = aceleracion_x;
        *outAcelerometroY = aceleracion_y;
        *outAcelerometroZ = aceleracion_z;
    }

}


void TransmitirInstrucciones( uint8_t *inputBuffer, const int8_t bufferSize ) {
    bool    instruccionESP = false;
    uint8_t txSize = 0;
    uint8_t index;
    

    if ( !inputBuffer || bufferSize <= 0 )
        return;

    inputBuffer[bufferSize] = '\0';

    //Serial.printf( ">>> TransmitirInstrucciones( inputBuffer = %p, bufferSize = %d )\n", inputBuffer, bufferSize );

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




/* Desentrama tramas recibidas (Rx).
 */
bool MdE_TramaRx( uint8_t *inputBuffer, const int8_t bufferSize, const uint8_t tramaSize, void (*callback)( uint8_t *inputBuffer, const int8_t bufferSize ) ) {
    uint8_t         buf;
    static uint8_t  *outputBuffer = nullptr;
    static uint8_t  endIndex = 0;
    bool            ret = false;

    /*
    if ( bufferSize < tramaSize )
        return false;
    */

    //Serial.printf( ">>> MdE_TramaRx( inputBuffer = %p, bufferSize = %d, tramaSize = %d, callback = %p )\n", inputBuffer, bufferSize, tramaSize, callback );

    if ( !callback || !inputBuffer || bufferSize <= 0 ) 
        return false;

    if ( !outputBuffer ) {
        outputBuffer = (uint8_t *) calloc( bufferSize, sizeof(uint8_t) );
        if ( !outputBuffer ) 
            return false;
    }

    for ( uint16_t index = 0; index < bufferSize; ++index ) {

        buf = inputBuffer[index];

        //Serial.printf( "> buf = %X, index = %d\n", buf, index );

        if ( buf == CERRAR_CONEXION && tramaSize == COMANDO_TAM ) {
            isClientConnected = false;
            break;
        }
        
        switch ( estado_Serial ) {

			case Estados_Serial_t::ESPERANDO_INICIO_DE_TRAMA:

				if ( buf == trama_sensores_t::INICIO_DE_TRAMA ) {
					estado_Serial = Estados_Serial_t::ESPERANDO_FIN_DE_TRAMA;
				}

				break;


			case Estados_Serial_t::ESPERANDO_FIN_DE_TRAMA:

                if ( endIndex > tramaSize ) {
                    // < ERROR > Superó tamaño de trama.
                    // Para no descartar lectura parcial (sabiendo que bufferSize puede ser mayor a tramaSize),
                    // se vuelve al inicio de la máquina.

                    endIndex = 0;
                    ret = false;
                    estado_Serial = Estados_Serial_t::ESPERANDO_INICIO_DE_TRAMA;

                    break;
                }

                if ( (uint32_t)endIndex + 2 == (uint32_t)tramaSize ) {
                    if ( buf == trama_sensores_t::FIN_DE_TRAMA ) {
                        //Serial.printf( "> Llegó al final de trama. Ejecutando callback...   \n" );
                        
                        callback( outputBuffer, endIndex );
                        
                        //Serial.printf( "Retornó exitosamente.\n" );

                        endIndex = 0;
                        ret = true;    
                        estado_Serial = Estados_Serial_t::ESPERANDO_INICIO_DE_TRAMA;

                        break;
                    } 
                } else if ( endIndex < tramaSize ) { 
                    // Sigue registrando Bytes.

					outputBuffer[endIndex] = buf;
					++endIndex;

					break;
                }
        }
    }

    free( outputBuffer );
    outputBuffer = nullptr;     // Por static.

    return ret;
}
