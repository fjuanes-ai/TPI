/*
 * systick.h
 *
 *  Created on: 23 ago. 2026
 *      Author: mateo
 */

#ifndef DRIVERS_SYSTICK_SYSTICK_H_
#define DRIVERS_SYSTICK_SYSTICK_H_

#include "tipos.h"
#include "PerifericosTemporizados/PerifericoTemporizado.h"
#include "LPC845.h"
#include <list>

using namespace std;
/***********************************************************************************************************************************
 *** TIPO DE DATOS GLOBALES
 **********************************************************************************************************************************/
#define FREQ_SYSTICK	(1)		// en ms

extern vector <PerifericoTemporizado*> g_ListaDePerifericos;

/***********************************************************************************************************************************
 *** PROTOTIPOS GLOBALES
 **********************************************************************************************************************************/
uint32_t Inicializar_SysTick( uint32_t ms );
void SysTick_CallBack_Install(void (*CallBack)(void));
void systick_callback (void);
/***********************************************************************************************************************************
 *** COMPATIBILIDAD CON C PARA SysTick_Handler PROPIA
 **********************************************************************************************************************************/
#if defined (__cplusplus)
	extern "C" {
	void SysTick_Handler(void);
	}
#endif



#endif /* DRIVERS_SYSTICK_SYSTICK_H_ */
