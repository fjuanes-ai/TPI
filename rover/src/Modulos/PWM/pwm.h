/*
 * pwm.h
 *
 *  Created on: 16 sep. 2026
 *      Author: mateo
 */

#ifndef MODULOS_PWM_PWM_H_
#define MODULOS_PWM_PWM_H_

#include "LPC845.h"

class PWM
{
	public:
			enum  Actividad {ALTA, BAJA};
			PWM(uint8_t port,uint8_t bit,bool Act);
			void SetPeriodo(uint32_t periodo); /*en ms*/
			void ConfigPWM( uint32_t duty);

			virtual ~PWM();
			void on();		/*por ahora no tiene codigo*/
			void off();		/*por ahora no tiene codigo*/

	private:
			void activarPin_PWM();
			void iniciarMotor();
			enum activated {ON, OFF};
			void apagarMotor(void);

			uint8_t  m_port;
			uint8_t m_bit;
			uint32_t m_duty;
			uint8_t m_Count_PWM;
			bool m_Actividad;
			static activated m_Activated;
			static uint32_t m_periodo;
			static uint8_t Count_PWM;
};

#endif /* MODULOS_PWM_PWM_H_ */
