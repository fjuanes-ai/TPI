/*********************************************
 *
 * ### HC_SR04.cpp ###
 * 
 * @brief           Drivers del sensor ultrasónico HC-SR04.
 * @date            Jun 21, 2026
 * @author          iyopolo
 *
 *********************************************/

/* ### Canales MAT/CAP utilizados ###
 *
 * # MAT #
 * ------------------------------------------------
 * Ut?	N°	Descripción
 * ------------------------------------------------
 * [X]	0	Canal de pulsos PWM para alimentar al TRIG.
 * [X]	1	Canal de delay/retardo entre pulso en TRIG y lectura en ECHO. CON INTERRUPCIÓN.
 * [ ]	2
 * [ ]	3
 * ------------------------------------------------
 *
 * # CAP #
 * ------------------------------------------------
 * Ut?	N°	Descripción
 * ------------------------------------------------
 * [X]	0	Canal de lectura de TC en flanco ascendente.
 * [X]	1 	Canal de lectura de TC en flanco descendente. CON INTERRUPCIÓN.
 * [ ]	2
 * [ ]	3
 * ------------------------------------------------
 */


/* ###########################################
 * ### INCLUDES ###
 * ########################################### */
#include "Aplicacion/inicializar.h"
#include "ExtraHW/Ultrasonido-HC_SR04/HC_SR04.h"


/* ###########################################
 * ### VARIABLES GLOBALES PÚBLICAS ###
 * ########################################### */
//


/* ###########################################
 * ### MACROS & TIPOS DE DATOS PRIVADOS ###
 * ########################################### */
#define		__PWM_MAT_CHANNEL_DEFAULT	3
#define 	__PWM_PERIOD_DEFAULT		100000				// us = 10^(-6) s.
#define 	__PWM_DUTY_CYCLE_DEFAULT	50					// us = 10^(-6) s.
//#define		__MAX_TICKS_UPDATE			2500			// ms = 10^(-3) s.
#define		__MAX_TICKS_UPDATE			80					// ms = 10^(-3) s.


/* ###########################################
 * ### VARIABLES GLOBALES PRIVADAS ###
 * ########################################### */
extern Us_HC_SR04 sensor_hc_sr04;


/* ###########################################
 * ### PROTOTIPOS DE FUNCIONES PRIVADAS ###
 * ########################################### */
//


// ====================================================================================
// ====================================================================================


/* ###########################################
 * ### FUNCIONES PRIVADAS ###
 * ########################################### */
#if defined (__cplusplus)
	extern "C" {
    	volatile void Callback_CAP_Save_Rising_Edge_Value();
    	volatile void Callback_CAP_Save_Falling_Edge_Value();
    	volatile void Callback_CAP_Save_Time();
	}
#endif


// ====================================================================================
// ====================================================================================



/*********************************************
 * *** FUNCIONES PÚBLICAS ***
 *********************************************/

/* #############################################
 * Callback_CAP_Save_Rising_Edge_Value (IRQ)
 * #############################################
 * Función asíncrona que guarda el tiempo entre lecturas del CAP.
 */
volatile void Callback_CAP_Save_Rising_Edge_Value() {
	sensor_hc_sr04.CAP_Save_Rising_Edge_Value();
}


/* #############################################
 * Callback_CAP_Save_Falling_Edge_Value (IRQ)
 * #############################################
 * Función asíncrona que guarda el tiempo entre lecturas del CAP.
 */
volatile void Callback_CAP_Save_Falling_Edge_Value() {
	sensor_hc_sr04.CAP_Save_Falling_Edge_Value();
}


/* #############################################
 * Callback_CAP_Save_Time (IRQ)
 * #############################################
 * Función asíncrona que guarda el tiempo entre lecturas del CAP.
 */
volatile void Callback_CAP_Save_Time() {
	sensor_hc_sr04.Measure_Time();
}


/* #############################################
 * Ultrasonido (CONSTRUCTOR)
 * #############################################
 * Establece puertos y pines del HW.
 */
Us_HC_SR04::Us_HC_SR04( uint8_t portTrig, uint8_t pinTrig,
						uint8_t portEcho, uint8_t pinEcho,
						CTimer *inputCTimerObject ) :
			__ticksUpdateCount( __MAX_TICKS_UPDATE ),
