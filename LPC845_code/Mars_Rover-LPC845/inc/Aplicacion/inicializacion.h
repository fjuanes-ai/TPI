#ifndef APLICACION_INICIALIZACION_H_
#define APLICACION_INICIALIZACION_H_

#include "tipos.h"
#include "Modulos/12-USART/Uart.h"


extern GPIO g_ledVerde;
extern GPIO g_ledAzul;
extern Uart *g_uart0;

void InicializarSistema(void);
void EnviarTramaESP32(uint16_t ultra, int32_t ax, int32_t ay, int32_t az);
uint8_t ObtenerEstadoMotores(void);

void RevisarComandoQt(void);
void ProcesarComandoQt(char comando);
void RetardoCorto(volatile uint32_t ciclos);

#endif /* APLICACION_INICIALIZACION_H_ */
