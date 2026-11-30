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
 * ### VARIABLES GLOBALES PRIVADAS ###
 * ########################################### */
//


/* ###########################################
 * ### PROTOTIPOS DE FUNCIONES PRIVADAS ###
 * ########################################### */
#if defined (__cplusplus)
	extern "C" {
    	void Esperando_Delay();
    	void Esperando_Inicio_de_Trama();
    	void Esperando_Fin_de_Trama();
    }
#endif

/* ###########################################
 * ### VARIABLES GLOBALES PÚBLICAS ###
 * ########################################### */

// ### Máquinas de Estados ###
// ## Serial Tx ##
void (*MdE_SerialTx[MDE_SERIALTX_ESTADOS])() = {
		Esperando_Delay
};
Estados_SerialTx_t estado_SerialTx = Estados_SerialTx_t::ESPERANDO_DELAY;

void (*MdE_SerialRx[MDE_SERIALRX_ESTADOS])() = {
		Esperando_Inicio_de_Trama,
		Esperando_Fin_de_Trama
};
Estados_SerialRx_t estado_SerialRx = Estados_SerialRx_t::ESPERANDO_INICIO_DE_TRAMA;



// ====================================================================================
// ====================================================================================


/* ###########################################
 * ### FUNCIONES PRIVADAS ###
 * ########################################### */

/*********************************************
 * Reset_MdE_SerialTx
 *********************************************
 * @brief:	resumen de la funcionalidad.
 *
 * @return:	void
 */
void Reset_MdE_SerialTx() {

}


/*********************************************
 * Reset_MdE_SerialRx
 *********************************************
 * @brief:	resumen de la funcionalidad.
 *
 * @return:	void
 */
void Reset_MdE_SerialRx() {

}


/*********************************************
 * Esperando_Delay
 *********************************************
 * @brief:	resumen de la funcionalidad.
 *
 * @return:	void
 */
void Esperando_Delay() {

}


/*********************************************
 * Esperando_Inicio_de_Trama
 *********************************************
 * @brief:	resumen de la funcionalidad.
 *
 * @return:	void
 */
void Esperando_Inicio_de_Trama() {

}


/*********************************************
 * Esperando_Fin_de_Trama
 *********************************************
 * @brief:	resumen de la funcionalidad.
 *
 * @return:	void
 */
void Esperando_Fin_de_Trama() {

}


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

