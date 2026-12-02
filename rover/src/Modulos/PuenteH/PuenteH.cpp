/*
 * PuenteH.cpp
 *
 *  Created on: 16 sep. 2026
 *      Author: mateo
 */

#include <PuenteH/PuenteH.h>

/*	PuenteH(uint8_t, uint8_t, uint8_t, uint8_t, uint8_t, uint8_t, uint32_t)
 * 	Constructor de la clase PuenteH
 * 	Inicializa los 4 pines de dirección como GPIO de salida (activo alto,
	push-pull) y los 2 canales de PWM para ENA/ENB. Define el período
	del PWM compartido y arranca ambos motores detenidos por seguridad.
 */
PuenteH::PuenteH(uint8_t bit_IN1, uint8_t bit_IN2, uint8_t bit_IN3, uint8_t bit_IN4,
                  uint8_t bit_ENA, uint8_t bit_ENB, uint32_t periodo_pwm) :
	m_IN1(gpio::PORT0, bit_IN1, gpio::PUSHPULL, gpio::HIGH, gpio::OUTPUT),
	m_IN2(gpio::PORT0, bit_IN2, gpio::PUSHPULL, gpio::HIGH, gpio::OUTPUT),
	m_IN3(gpio::PORT0, bit_IN3, gpio::PUSHPULL, gpio::HIGH, gpio::OUTPUT),
	m_IN4(gpio::PORT0, bit_IN4, gpio::PUSHPULL, gpio::HIGH, gpio::OUTPUT),
	m_pwmA(0, bit_ENA, PWM::ALTA),
	m_pwmB(0, bit_ENB, PWM::ALTA)
{
	m_estadoA.dir = DETENER;
	m_estadoA.velocidad = 0;
	m_estadoB.dir = DETENER;
	m_estadoB.velocidad = 0;

	m_pwmA.SetPeriodo(periodo_pwm); // período del SCT, compartido por ambos canales
	m_pwmA.ConfigPWM(0);
	m_pwmB.ConfigPWM(0);

	DetenerTodo();
}

/* void AplicarDireccion(gpio&, gpio&, direccion_t)
 * Traduce una dirección lógica a la tabla de verdad del L298N
 */
void PuenteH::AplicarDireccion(gpio &pinPrincipal, gpio &pinSecundario, direccion_t dir)
{
	switch (dir)
	{
		case ADELANTE:
						pinPrincipal.SetPin();
						pinSecundario.ClrPin();
						break;

		case ATRAS:
						pinPrincipal.ClrPin();
						pinSecundario.SetPin();
						break;
		case FRENO:
						pinPrincipal.SetPin();
						pinSecundario.SetPin();
						break;
		case DETENER:

		default:
						pinPrincipal.ClrPin();
						pinSecundario.ClrPin();
						break;
	}
}

/* void SetDireccion(motor_t, direccion_t)
 * Cambia la dirección de giro de un motor y actualiza su estado
 */
void PuenteH::SetDireccion(motor_t motor, direccion_t dir)
{
	if (motor == MOTOR_A)
	{
		AplicarDireccion(m_IN1, m_IN2, dir);
		m_estadoA.dir = dir;
	}else
		{
			AplicarDireccion(m_IN3, m_IN4, dir);
			m_estadoB.dir = dir;
		}
}

/* void SetVelocidad(motor_t, uint32_t)
 * Cambia el duty (velocidad) de un motor y actualiza su estado
 */
void PuenteH::SetVelocidad(motor_t motor, uint32_t duty)
{
	if (motor == MOTOR_A)
	{
		m_pwmA.ConfigPWM(duty);
		m_estadoA.velocidad = duty;
	}else
		{
			m_pwmB.ConfigPWM(duty);
			m_estadoB.velocidad = duty;
		}
}

/*	void Detener(motor_t)
 * Detiene un motor puntual (dirección DETENER + velocidad 0)
 */
void PuenteH::Detener(motor_t motor)
{
	SetDireccion(motor, DETENER);
	SetVelocidad(motor, 0);
}

/*	void DetenerTodo(void)
 * Detiene ambos motores
 */
void PuenteH::DetenerTodo(void)
{
	Detener(MOTOR_A);
	Detener(MOTOR_B);
}

/*
 * estado_t GetEstado(motor_t) const
 * Devuelve el estado actual (dirección + velocidad) de un motor
 * return estado_t
*/
PuenteH::estado_t PuenteH::GetEstado(motor_t motor) const
{
	return (motor == MOTOR_A) ? m_estadoA : m_estadoB;
}

/*	uint8_t ConstruirEstadoMotores(void) const
 * 	Empaqueta la dirección de ambos motores en 1 solo byte
 * 	bits 0-1: dirección Motor A, bits 2-3: dirección Motor B, bits 4-7 libres.
	Pensado para pasarlo directo como parámetro "estadoMotores" de EnviarTramaESP32.
	\return uint8_t
 */
uint8_t PuenteH::ConstruirEstadoMotores(void) const
{
	uint8_t estado = 0;
	estado |= (uint8_t)(m_estadoA.dir & 0x03);
	estado |= (uint8_t)((m_estadoB.dir & 0x03) << 2);
	return estado;
}

/*	bool ProcesarComando(const uint8_t*)
 * 	Aplica un comando recibido con la trama '$'[dirA][velA][dirB][velB]'%'
 * 	Valida el byte inicial '$' y el byte final '%' antes de tocar el hardware.
	Si la trama no es válida, no hace nada y devuelve false.
 *	buffer: 6 bytes ya recibidos completos
 *	return bool: true si se aplicó el comando, false si la trama se descartó
*/
bool PuenteH::ProcesarComando(const uint8_t *buffer)
{
	if (buffer[0] != '$' || buffer[5] != '%')
		return false;

	SetDireccion(MOTOR_A, (direccion_t)buffer[1]);
	SetVelocidad(MOTOR_A, buffer[2]);

	SetDireccion(MOTOR_B, (direccion_t)buffer[3]);
	SetVelocidad(MOTOR_B, buffer[4]);

	return true;
}

PuenteH::~PuenteH()
{
	DetenerTodo();
}

