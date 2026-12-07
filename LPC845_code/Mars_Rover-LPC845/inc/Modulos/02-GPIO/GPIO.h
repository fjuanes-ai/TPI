
/*
 * GPIO.h
 *
 *  Created on: Apr 15, 2026
 *      Author: iyopolo
 */


#ifndef MODULOS_02_GPIO_GPIO_H_
	#define MODULOS_02_GPIO_GPIO_H_

/***********************************************************************************************************************************
 *** INCLUDES GLOBALES
 **********************************************************************************************************************************/
#include "Drivers/LPC845.h"
#include "Modulos/01-In_Out/in.h"
#include "Modulos/01-In_Out/out.h"

/***********************************************************************************************************************************
 *** DEFINES GLOBALES
 **********************************************************************************************************************************/

/***********************************************************************************************************************************
 *** MACROS GLOBALES
 **********************************************************************************************************************************/

/***********************************************************************************************************************************
 *** TIPO DE DATOS GLOBALES
 **********************************************************************************************************************************/

/***********************************************************************************************************************************
 *** VARIABLES GLOBALES
 **********************************************************************************************************************************/

/***********************************************************************************************************************************
 *** IMPLANTACION DE LA CLASE
 **********************************************************************************************************************************/
class GPIO : public Outputs ,  public Inputs
{
	protected:
		const 	uint8_t m_port ;
		const 	uint8_t m_bit ;
		const 	uint8_t m_modo ;
				uint8_t m_direccion ;
		const 	uint8_t m_actividad ;
				int8_t  m_error ;
	public:
		enum port_t			{ PORT0 , PORT1 };
		enum max_bits_port_t{ B_PORT0 = 31 , B_PORT1 = 31 };
		enum direction_t	{ INPUT , OUTPUT };
		enum power_t		{ OFF , ON };
		enum mode_output_t 	{ PUSHPULL , OPENCOLECTOR }; // el orden esta atado a las hojas de datos
		enum mode_input_t 	{ INACTIVE , PULLDOWN , PULLUP , REPEATER };
		enum activity_t		{ LOW ,	HIGH };
		enum error_t		{ ERROR = 2 , OK };

		GPIO ( uint8_t port , uint8_t bit , uint8_t mode , uint8_t activity , uint8_t direction );

		uint8_t SetPin ( void );
		uint8_t ClrPin ( void );
		uint8_t SetTogglePin ( void ) ;
		uint8_t SetDirInputs ( void )  ;
		uint8_t SetDirOutputs ( void )  ;
		uint8_t SetToggleDir ( void ) ;
		uint8_t GetPin ( void ) const ;
		uint8_t SetPinModeOut ( void )  ;
		uint8_t SetPinModeIn ( void ) ;
		GPIO& operator=( bool estado );
		bool operator== ( bool estado );
		bool operator== ( GPIO& );

		explicit operator bool( ) ;

		~GPIO (){};
};


#endif /* GPIO_H_ */
