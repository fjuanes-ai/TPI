/*
 * rover.cpp
 *
 *  Created on: 23 ago. 2026
 *      Author: mateo
 */

#include "inicializacion.h"
#include "Drivers/Oscilador/oscilador.h"

int main(void)
{
    inicOScilador();
    InicializarSistema();

    uint16_t ultraSimulado = 120;
    int32_t  axSimulado    = 512;
    int32_t  aySimulado    = -300;
    int32_t  azSimulado    = 980;
    uint32_t contadorEnvio = 0;

    while (1)
    {
        RevisarComandoQt();

        contadorEnvio++;
        if (contadorEnvio >= 100000)
        {
            EnviarTramaESP32(ultraSimulado, axSimulado, aySimulado, azSimulado);
            contadorEnvio = 0;
        }
    }

    return 0;
}
