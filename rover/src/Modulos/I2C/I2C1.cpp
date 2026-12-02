/*
 * I2C1.cpp
 *
 *  Created on: 23 ago. 2026
 *      Author: mateo
 */

#include "I2C1.h"
#include "lpc845.h"

I2C1::I2C1(uint8_t SDA_PORT ,uint8_t SDA_PIN , uint8_t SCL_PORT ,uint8_t SCL_PIN )
{
	// TODO Auto-generated constructor stub

	/*configuracion de registros*/


	SYSCON->SYSAHBCLKCTRL0 |= (1 <<7);    /*activa el SMX*/
	SYSCON->SYSAHBCLKCTRL0 |= (1<<21);    /*habilita el reloj de I2C1*/
	SYSCON->PRESETCTRL0	   |= (1<<21); 	  /*Limbia el reset del I2C1*/
	I2C1CLKSEL			   |= (0x0<<0);   /*FRO como reloj*/
	I2C1MSTEN			   |= (1<<0);	  /*habilita funciones como maestro*/
	I2C1MSTEN			   &= ~(1<<1);	  /*deshabilita funciones como esclavo*/
	I2C1CLKDIV			   |= (0x001E<<0);/*divide en 30 el FRO*/
	I2C_MSTTIME			   |= (0x3<<0);	  /*5 periodos en bajo = 50khz*/
	I2C_MSTTIME			   |= (0x3<<4);	  /*5 periodos en alto = 50khz  (total 100khz)*/



	/*Seleccion de pines*/

	SWM0->PINASSIGN.PINASSIGN9 &= ~(0xFF<< 16); 				/*limpia la seccion I2C SDA*/
	SWM0->PINASSIGN.PINASSIGN9 |= ((32*SDA_PORT+SDA_PIN)<<16);  /*seleccion del pin I2C SDA*/
	SWM0->PINASSIGN.PINASSIGN9 &= ~(0xFF<<24);					/*limpia la seccion I2C SCL*/
	SWM0->PINASSIGN.PINASSIGN9 |= ((32*SCL_PORT+SCL_PIN)<< 24); /*seleccion del pin I2C SCL*/



	SYSCON->SYSAHBCLKCTRL0 &=~(1 <<7); /*apaga el SMX*/


	bufferTX=0;
	bufferRX=0;
	nuevo_envio=NO;
}

void I2C1::Transmitir(uint8_t buffer)
{

	bufferTX=buffer;
	nuevo_envio=SI;	/*estado para handlerDP para que se*/
}

void I2C1::LeerEstado(void)
{
	Estado = static_cast<estado_i2c>((I2C1STAT >> 1) & 0x7); /*lee MSTSTATE desde el estado 0 al 4*/
}


void I2C1::handlerDelPeriferico ( void )
{
	LeerEstado();

	if(nuevo_envio==SI)
	{
		if(Estado==Libre)
		{

		}

	}
}

I2C1::~I2C1() {
	// TODO Auto-generated destructor stub
}

