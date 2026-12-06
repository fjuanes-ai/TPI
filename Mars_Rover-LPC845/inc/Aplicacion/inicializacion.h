#ifndef APLICACION_INICIALIZACION_H_
#define APLICACION_INICIALIZACION_H_

#include "tipos.h"
#include "Uart/uart.h"
#include "paso_a_paso/pasoapaso.h"

extern gpio g_ledVerde;
extern gpio g_ledAzul;

extern Paso_a_paso g_direccion;
extern Uart *g_uart0;

void InicializarSistema(void);
void EnviarTramaESP32(uint16_t ultra, int32_t ax, int32_t ay, int32_t az);
uint8_t ObtenerEstadoMotores(void);

void RevisarComandoQt(void);
void ProcesarComandoQt(char comando);
void RetardoCorto(volatile uint32_t ciclos);

#endif /* APLICACION_INICIALIZACION_H_ */
