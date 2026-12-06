/*
 * PerifericoTemporizado.cpp
 *
 *  Created on: 23 ago. 2026
 *      Author: mateo
 */

#include "inicializacion.h"
#include "PerifericosTemporizados/PerifericoTemporizado.h"

/**
	\fn 		PerifericoTemporizado(void(*Callback)(void))
	\brief 		Función constructor de clase PerifericoTemporizado
 	\details 	Crea objeto de clase PerifericoTemporizado, recibe callback y lo encola
 	\param 		void(*Callback)(void): puntero a función callback
	\return 	void
*/

std::vector<PerifericoTemporizado*> g_ListaDePerifericos;

PerifericoTemporizado::PerifericoTemporizado(void(*Callback)(void)){
	m_HandlerDelPeriferico = Callback;
	if(m_HandlerDelPeriferico)
		g_ListaDePerifericos.push_back(this);
}

void PerifericoTemporizado::pushCallback (void)
{
	g_ListaDePerifericos.push_back( this );
}

