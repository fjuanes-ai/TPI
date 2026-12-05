#include "Drivers/LPC845.h"
#include "Modulos/I2C/I2C.h"
#include "Modulos/MPU-6000/Mpu6000.h"
#include "Modulos/02-GPIO/GPIO.h"

/* ------------------------------------------------------------------------- */
/* Configuracion                                                             */
/* ------------------------------------------------------------------------- */
#define MAIN_CLOCK_HZ     12000000UL   // FRO 12 MHz (reset). Cambiar si configuras PLL
#define SAMPLE_PERIOD_MS  10           // 100 Hz
#define USE_LED           1            // LED rojo de la LPC845-BRK (PIO1_0, activo bajo)
#define MOVE_THRESHOLD    0.05f        // m/s: por encima de esto se prende el LED

/* ------------------------------------------------------------------------- */
/* Base de tiempo con SysTick (1 ms)                                         */
/* ------------------------------------------------------------------------- */
static volatile uint32_t g_ms = 0;

extern "C" void SysTick_Handler(void)
{
    g_ms++;
}

static void systickInit(void)
{
    SysTick->RELOAD = (MAIN_CLOCK_HZ / 1000UL) - 1UL;
    SysTick->CURR   = 0;
    SysTick->CTRL   = 0x7;   // ENABLE | TICKINT | CLKSOURCE (reloj del core)
}

static void delayMs(uint32_t ms)
{
    uint32_t t0 = g_ms;
    while ((g_ms - t0) < ms) { }
}

/* ------------------------------------------------------------------------- */
/* Objetos                                                                   */
/* ------------------------------------------------------------------------- */
static I2C    i2c(LPC_I2C0, MAIN_CLOCK_HZ);
static Mpu6000 imu(i2c, 0x68, delayMs);

#if USE_LED
// Orden segun el .cpp: (port, bit, mode, direction, activity)
static Gpio led(Gpio::PORT1, 0, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::LOW);
#endif

/* ------------------------------------------------------------------------- */
/* Variables para observar en el debugger                                    */
/* ------------------------------------------------------------------------- */
volatile Mpu6000::Vec3 g_acc   = {0, 0, 0};   // m/s2 sin gravedad
volatile Mpu6000::Vec3 g_vel   = {0, 0, 0};   // m/s
volatile float         g_speed = 0.0f;        // m/s (modulo)
volatile int           g_err   = 0;           // ultimo codigo de error

/* ------------------------------------------------------------------------- */
/* Error fatal: parpadeo rapido del LED                                      */
/* ------------------------------------------------------------------------- */
static void fatal(int code)
{
    g_err = code;
    while (1) {
#if USE_LED
        led.SetTogglePin();
#endif
        delayMs(100);
    }
}

/* ------------------------------------------------------------------------- */
int main(void)
{
    systickInit();

    // --- I2C a 400 kHz ---
    i2c.begin(400000);

    // --- Verificar que el sensor responda ---
    if (!i2c.probe(0x68))
        fatal(I2C::ERR_NACK_ADDR);

    // --- Configurar MPU: +-4g, DLPF 44 Hz (valor 3), 100 Hz de muestreo ---



    int rc = imu.begin(Mpu6000::RANGE_4G, 3, 1000 / SAMPLE_PERIOD_MS);
    if (rc != Mpu6000::OK)
        fatal(rc);          // ERR_ID = -10 si el WHO_AM_I no es 0x68
                            // (si es un clon: begin(..., false))

    // Zona muerta (ruido) en m/s2
    imu.setDeadband(0.08f);

    // Opcional: forzar v = 0 cuando el sensor esta quieto 0.3 s
    // imu.enableZeroVelocity(true, 0.15f, 0.3f);

    // --- Calibracion: el sensor debe estar QUIETO en su posicion de trabajo ---
#if USE_LED
    led.SetPin();           // LED prendido durante la calibracion
#endif
    rc = imu.calibrate(200);   // 200 muestras = ~2 s
    if (rc != Mpu6000::OK)
        fatal(rc);
#if USE_LED
    led.ClrPin();
#endif

    // --- Lazo principal: una actualizacion cada SAMPLE_PERIOD_MS ---
    uint32_t next = g_ms + SAMPLE_PERIOD_MS;

    while (1)
    {
        if ((int32_t)(g_ms - next) >= 0)
        {
            next += SAMPLE_PERIOD_MS;

            rc = imu.update(SAMPLE_PERIOD_MS / 1000.0f);
            if (rc != Mpu6000::OK) {
                g_err = rc;         // error de bus: se reintenta en la proxima muestra
                continue;
            }

            Mpu6000::Vec3 a = imu.acceleration();
            Mpu6000::Vec3 v = imu.velocity();

            g_acc.x = a.x;  g_acc.y = a.y;  g_acc.z = a.z;
            g_vel.x = v.x;  g_vel.y = v.y;  g_vel.z = v.z;
            g_speed = imu.speed();
            g_err   = 0;

#if USE_LED
            if (g_speed > MOVE_THRESHOLD)
                led.SetPin();
            else
                led.ClrPin();
#endif
        }
    }

    return 0;
}
