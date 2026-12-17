/*
 * aplicacion.cpp
 *
 *  Created on: Nov 29, 2026
 *      Author: iyopolo
 */



/* ###########################################
 * ### INCLUDES ###
 * ########################################### */
#include 	"Aplicacion/inicializar.h"
#include    "Aplicacion/aplicacion.h"


/* ###########################################
 * ### MACROS & TIPOS DE DATOS PRIVADOS ###
 * ########################################### */

// ### Serial ###
// ## Tx ##
// x10^(-1) s
#define SERIAL_TX_DELAY		5

// ## Rx ##
// x10^(-1) s
#define SERIAL_RX_DELAY		10
#define SERIAL_TIMEOUT		10
#define TIMEOUT_MOTORES		10


// ### Máquinas de Estados ###

// ## Serial Rx ##
typedef enum Estados_SerialRx_e {
	ESPERANDO_INICIO_DE_TRAMA,
	ESPERANDO_FIN_DE_TRAMA,
	MDE_SERIALRX_ESTADOS = 2
} Estados_SerialRx_t;


/* ###########################################
 * ### VARIABLES GLOBALES PRIVADAS ###
 * ########################################### */
bool		__isSerialTimeout = false;
bool 		__serial_errorFlag = false;
uint32_t 	indexBufferRx = 0;
uint8_t 	bufferRx[__UART1_MAX_RX];


/* ###########################################
 * ### PROTOTIPOS DE FUNCIONES PRIVADAS ###
 * ########################################### */
#if defined (__cplusplus)
	extern "C" {
		// ### Tx ###
		void Serial_Transmitir();
		// ### Rx ###
		void Serial_Desentramar();
    }
#endif

void ArmarTrama( int8_t **inputTrama, uint32_t txSize,
				 int8_t inicioDeTrama, int8_t finDeTrama );


/* ###########################################
 * ### VARIABLES GLOBALES PÚBLICAS ###
 * ########################################### */

// ### Máquinas de Estados (por switch case) ###

// ## Serial Rx ##
Estados_SerialRx_t estado_SerialRx = Estados_SerialRx_t::ESPERANDO_INICIO_DE_TRAMA;



// ====================================================================================
// ====================================================================================


/* ###########################################
 * ### FUNCIONES PRIVADAS ###
 * ########################################### */


/*********************************************
 * ArmarTrama
 *********************************************
 * @brief:	Arma trama según vector de entrada.
 *
 * @return:	void
 */
void ArmarTrama( int8_t **inputTrama, uint32_t txSize,
				 int8_t inicioDeTrama, int8_t finDeTrama ) {


	if ( txSize < 0 ) {	// < ERROR >
		return;
	}

	if ( !(*inputTrama) ) {	// # Dinámico #
		delete[] (*inputTrama);
		*inputTrama = new int8_t[txSize];

		if ( !(*inputTrama) ) {
			return;
		}
	}


	for ( uint32_t i = 1; i < txSize - 1; ++i ) {
		(*inputTrama)[i] = 0;
	}


	(*inputTrama)[0] = inicioDeTrama;
	(*inputTrama)[txSize - 1] = finDeTrama;
}


/*********************************************
 * Serial_Transmitir
 *********************************************
 * @brief:	Transmite periódicamente datos de sensores.
 *
 * @return:	void
 *
 * Tipo de trama:
 * [u=123,ax=45.6,ay=78.9,az=12.3]
 * Donde el primer valor es distancia del sensor ultrasónico,
 * y los siguientes 3 son aceleración en X-Y-Z.
 * Se transmiten datos binarios y van del LSB como primero, terminando en el MSB (LITTLE ENDIAN).
 */
