/*
 * outputs.h
 *
 *  Created on: 23 ago. 2026
 *      Author: mateo
 */

#ifndef MODULOS_IO_OUTPUTS_H_
#define MODULOS_IO_OUTPUTS_H_

#include "tipos.h"

/*! \class outputs outputs.h "src/Modulos/outputs.h"
 *  \brief Clase abstracta de salidas
 *
 * Clase pensada para modelar la interfaz de una salida
 */

class outputs
{
	public:
		outputs(){};
		virtual uint8_t SetDirOutputs(void)=0;
		virtual uint8_t SetPin(void)const =0;
		virtual uint8_t ClrPin(void)const =0;
		virtual uint8_t SetTogglePin(void) =0;
		virtual uint8_t SetPinMode_OUT(void)=0;
		virtual ~outputs(){};
};


#endif /* MODULOS_IO_OUTPUTS_H_ */
