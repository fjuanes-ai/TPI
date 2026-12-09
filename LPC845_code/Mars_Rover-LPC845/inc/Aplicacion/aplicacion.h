/*
 * aplicacion.h
 *
 *  Created on: Nov 29, 2026
 *      Author: iyopolo
 */



#ifndef         APLICACION_APLICACION_H_     
    #define     APLICACION_APLICACION_H_

    // #include    "Aplicacion/aplicacion.h"

    /* ###########################################
     * ### INCLUDES GLOBALES ###
     * ########################################### */
    #include  	"Aplicacion/protocoloSerial.h"
	#include 	"Aplicacion/inicializar.h"

	#include 	"Drivers/includeDrivers.h"
	#include 	"Modulos/includeModulos.h"
	#include 	"ExtraHW/includeHW.h"


    /* ###########################################
     * ### MACROS & TIPOS DE DATOS GLOBALES ###
     * ########################################### */


    /* ###########################################
     * ### VARIABLES GLOBALES PÚBLICAS ###
     * ########################################### */
    //


    /* ###########################################
     * ### PROTOTIPOS DE FUNCIONES PÚBLICAS ###
     * ########################################### */
	void CheckTimers();
	void MaquinaDeEstados_General();
	void procesarTrama( uint8_t *inputBuffer, uint8_t bufferSize );

	#if defined (__cplusplus)
		extern "C" {
			void Handler_SerialTimeout();
			void Handler_TimerMotorPrincipal();
			void Handler_TimerMotorViraje();
		}
	#endif


    /* ###########################################
     * ### DEFINICIONES DE CLASES ###
     * ########################################### */
    //


#endif          /* APLICACION_APLICACION_H_ */
