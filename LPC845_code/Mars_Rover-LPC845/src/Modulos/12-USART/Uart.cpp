/*******************************************************************************************************************************//**
 *
 * @file		uart.cpp
 * @brief		Descripcion del modulo
 * @date		5 oct. 2022
 * @author		Ing. Marcelo Trujillo
 *
 **********************************************************************************************************************************/

/***********************************************************************************************************************************
 *** INCLUDES
 **********************************************************************************************************************************/
#include "Modulos/12-USART/Uart.h"
#include "Drivers/SwitchMatrix/swm.h"
#include "Drivers/IOCON/iocon.h"

/***********************************************************************************************************************************
 *** DEFINES PRIVADOS AL MODULO
 **********************************************************************************************************************************/

/***********************************************************************************************************************************
 *** MACROS PRIVADAS AL MODULO
 **********************************************************************************************************************************/

/***********************************************************************************************************************************
 *** TIPOS DE DATOS PRIVADOS AL MODULO
 **********************************************************************************************************************************/

/***********************************************************************************************************************************
 *** TABLAS PRIVADAS AL MODULO
 **********************************************************************************************************************************/
USART_Type*  USARTS[]={ USART0, USART1, USART2, USART3, USART4 };

/***********************************************************************************************************************************
 *** VARIABLES GLOBALES PUBLICAS
 **********************************************************************************************************************************/
Uart *g_usart[ 5 ];		// Como el fabricante tiene separados los IRQs por USART, se arma un vector global que ejecute las interrupciones.

/***********************************************************************************************************************************
 *** VARIABLES GLOBALES PRIVADAS AL MODULO
 **********************************************************************************************************************************/

/***********************************************************************************************************************************
 *** IMPLEMENTACION DE LOS METODODS DE LA CLASE
 **********************************************************************************************************************************/

