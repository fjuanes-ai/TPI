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
#define SERIAL_TIMEOUT		10
#define SERIAL_RX_DELAY		10


// ### Máquinas de Estados ###
// ## Serial Tx ##
#define	MDE_SERIALTX_ESTADOS	(1)
typedef enum Estados_SerialTx_e {
	ESPERANDO_DELAY
} Estados_SerialTx_t;

// ## Serial Rx ##
#define	MDE_SERIALRX_ESTADOS	(2)
typedef enum Estados_SerialRx_e {
	ESPERANDO_INICIO_DE_TRAMA,
	ESPERANDO_FIN_DE_TRAMA
} Estados_SerialRx_t;


/* ###########################################
 * ### VARIABLES GLOBALES PRIVADAS ###
 * ########################################### */
bool		__isSerialTimeout = false;
bool 		__serial_errorFlag = false;
uint32_t 	indexBufferRx = 0;
//uint8_t 	RxBuff[__UART0_MAX_RX];
//uint8_t 	TxBuff[__UART0_MAX_TX];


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

// ## Serial Tx ##
Estados_SerialTx_t estado_SerialTx = Estados_SerialTx_t::ESPERANDO_DELAY;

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
 * Se transmiten datos binarios y van del LSB como primero, terminando en el MSB (BIG ENDIAN).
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
//	distancia = sensor_hc_sr04.GetDistance_mm();
	// >>> DEBUG <<<
	distancia = 314;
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
	uint32_t 	nByteRx = 0;
	uint8_t 	datosRx[__UART1_MAX_RX];
	uint8_t 	buffer[__UART1_MAX_RX];
	uint8_t		temp;


	for ( uint8_t index = 0; index < __UART1_MAX_RX; ++index ) {
		datosRx[index] = 0;
		buffer[index] = 0;
	}

//	timer_SerialTimeout.TimerStart( SERIAL_TIMEOUT );
	timer_SerialTimeout.TimerStart( SERIAL_TIMEOUT, Timer::bases_t::DEC, Handler_SerialTimeout );
//	__Serial_Timeout_expired = false;

	// Recibe y guarda los datos de la Uart (Rx).
	temp = serialCOMS_LPC_ESP.Receive( datosRx, __UART1_MAX_RX );

	if ( temp ) {
		serialDEBUG.Transmit( "\n>>> DEBUG <<<\n" );
		serialDEBUG.Transmit( "<< Comandos entrantes:   " );
		serialDEBUG.Transmit( datosRx, __UART1_MAX_RX );
	}

	for ( uint8_t i = 0; i < __UART1_MAX_RX; ++i ) {

		// ## Timeout ##
//		timer_SerialTimeout.TmrEvent();
		if ( __isSerialTimeout ) {
			estado_SerialRx = Estados_SerialRx_t::ESPERANDO_INICIO_DE_TRAMA;
			__serial_errorFlag = true;
			__isSerialTimeout = false;
			break;
		}


		tmpDatoInput_Rx = datosRx[i];

		switch ( estado_SerialRx ) {

			case Estados_SerialRx_t::ESPERANDO_INICIO_DE_TRAMA:

				if ( tmpDatoInput_Rx == trama_sensores_t::INICIO_DE_TRAMA ) {
					estado_SerialRx = Estados_SerialRx_t::ESPERANDO_FIN_DE_TRAMA;
				}

				break;


			case Estados_SerialRx_t::ESPERANDO_FIN_DE_TRAMA:

				if ( tmpDatoInput_Rx != trama_sensores_t::FIN_DE_TRAMA ) {
					buffer[nByteRx] = tmpDatoInput_Rx;
					++nByteRx;
					break;
				}

				if ( nByteRx >= TAM_TRAMA_COMANDO ) {
					nByteRx = 0;
					__serial_errorFlag = true;

					estado_SerialRx = Estados_SerialRx_t::ESPERANDO_INICIO_DE_TRAMA;
					break;
				}

				if ( tmpDatoInput_Rx == trama_sensores_t::FIN_DE_TRAMA ) {
					procesarTrama( buffer, nByteRx );
					nByteRx = 0;
					__serial_errorFlag = false;

					estado_SerialRx = Estados_SerialRx_t::ESPERANDO_INICIO_DE_TRAMA;
					break;
				}

				break;
		}
	}

//	timer_RxDelay.TimerStart( 5, Serial_Desentramar, Timer::bases_t::DEC );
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
				
				motorPrincipal_avance.SetPin();
				motorPrincipal_retroceso.ClrPin();
				motorPrincipal.start();

				timer_MotorPrincipal.TimerStart( SERIAL_TIMEOUT );
				break;

			case comandos_t::COMANDO_IZQUIERDA:
//				serialDEBUG.Transmit( "\n( MOTORES: izquierda )\n" );
				
				motorViraje_derecha.ClrPin();
				motorViraje_izquierda.SetPin();

				timer_MotorViraje.TimerStart( SERIAL_TIMEOUT );
				break;

			case comandos_t::COMANDO_RETROCEDER:
//				serialDEBUG.Transmit( "\n( MOTORES: retroceso )\n" );
				
				motorPrincipal_avance.ClrPin();
				motorPrincipal_retroceso.SetPin();
				motorPrincipal.start();

				timer_MotorPrincipal.TimerStart( SERIAL_TIMEOUT );
				break;

			case comandos_t::COMANDO_DERECHA:
//				serialDEBUG.Transmit( "\n( MOTORES: derecha )\n" );
				
				motorViraje_izquierda.ClrPin();
				motorViraje_derecha.SetPin();

				timer_MotorViraje.TimerStart( SERIAL_TIMEOUT );
				break;

			default:
			case comandos_t::COMANDO_FRENAR:
//				serialDEBUG.Transmit( "\n( MOTORES: #frenado# )\n" );
				
				motorPrincipal.stop();
				motorPrincipal_avance.ClrPin();
				motorPrincipal_retroceso.ClrPin();
				motorViraje_derecha.ClrPin();
				motorViraje_izquierda.ClrPin();

				timer_MotorPrincipal.TimerStop();
				timer_MotorViraje.TimerStop();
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
	
	motorViraje_derecha.ClrPin();
	motorViraje_izquierda.ClrPin();

	timer_MotorViraje.TimerStop();
}
