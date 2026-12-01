/*********************************************
 *
 * ### TPO: Mars Rover - Grupo 6 ###
 * ## Informática II - R2002 - CL2026 ##
 *
 * @brief           TPO. Integración de módulos.
 *
 * @author			Francisco Juanes
 * 					Mateo Román
 * 					Iván Yopolo
 *
 *********************************************/

#include "Aplicacion/inicializar.h"
#include "Aplicacion/aplicacion.h"


int main( void ) {

	Inicializar();

    while ( 1 ) {
    	CheckTimers();
//    	MaquinaDeEstados_General();
    }


    return 0;
}
