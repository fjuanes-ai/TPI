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
#define SERIAL_TIMEOUT		100
#define SERIAL_RX_DELAY		100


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
bool 		__serial_errorFlag = false;
uint32_t 	indexBufferRx = 0;
uint8_t 	RxBuff[__UART_MAX_RX];
uint8_t 	TxBuff[__UART_MAX_TX];


/* ###########################################
 * ### PROTOTIPOS DE FUNCIONES PRIVADAS ###
 * ########################################### */
#if defined (__cplusplus)
	extern "C" {
//		// ### Tx ###
//    	void Esperando_Delay();
		void Serial_Transmitir();
//    	// ### Rx ###
//    	void Esperando_Inicio_de_Trama();
//    	void Esperando_Fin_de_Trama();
		void Serial_Desentramar();
    }
#endif

void ArmarTrama( int8_t **inputTrama, uint32_t txSize,
				 int8_t inicioDeTrama, int8_t finDeTrama );


/* ###########################################
 * ### VARIABLES GLOBALES PÚBLICAS ###
 * ########################################### */

// ### Máquinas de Estados ###

// ## Serial Tx ##
//void (*MdE_SerialTx[MDE_SERIALTX_ESTADOS])() = {
//		Esperando_Delay
//};
Estados_SerialTx_t estado_SerialTx = Estados_SerialTx_t::ESPERANDO_DELAY;

// ## Serial Rx ##
//void (*MdE_SerialRx[MDE_SERIALRX_ESTADOS])() = {
//		Esperando_Inicio_de_Trama,
//		Esperando_Fin_de_Trama
//};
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
 * [u=123,ax=456,ay=789,az=123]
 * Donde el primer valor es distancia del sensor ultrasónico,
 * y los siguientes 3 son aceleración en X-Y-Z.
 */
