/*
 * digitaloutputs.h
 *
 *  Created on: 23 ago. 2026
 *      Author: mateo
 */

#ifndef MODULOS_DIGITALOUT_DIGITALOUTPUTS_H_
#define MODULOS_DIGITALOUT_DIGITALOUTPUTS_H_

/*	INCLUDES GLOBALES	*/
#include "tipos.h"
#include "Gpio/gpio.h"
#include "PerifericosTemporizados/PerifericoTemporizado.h"
/*	DEFINES GLOBALES*/

/*	MACROS GLOBALES	*/

/*	TIPO DE DATOS GLOBALES	*/

/*	VARIABLES GLOBALES	*/

/*	IMPLANTACION DE UNA CLASE	*/

class DigitalOutputs : protected gpio , public PerifericoTemporizado
{
	uint8_t m_buffer;

	public:
		DigitalOutputs( uint8_t puerto , uint8_t bit , uint8_t modo , uint8_t actividad , uint8_t estado );//:
		int8_t set 		( void );
		int8_t clr 		( void );
		int8_t toggle 	(void);


		DigitalOutputs& operator= ( uint8_t estado );
		void handlerDelPeriferico ( void );

		virtual ~DigitalOutputs(){};
};

#endif /* MODULOS_DIGITALOUT_DIGITALOUTPUTS_H_ */
