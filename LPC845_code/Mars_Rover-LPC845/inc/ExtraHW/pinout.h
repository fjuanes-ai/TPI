/*
 * pinout.h
 *
 *  Created on: Dec 8, 2026
 *      Author: iyopolo
 */



#ifndef         EXTRAHW_PINOUT_H_     
    #define     EXTRAHW_PINOUT_H_

    // #include    "ExtraHW/pinout.h"

    /* ###########################################
     * ### INCLUDES GLOBALES ###
     * ########################################### */
    //


    /* ###########################################
     * ### MACROS & TIPOS DE DATOS GLOBALES ###
     * ########################################### */

	// >> HC_SR04: Sensor ultrasónico
	#define __HC_SR04_TRIG_PORT			0
	#define __HC_SR04_TRIG_PIN			6
	#define __HC_SR04_ECHO_PORT			0
	#define __HC_SR04_ECHO_PIN			8
	#define	__CTIMER_PRESCALER_FREQ		((uint32_t) 1e6)	// Hz

	// >> Puente H: Motores principal y de viraje
	#define __MOTOR_PRINCIPAL_DUTY_CYCLE	25.0
	#define	__MOTOR_PRINCIPAL_PIN_MOVIBLE	PA_SCT_OUT0
	#define	__MOTOR_PRINCIPAL_ENA_PORT	(GPIO::port_t::PORT0)
	#define	__MOTOR_PRINCIPAL_ENA_PIN	26
	#define	__MOTOR_PRINCIPAL_IN1_PORT	(GPIO::port_t::PORT0)
	#define	__MOTOR_PRINCIPAL_IN1_PIN	27
	#define	__MOTOR_PRINCIPAL_IN2_PORT	(GPIO::port_t::PORT0)
	#define	__MOTOR_PRINCIPAL_IN2_PIN	28
//	#define	__MOTOR_VIRAJE_PIN_MOVIBLE	PA_SCT_OUT1
//	#define	__MOTOR_VIRAJE_ENB_PORT		0
//	#define	__MOTOR_VIRAJE_ENB_PIN		29
	#define	__MOTOR_VIRAJE_IN1_PORT		(GPIO::port_t::PORT0)
	#define	__MOTOR_VIRAJE_IN1_PIN		30
	#define	__MOTOR_VIRAJE_IN2_PORT		(GPIO::port_t::PORT0)
	#define	__MOTOR_VIRAJE_IN2_PIN		31
	#define	__SCTIMER_OUTPUT_FREQ		100					// Hz

	// >> UART: comunicación asíncrona
	// UART0: Debug por USB.
	#define __UART0_RX_PORT				0		// Los PIO0_24/PIO0_25 están mapeados
	#define __UART0_RX_PIN				24		// al puerto virtual via USB.
	#define __UART0_TX_PORT				0		// NO se pueden usar de manera externa.
	#define __UART0_TX_PIN				25
	#define __UART0_USART_x				0
	#define __UART0_BAUDRATE			9600
	#define __UART0_MAX_RX				250
	#define __UART0_MAX_TX				250
	// UART1: Comunicación LPC-ESP.
	#define __UART1_RX_PORT				0
	#define __UART1_RX_PIN				9
	#define __UART1_TX_PORT				0
	#define __UART1_TX_PIN				8
	#define __UART1_USART_x				1
	#define __UART1_BAUDRATE			9600
	#define __UART1_MAX_RX				((uint32_t)(3*TAM_TRAMA_COMANDO))
	#define __UART1_MAX_TX				((uint32_t)(3*TAM_TRAMA_SENSORES_TX))

	// >> I2C
	#define __I2C0_SDA_PORT				0
	#define __I2C0_SDA_PIN				11
	#define __I2C0_SCL_PORT				0	// Estos están FIJOS, no se pueden mover con PINASSIGN.
	#define __I2C0_SCL_PIN				10	// Solo se pueden activar mediante PINENABLE.

	// >> LED
	#define	__LED_PORT					(GPIO::port_t::PORT1)
	#define	__LED_PIN					1


    /* ###########################################
     * ### VARIABLES GLOBALES PÚBLICAS ###
     * ########################################### */

	// ### Periféricos ###
	extern CTimer ctimerObject;
	extern Uart serialDEBUG;
	extern Uart serialCOMS_LPC_ESP;
//	extern I2C i2c;
	extern SctPwm motorPrincipal;
	extern GPIO	  motorPrincipal_avance;
	extern GPIO	  motorPrincipal_retroceso;
//	extern SctPwm motorViraje;
	extern GPIO	  motorViraje_izquierda;
	extern GPIO	  motorViraje_derecha;

	// ### Timers ###
	extern Timer timer_SerialTimeout;
	extern Timer timer_RxDelay;
	extern Timer timer_TxDelay;
	extern Timer timer_MotorPrincipal;
	extern Timer timer_MotorViraje;

	// ### Hardware ###
	extern GPIO lpcLED;
	extern Us_HC_SR04 sensor_hc_sr04;
//	extern Mpu6000 imu;


#endif          /* EXTRAHW_PINOUT_H_ */
