/*
 * systick.cpp
 *
 *  Created on: 23 ago. 2026
 *      Author: mateo
 */

#include "inicializacion.h"
#include "LPC845.h"
#include "PerifericosTemporizados/PerifericoTemporizado.h"
using namespace std;

/*DEFINES PRIVADOS AL MODULO	*/
#define MAX_TICKS 	0xffffff

//!< Puntero a funcion del callback del systick
volatile void (*pf_SysTickCallback)(void) = nullptr ;

/**
	\fn 		void systick_callback ( void  )
	\brief 		Funcion callback del sytick
	\details 	Funcion callback del sytick, recorre la lista de callback encolados
 	\param 		void
	\return 	void
*/

void systick_callback ( void  )
{
	for (PerifericoTemporizado* q : g_ListaDePerifericos )
		q->handlerDelPeriferico();
}

/**
	\fn 		void SysTick_Handler(void)
	\brief 		Handler de interrupcion del sytick
	\details 	Handler de interrupcion del sytick, llama al callback del systick si este esta instalado
 	\param 		void
	\return 	void
*/

void SysTick_Handler(void)
{
	if (pf_SysTickCallback)
		pf_SysTickCallback();
}

/**
	\fn 		void SysTick_CallBack_Install(void (*PerifericoTemporizado)(void))
	\brief 		Funcion que instala callback del systick
	\details 	Funcion que instala callback del systick
 	\param 		void (*PerifericoTemporizado)(void): puntero a funcion callback
	\return 	void
*/
void SysTick_CallBack_Install(void (*PerifericoTemporizado)(void))
{
	 pf_SysTickCallback = (volatile void (*)(void))PerifericoTemporizado;
}

/**
	\fn 		uint32_t Inicializar_SysTick( uint32_t ms )
	\brief 		Funcion que inicializa el systick
	\details 	Funcion que inicializa el systick, recibe el tiempo de tick en ms
 	\param 		uint32_t ms: tiempo de interrupcion de systick en ms
	\return 	uint32_t: 0 si todo ok / 1 si la configuracion excede el tiempo maximo
*/
uint32_t Inicializar_SysTick( uint32_t ms )
{
	uint32_t FrecuenciaSystick , ticks ;
	FrecuenciaSystick = ms * 1000 ;				 	// FrecuenciaSystick = 1 / ( ms * 0.001)

	ticks = FREQ_CLOCK / FrecuenciaSystick;  		// ticks = Tsystic / Tclock ;

	if (ticks > MAX_TICKS)
		return 1 ;          		//* Reload value fuera de rango

	SysTick->RELOAD = ticks - 1;  	//* Cargamos la Cuenta

	SysTick->CURR = 0;   			//* SysTick Counter en 0 para que se recargue

	SysTick->CTRL = 7;	// ENABLE = 1, TICKINT = 1, CLKSOURCE = 1;

	return 0;
}