//			__MATchannelPWM( __PWM_MAT_CHANNEL_DEFAULT ),
			__PWM_totalPeriod( __PWM_PERIOD_DEFAULT ),
			__PWM_onPeriod( __PWM_DUTY_CYCLE_DEFAULT ),
			__initialCAPvalue( 0 ),
			__finalCAPvalue( 0 ),
			__CTimerFeatures( inputCTimerObject ) {

	risingEdge = false;
	fallingEdge = false;
	registeredPulses = 0;

//	waitingSetup = true;

	// ## CTimer + drivers ##
	if ( __CTimerFeatures == nullptr ) {
		return;		// < ERROR >
	}

	__CTimerFeatures->Enable_Timer_Prescale( false );

	this->Config_TRIG( portTrig, pinTrig );
	this->Config_ECHO( portEcho, pinEcho );

	__CTimerFeatures->Enable_Timer_Prescale( true );
	__CTimerFeatures->Reset_Timer_Prescale();

	// ## Callback para censado de datos ##
	this->InstalarPerifericoTemporizado( this );
}


/* #############################################
 * Config_TRIG
 * #############################################
 * \brief:			Configura puerto-pin del TRIG del ultrasonido para
 * 					que funcione con PWM.
 *
 * Una vez que esté todo configurado, funciona de manera ASINCRÓNICA.
 * No hace interrupciones más que por la clas de "PerifericoTemporizado" para
 * mostrar datos cada cierto tiempo.
 *
 * Los datos de puerto-pin son guardados en el objeto tipo CTimer, en los
 * canales MAT/CAP guardados en esta clase (HC_SR04).
 */
void Us_HC_SR04::Config_TRIG( uint8_t portTrig, uint8_t pinTrig ) {
	int8_t	__tempErrorBuffer;

	// ### Obtención de los canales necesarios de MAT y CAP, para TRIG y ECHO respectivamente ###

	// ## MAT CHANNEL ##
	// # MATx = TRIG (duty cycle) #
	__tempErrorBuffer = __CTimerFeatures->Get_available_MAT_channel();
	if ( __tempErrorBuffer < 0 ) {
		return;		// < ERROR >
	}

	__MATchannelTRIG = __tempErrorBuffer;

	__tempErrorBuffer = __CTimerFeatures->SwitchMatrix_Config_MAT( portTrig, pinTrig, __MATchannelTRIG );
	if ( __tempErrorBuffer < 0 ) {
		return;		// < ERROR >
	}

	// # MAT3 = PWM (totalPeriod) #
	__tempErrorBuffer = __CTimerFeatures->Get_available_MAT_channel();	// No lo usamos, pero dejamos en claro que tomamos un canal.
	if ( __tempErrorBuffer < 0 ) {
		return;		// < ERROR >
	}
	__MATchannelPWM = __tempErrorBuffer;

	// El NO configurado como PWM define Período total.
	__CTimerFeatures->Set_PWM_MAT_channel( __MATchannelPWM, false );
	__CTimerFeatures->Set_PWM_totalPeriod( __MATchannelPWM, __PWM_totalPeriod );

	__CTimerFeatures->Config_MatchControlRegister( __MATchannelPWM, CTimer::MCRtriggers_t::INTERRUPT_MCR, false );
	__CTimerFeatures->Config_MatchControlRegister( __MATchannelPWM, CTimer::MCRtriggers_t::RESET_MCR, true );
	__CTimerFeatures->Config_MatchControlRegister( __MATchannelPWM, CTimer::MCRtriggers_t::STOP_MCR, false );

	// El configurado como PWM define Duty Cycle (período en alto) individual.
	__CTimerFeatures->Set_PWM_MAT_channel( __MATchannelTRIG, true );
	__CTimerFeatures->Set_PWM_onPeriod( __MATchannelTRIG, __MATchannelPWM, __PWM_onPeriod );

	__CTimerFeatures->Config_MatchControlRegister( __MATchannelTRIG, CTimer::MCRtriggers_t::INTERRUPT_MCR, true );
	__CTimerFeatures->Config_MatchControlRegister( __MATchannelTRIG, CTimer::MCRtriggers_t::RESET_MCR, false );
	__CTimerFeatures->Config_MatchControlRegister( __MATchannelTRIG, CTimer::MCRtriggers_t::STOP_MCR, false );

	// # Resistencia a Pulldown #
	IOCON_Config_PIO( portTrig, pinTrig, 0xFFFFFFFF, false );
	IOCON_Config_PIO( portTrig, pinTrig, __IOCON_MODE_PULL_DOWN_MASK, true );
}


