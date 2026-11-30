/*
 * protocoloSerial.h
 *
 *  Created on: Nov 30, 2026
 *      Author: iyopolo
 */



#ifndef         APLICACION_PROTOCOLOSERIAL_H_     
    #define     APLICACION_PROTOCOLOSERIAL_H_

    // #include    "Aplicacion/protocoloSerial.h"

    /* ###########################################
     * ### INCLUDES GLOBALES ###
     * ########################################### */
    //


    /* ###########################################
     * ### MACROS & TIPOS DE DATOS GLOBALES ###
     * ########################################### */
	// Ultrasonido + 3*aceleracion.
	#define N_DATOS 	4

	// Tipo de trama:
	// [u=123,ax=456,ay=789,az=123]
	typedef enum trama_e {
		INICIO_DE_TRAMA = '[',
		FIN_DE_TRAMA = ']',
		SEPARADOR_DE_TRAMA = ',',
		IDENTIFICADOR = '=',
		CAR_ULTRASONIDO = 'u',
		CAR_ACELERACION = 'a',
		CAR_EJE_X = 'x',
		CAR_EJE_Y = 'y',
		CAR_EJE_Z = 'z'
	} trama_t;


    /* # Mapa de Controles #
     * Son iguales con las flechas.
     * 'W': Adelante.
     * 'A': Izquierda.
     * 'S': Atrás.
     * 'D': Derecha.
     * ' ': Frenado (espacio).
     */
    typedef enum comandos_e {
        COMANDO_AVANZAR = 'W',
        COMANDO_IZQUIERDA = 'A',
        COMANDO_RETROCEDER = 'S',
        COMANDO_DERECHA = 'D',
        COMANDO_FRENAR = ' '
    } comandos_t;


#endif          /* APLICACION_PROTOCOLOSERIAL_H_ */
