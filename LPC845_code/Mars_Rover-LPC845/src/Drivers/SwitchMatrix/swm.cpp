/*
 * swm.cpp
 *
 *  Created on: 23 ago. 2026
 *      Author: mateo
 */

<<<<<<< HEAD
/*	INCLUDES	*/
#include "inicializacion.h"
#include "lpc845.h"
#include "swm.h"
#include "tipos.h"
=======
/***********************************************************************************************************************************
 *** INCLUDES
 **********************************************************************************************************************************/
#include "Drivers/SwitchMatrix/swm.h"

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

/***********************************************************************************************************************************
 *** VARIABLES GLOBALES PUBLICAS
 **********************************************************************************************************************************/

/***********************************************************************************************************************************
 *** VARIABLES GLOBALES PRIVADAS AL MODULO
 **********************************************************************************************************************************/
//int f;
/***********************************************************************************************************************************
 *** IMPLEMENTACION DE LOS METODODS DE LA CLASE
 **********************************************************************************************************************************/
void SwitchMatrix_EnableDisable( bool encender ) {
	if ( encender )
		SYSCON->SYSAHBCLKCTRL0 |= 0x01 << 7;
	else
		SYSCON->SYSAHBCLKCTRL0 &= ~(0x01 << 7);
}
>>>>>>> testing

/*	IMPLEMENTACION DE METODOS Y FUNCIONES	*/

void PINASSIGN_Config( uint8_t pin_movible , uint8_t port , uint8_t pin )
{
	if ( port == 1 )
		pin = pin + 32;

	SYSCON->SYSAHBCLKCTRL0 |= SYSCON_SYSAHBCLKCTRL0_SWM_MASK;

	// Cast a puntero de 32 bits para acceder por índice numérico
	volatile uint32_t *pPinAssign = (volatile uint32_t *)&SWM0->PINASSIGN;

	pPinAssign[ pin_movible / 4 ] &= ~(0xFF << (( pin_movible % 4 ) * 8 ));
	pPinAssign[ pin_movible / 4 ] |= (pin << (( pin_movible % 4 ) * 8 ));

	SYSCON->SYSAHBCLKCTRL0 &= ~SYSCON_SYSAHBCLKCTRL0_SWM_MASK;
}

void PINENABLE_Config( uint8_t pin_config , uint8_t enable )
{
	// Activa el reloj de la Matriz de Conmutación (SWM)
	SYSCON->SYSAHBCLKCTRL0 |= SYSCON_SYSAHBCLKCTRL0_SWM_MASK;

	// TIENE LOGICA NEGADA, ES ACTIVO BAJO (PINENABLE0 para funciones fijas)
	if ( !enable )
		SWM0->PINENABLE0 |= (1 << pin_config);
	else
		SWM0->PINENABLE0 &= ~(1 << pin_config);

	// Desactiva el reloj de la SWM
	SYSCON->SYSAHBCLKCTRL0 &= ~SYSCON_SYSAHBCLKCTRL0_SWM_MASK;
}
