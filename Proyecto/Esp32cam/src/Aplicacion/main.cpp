/*********************************************
 *
 * ### main.cpp ###
 *
 * @brief           Prueba de interrupciones externas.
 * @date            10/06/2026
 * @author          iyopolo
 *
 *********************************************/
//
#include "Aplicacion/inicializar.h"
#include "Aplicacion/secuencia.h"

//Intext pulsadorInterExt;

int main( void ) {

	Inicializar();

	// ARMAR UN VECTOR SCHEDULER COOPERATIVO...

    while ( 1 ) {
//    	SetupTimers();
    }	// Loop infinito... Funciona a base de interrupciones.



    return 0;
}
