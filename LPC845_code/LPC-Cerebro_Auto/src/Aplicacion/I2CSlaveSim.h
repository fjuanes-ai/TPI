#ifndef I2C_SLAVE_SIM_H_
#define I2C_SLAVE_SIM_H_

#include "Drivers/LPC845.h"

// Simula un MPU-6050 minimo en I2C1 (SDA=PIO1_0, SCL=PIO1_1).
class I2CSlaveSim {
public:
    I2CSlaveSim(I2C_Type *inst, uint8_t addr7);
    void begin();
    void isr();                                   // llamar desde I2C1_IRQHandler

    // Valores crudos (cuentas) que va a leer el master. 16384 = 1 g en +-2g
    void setAccelRaw(int16_t x, int16_t y, int16_t z);

private:
    I2C_Type *i2c_;
    uint8_t   addr_;
    volatile uint8_t regs_[128];
    uint8_t   ptr_;
    bool      gotPtr_;

    void resetRegs();
    void writeReg(uint8_t r, uint8_t v);
};

#endif
