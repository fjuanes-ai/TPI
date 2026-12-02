/*
 * digitaloutputs.cpp
 *
 *  Created on: 23 ago. 2026
 *      Author: mateo
 */

#include "digitaloutputs.h"
#include "inicializacion.h"
#include "PerifericosTemporizados/PerifericoTemporizado.h"

//gpio LEDV(gpio::PORT1,0,gpio::PUSHPULL,gpio::HIGH,gpio::OUTPUT);
DigitalOutputs::DigitalOutputs( uint8_t puerto , uint8_t bit , uint8_t modo , uint8_t actividad , uint8_t estado ):
					gpio( puerto , bit , modo , actividad, gpio::OUTPUT )
{
	m_buffer = estado;
	g_ListaDePerifericos.push_back( this );
}

int8_t DigitalOutputs::set ( void )
{
	m_buffer = gpio::ON;
	return gpio::OK;
}

int8_t DigitalOutputs::clr ( void )
{
	m_buffer =  gpio::OFF;
	return gpio::OK;
}

int8_t DigitalOutputs::toggle (void)
{
    if (m_buffer == gpio::ON )
		m_buffer = gpio::OFF;
	else
		m_buffer = gpio::ON;
	return m_error;
}

DigitalOutputs& DigitalOutputs::operator= ( uint8_t estado )
{
	m_buffer =  estado ;
	return *this;
}


void DigitalOutputs::handlerDelPeriferico ( void )
{
	if ( m_buffer )
		SetPin( );
	else
		ClrPin( );
}

