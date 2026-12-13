/*********************************************
 *
 * ### inicializar.cpp ###
 * 
 * @brief
 * @date            Jun 10, 2026
 * @author          iyopolo
 *
 *********************************************/


/* ###########################################
 * ### INCLUDES ###
 * ########################################### */
#include "Aplicacion/inicializar.h"
#include "Aplicacion/aplicacion.h"
#include "Aplicacion/protocoloSerial.h"


/* ###########################################
 * ### MACROS & TIPOS DE DATOS PRIVADOS ###
 * ########################################### */
//


/* ###########################################
 * ### PROTOTIPOS DE FUNCIONES PRIVADAS ###
 * ########################################### */
//


/* ###########################################
 * ### VARIABLES GLOBALES PRIVADAS ###
 * ########################################### */

// ### Periféricos ###
CTimer 	ctimerObject( __CTIMER_PRESCALER_FREQ );
Uart 	serialDEBUG( __UART0_TX_PORT, __UART0_TX_PIN, __UART0_RX_PORT, __UART0_RX_PIN, __UART0_USART_x,
					 __UART0_BAUDRATE, Uart::bits_de_datos::ocho_bits, Uart::paridad_t::NoParidad,
					 __UART0_MAX_RX, __UART0_MAX_TX );
Uart 	serialCOMS_LPC_ESP( __UART1_TX_PORT, __UART1_TX_PIN, __UART1_RX_PORT, __UART1_RX_PIN, __UART1_USART_x,
						 	__UART1_BAUDRATE, Uart::bits_de_datos::ocho_bits, Uart::paridad_t::NoParidad,
							__UART1_MAX_RX, __UART1_MAX_TX );
I2C 	i2c( I2C::I2C_channel_t::I2C0, FREQ_CLOCK, __I2C_DEFAULT_BAUDRATE );

// ### Timers ###
Timer 	timer_SerialTimeout( Timer::bases_t::DEC, Handler_SerialTimeout );
Timer 	timer_RxDelay;
Timer 	timer_TxDelay;
Timer 	timer_MotorPrincipal( Timer::bases_t::DEC, Handler_TimerMotorPrincipal );
Timer 	timer_MotorViraje( Timer::bases_t::DEC, Handler_TimerMotorViraje );

// ### Hardware ###
GPIO 	lpcLED( GPIO::port_t::PORT1, 1, GPIO::mode_output_t::PUSHPULL, GPIO::activity_t::LOW, GPIO::direction_t::OUTPUT );
Us_HC_SR04 	sensor_hc_sr04( __HC_SR04_TRIG_PORT, __HC_SR04_TRIG_PIN,
						   	__HC_SR04_ECHO_PORT, __HC_SR04_ECHO_PIN,
							&ctimerObject );
//Mpu6000 imu( i2c, 0x68, delayMs );        // delayMs: tu funcion de espera en ms
Mpu6000 imu( i2c, 0x68, nullptr );
SctPwm  motorPrincipal( FREQ_CLOCK, __MOTOR_PRINCIPAL_PIN_MOVIBLE, __MOTOR_PRINCIPAL_ENA_PORT, __MOTOR_PRINCIPAL_ENA_PIN );
//GPIO	motorPrincipal_avance( __MOTOR_PRINCIPAL_IN1_PORT, __MOTOR_PRINCIPAL_IN1_PIN, GPIO::direccion_e::SALIDA, GPIO::actividad_e::ALTO );
GPIO	motorPrincipal_avance( __MOTOR_PRINCIPAL_IN1_PORT, __MOTOR_PRINCIPAL_IN1_PIN, GPIO::mode_output_t::PUSHPULL, GPIO::activity_t::HIGH, GPIO::direction_t::OUTPUT );
//GPIO	motorPrincipal_retroceso( __MOTOR_PRINCIPAL_IN2_PORT, __MOTOR_PRINCIPAL_IN2_PIN, GPIO::direccion_e::SALIDA, GPIO::actividad_e::ALTO );
GPIO	motorPrincipal_retroceso( __MOTOR_PRINCIPAL_IN2_PORT, __MOTOR_PRINCIPAL_IN2_PIN, GPIO::mode_output_t::PUSHPULL, GPIO::activity_t::HIGH, GPIO::direction_t::OUTPUT );

//SctPwm  motorViraje( FREQ_CLOCK, __MOTOR_VIRAJE_PIN_MOVIBLE, __MOTOR_VIRAJE_ENA_PORT, __MOTOR_VIRAJE_ENA_PIN );
//GPIO	motorViraje_izquierda( __MOTOR_VIRAJE_IN1_PORT, __MOTOR_VIRAJE_IN1_PIN, GPIO::direccion_e::SALIDA, GPIO::actividad_e::ALTO );
GPIO	motorViraje_izquierda( __MOTOR_VIRAJE_IN1_PORT, __MOTOR_VIRAJE_IN1_PIN, GPIO::mode_output_t::PUSHPULL, GPIO::activity_t::HIGH, GPIO::direction_t::OUTPUT );
//GPIO	motorViraje_derecha( __MOTOR_VIRAJE_IN2_PORT, __MOTOR_VIRAJE_IN2_PIN, GPIO::direccion_e::SALIDA, GPIO::actividad_e::ALTO );
GPIO	motorViraje_derecha( __MOTOR_VIRAJE_IN2_PORT, __MOTOR_VIRAJE_IN2_PIN, GPIO::mode_output_t::PUSHPULL, GPIO::activity_t::HIGH, GPIO::direction_t::OUTPUT );


/* ###########################################
 * ### FUNCIONES PRIVADAS ###
 * ########################################### */
//


/* ###########################################
 * ### VARIABLES GLOBALES PÚBLICAS ###
 * ########################################### */
//


/* ###########################################
 * ### FUNCIONES PÚBLICAS ###
 * ########################################### */

/*********************************************
 * Inicializar
 *********************************************
 * Inicializa el SysTick a 1 ms e inicia las secuencias.
 * Configura el modo de funcionamiento de la interrupción externa.
 */
void Inicializar() {
//	### Systick ###
	SysTick_Config( 1 );

//	### Hardware ###
//	## UART DEBUG (VCOM) ##
	serialDEBUG.Transmit( "### Iniciando debug LPC845 ###\n" );

//	## I2C ##
	i2c.begin( 400e3 );

//	## Acelerometro ##
	imu.begin( Mpu6000::RANGE_4G, 3, 100 );   // +-4g, filtro 44 Hz, 100 Hz de muestreo
	imu.calibrate();                        // sensor QUIETO en su posicion de trabajo

//	## Motores ##
	motorPrincipal.init();
	motorPrincipal.Config( SctCounter::L, __MOTOR_PRINCIPAL_PIN_MOVIBLE, __MOTOR_PRINCIPAL_ENA_PORT, __MOTOR_PRINCIPAL_ENA_PIN, __SCTIMER_OUTPUT_FREQ );
	motorPrincipal.setDutyCycle( 50.0 );

	motorPrincipal_avance.ClrPin();
	motorPrincipal_retroceso.ClrPin();

	motorViraje_derecha.ClrPin();
	motorViraje_izquierda.ClrPin();

//	### Máquinas de Estados ###
	MaquinaDeEstados_General();
}

