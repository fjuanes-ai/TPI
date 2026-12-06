/*
 * inputs.h
 *
 *  Created on: 23 ago. 2026
 *      Author: mateo
 */

#ifndef MODULOS_IO_INPUTS_H_
#define MODULOS_IO_INPUTS_H_

#include "tipos.h"

/*! \class inputs inputs.h "src/Modulos/inputs.h"
 *  \brief Clase abstracta de entradas
 *
 * Clase pensada para modelar la interfaz de una entrada
 */
class inputs
{
	public:
		inputs(){};
		virtual uint8_t SetDirInputs(void)=0;
		virtual uint8_t GetPin(void)const =0;
		virtual uint8_t SetPinMode_IN(void)=0;
		virtual ~inputs(){};
};



#endif /* MODULOS_IO_INPUTS_H_ */
