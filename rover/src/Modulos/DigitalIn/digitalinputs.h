/*
 * digitalinputs.h
 *
 *  Created on: 23 ago. 2026
 *      Author: mateo
 */

#ifndef MODULOS_DIGITALIN_DIGITALINPUTS_H_
#define MODULOS_DIGITALIN_DIGITALINPUTS_H_

/*INCLUDES GLOBALES*/
#include "Gpio/gpio.h"
#include "tipos.h"
#include "PerifericosTemporizados/PerifericoTemporizado.h"
/*DEFINES GLOBALES*/
#define MAX_BOUNCE		25

/*MACROS GLOBALES*/

/*TIPO DE DATOS GLOBALES*/

/*VARIABLES GLOBALES*/

/*IMPLANTACION DE LA CLASE**/
class DigitalInputs : protected gpio , public PerifericoTemporizado
{
	private:
		uint8_t m_BufferEntrada ;
		uint8_t m_MaxBounce ;
		uint8_t m_CountBounce ;
	public:
		DigitalInputs( uint8_t puerto , uint8_t bit , uint8_t modo , uint8_t actividad , uint8_t MaxBounce = MAX_BOUNCE );
		uint8_t get ( void );
		explicit operator bool( ) ;
		bool operator!( void );

		// las virtuales puras deben ser si o si redefinidas
		void handlerDelPeriferico ( void );
		virtual ~DigitalInputs( );
};

#endif /* MODULOS_DIGITALIN_DIGITALINPUTS_H_ */
