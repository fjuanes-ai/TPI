/*********************************************
 *
 * ### HC_SR04.h ###
 * 
 * @brief           Archivo de cabecera del sensor ultrasónico HC-SR04.
 * @date            Jun 21, 2026
 * @author          iyopolo
 *
 *********************************************/


#ifndef         DRIVERS_Ultrasonido_HC_SR04_HC_SR04_H_
    #define     DRIVERS_Ultrasonido_HC_SR04_HC_SR04_H_

//	#include "ExtraHW/Ultrasonido-HC_SR04/HC_SR04.h"

    /* ###########################################
     * ### INCLUDES GLOBALES ###
     * ########################################### */
	#include "Modulos/includeModulos.h"
	#include "Drivers/C-Timer/c_timer.h"
	#include "ExtraHW/Ultrasonido-HC_SR04/s_ultrasonico_plantilla.h"
	

    /* ###########################################
     * ### MACROS & TIPOS DE DATOS GLOBALES ###
     * ########################################### */
//	#define		__MY_FLOAT_POS_INFINITY		0x7F800000
//	#define		__MY_FLOAT_NEG_INFINITY		0xFF800000
//	#define		__MY_DOUBLE_POS_INFINITY	0x7FF0000000000000
//	#define		__MY_DOUBLE_NEG_INFINITY	0xFFF0000000000000
	#define 	__TX_BYTES_SIZE 			4


    /* ###########################################
     * ### VARIABLES GLOBALES PÚBLICAS ###
     * ########################################### */
	//


    /* ###########################################
     * ### PROTOTIPOS DE FUNCIONES PÚBLICAS ###
     * ########################################### */
	//


    /* ###########################################
     * ### DEFINICIONES DE CLASES ###
     * ########################################### */

	class Us_HC_SR04 : protected PerifericoTemporizado, public Ultrasonido {
		// # Tipos de datos #
		public:
			typedef enum HC_SR04_TimeValues_microSeconds_e {
				TIME_MIN		 =	100,
				TIME_MAX		 =	30000,
				TIME_NO_OBSTACLE =  60000
			} HC_SR04_TimeValues_microSeconds_t;

			typedef enum HC_SR04_DistanceValues_millimeters_e {
				DISTANCE_MIN		 	=	20,
				DISTANCE_MAX		 	=	4000,
				DISTANCE_NO_OBSTACLE  	=  	((uint16_t)~0),
				DISTANCE_OUT_OF_RANGE 	=  	((uint16_t)~0)
			} HC_SR04_DistanceValues_millimeters_t;

		private:
			// # Unión entre datos para transmisión #
			typedef union SERIAL_PROTOCOL_DATA_u {
				uint16_t	dataInput;
				uint8_t	 	dataOutput[2];
			} SERIAL_PROTOCOL_DATA_t;


		// ### Variables ###
		public:
			//

		private:
//			bool			waitingSetup;
			bool 			risingEdge;
//			bool 			fallingEdge;
			uint32_t		registeredPulses;

			__IO uint16_t	__measuredTime_microSec;
			__IO uint16_t	__distance_millimeters;
			__IO uint16_t	__ticksUpdateCount;

			// ## MAT = TRIG ##
			uint8_t			__MATchannelTRIG;
			const uint8_t	__MATchannelPWM;

			uint32_t		__PWM_totalPeriod;
			uint32_t		__PWM_onPeriod;

			// ## CAP = ECHO ##
			uint8_t			__CAPchannelECHO_risingEdge;
			uint8_t			__CAPchannelECHO_fallingEdge;
			__IO uint32_t	__initialCAPvalue;
			__IO uint32_t	__finalCAPvalue;

			CTimer		   *__CTimerFeatures;


		// ### Métodos ###
		public:
			// ## Constructor ##
						Us_HC_SR04( uint8_t portTrig, uint8_t pinTrig,
									uint8_t portEcho, uint8_t pinEcho,
									CTimer *inputCTimerObject = nullptr );

			// ## Sensado de datos ##
			void		CAP_Save_Rising_Edge_Value();
			void		CAP_Save_Falling_Edge_Value();

			// ## Guardado de datos sensados ##
			void 		Measure_Time();
			void 		Save_Distance_millimeters_from_Time_microSec();
			void		HandlerDelPeriferico();
			uint16_t	GetDistance_mm() const;
//						~Ultrasonido();

		private:
			// ## Configuración TRIG/ECHO ##
			void		Config_TRIG( uint8_t portTrig, uint8_t pinTrig );
			void		Config_ECHO( uint8_t portEcho, uint8_t pinEcho );

			// ## Envío de datos por UART ##
			void 		ArmadoDeTrama( const char inputTrama[] );
			void 		GuardarDatosSerial();
			void		EnvioDeDatos_UART();

			// ## DEBUG ##
			void  		Debug_HC_SR04();
	};


#endif          /* DRIVERS_Ultrasonido_HC_SR04_HC_SR04_H_ */