void Serial_Transmitir() {
	uint16_t 		distancia;	// Rango: 2 mm ~ 4000 mm. [4 dígitos]
	Mpu6000::Vec3	aceleracion;	// Rango: -160.00 m/s^2 ~ +160.00 m/s^2. [5 dígitos + signo]
	int8_t			*trama = nullptr;	// Se hace dinámico.
	uint32_t 		txSize;
	const uint8_t 	tamCarTrama = sizeof(char);
	const uint16_t	ultrasonidoTramaPos = 3*tamCarTrama;
	const uint16_t	acelerometroXTramaPos = ultrasonidoTramaPos + sizeof(distancia) + 4*tamCarTrama;		// ... ',' 'a' 'x' '='
	const uint16_t	acelerometroYTramaPos = acelerometroXTramaPos + sizeof(aceleracion.x) + 4*tamCarTrama;	// ... ',' 'a' 'y' '='
	const uint16_t	acelerometroZTramaPos = acelerometroYTramaPos + sizeof(aceleracion.x) + 4*tamCarTrama;	// ... ',' 'a' 'z' '='


	// ### Armado de trama ###

//	txSize = acelerometroZTramaPos + sizeof(aceleracion.x) + tamCarTrama;
	txSize = TAM_TRAMA_SENSORES_TX;

	ArmarTrama( &trama, txSize, INICIO_DE_TRAMA, FIN_DE_TRAMA );

	trama[ultrasonidoTramaPos + sizeof(distancia)] = SEPARADOR_DE_TRAMA;
	trama[acelerometroXTramaPos + sizeof(aceleracion.x)] = SEPARADOR_DE_TRAMA;
	trama[acelerometroYTramaPos + sizeof(aceleracion.y)] = SEPARADOR_DE_TRAMA;

	trama[1] = CAR_ULTRASONIDO;
	trama[2] = IDENTIFICADOR;

	trama[acelerometroXTramaPos - 3*tamCarTrama] = CAR_ACELERACION;
	trama[acelerometroXTramaPos - 2*tamCarTrama] = CAR_EJE_X;
	trama[acelerometroXTramaPos - 1*tamCarTrama] = IDENTIFICADOR;

	trama[acelerometroYTramaPos - 3*tamCarTrama] = CAR_ACELERACION;
	trama[acelerometroYTramaPos - 2*tamCarTrama] = CAR_EJE_Y;
	trama[acelerometroYTramaPos - 1*tamCarTrama] = IDENTIFICADOR;

	trama[acelerometroZTramaPos - 3*tamCarTrama] = CAR_ACELERACION;
	trama[acelerometroZTramaPos - 2*tamCarTrama] = CAR_EJE_Z;
	trama[acelerometroZTramaPos - 1*tamCarTrama] = IDENTIFICADOR;


	// ### Obtención de valores ###

	// ## Ultrasonido ##
	distancia = sensor_hc_sr04.GetDistance_mm();
	// >>> DEBUG <<<
//	distancia = 314;
	for ( uint8_t i = 0; i < sizeof(distancia); ++i ) {
		trama[ultrasonidoTramaPos + i] = ((int8_t *) &distancia)[i];
	}

	// ## Acelerómetro ##
//	imu.update( 0.010f );
//	aceleracion = imu.acceleration();   // m/s2 (sin gravedad)
	// >>> DEBUG <<<
	aceleracion = Mpu6000::Vec3{ 0.0, -2.0, 9.81 };
	// X-Y-Z
	for ( uint8_t i = 0; i < sizeof(aceleracion.x); ++i ) {
		trama[acelerometroXTramaPos + i] = ((int8_t *) &(aceleracion.x))[i];
		trama[acelerometroYTramaPos + i] = ((int8_t *) &(aceleracion.y))[i];
		trama[acelerometroZTramaPos + i] = ((int8_t *) &(aceleracion.z))[i];
	}

	serialCOMS_LPC_ESP.Transmit( trama, txSize );
	
	serialDEBUG.Transmit( "\n>>> DEBUG <<<\n" );
	serialDEBUG.Transmit( ">> Envío de datos de sensores:   " );
	serialDEBUG.Transmit( trama, txSize );


	delete [] trama;

	timer_TxDelay.TimerStart( SERIAL_TX_DELAY, Timer::bases_t::DEC, Serial_Transmitir );
}


/*********************************************
 * Serial_Desentramar
 *********************************************
 * @brief:	Recibe y ejecuta comandos por UART (Rx).
 *
 * @return:	void
 */
