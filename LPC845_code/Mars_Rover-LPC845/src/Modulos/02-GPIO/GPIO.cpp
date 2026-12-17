#include "Modulos/02-GPIO/GPIO.h"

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
const uint8_t IOCON_INDEX_PIO0[] = { 17,11,6,5,4,3,16,15,4,13,8,7,2,1,18,10,9,0,30,29,28,27,26,25,24,23,22,21,20,0,0,35};
const uint8_t IOCON_INDEX_PIO1[] = { 36,37,3,41,42,43,46,49,31,32,55,54,33,34,39,40,44,45,47,48,52,53,0,0,0,0,0,0,0,50,51};

/***********************************************************************************************************************************
 *** VARIABLES GLOBALES PUBLICAS
 **********************************************************************************************************************************/

/***********************************************************************************************************************************
 *** VARIABLES GLOBALES PRIVADAS AL MODULO
 **********************************************************************************************************************************/

/***********************************************************************************************************************************
 *** IMPLEMENTACION DE LOS METODODS DE LA CLASE
 **********************************************************************************************************************************/
GPIO::GPIO ( port_t port , uint8_t bit , uint8_t mode , activity_t activity , direction_t direction ) :
m_port ( port) , m_bit ( bit ) , m_modo ( mode ) , m_actividad ( activity ) , m_direccion ( direction )
{
	m_error = OK;

	if ( m_port > PORT1 )
		m_error = ERROR;
	if ( m_port == PORT0 && m_bit > B_PORT0 )
		m_error = ERROR;
	if ( m_port == PORT1 && m_bit > B_PORT1 )
		m_error = ERROR;

	if ( m_error == OK ) {

		SwitchMatrix_EnableDisable( true );								// 7 = SWM
		SYSCON->SYSAHBCLKCTRL0 |= (1 << 6) | (1 << 20) | (1 << 18);		// 6 = GPIO0	20 = GPIO1	18 = IOCON

		switch ( m_direccion ) {
			case OUTPUT:
				SetPinModeOut();
				SetDirOutputs();
				break;

			case INPUT:
				SetDirInputs();
				SetPinModeIn();
				break;
		}

		SwitchMatrix_EnableDisable( false );							// 7 = SW
	}

}

uint8_t GPIO::SetPin ( void )
{
	if ( m_error == OK )
	{
		if ( m_actividad == HIGH )
			GPIO_REG->B[ m_port ][m_bit]  = ON;
		else
			GPIO_REG->B[ m_port ][m_bit]  = OFF;
	}

	return m_error;
}

uint8_t GPIO::ClrPin ( void )
{
	if ( m_error == OK )
	{
		if ( m_actividad == HIGH )
			GPIO_REG->CLR[ m_port ] = 1 << m_bit ;
		else
			GPIO_REG->SET[ m_port ] = 1 << m_bit ;
	}
	return m_error;
}

uint8_t GPIO::SetTogglePin ( void )
{
	if ( m_error == OK )
		GPIO_REG->NOT[ m_port ] = 1 << m_bit ;

	return m_error;
}

uint8_t GPIO::SetDirOutputs ( void )
{
	if ( m_error == OK )
	{
		m_direccion = OUTPUT ;
		GPIO_REG->DIRSET[ m_port ] = 1 << m_bit ;
	}

	return m_error ;
}

uint8_t GPIO::SetDirInputs ( void )
{
	if ( m_error == OK )
	{
		m_direccion = INPUT ;
		GPIO_REG->DIRCLR[ m_port ] = 1 << m_bit ;
	}

	return m_error ;
}

uint8_t GPIO::SetToggleDir ( void )
{
	if ( m_error == OK )
		GPIO_REG->DIRNOT[m_port] = ( 1 << m_bit );

	return m_error;
}

uint8_t GPIO::GetPin ( void ) const
{
	uint8_t in;
	in = GPIO_REG->B[m_port][m_bit] ;
	in = (m_actividad == HIGH ) ? in : !in;

	if ( m_error == OK )
		return in;
	return m_error;
}

uint8_t GPIO::SetPinModeOut( void ) {
	uint8_t Indice_PortPin;

	if ( m_error == OK ) {

		Indice_PortPin = ( m_port == PORT0 ) ? IOCON_INDEX_PIO0[m_bit] : IOCON_INDEX_PIO1[m_bit];

		// Limpieza de modos en IOCON.
		IOCON->PIO[ Indice_PortPin ] = 0x0;
	}

	return m_error;
}

uint8_t GPIO::SetPinModeIn ( void ) {
	uint8_t Indice_PortPin;

	if ( m_error == OK ) {

		Indice_PortPin = ( m_port == PORT0 ) ? IOCON_INDEX_PIO0[m_bit] : IOCON_INDEX_PIO1[m_bit];

		IOCON->PIO[ Indice_PortPin ] = ~0x18;
		IOCON->PIO[ Indice_PortPin ] = (uint32_t)m_modo << 3;
	}

	return m_error;
}

GPIO & GPIO::operator=( bool estado )
{
	if ( estado == ON )
		SetPin();
	else
		ClrPin();
	return *this;
}

bool GPIO::operator== ( bool estado )
{
	if ( GetPin() == estado )
		return true ;
	return false;
}

bool GPIO::operator== ( GPIO & gpio )
{
	if ( GetPin() == gpio.GetPin() )
		return true ;
	return false;
}
GPIO::operator bool( )
{
	return GetPin();
}
