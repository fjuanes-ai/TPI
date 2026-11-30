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


    /* ###########################################
     * ### MACROS & TIPOS DE DATOS GLOBALES ###
     * ########################################### */
    //


    /* ###########################################
     * ### VARIABLES GLOBALES PÚBLICAS ###
     * ########################################### */
    //


    /* ###########################################
     * ### PROTOTIPOS DE FUNCIONES PÚBLICAS ###
     * ########################################### */
	void CheckTimers();
	void MaquinaDeEstados_General();
//	void Reset_MdE_SerialTx();
//	void Reset_MdE_SerialRx();
	void procesarTrama( uint8_t *inputBuffer, uint8_t bufferSize );


    /* ###########################################
     * ### DEFINICIONES DE CLASES ###
     * ########################################### */
    //


#endif          /* APLICACION_APLICACION_H_ */