Uart::Uart(
		uint8_t portTx ,			// Puerto en el queremos a la Tx
		uint8_t pinTx ,				// Bit del puerto el queremos a la Tx
		uint8_t portRx ,			// Puerto en el queremos a la Rx
		uint8_t pinRx ,				// Bit del puerto el queremos a la Tx
		uint8_t  usart ,			// USART seleccionada
		uint32_t baudrate,			// velocidad de transmisión
		bits_de_datos BitsDeDatos,	// Cantidad de bits de datos
		paridad_t paridad ,			// Tipo de paridad
		uint32_t maxRx ,			// Tamaño del buffer de RX
		uint32_t maxTx)				// Tamaño del buffer de RX
{
//	uint8_t iser ;
	const uint32_t sysconClkMaskTable[5]= {
			(uint32_t)1 << 14, (uint32_t)1 << 15, (uint32_t)1 << 16, (uint32_t)1 << 30, (uint32_t)1 << 31
	};
	const uint8_t iserTable[5] 		 	= { 3, 4, 5, 30, 31 };
	const uint8_t pinAssingTableRx[5] 	= { PA_U0_RXD, PA_U1_RXD, PA_U2_RXD, PA_U3_RXD, PA_U4_RXD };
	const uint8_t pinAssingTableTx[5] 	= { PA_U0_TXD, PA_U1_TXD, PA_U2_TXD, PA_U3_TXD, PA_U4_TXD };


	m_usart = USARTS[usart];			// USART seleccionada

	m_bufferRX = new uint8_t[ maxRx ];	// buffer de Rx
	if ( !m_bufferRX || maxRx == 0 ) {
		return;
	}
	m_inxRxIn = m_inxRxOut = 0;			// indices del bufer e Rx
	m_maxRx = maxRx;					// tamaño del buffer de Rx
	for ( uint8_t i = 0; i < maxRx; ++i ) {
		m_bufferRX[i] = 0;
	}

	m_bufferTX = new uint8_t[ maxTx ];	// buffer de Tx
	if ( !m_bufferTX || maxTx == 0 ) {
		return;
	}
	m_inxTxIn = m_inxTxOut = 0;			// indices del bufer e Tx
	m_maxTx = maxTx;					// tamaño del buffer de Tx

	for ( uint8_t j = 0; j < maxTx; ++j ) {
		m_bufferTX[j] = 0;
	}

	m_flagTx = false ;					// flag de fin de Tx

	g_usart[usart] = this;

	SYSCON->SYSAHBCLKCTRL0 	|=  (sysconClkMaskTable[usart]);

	// Reseteo del periférico:
	SYSCON->PRESETCTRL0 	&= ~(sysconClkMaskTable[usart]);
	SYSCON->PRESETCTRL0 	|=  (sysconClkMaskTable[usart]);
	SYSCON->FCLKSEL[usart] 	 =   0x0;

	PINASSIGN_Config(pinAssingTableTx[usart], portTx, pinTx);
	PINASSIGN_Config(pinAssingTableRx[usart], portRx, pinRx);


	USARTS[usart]->CFG = ( 0 << 0 )				// 0=DISABLE 1=ENABLE
				| ( BitsDeDatos << 2 )			// 0=7BITS 1=8BITS 2=9BITS
				| ( paridad << 4 )				// 0=NOPARITY 2=PAR 3=IMPAR
				| ( 0 << 6 )					// 0=1BITSTOP 1=2BITSTOP
				| ( 0 << 9 )					// 0=NOFLOWCONTROL 1=FLOWCONTROL
				| ( 0 << 11 )					// 0=ASINCRONICA 1=SINCRONICA
				| ( 0 << 15 );					// 0=N/LOOP 1=LOOP. Puentea Rx con Tx.

	this->SetupLoop( false );

	// Resistencia a PULL-UP
	// Se saca porque genera un registro contínuo de 0xFF.
//	IOCON_Config_PIO( portTx, pinTx, input_mask, enable );
//	IOCON_Config_PIO( portRx, pinRx, __IOCON_MODE_PULL_UP_MASK, true );

	// OSR vale por default 15 = 0x0F
//	m_usart->OSR = 0x0F;
	USARTS[usart]->BRG = (( FREQ_CLOCK / baudrate ) / ( m_usart->OSR + 1 )) - 1;

	USARTS[usart]->INTENSET |= ( 1 << 0 );		// RX interrupcion

	NVIC->ISER[0] |= ( 1 << iserTable[usart] ); // habilitamos UART_IRQ

	USARTS[usart]->CFG |= 	( 1 << 0 );			// habilitamos USART
}

Uart::~Uart() {
	// TODO Auto-generated destructor stub
}

/* Setea un Loop donde se conecta internamente Tx con Rx
 * para poder Debuggear correctamente.
 * Por ejemplo, con PIO0_24 en Rx y PIO0_25 en Tx (datasheet, p.11 -
 * BOOT PROCESS), se conecta al VCOM o puerto virtual via USB para
 * ver por terminal.
 */
void Uart::SetupLoop( bool loop ) {
	if ( loop )
		m_usart->CFG |=   (uint32_t)(0x1 << 15);
	else
		m_usart->CFG &= ~((uint32_t)(0x1 << 15));
}

void Uart::pushRx ( uint8_t dato )
{
	m_bufferRX[ m_inxRxIn ] = dato;
	m_inxRxIn ++;
	m_inxRxIn %= m_maxRx;
}

uint8_t Uart::popRx (uint8_t * dato )
{
	if ( m_inxRxIn != m_inxRxOut )		// Se asume que hay dato si son distintos.
	{
		*dato = m_bufferRX[ m_inxRxOut ] ;
		m_inxRxOut ++;
		m_inxRxOut %= m_maxRx;
		return 1;
	}
	return 0;		// VACÍO.
}

void Uart::pushTx ( uint8_t dato )
{
	m_bufferTX[ m_inxTxIn ] = dato;
	m_inxTxIn ++;
	m_inxTxIn %= m_maxTx;
}

uint8_t Uart::popTx (uint8_t * dato )
{
	if ( m_inxTxIn != m_inxTxOut )
	{
		*dato = m_bufferTX[ m_inxTxOut ] ;
		m_inxTxOut ++;
		m_inxTxOut %= m_maxTx;
		return 1;
	}
	return 0;
}