void Serial_Desentramar() {
	int8_t 		tmpDatoInput_Rx = 0;
	static uint32_t 	nByteRx = 0; 	// Para tramas parciales.
	uint32_t	nread;
	uint8_t 	datosRx[__UART1_MAX_RX];
	bool		partialRead = false;
//	uint8_t		temp;


	// Limpieza del buffer global en caso de error o de lectura completa.
	if ( !partialRead || __serial_errorFlag ) {
		for ( uint8_t index = 0; index < __UART1_MAX_RX; ++index ) {
			datosRx[index] = 0;
			bufferRx[index] = 0;
		}
	}

	// Recibe y guarda los datos de la Uart (Rx).
	nread = serialCOMS_LPC_ESP.Receive( datosRx, __UART1_MAX_RX );

	timer_SerialTimeout.TimerStart( SERIAL_TIMEOUT, Timer::bases_t::DEC, Handler_SerialTimeout );

	for ( uint8_t i = 0; i < nread; ++i ) {

		// ## Timeout ##
		if ( __isSerialTimeout ) {
			estado_SerialRx = Estados_SerialRx_t::ESPERANDO_INICIO_DE_TRAMA;
			__serial_errorFlag = true;
			__isSerialTimeout = false;
			nByteRx = 0;
			break;
		}

		tmpDatoInput_Rx = datosRx[i];

		switch ( estado_SerialRx ) {

			default:
			case Estados_SerialRx_t::ESPERANDO_INICIO_DE_TRAMA:

				if ( tmpDatoInput_Rx == trama_sensores_t::INICIO_DE_TRAMA ) {
					nByteRx = 0;
					partialRead = true;
					estado_SerialRx = Estados_SerialRx_t::ESPERANDO_FIN_DE_TRAMA;
				}

				break;


			case Estados_SerialRx_t::ESPERANDO_FIN_DE_TRAMA:

                // Protección
                if ( nByteRx >= __UART1_MAX_RX ) {

                	nByteRx = 0;
                	__serial_errorFlag = true;
                    partialRead = false;

                    estado_SerialRx = Estados_SerialRx_t::ESPERANDO_INICIO_DE_TRAMA;
                    break;
                }

				if ( nByteRx + 2 > TAM_TRAMA_COMANDO ) {
					// < ERROR > Superó tamaño de trama.
					// Para no descartar lectura parcial (sabiendo que bufferSize puede ser mayor a tramaSize),
					// se vuelve al inicio de la máquina.

					nByteRx = 0;
                    partialRead = false;    // Se reinicia la lectura.
                    __serial_errorFlag = true;

					estado_SerialRx = Estados_SerialRx_t::ESPERANDO_INICIO_DE_TRAMA;
					break;
				} else if ( nByteRx + 2 == TAM_TRAMA_COMANDO ) {
					if ( tmpDatoInput_Rx == trama_sensores_t::FIN_DE_TRAMA ) {
						// Llegó al caracter de fin de trama en el tamaño correcto.
						procesarTrama( bufferRx, nByteRx );
						nByteRx = 0;
						__serial_errorFlag = false;
	                    partialRead = false;    // Se reinicia la lectura.

						estado_SerialRx = Estados_SerialRx_t::ESPERANDO_INICIO_DE_TRAMA;
					} else {
						// Llegó al tamaño indicado, pero no llegó el caracter de fin de trama.
						// LECTURA PARCIAL.

                        // Conserva el índice.
						//nByteRx = nByteRx;
                        partialRead = true;     // Para continuar la lectura en el siguiente llamado.

                        estado_SerialRx = Estados_SerialRx_t::ESPERANDO_FIN_DE_TRAMA; 	// Sigue en el mismo estado.
					}

					break;
				} else if ( tmpDatoInput_Rx != trama_sensores_t::FIN_DE_TRAMA ) {

					bufferRx[nByteRx] = tmpDatoInput_Rx;
					++nByteRx;
                    partialRead = true;     // Para continuar la lectura en el siguiente llamado.
					break;
				}

				break;
		}
	}


	__isSerialTimeout = false;
	timer_SerialTimeout.TimerStop();
	timer_RxDelay.TimerStart( SERIAL_RX_DELAY, Timer::bases_t::DEC, Serial_Desentramar );
}



// ====================================================================================
// ====================================================================================



/* ###########################################
 * ### FUNCIONES PÚBLICAS ###
 * ########################################### */


/*********************************************
 * procesarTrama
 *********************************************
 * @brief:	Una vez tenga la trama de datos (sin los caracteres de inicio/fin),
 * 			procede a ejecutar las instrucciones correspondientes.
 *
 * @return:	void
 */
