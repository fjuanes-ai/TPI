/*
 * colacircular.h
 *
 *  Created on: 23 ago. 2026
 *      Author: mateo
 */

#ifndef MODULOS_UART_COLACIRCULAR_H_
#define MODULOS_UART_COLACIRCULAR_H_

#include "tipos.h"
class Uart; // forward

class ColaCircular
{
	public:
    		explicit ColaCircular(uint32_t capacidad);
    		~ColaCircular();

    		// Encola SIEMPRE (no se controla “lleno”).
    		uint8_t push(uint8_t dato);

    		// Desencola: 1 si leyó, 0 si estaba vacía.
    		uint8_t pop(uint8_t& dato);

	private:
    		uint8_t*  m_buf;
    		uint32_t  m_tam;              // tamaño dinámico
    		volatile uint32_t m_inxIn;    // próximo a escribir
    		volatile uint32_t m_inxOut;   // próximo a leer

    		//friend class Uart;            // Uart puede tocar índices si quiere
};

#endif /* MODULOS_UART_COLACIRCULAR_H_ */
