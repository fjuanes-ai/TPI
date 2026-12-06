/*
 * oscilador.cpp
 *
 *  Created on: 23 ago. 2026
 *      Author: mateo
 */

#include "inicializacion.h"
#include "lpc845.h"
#include "tipos.h"

// Dirección de la API de la ROM para configurar la frecuencia del FRO
#define PWR_FRO_SETTING_API_ROM_ADDRESS 0x0F0026F5

typedef void (*PWR_FRO_SETTING_API)(uint32_t freq);

void inicOScilador(void)
{
    // 1. Asegura que el FRO y su salida estén encendidos (Bits 4 y 5 en 0 = alimentados)
    SYSCON->PDRUNCFG &= ~((1u << 4) | (1u << 5));

    // 2. Llama a la API de la ROM para fijar la frecuencia a 30 MHz (30000 kHz)
    PWR_FRO_SETTING_API pPWR_FroSetting = (PWR_FRO_SETTING_API)(PWR_FRO_SETTING_API_ROM_ADDRESS);
    pPWR_FroSetting(30000);

    // 3. Activa la salida directa del FRO (Bit 17)
    SYSCON->FROOSCCTRL |= (1u << 17);

    // Conmuta el reloj directo de FRO (Toggle bit 0)
    SYSCON->FRODIRECTCLKUEN &= ~(1u << 0);
    SYSCON->FRODIRECTCLKUEN |= (1u << 0);

    // 4. Selecciona el FRO como MAINCLKSEL (0 = FRO, 1 = Main Oscillator, 2 = FRO_DIV, 3 = SYS_PLL)
    SYSCON->MAINCLKSEL = 0;

    // Conmuta la actualización del reloj principal (Toggle bit 0)
    SYSCON->MAINCLKUEN &= ~(1u << 0);
    SYSCON->MAINCLKUEN |= (1u << 0);

    // 5. Ajusta el divisor del reloj del sistema (AHB) a 1
    SYSCON->SYSAHBCLKDIV = 1;
}
