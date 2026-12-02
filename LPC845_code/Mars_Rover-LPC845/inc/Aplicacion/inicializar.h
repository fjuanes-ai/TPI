/*********************************************
 *
 * ### inicializar.h ###
 * 
 * @brief           Descripción del módulo...
 * @date            Jun 10, 2026
 * @author          iyopolo
 *
 *********************************************/


#ifndef         APLICACION_INICIALIZAR_H_
    #define     APLICACION_INICIALIZAR_H_

//	#include "Aplicacion/inicializar.h"


    /* ###########################################
     * ### INCLUDES GLOBALES ###
     * ########################################### */
	#include "Drivers/tipos.h"
	#include "Drivers/LPC845.h"
	#include "Drivers/Systick/systick.h"
	#include "Modulos/includeModulos.h"
	#include "Drivers/C-Timer/c_timer.h"
	#include "Drivers/I2C/I2C.h"
	#include "Drivers/SCTimer/pwm.h"
	#include "ExtraHW/Acelerometro-MPU6050/Mpu6050.h"
	#include "ExtraHW/Ultrasonido-HC_SR04/HC_SR04.h"

    /* ###########################################
     * ### MACROS & TIPOS DE DATOS GLOBALES ###
     * ########################################### */

	#define	__CTIMER_PRESCALER_FREQ		((uint32_t) 1e6)
	#define	__SCTIMER_OUTPUT_FREQ		100					// Hz

	/***************************
	 *** PINOUT ***
	 ***************************/
	// >> HC_SR04: Sensor ultrasónico
	#define __HC_SR04_TRIG_PORT			1
	#define __HC_SR04_TRIG_PIN			0
	#define __HC_SR04_ECHO_PORT			0
	#define __HC_SR04_ECHO_PIN			8

	// >> Puente H: Motores principal y de viraje
	#define	__MOTOR_PRINCIPAL_PIN_MOVIBLE	PA_SCT_OUT0
	#define	__MOTOR_PRINCIPAL_ENA_PORT	0
	#define	__MOTOR_PRINCIPAL_ENA_PIN	17
	#define	__MOTOR_PRINCIPAL_IN1_PORT	0
	#define	__MOTOR_PRINCIPAL_IN1_PIN	18
	#define	__MOTOR_PRINCIPAL_IN2_PORT	0
	#define	__MOTOR_PRINCIPAL_IN2_PIN	19

//	#define	__MOTOR_VIRAJE_PIN_MOVIBLE	PA_SCT_OUT1
//	#define	__MOTOR_VIRAJE_ENA_PORT		0
//	#define	__MOTOR_VIRAJE_ENA_PIN		22
	#define	__MOTOR_VIRAJE_IN1_PORT		0
	#define	__MOTOR_VIRAJE_IN1_PIN		21
	#define	__MOTOR_VIRAJE_IN2_PORT		0
	#define	__MOTOR_VIRAJE_IN2_PIN		22

	// >> UART: comunicación asíncrona
	#define __UART_TX_PORT				0
	#define __UART_TX_PIN				25
	#define __UART_RX_PORT				0
	#define __UART_RX_PIN				24
	#define __UART_USART_x				0
	#define __UART_BAUDRATE				9600
// 	TODO: revisar macros.
	#define __UART_MAX_RX				9
	#define __UART_MAX_TX				50


    /* ###########################################
     * ### VARIABLES GLOBALES PÚBLICAS ###
     * ########################################### */

	// ### Periféricos ###
	extern CTimer ctimerObject;
	extern Uart serialCOMS_LPC_ESP;
	extern I2C i2c;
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
	extern Mpu6050 imu;


    /* ###########################################
     * ### PROTOTIPOS DE FUNCIONES PÚBLICAS ###
     * ########################################### */
    void Inicializar();
#endif          /* APLICACION_INICIALIZAR_H_ */