/* #############################################
 * Config_ECHO
 * #############################################
 * \brief:			Configura puerto-pin del ECHO del ultrasonido para
 * 					que registre datos de tiempo, luego siendo
 * 					convertidos a distancia.
 *
 * Notar que se utilizan 2 canales CAP en mismo puerto-pin del ECHO:
 * CAPx:	Copia TC en flanco ascendente.
 * CAPx+1:	Copia TC en flanco descendente.
 *
 * Además, NO se configuran para que resetee ninguno la cuenta (TC), así
 * se puede configurar un PWM fácil (con un período suficientemente largo),
 * no pisando lecturas del ECHO con pulsos del TRIG constantes.
 *
 * Los datos de puerto-pin son guardados en el objeto tipo CTimer, en los
 * canales MAT/CAP guardados en esta clase (HC_SR04).
 */
void Us_HC_SR04::Config_ECHO( uint8_t portEcho, uint8_t pinEcho ) {
	int8_t	__tempErrorBuffer;

	// # CAPx = ECHO 1 (rising edge) #
	__tempErrorBuffer = __CTimerFeatures->Get_available_CAP_channel();
	if ( __tempErrorBuffer < 0 ) {
		return;		// < ERROR >
	}

	__CAPchannelECHO_risingEdge = __tempErrorBuffer;

	__tempErrorBuffer = __CTimerFeatures->SwitchMatrix_Config_CAP( portEcho, pinEcho, __CAPchannelECHO_risingEdge );
	if ( __tempErrorBuffer < 0 ) {
		return;		// < ERROR >
	}

	__CTimerFeatures->Config_CaptureControlRegister( __CAPchannelECHO_risingEdge, CTimer::CCRtriggers_t::RISING_CCR, true );
	__CTimerFeatures->Config_CaptureControlRegister( __CAPchannelECHO_risingEdge, CTimer::CCRtriggers_t::FALLING_CCR, false );
	__CTimerFeatures->Config_CaptureControlRegister( __CAPchannelECHO_risingEdge, CTimer::CCRtriggers_t::INTERRUPT_CCR, true );


	// # CAPy = ECHO 2 (falling edge) #
	__tempErrorBuffer = __CTimerFeatures->Get_available_CAP_channel();
	if ( __tempErrorBuffer < 0 ) {
		return;		// < ERROR >
	}

	__CAPchannelECHO_fallingEdge = __tempErrorBuffer;

	__tempErrorBuffer = __CTimerFeatures->SwitchMatrix_Config_CAP( portEcho, pinEcho, __CAPchannelECHO_fallingEdge );
	if ( __tempErrorBuffer < 0 ) {
		return;		// < ERROR >
	}

	__CTimerFeatures->Config_CaptureControlRegister( __CAPchannelECHO_fallingEdge, CTimer::CCRtriggers_t::RISING_CCR, false );
	__CTimerFeatures->Config_CaptureControlRegister( __CAPchannelECHO_fallingEdge, CTimer::CCRtriggers_t::FALLING_CCR, true );
	__CTimerFeatures->Config_CaptureControlRegister( __CAPchannelECHO_fallingEdge, CTimer::CCRtriggers_t::INTERRUPT_CCR, true );


	// ## CALLBACKS ##

	// # CAPx = ECHO 1 (rising edge) #
	__CTimerFeatures->Set_Callback( CTimer::registerSelection_MAT_CAP_t::CAP_REGISTER, __CAPchannelECHO_risingEdge, Callback_CAP_Save_Rising_Edge_Value );

	// # CAPy = ECHO 2 (falling edge) #
	__CTimerFeatures->Set_Callback( CTimer::registerSelection_MAT_CAP_t::CAP_REGISTER, __CAPchannelECHO_fallingEdge, Callback_CAP_Save_Falling_Edge_Value );


	// ## IOCON: Para reducir ruido ##
	// # Resistencia a Pulldown #
	IOCON_Config_PIO( portEcho, pinEcho, 0xFFFFFFFF, false );
	IOCON_Config_PIO( portEcho, pinEcho, __IOCON_MODE_PULL_DOWN_MASK, true );
}


/* #############################################
 * CAP_Save_Rising_Edge_Value (IRQ)
 * #############################################
 * \brief:			Copia automáticamente el valor de CAP0 (TC) al momento
 * 					en el cual CTimer detecta un flanco ascendente por el
 * 					pin de ECHO.
 *
 * Entra por interrupción en CAP0 (canal por flanco ascendente).
 */