void Serial_Transmitir() {
	uint16_t 		distancia;
	Mpu6050::Vec3	aceleracion;
	int8_t			*trama = nullptr;
	uint32_t 		txSize;
	uint32_t 		tamCarTrama = sizeof(char);
	uint32_t		ultrasonidoTramaPos = 3*tamCarTrama;													// '[' 'u' '='
	uint32_t		acelerometroXTramaPos = ultrasonidoTramaPos + sizeof(distancia) + 4*tamCarTrama;		// ... ',' 'a' 'x' '='
	uint32_t		acelerometroYTramaPos = acelerometroXTramaPos + sizeof(aceleracion.x) + 4*tamCarTrama;	// ... ',' 'a' 'y' '='
	uint32_t		acelerometroZTramaPos = acelerometroYTramaPos + sizeof(aceleracion.x) + 4*tamCarTrama;	// ... ',' 'a' 'z' '='


	// < DEBUG >
	// >> Ver cómo mandar datos de aceleración.


	txSize = 2*tamCarTrama + sizeof(distancia) + 3*tamCarTrama + sizeof(aceleracion) + 11*tamCarTrama;	// 2 por inicio + fin de trama. 3 por separadores. 11 caracteres de identificación.
//	txSize = 2*tamCarTrama + sizeof(distancia);	// 2 por inicio + fin de trama.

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
	for ( uint8_t i = 0; i < sizeof(distancia); ++i ) {
		trama[ultrasonidoTramaPos + i] = (distancia == 0) ? '0' : ((int8_t *) &distancia)[i];
	}

	// ## Acelerómetro ##
	imu.update( 0.010f );
	aceleracion = imu.acceleration();   // m/s2 (sin gravedad)
	// TODO: revisar escritura de '0' o si mandar todo binario.
	// X
	for ( uint8_t i = 0; i < sizeof(aceleracion.x); ++i ) {
		trama[acelerometroXTramaPos + i] = (aceleracion.x == 0) ? '0' : ((int8_t *) &(aceleracion.x))[i];
	}

	// Y
	for ( uint8_t i = 0; i < sizeof(aceleracion.y); ++i ) {
		trama[acelerometroYTramaPos + i] = (aceleracion.y == 0) ? '0' : ((int8_t *) &(aceleracion.y))[i];
	}

	// Z
	for ( uint8_t i = 0; i < sizeof(aceleracion.z); ++i ) {
		trama[acelerometroZTramaPos + i] = (aceleracion.z == 0) ? '0' : ((int8_t *) &(aceleracion.z))[i];
	}

	// ### Armado de trama ###

	serialCOMS_LPC_ESP.Transmit( trama, txSize );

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
	uint8_t 	__datosRx[__UART_MAX_RX];


	for ( uint8_t index = 0; index < __UART_MAX_RX; ++index ) {
		__datosRx[index] = 0;
	}

//	timer_SerialTimeout.TimerStart( SERIAL_TIMEOUT );
	timer_SerialTimeout.TimerStart( SERIAL_TIMEOUT, Timer::bases_t::DEC, nullptr );
//	__Serial_Timeout_expired = false;

	// Recibe y guarda los datos de la Uart (Rx).
	serialCOMS_LPC_ESP.Receive( __datosRx, __UART_MAX_RX );

	for ( uint8_t i = 0; i < __UART_MAX_RX; ++i ) {

		// ## Timeout ##
//		timer_SerialTimeout.TmrEvent();
		// Sobrecarga de booleano; pregunta si venció.
		if ( timer_SerialTimeout ) {
			estado_SerialRx = Estados_SerialRx_t::ESPERANDO_INICIO_DE_TRAMA;
//			__Serial_Timeout_expired = false;
			break;
		}


		tmpDatoInput_Rx = __datosRx[i];

		switch ( estado_SerialRx ) {

			case Estados_SerialRx_t::ESPERANDO_INICIO_DE_TRAMA:

				if ( tmpDatoInput_Rx == trama_t::INICIO_DE_TRAMA ) {
					estado_SerialRx = Estados_SerialRx_t::ESPERANDO_FIN_DE_TRAMA;
				}

				break;


			case Estados_SerialRx_t::ESPERANDO_FIN_DE_TRAMA:

				if ( tmpDatoInput_Rx != trama_t::FIN_DE_TRAMA ) {
					__datosRx[nByteRx] = tmpDatoInput_Rx;
					++nByteRx;
					break;
				}

				if ( nByteRx >= __UART_MAX_RX ) {
					__serial_errorFlag = true;
					break;
				}

				if ( tmpDatoInput_Rx == trama_t::FIN_DE_TRAMA ) {
					estado_SerialRx = Estados_SerialRx_t::ESPERANDO_INICIO_DE_TRAMA;
					procesarTrama( __datosRx, nByteRx );
					break;
				}

				break;
		}
	}

//	timer_RxDelay.TimerStart( 5, Serial_Desentramar, Timer::bases_t::DEC );
	timer_RxDelay.TimerStart( SERIAL_RX_DELAY, Timer::bases_t::DEC, Serial_Desentramar );
}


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
				// Avanzar por un período igual a SERIAL_RX_DELAY.
				motorPrincipal.start();
				break;

			case comandos_t::COMANDO_IZQUIERDA:
				// Virar a izquierda por un período igual a SERIAL_RX_DELAY.
				break;

			case comandos_t::COMANDO_RETROCEDER:
				// Retroceder por un período igual a SERIAL_RX_DELAY.
				break;

			case comandos_t::COMANDO_DERECHA:
				// Virar a derecha por un período igual a SERIAL_RX_DELAY.
				break;

			case comandos_t::COMANDO_FRENAR:
				// Frenar completamente.
				break;
		}
	}
}



// ====================================================================================
// ====================================================================================


/* ###########################################
 * ### FUNCIONES PÚBLICAS ###
 * ########################################### */

/*********************************************
 * CheckTimers
 *********************************************
 * @brief:	Checkea por eventos de timers.
 *
 * @return:	void
 */
void CheckTimers() {
	timer_RxDelay.TmrEvent();
	timer_TxDelay.TmrEvent();
	timer_SerialTimeout.TmrEvent();
}


/*********************************************
 * MaquinaDeEstados_General
 *********************************************
 * @brief:	Máquina de estados general a ejecutarse periódicamente.
 *
 * @return:	void
 */
void MaquinaDeEstados_General() {
//	if ( MdE_SerialTx[estado_SerialTx] != nullptr )
//		MdE_SerialTx[estado_SerialTx]();
	Serial_Transmitir();

//	if ( MdE_SerialRx[estado_SerialRx] != nullptr )
//		MdE_SerialRx[estado_SerialRx]();
	Serial_Desentramar();
}

