/*
 * gpio.cpp
 *
 *  Created on: 23 ago. 2026
 *      Author: mateo
 */

#include "gpio.h"
#include "inicializacion.h"
#include "PerifericosTemporizados/PerifericoTemporizado.h"
#include "LPC845.h"

/**
	\fn 		gpio(uint8_t, uint8_t, uint8_t, uint8_t, uint8_t)
	\brief 		Función constructor de clase gpio
 	\details 	Crea objeto gpio
 	\param 		uint8_r port: puerto de gpio
 	\param 		uint8_r bit: pin de gpio
 	\param 		uint8_r modo: modo de gpio (push pull/ open drain si es salida), (no pull / pull up / pull down / repetidor)
	\param 		uint8_r actividad: activo bajo / alto
	\param 		uint8_r direccion: entrada / salida
	\return 	void
*/
gpio::gpio(uint8_t port, uint8_t bit, uint8_t modo, uint8_t actividad, uint8_t direccion):
	 m_port(port), m_bit(bit), m_modo(modo), m_actividad(actividad), m_direccion(direccion)
{
	// TODO Auto-generated constructor stub
	// El puerto y el pin son correctos
	m_error = OK;
	if(m_port > PORT1)
		m_error = ERROR;
	if(m_port > PORT0 && m_bit > B_PORT0)
		m_error = ERROR;
	if(m_port > PORT1 && m_bit > B_PORT1)
			m_error = ERROR;

	// Si no hay error enciendo el clock
	if(m_error == OK)
		SYSCON->SYSAHBCLKCTRL0 |= (1<<6) | (1<<20) | (1<<18);	// GPIO0, GPIO1, IOCON

	if(m_direccion == OUTPUT)
	{
		SetPinMode_OUT();
		SetDirOutputs();
	}

	if(m_direccion == INPUT)
	{
		SetPinMode_IN();
		SetDirInputs();
	}
}

/**
	\fn 		uint8_t SetPin(void)const
	\brief 		Función activa el pin de gpio
 	\details 	Pone el pin de gpio en 1 o en 0 dependiendo del parametro actividad
 	\param 		void
	\return 	uint8_t OK / ERROR
*/
uint8_t gpio::SetPin(void)const{
	if(m_error == OK){
		if(m_actividad == HIGH){
			GPIO->SET[m_port] = 1 << m_bit;
		}
		else{
			GPIO->CLR[m_port] = 1 << m_bit;
		}
	}
	return m_error;
}

/**
	\fn 		uint8_t ClrPin(void)const
	\brief 		Función desactiva el pin de gpio
 	\details 	Pone el pin de gpio en 0 o en 1 dependiendo del parametro actividad
 	\param 		void
	\return 	uint8_t OK / ERROR
*/
uint8_t gpio::ClrPin(void)const{
	if(m_error == OK){
		if(m_actividad == HIGH){
			GPIO->CLR[m_port] = 1 << m_bit;
		}
		else{
			GPIO->SET[m_port] = 1 << m_bit;
		}
	}
	return m_error;
}

/**
	\fn 		uint8_t SetTogglePin(void)
	\brief 		Función invierte el pin de gpio
 	\details 	Invierte el valor del pin de gpio representado por el objeto
 	\param 		void
	\return 	uint8_t OK / ERROR
*/
uint8_t gpio::SetTogglePin(void){
	if(m_error == OK)
		GPIO->NOT[m_port] = 1 << m_bit;
	return m_error;
}

/**
	\fn 		uint8_t GetPin(void) const
	\brief 		Función devuelte el estado del pin
 	\details 	Devuelve el valor del pin de gpio representado por el objeto en funcion de el parametro actividad
 	\param 		void
	\return 	uint8_t OK / ERROR
*/
uint8_t gpio::GetPin(void) const{
	if(m_error == OK)
		return (m_actividad == HIGH)?GPIO->B[m_port][m_bit]:!GPIO->B[m_port][m_bit];
	return m_error;
}

/**
	\fn 		uint8_t SetDirOutputs(void)
	\brief 		Configura la dirección del pin como salida
 	\details 	Configura la dirección del pin como salida
 	\param 		void
	\return 	uint8_t OK / ERROR
*/
uint8_t gpio::SetDirOutputs(void){
	if(m_error == OK){
		m_direccion = OUTPUT;
		GPIO->DIRSET[m_port] = 1 << m_bit;
	}
	return m_error;
}

/**
	\fn 		uint8_t SetDirInputs(void)
	\brief 		Configura la dirección del pin como entrada
 	\details 	Configura la dirección del pin como entrada
 	\param 		void
	\return 	uint8_t OK / ERROR
*/
uint8_t gpio::SetDirInputs(void){
	if(m_error == OK){
		m_direccion = INPUT;
		GPIO->DIRCLR[m_port] = 1 << m_bit;
	}
	return m_error;
}

/**
	\fn 		uint8_t SetToggleDir(void)
	\brief 		Invierte la dirección del pin
 	\details 	Invierte la dirección del pin
 	\param 		void
	\return 	uint8_t OK / ERROR
*/
uint8_t gpio::SetToggleDir(void){
	if(m_error == OK){
		// La acutalización de la variable miebro direccion no se hace en el codigo de la presentacion
		m_direccion == OUTPUT? m_direccion = INPUT : m_direccion = OUTPUT;
		GPIO->DIRNOT[m_port] = 1 << m_bit;
	}
	return m_error;
}

/**
	\fn 		uint8_t SetPinMode_IN(void)
	\brief 		Configura el modo de entrada
 	\details 	Configura el modo electrico de entrada del pin  en funcion del parametro modo
 	\param 		void
	\return 	uint8_t OK / ERROR
*/
uint8_t gpio::SetPinMode_IN(void){
	uint8_t Indice_PortPin;
	if(m_error == OK){
		if(m_port)
			Indice_PortPin =  IOCON_INDEX_PIO1[m_bit];
		else
			Indice_PortPin =  IOCON_INDEX_PIO0[m_bit];
		IOCON->PIO[Indice_PortPin] = IOCON_PIO_MODE(m_modo);
	}
	return m_error;
}

/**
	\fn 		uint8_t SetPinMode_OUT(void)
	\brief 		Configura el modo de salida
 	\details 	Configura el modo electrico de salida del pin en funcion del parametro modo
 	\param 		void
	\return 	uint8_t OK / ERROR
*/
uint8_t gpio::SetPinMode_OUT(void){
	uint8_t Indice_PortPin;
	if(m_error == OK){
		if(m_port)
			Indice_PortPin =  IOCON_INDEX_PIO1[m_bit];
		else
			Indice_PortPin =  IOCON_INDEX_PIO0[m_bit];
		IOCON->PIO[Indice_PortPin] = IOCON_PIO_OD(m_modo);
	}
	return m_error;
}

/**
	\fn 		~gpio()
	\brief 		Destructor
 	\details 	Destructor
 	\param 		void
	\return 	uint8_t OK / ERROR
*/
gpio::~gpio() {
	// TODO Auto-generated destructor stub
}



