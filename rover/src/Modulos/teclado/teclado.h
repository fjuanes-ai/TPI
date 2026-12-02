/*
 * teclado.h
 *
 *  Created on: 22 sep. 2026
 *      Author: mateo
 */

#ifndef MODULOS_TECLADO_TECLADO_H_
#define MODULOS_TECLADO_TECLADO_H_

#include "Gpio/Gpio.h"
#include "Systick/systick.h"
#include "PerifericosTemporizados/perifericotemporizado.h"

#define NO_KEY		0xff

class Teclado : public PerifericoTemporizado
{
	private:
		gpio **m_ret;
		gpio **m_scn;

		uint8_t m_TeclaEstadoInicial ;
		uint8_t m_TeclaCantidadDeRebotes ;
		uint8_t m_BufferTeclado ;
		uint8_t m_MaxRebotes;
		int8_t m_MaxReturns;
		int8_t m_MaxScans;

	public:
		Teclado ( gpio **r , gpio **s = nullptr);
		void HandlerDelPeriferico ( void );
		uint8_t	GetKey( void );
		virtual ~Teclado();

	private:
		uint8_t TecladoHW ( void );
		void TecladoSW ( uint8_t TeclaEstadoActual );
};

#endif /* MODULOS_TECLADO_TECLADO_H_ */