void procesarTrama( uint8_t *inputBuffer, uint8_t bufferSize ) {

	for ( uint8_t i = 0; i < bufferSize; ++i ) {

		switch ( inputBuffer[i] ) {
			case comandos_t::COMANDO_AVANZAR:
//				serialDEBUG.Transmit( "\n( MOTORES: avance )\n" );
				
//				lpcLEDs[0]->SetPin();

				motorPrincipal_avance.SetPin();
				motorPrincipal_retroceso.ClrPin();
				motorPrincipal.start();

				timer_MotorPrincipal.TimerStart( TIMEOUT_MOTORES );
				break;

			case comandos_t::COMANDO_IZQUIERDA:
//				serialDEBUG.Transmit( "\n( MOTORES: izquierda )\n" );
				
//				lpcLEDs[1]->SetPin();

				motorViraje_derecha.ClrPin();
				motorViraje_izquierda.SetPin();

				timer_MotorViraje.TimerStart( TIMEOUT_MOTORES );
				break;

			case comandos_t::COMANDO_RETROCEDER:
//				serialDEBUG.Transmit( "\n( MOTORES: retroceso )\n" );
				
//				lpcLEDs[2]->SetPin();

				motorPrincipal_avance.ClrPin();
				motorPrincipal_retroceso.SetPin();
				motorPrincipal.start();

				timer_MotorPrincipal.TimerStart( TIMEOUT_MOTORES );
				break;

			case comandos_t::COMANDO_DERECHA:
//				serialDEBUG.Transmit( "\n( MOTORES: derecha )\n" );
				
//				lpcLEDs[3]->SetPin();

				motorViraje_izquierda.ClrPin();
				motorViraje_derecha.SetPin();

				timer_MotorViraje.TimerStart( TIMEOUT_MOTORES );
				break;

			default:
			case comandos_t::COMANDO_FRENAR:
//				serialDEBUG.Transmit( "\n( MOTORES: #frenado# )\n" );
//				lpcLEDs[4]->SetPin();
//				Handler_TimerMotorPrincipal();
//				Handler_TimerMotorViraje();

				motorPrincipal_avance.SetPin();
				motorPrincipal_retroceso.SetPin();
				motorPrincipal.start();
				motorViraje_derecha.SetPin();
				motorViraje_izquierda.SetPin();

				timer_MotorPrincipal.TimerStart( TIMEOUT_MOTORES );
				timer_MotorViraje.TimerStart( TIMEOUT_MOTORES );

				break;
		}
	}
}


/*********************************************
 * CheckTimers
 *********************************************
 * @brief:	Checkea por eventos de timers.
 *
 * @return:	void
 */
void CheckTimers() {
	timer_SerialTimeout.TmrEvent();
	timer_RxDelay.TmrEvent();
	timer_TxDelay.TmrEvent();
	timer_MotorPrincipal.TmrEvent();
	timer_MotorViraje.TmrEvent();
}


/*********************************************
 * MaquinaDeEstados_General
 *********************************************
 * @brief:	Máquina de estados general a ejecutarse periódicamente.
 *
 * @return:	void
 *
 * Se ejecuta una vez en "Inicializar" y luego vuelve
 * por medio de timers y callbacks.
 */
void MaquinaDeEstados_General() {
	Serial_Transmitir();
	Serial_Desentramar();
}


/*********************************************
 * Handler_SerialTimeout
 *********************************************
 * @brief:	Handler para timeout de
 * 			comunicación serial.
 *
 * @return:	void
 */
void Handler_SerialTimeout() {
	__isSerialTimeout = true;
//	serialDEBUG.Transmit( "\n[ TIMEOUT en 'Serial_Desentramar' (Rx) ]\n" );
}


/*********************************************
 * Handler_TimerMotorPrincipal
 *********************************************
 * @brief:	Handler del motor principal.
 *
 * @return:	void
 *
 * Se ejecuta después de un período sin recibir
 * comandos, por seguridad.
 */
void Handler_TimerMotorPrincipal() {
//	serialDEBUG.Transmit( "\n( Handler Motores: frenado de motor principal/de tracción )\n" );
//	lpcLEDs[LED_R]->ClrPin();

	motorPrincipal.stop();
	motorPrincipal_avance.ClrPin();
	motorPrincipal_retroceso.ClrPin();

	timer_MotorPrincipal.TimerStop();
}


/*********************************************
 * Handler_TimerMotorViraje
 *********************************************
 * @brief:	Handler del motor de viraje.
 *
 * @return:	void
 *
 * Se ejecuta después de un período sin recibir
 * comandos, por seguridad.
 */
void Handler_TimerMotorViraje() {
//	serialDEBUG.Transmit( "\n( Handler Motores: frenado de motor de viraje )\n" );
//	lpcLEDs[LED_B]->ClrPin();
	
	motorViraje_derecha.ClrPin();
	motorViraje_izquierda.ClrPin();

	timer_MotorViraje.TimerStop();
}
