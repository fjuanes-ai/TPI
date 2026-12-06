/*
 * pasoapaso.h
 *
 *  Created on: 21 sep. 2026
 *      Author: mateo
 */

#ifndef MODULOS_PASO_A_PASO_PASOAPASO_H_
#define MODULOS_PASO_A_PASO_PASOAPASO_H_

#include "DigitalOut/digitaloutputs.h"
#include "Gpio/gpio.h"

class Paso_a_paso:public PerifericoTemporizado
{
	public:
			enum giro: uint8_t {HORARIO , ANTIHORARIO};
			Paso_a_paso(uint8_t Ports[6],uint8_t Bits[6]);
			virtual ~Paso_a_paso();
			void handlerDelPeriferico ( void );
			void on();
			void off();
			void GirarServo(giro Sentido, float32_t cantGrados,uint32_t Velocidad);

	private:
			uint8_t m_estado=0;
			gpio m_giro;
			gpio m_paso;
			gpio m_M0;
			gpio m_M1;
			gpio m_M2;
			gpio m_Driver;

			uint8_t m_on;
			float32_t m_Velocidad;
			float32_t m_coutPeriodo=0;
			float32_t m_countPaso=0;
};

#endif /* MODULOS_PASO_A_PASO_PASOAPASO_H_ */