void Us_HC_SR04::CAP_Save_Rising_Edge_Value() {
	__initialCAPvalue = __CTimerFeatures->CTimer::GetCAPxValue( __CAPchannelECHO_risingEdge );

	if ( !fallingEdge )
		risingEdge = true;
}


/* #############################################
 * CAP_Save_Falling_Edge_Value (IRQ)
 * #############################################
 * \brief:			Copia automáticamente el valor de CAP0 (TC) al momento
 * 					en el cual CTimer detecta un flanco descendente por el
 * 					pin de ECHO.
 *
 * Entra por interrupción en CAP1 (canal por flanco descendente).
 */
void Us_HC_SR04::CAP_Save_Falling_Edge_Value() {
	__finalCAPvalue = __CTimerFeatures->CTimer::GetCAPxValue( __CAPchannelECHO_fallingEdge );

	fallingEdge = true;

	if ( risingEdge ) {
		++registeredPulses;
	}
}


/* #############################################
 * Measure_Time (IRQ)
 * #############################################
 * \brief:			Mide el tiempo de pulso recibido en "ECHO".
 *
 * # Valores típicos #
 * 	MIN: 100 	uS.
 * 	MAX: 18000  uS.
 * 	N/O: 36000  uS.	(No Obstacle)
 *
 * 	Si es una "copia" del sensor, el valor N/O puede ser mayor (60 ms).
 */
void Us_HC_SR04::Measure_Time() {
	if ( risingEdge && fallingEdge && (__finalCAPvalue > __initialCAPvalue) ) {
		__measuredTime_microSec = __finalCAPvalue - __initialCAPvalue;
	} else {
		__measuredTime_microSec = 0;
	}

	__initialCAPvalue = __finalCAPvalue = 0;
	risingEdge = fallingEdge = false;
}


/* #############################################
 * Save_Distance_millimeters_from_Time_microSec
 * #############################################
 * \brief:			Convierte la duración del pulso de "ECHO" a
 * 					centímetros (mm).
 *
 * # FÓRMULA #
 * uS * 10 / 58 = mm
 *
 * Viene de la distancia recorrida por el sonido (343 m/s) en una
 * distancia desconocida "d" 2 veces (por rebote), en un tiempo "t" medido.
 * Se convierte:
 * |-> 'm' 		-> 	'mm 		= 10^(-3) m'
 * |-> 'S^(-1)'	->	'(uS)^(-1) 	= (10^(-6) S)^(-1)	= 10^6 S^(-1)'
 */
void Us_HC_SR04::Save_Distance_millimeters_from_Time_microSec() {
	this->Measure_Time();

	if ( __measuredTime_microSec <= (uint32_t) Us_HC_SR04::TIME_MIN ) {
		__distance_millimeters = Us_HC_SR04::DISTANCE_MIN;

	} else if ( (__measuredTime_microSec >= (uint32_t) Us_HC_SR04::TIME_MAX) && (__measuredTime_microSec < (uint32_t) Us_HC_SR04::TIME_NO_OBSTACLE) ) {
		__distance_millimeters = Us_HC_SR04::DISTANCE_MAX;

	} else if ( __measuredTime_microSec >= (uint32_t) Us_HC_SR04::TIME_NO_OBSTACLE ) {
		__distance_millimeters = __distance_millimeters;

	} else {
		__distance_millimeters = (__measuredTime_microSec * 343) / 2000;
	}

	registeredPulses = 0;
}


/* #############################################
 * HandlerDelPeriferico
 * #############################################
 * \brief:			Handler para actualizar información de distancia.
 */
void Us_HC_SR04::HandlerDelPeriferico() {

	if ( __ticksUpdateCount == 0 ) {
		__ticksUpdateCount = __MAX_TICKS_UPDATE;

		this->Save_Distance_millimeters_from_Time_microSec();
	} else {

		--__ticksUpdateCount;
	}
}


/* #############################################
 * GetDistance_mm
 * #############################################
 * \brief:			Devuelve la distancia en mm.
 */
uint16_t Us_HC_SR04::GetDistance_mm() const {
//	this->Save_Distance_millimeters_from_Time_microSec();
	return __distance_millimeters;
}


/* #############################################
 * Debug_HC_SR04
 * #############################################
 * \brief:			DEBUGEO del sensor (ECHO + TRIG).
 */
void Us_HC_SR04::Debug_HC_SR04() {

}


/* #############################################
 * Debug_HC_SR04
 * #############################################
 * \brief:			DEBUGEO del sensor (ECHO + TRIG).
 */
//void Debug_HC_SR04() {
//	...
//}
