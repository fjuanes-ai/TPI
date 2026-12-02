/* Código de TIMER (SysTick)
 * Iván Yolo.
 * R2022.
 * 13/05/2026
 */




/***********************************************************************************************************************************
 *** INCLUDES
 **********************************************************************************************************************************/
#include "Drivers/systick.h"


/***********************************************************************************************************************************
 *** DEFINES PRIVADOS AL MODULO
 **********************************************************************************************************************************/


/***********************************************************************************************************************************
 *** MACROS PRIVADAS AL MODULO
 **********************************************************************************************************************************/
#define MAX_TICKS	0xFFFFFF


/***********************************************************************************************************************************
 *** TIPOS DE DATOS PRIVADOS AL MODULO
 **********************************************************************************************************************************/
//typedef void (* Callback_Func)(void);


/***********************************************************************************************************************************
 *** TABLAS PRIVADAS AL MODULO
 **********************************************************************************************************************************/


/***********************************************************************************************************************************
 *** VARIABLES GLOBALES PUBLICAS
 **********************************************************************************************************************************/
list <PerifericoTemporizado*> g_ListaDePerifericos;
Callback_Func CallbackGlobal = nullptr;


/***********************************************************************************************************************************
 *** VARIABLES GLOBALES PRIVADAS
 **********************************************************************************************************************************/


/***********************************************************************************************************************************
 *** PROTOTIPOS DE FUNCIONES PRIVADAS
 **********************************************************************************************************************************/



/* #############################################
 * SysTick_Config
 * #############################################
 * Configura manualmente las interrupciones del SysTick con
 * campos de bits.
 */
uint32_t SysTick_Config( uint32_t ms ) {

	uint32_t frecuenciaSystick, ticks;
	frecuenciaSystick = 1000 / ms;				 	// frecuenciaSystick = 1 / ( ms * 0.001)

	ticks = FREQ_CLOCK / frecuenciaSystick;  		// ticks = Tsystic / Tclock ;

	if (ticks > MAX_TICKS)
		return 1 ;

	SYST_RVR  =  ticks - 1;
//	SYST_RVR  =  0 ;
	SYS_CSR_CLKSOURCE  =  1;
	SYS_CSR_ENABLE  =  1;
	SYS_CSR_TICKINT  =  1;
	//o…. SYS_CSR  = 7;

	// # Función de interrupción CALLBACK #
	InstalarCallback( Scheduler );

	return 0;
}


/* #############################################
 * InstalarCallback
 * #############################################
 * Instala la función callback a elegir mediante un
 * puntero global
 */
void InstalarCallback( Callback_Func callback_input ) {
	if ( callback_input )
		CallbackGlobal = callback_input;
}


/* #############################################
 * SysTick_Handler (ASYNC)
 * #############################################
 * Función ASÍNCRONA que es ejecutada cada vez que se
 * reinicia la cuenta del SysTick.
 */
void SysTick_Handler() {
//	Le metemos un callback para no tocar más la función SysTick_Handler.
	if ( CallbackGlobal != nullptr )
		CallbackGlobal();
}


/* #############################################
 * Scheduler (ASYNC)
 * #############################################
 * Función ASÍNCRONA que barre el vector de periféricos temporizados.
 * Ejecuta todos los handlers.
 */
void Scheduler ( void ) {
	uint8_t i;

	for( i=0; i < PerifericoTemporizado::m_countPerifericosTemporizados; i++ )
		g_perifericosTemporizados[i]->HandlerDelPeriferico();
}


/* #############################################
 * Systick_Callback (ASYNC)
 * #############################################
 * ALTERNATIVA para barrer la lista de periféricos.
 * Función ASÍNCRONA que barre el vector de periféricos temporizados.
 * Ejecuta todos los handlers.
 */
void Systick_Callback ( void ) {
	for ( PerifericoTemporizado *q : g_ListaDePerifericos )
		q->HandlerDelPeriferico();
}



