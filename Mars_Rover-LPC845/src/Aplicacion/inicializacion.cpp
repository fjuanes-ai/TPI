#include "inicializacion.h"
#include "lpc845.h"
#include "tipos.h"

/* Configuración de constantes para la dirección */

#define GRADOS_DIRECCION     15.0f  /* Grados que gira el stepper por pulso de comando */
#define VELOCIDAD_STEPPER    5      /* Período de temporización para el motor paso a paso */
#define ESTADO_DETENIDO      0
#define ESTADO_ADELANTE      1
#define ESTADO_ATRAS         2
#define BAUDRATE_ESP32       9600   /* Debe coincidir con BAUDRATE_UART del ESP32 */

gpio g_ledVerde(gpio::PORT1, 0, gpio::PUSHPULL, gpio::HIGH, gpio::OUTPUT);
gpio g_ledAzul(gpio::PORT1, 1, gpio::PUSHPULL, gpio::HIGH, gpio::OUTPUT);

static uint8_t s_estadoMotores = ESTADO_DETENIDO;
static uint8_t s_portsStepper[6] = {0, 0, 0, 0, 0, 0}; 		/* modificar según la conexión */
static uint8_t s_bitsStepper[6]  = {8, 9, 10, 11, 12, 15};
Paso_a_paso g_direccion(s_portsStepper, s_bitsStepper);

/* UART hacia el ESP32-CAM: USART0, TX en P0.25, RX en P0.24 */
static Uart s_uart0(0, 0, 25, 0, 24, BAUDRATE_ESP32, Uart::ocho_bits, Uart::NoParidad, 64, 64);
Uart *g_uart0 = nullptr;

void InicializarSistema(void)
{
    g_uart0 = &s_uart0;

    g_ledVerde.SetPin();
    g_ledAzul.SetPin();
    s_estadoMotores = ESTADO_DETENIDO;
}

/* Arma y envía la trama hacia el ESP32-CAM (30 bytes):
 * '[' 'u' '=' u_L u_H ',' 'a' 'x' '=' ax(4) ',' 'a' 'y' '=' ay(4) ',' 'a' 'z' '=' az(4) ']'
 * Los números van con el byte menos significativo primero (little-endian). */

void EnviarTramaESP32(uint16_t ultra, int32_t ax, int32_t ay, int32_t az)
{
    if (g_uart0 == nullptr)
    {
        return;
    }

    uint32_t x = (uint32_t)ax;
    uint32_t y = (uint32_t)ay;
    uint32_t z = (uint32_t)az;
    uint8_t buffer[30];

    buffer[0] = '[';
    buffer[1] = 'u'; 						/* valor = alto × 256 + bajo */
    buffer[2] = '=';
    buffer[3] = (uint8_t)(ultra & 0xFF);	/* 			bajo			 */
    buffer[4] = (uint8_t)(ultra >> 8); 		/* 			alto			 */
    buffer[5] = ',';

    buffer[6]  = 'a';
    buffer[7]  = 'x';
    buffer[8]  = '=';
    buffer[9]  = (uint8_t)(x & 0xFF);
    buffer[10] = (uint8_t)((x >> 8) & 0xFF);
    buffer[11] = (uint8_t)((x >> 16) & 0xFF);
    buffer[12] = (uint8_t)((x >> 24) & 0xFF);
    buffer[13] = ',';

    buffer[14] = 'a';
    buffer[15] = 'y';
    buffer[16] = '=';
    buffer[17] = (uint8_t)(y & 0xFF);
    buffer[18] = (uint8_t)((y >> 8) & 0xFF);
    buffer[19] = (uint8_t)((y >> 16) & 0xFF);
    buffer[20] = (uint8_t)((y >> 24) & 0xFF);
    buffer[21] = ',';

    buffer[22] = 'a';
    buffer[23] = 'z';
    buffer[24] = '=';
    buffer[25] = (uint8_t)(z & 0xFF);
    buffer[26] = (uint8_t)((z >> 8) & 0xFF);
    buffer[27] = (uint8_t)((z >> 16) & 0xFF);
    buffer[28] = (uint8_t)((z >> 24) & 0xFF);
    buffer[29] = ']';

    g_uart0->Transmit(buffer, 30);
}

/* Revisa de a 1 byte si llegó un comando de Qt reenviado por la ESP32-CAM */
void RevisarComandoQt(void)
{
    if (g_uart0 == nullptr)
    {
        return;
    }

    uint8_t comandoByte = 0;

    if (g_uart0->RxMensaje(&comandoByte, 1)) /* Lee de a 1 byte desde la cola circular de la UART */
    {
        ProcesarComandoQt((char)comandoByte);
    }
}

uint8_t ObtenerEstadoMotores(void)
{
    return s_estadoMotores;
}

void ProcesarComandoQt(char comando)
{
    switch (comando)
    {
        case '[':   /* delimitadores de la trama de Qt: se ignoran */
        case ']':
            break;

        case 'W': /* Adelante */
            g_ledVerde.SetPin();
            g_ledAzul.ClrPin();
            s_estadoMotores = ESTADO_ADELANTE;
            break;

        case 'S': /* Atrás */
            g_ledAzul.SetPin();
            g_ledVerde.ClrPin();
            s_estadoMotores = ESTADO_ATRAS;
            break;

        case 'A': /* Izquierda (Paso a paso ANTIHORARIO) */
            g_ledAzul.SetPin();
            g_ledVerde.ClrPin();
            g_direccion.GirarServo(Paso_a_paso::ANTIHORARIO, GRADOS_DIRECCION, VELOCIDAD_STEPPER);
            break;

        case 'D': /* Derecha (Paso a paso HORARIO) */
            g_ledVerde.SetPin();
            g_ledAzul.ClrPin();
            g_direccion.GirarServo(Paso_a_paso::HORARIO, GRADOS_DIRECCION, VELOCIDAD_STEPPER);
            break;

        case ' ': /* Frenado (espacio) */
        default:
            g_ledVerde.SetPin();
            g_ledAzul.SetPin();
            s_estadoMotores = ESTADO_DETENIDO;
            break;
    }
}
