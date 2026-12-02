/*
 * PuenteH.h
 *
 *  Created on: 16 sep. 2026
 *      Author: mateo
 */

#ifndef MODULOS_PUENTEH_PUENTEH_H_
#define MODULOS_PUENTEH_PUENTEH_H_


#include "tipos.h"
#include "Gpio/gpio.h"
#include "PWM/PWM.h"

/*
 *  Maneja la dirección de giro (vía GPIO, pines IN1-IN4) y la velocidad
 *  (vía PWM sobre el SCT, pines ENA/ENB) de dos motores DC, y expone el
 *  estado actual de cada uno para que se pueda armar el byte "estadoMotores"
 *  que viaja en la trama hacia el ESP32-CAM.
 *
 *  Todos los pines de dirección y de PWM se asumen sobre PORT0.
 */

class PuenteH
{
	public:
			enum motor_t {MOTOR_A = 0, MOTOR_B = 1};
			enum direccion_t {DETENER = 0, ADELANTE = 1, ATRAS = 2, FRENO = 3};

			/*Estado actual de un motor (dirección + velocidad aplicada)*/
			struct estado_t
			{
				direccion_t dir;
				uint32_t    velocidad; // duty aplicado, misma unidad que PWM::ConfigPWM
			};

	/*	PuenteH(uint8_t, uint8_t, uint8_t, uint8_t, uint8_t, uint8_t, uint32_t)
	 *	Constructor de la clase PuenteH
	 *	bit_IN1, bit_IN2: pines de dirección del Motor A (PORT0)
	 *	bit_IN3, bit_IN4: pines de dirección del Motor B (PORT0)
	 *	bit_ENA: pin de PWM (velocidad) del Motor A (PORT0, va a SCT_OUT0)
	 *	bit_ENB: pin de PWM (velocidad) del Motor B (PORT0, va a SCT_OUT1)
	 *	periodo_pwm: período del SCT (compartido), en las unidades que usa PWM::SetPeriodo
	 */
			PuenteH(uint8_t bit_IN1, uint8_t bit_IN2, uint8_t bit_IN3, uint8_t bit_IN4,
					uint8_t bit_ENA, uint8_t bit_ENB, uint32_t periodo_pwm);

			void SetDireccion(motor_t motor, direccion_t dir);
			void SetVelocidad(motor_t motor, uint32_t duty);
			void Detener(motor_t motor);
			void DetenerTodo(void);
			estado_t GetEstado(motor_t motor) const;

	/*	Empaqueta el estado de ambos motores en 1 byte, listo para EnviarTramaESP32.
	 * 	bits 0-1: dirección Motor A (0=STOP,1=FORWARD,2=BACKWARD,3=BRAKE)
	 *  bits 2-3: dirección Motor B
	 *  bits 4-7: libres (reservados para flags futuros, ej. sobrecorriente)
	 */

			uint8_t ConstruirEstadoMotores(void) const;

	/*	Aplica un comando recibido con la trama '$'[dirA][velA][dirB][velB]'%'
	 *  buffer: 6 bytes ya recibidos completos
	 *  return true si la trama era válida y se aplicó, false si se descartó
	 */

			bool ProcesarComando(const uint8_t *buffer);
			virtual ~PuenteH();

	private:
			gpio m_IN1;
			gpio m_IN2;
			gpio m_IN3;
			gpio m_IN4;
			PWM  m_pwmA;
			PWM  m_pwmB;

			estado_t m_estadoA;
			estado_t m_estadoB;

	void AplicarDireccion(gpio &pinPrincipal, gpio &pinSecundario, direccion_t dir);
};

#endif /* MODULOS_PUENTEH_PUENTEH_H_ */
