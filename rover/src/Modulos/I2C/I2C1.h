/*
 * I2C1.h
 *
 *  Created on: 23 ago. 2026
 *      Author: mateo
 */

#ifndef MODULOS_I2C_I2C1_H_
#define MODULOS_I2C_I2C1_H_

#include "inicializacion.h"
#include "tipos.h"
#include "PerifericosTemporizados/PerifericoTemporizado.h"

class I2C1:public PerifericoTemporizado
{
	public:
		enum estado_tx: uint8_t {SI, NO};
		enum estado_i2c: uint8_t{Libre, Recibiendo, transmitiendo, NO_OK_DIR, NO_OK_DATO};

		I2C1(uint8_t SDA_PORT ,uint8_t SDA_PIN , uint8_t SCL_PORT ,uint8_t SCL_PIN );

		void LeerEstado(void);
		void Transmitir(uint8_t buffer);
		uint8_t Recibir();

		void handlerDelPeriferico ( void );

		virtual ~I2C1();

	private:
		uint8_t	bufferTX;
		uint8_t	bufferRX;
		estado_tx nuevo_envio;
		static estado_i2c Estado;
};


#endif /* MODULOS_I2C_I2C1_H_ */