void Uart::Transmit ( const char * msg)
{
	while ( *msg )
	{
		pushTx ( *msg );		// Carga el vector.
		msg++;

		if ( m_flagTx == false )
		{
			m_flagTx = true ;
			Tx_EnableInterupt (  );
		}

		// TODO: checkear en alguna parte el registro STAT que tira
		// data de si está IDLE Rx/Tx (1) o si ESTÁN PROCESANDO
		// RECEPCIÓN/TRANSMIMSIÓN (0).
	}
}

void Uart::Transmit ( void * msg , uint32_t n )
{
	for ( uint32_t i = 0 ; i < n ; i++ )
	{
		pushTx ( ((uint8_t*)msg)[ i ] );

		if ( m_flagTx == false )
		{
			m_flagTx = true ;
			Tx_EnableInterupt (  );
		}
	}
}


/*************************************************************************
 * Receive
 *************************************************************************
 *
 * Como a 9600 baudios un dato tarda en mandarse/recibirse aprox 1 ms,
 * pregunta cada que llega un dato para ir cargando mientras espera al PopRx.
 */
uint8_t Uart:: Receive ( void * msg , uint32_t n )
{
	uint8_t dato;

//	static uint8_t bytesLeídos = 0;
	uint8_t bytesLeídos = 0;
	uint8_t * p = (uint8_t *) msg;

	if ( !msg || n == 0 ) {
		return 0;
	}

	while ( (popRx( &dato ) != 0) && (bytesLeídos < n) ) {
		p[ bytesLeídos ] = dato;
		++bytesLeídos;
	}

	return bytesLeídos;
}


// Sobrecarga con strings.
// Se asume que se transmite el '\0'.
uint8_t Uart:: Receive ( void * msg )
{
	uint8_t dato;

	static uint8_t bytesLeídos = 0;
	char * p = ( char *) msg;

	if ( popRx ( &dato ) )
	{
		p[ bytesLeídos ] = dato ;

		if ( p[ bytesLeídos ] == '\0' )
		{
			dato = bytesLeídos;
			bytesLeídos = 0;
			return dato;
		}
		bytesLeídos ++;
	}
	return 0;
}

void Uart::Tx_EnableInterupt (  void )
{
	m_usart->INTENSET = (1 << 2);
}

void Uart::Tx_DisableInterupt (  void )
{
	m_usart->INTENCLR = (1 << 2);
}

void Uart::UART_IRQHandler ( void )
{
	uint8_t terminar ;
	uint8_t dato ;
	uint32_t stat = m_usart->STAT ;		// Se resetea por HARDWARE, por ende, la lectura es DESTRUCTIVA y requiere de una variable auxiliar.
	uint32_t errors = (uint32_t)( FRAMEERRINT | PARITYERRINT | RXNOISEINT | ABERR );

	// # RECEPCIÓN (RECEIVE) #
	if( stat & ( 1 << 0 ) )
	{
		dato = ( uint8_t ) m_usart->RXDAT ;
		if ( stat & errors ) {	// Descarte de datos con errores.
			m_usart->STAT |= errors;	// Limpia las flags escribiendo 1.
		} else {
			pushRx( dato );
		}
	}

	// # TRANSMISIÓN (TRANSMIT) #
	if( stat & (1 << 2) )
	{
		terminar = popTx ( &dato );

		if( terminar )
			m_usart->TXDAT = ( uint8_t ) dato ;
		else
		{
			Tx_DisableInterupt ( );
			m_flagTx = false ;
		}
	}
}

void UART0_IRQHandler ( void )
{
	g_usart[ 0 ]->UART_IRQHandler();
}
void UART1_IRQHandler ( void )
{
	g_usart[ 1 ]->UART_IRQHandler();
}
void UART2_IRQHandler ( void )
{
	g_usart[ 2 ]->UART_IRQHandler();
}
void PININT6_IRQHandler ( void )
{
	g_usart[ 3 ]->UART_IRQHandler();
}
void  PININT7_IRQHandler ( void )
{
	g_usart[ 4 ]->UART_IRQHandler();
}

// PRENDER LA SWITCH MATRIX
