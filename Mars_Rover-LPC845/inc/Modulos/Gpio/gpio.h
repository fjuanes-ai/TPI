/*
 * gpio.h
 *
 *  Created on: 23 ago. 2026
 *      Author: mateo
 */

#ifndef MODULOS_GPIO_GPIO_H_
#define MODULOS_GPIO_GPIO_H_

#include "tipos.h"
#include "io/inputs.h"
#include "io/outputs.h"

/*! \class gpio gpio.h "src/Modulos/gpio.h"
 *  \brief Clase que representa las gpio del LPC845
 *
 *
 */

const uint8_t IOCON_INDEX_PIO0[] = { 17,11,6,5,4,3,16,15,4,13,8,7,2,1,18,10,9,0,30,29,28,27,26,25,24,23,22,21,20,0,0,35};
const uint8_t IOCON_INDEX_PIO1[] = { 36,37,3,41,42,43,46,49,31,32,55,54,33,34,39,40,44,45,47,48,52,53,0,0,0,0,0,0,0,50,51};

class gpio : public outputs, public inputs
{

	protected:
		const 	uint8_t m_port;
		const 	uint8_t m_bit;
		uint8_t m_modo;
		const 	uint8_t m_actividad;			// Es un parametro similar a mode y direction, o sea que se puede modificar en aplicacions por lo tanto no tiene sentido que sea const
		uint8_t m_direccion;
		uint8_t m_error;

	public:
		// ENUMS HW dependiente
		enum port_t {PORT0,PORT1};
		enum max_bits_ports_t {B_PORT0=31, B_PORT1=9};
		enum direccion {INPUT, OUTPUT};
		enum power_t {OFF, ON};
		enum modo_output_t {PUSHPULL, OPENCOLLECTOR};
		enum modo_input_t {INACTIVE, PULLUP, PULLDOEN, REPEATER};
		enum actividad_t {LOW, HIGH};
		enum error_t {ERROR= 2, OK};

		gpio(uint8_t port, uint8_t bit, uint8_t modo, uint8_t actividad, uint8_t direccion);
		uint8_t SetDirInputs(void);
		uint8_t GetPin(void)const;
		uint8_t SetPinMode_IN(void);
		uint8_t SetDirOutputs(void);
		uint8_t SetToggleDir(void);
		uint8_t SetPin(void)const;
		uint8_t ClrPin(void)const;
		uint8_t SetTogglePin(void);
		uint8_t SetPinMode_OUT(void);
		~gpio();
};

#endif /* MODULOS_GPIO_GPIO_H_ */
