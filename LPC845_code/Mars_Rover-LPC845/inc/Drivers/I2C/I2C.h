
#ifndef I2C_
#define I2C_

#include "Drivers/LPC845.h"
#include "Drivers/tipos.h"
#include "Drivers/SwitchMatrix/swm.h"
#include "Modulos/06-PerifericosTemporizados/perifericotemporizado.h"

#define __I2C_DEFAULT_TIMEOUT_MSEC	50
#define __I2C_DEFAULT_BAUDRATE		100000

class I2C : public PerifericoTemporizado {
public:

    enum Result : int {
        OK             =  0,
        ERR_NACK_ADDR  = -1,   // el esclavo no respondio a la direccion
        ERR_NACK_DATA  = -2,   // el esclavo NACKeo un dato
        ERR_ARBLOSS    = -3,   // perdida de arbitraje
        ERR_BUS        = -4,   // START/STOP en posicion invalida
        ERR_TIMEOUT    = -5
    };

    typedef enum {
    	I2C0,
		I2C1,
		I2C2,
		I2C3
    } I2C_channel_t;

    I2C(I2C_Type *inst, uint32_t srcClockHz);

    I2C( I2C_channel_t canalI2C, uint32_t srcClockHz, uint32_t baudRate = __I2C_DEFAULT_BAUDRATE,
    	 uint8_t portSDA = 0, uint8_t pinSDA = 11,
    	 uint8_t portSCL = 0, uint8_t pinSCL = 10,
		 uint32_t msecTimeout = __I2C_DEFAULT_TIMEOUT_MSEC );

    // Inicializa el periferico. Para I2C0 configura tambien los pines fijos (PIO0_10/PIO0_11)
    void begin(uint32_t baud = __I2C_DEFAULT_BAUDRATE);

    void setTimeout(uint32_t msec);

    // Escribe len bytes. stop=false deja el bus retenido (repeated start luego).
    int write(uint8_t addr7, const uint8_t *data, uint32_t len, bool stop = true);

    // Lee len bytes (NACK + STOP automaticos tras el ultimo byte si stop=true).
    int read(uint8_t addr7, uint8_t *buf, uint32_t len, bool stop = true);

    // Escribe registros
    int writeReg(uint8_t addr7, uint8_t reg, const uint8_t *data, uint32_t len);

    // Lee registros con repeated start
    int readReg(uint8_t addr7, uint8_t reg, uint8_t *buf, uint32_t len);

    // Devuelve true si algun esclavo responde en esa direccion.
    bool probe(uint8_t addr7);

    // Escanea el bus; guarda direcciones encontradas en 'found'. Devuelve cantidad.
    uint32_t scan(uint8_t *found, uint32_t maxFound);
    void irqHandler();                       // la llama I2Cn_IRQHandler
        static I2C* inst_[4];

    void HandlerDelPeriferico();

private:

   enum Phase : uint8_t { PH_IDLE, PH_ADDR, PH_DATA, PH_STOP };

      int  transfer(uint8_t addr7, uint8_t *rx, const uint8_t *tx,
                          uint32_t len, bool rd, bool stop);
      void complete(int rc);
      void stopBus();
      void writeStep();
      void readStep();

    volatile Phase    	phase_ = PH_IDLE;
    volatile bool     	done_  = true;
    volatile int      	result_ = 0;
    volatile uint32_t 	idx_   = 0;
    uint8_t           	*rxBuf_ = nullptr;
    const uint8_t     	*txBuf_ = nullptr;
    uint32_t          	len_   = 0;
    bool              	rd_    = false;
    bool              	stop_  = true;
    I2C_Type 			*i2c_;
    uint32_t  			srcHz_;
    uint32_t 			baudrate_;
    uint8_t				port_SDA;
    uint8_t				pin_SDA;
    uint8_t				port_SCL;
    uint8_t				pin_SCL;
    uint32_t  			timeout_;


    bool waitStat(uint32_t mask, uint32_t expected);
    void recover();
    void doStop();
    void finish(int rc, bool stop);
    int  start(uint8_t addr7, bool rd);
    int  txByte(uint8_t byte);
    int  checkState(uint32_t expected);
};

#endif // I2C
