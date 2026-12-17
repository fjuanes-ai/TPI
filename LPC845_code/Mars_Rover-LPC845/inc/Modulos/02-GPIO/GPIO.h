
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
#include "Drivers/SwitchMatrix/swm.h"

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
	public:
		typedef enum 	{ PORT0 , PORT1 } port_t;
		typedef enum 	{ B_PORT0 = 31 , B_PORT1 = 31 } max_bits_port_t;
		typedef enum 	{ INPUT , OUTPUT } direction_t;
		typedef enum 	{ OFF , ON } power_t;
		typedef enum	{ PUSHPULL , OPENCOLECTOR } mode_output_t; // el orden esta atado a las hojas de datos
		typedef enum  	{ INACTIVE , PULLDOWN , PULLUP , REPEATER } mode_input_t;
		typedef enum 	{ LOW ,	HIGH } activity_t;
		typedef enum 	{ ERROR = 2 , OK } error_t;

	protected:
		const 	port_t 		m_port ;
		const 	uint8_t 	m_bit ;
		const 	uint8_t 	m_modo ;
		const 	activity_t 	m_actividad ;
				direction_t m_direccion ;
				error_t  	m_error ;

	public:
		GPIO ( port_t port , uint8_t bit , uint8_t mode , activity_t activity , direction_t direction );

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

//		~GPIO (){};
};


#endif /* GPIO_H_ */
