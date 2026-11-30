/*
 * aplicacion.cpp
 *
 *  Created on: Nov 29, 2026
 *      Author: iyopolo
 */



/* ###########################################
 * ### INCLUDES ###
 * ########################################### */
#include    "Aplicacion/aplicacion.h"


/* ###########################################
 * ### MACROS & TIPOS DE DATOS PRIVADOS ###
 * ########################################### */

// ### Máquinas de Estados ###
// ## Serial Tx ##
#define	MDE_SERIALTX_ESTADOS	(1)
typedef enum Estados_SerialTx_e {
	ESPERANDO_DELAY
} Estados_SerialTx_t;

// ## Serial Rx ##
#define	MDE_SERIALRX_ESTADOS	(2)
typedef enum Estados_SerialRx_e {
	ESPERANDO_INICIO_DE_TRAMA,
	ESPERANDO_FIN_DE_TRAMA
} Estados_SerialRx_t;


/* ###########################################
 * ### VARIABLES GLOBALES PÚBLICAS ###
 * ########################################### */

// ### Máquinas de Estados ###
// ## Serial Tx ##
void (*MdE_SerialTx[MDE_SERIALTX_ESTADOS])();
Estados_SerialTx_t estado_SerialTx;

void (*MdE_SerialRx[MDE_SERIALRX_ESTADOS])();
Estados_SerialRx_t estado_SerialRx;


/* ###########################################
 * ### VARIABLES GLOBALES PRIVADAS ###
 * ########################################### */
//


/* ###########################################
 * ### PROTOTIPOS DE FUNCIONES PRIVADAS ###
 * ########################################### */
/*  
#if defined (__cplusplus)
	extern "C" {
    	void Funcion_ASYNC();
    }
#endif
*/
//


// ====================================================================================
// ====================================================================================


/* ###########################################
 * ### FUNCIONES PRIVADAS ###
 * ########################################### */

/*********************************************
 * NombreFuncion
 *********************************************
 * @brief:	resumen de la funcionalidad.
 *
 * @return:	valores de retorno.
 */
// void NombreFuncion() {...}


// ====================================================================================
// ====================================================================================


/* ###########################################
 * ### FUNCIONES PÚBLICAS ###
 * ########################################### */

/*********************************************
 * MaquinaDeEstados_General
 *********************************************
 * @brief:	Máquina de estados general a ejecutarse periódicamente.
 *
 * @return:	void
 */
void MaquinaDeEstados_General() {
	if ( MdE_SerialTx[estado_SerialTx] != nullptr )
		MdE_SerialTx[estado_SerialTx]();

	if ( MdE_SerialRx[estado_SerialRx] != nullptr )
		MdE_SerialRx[estado_SerialRx]();
}

