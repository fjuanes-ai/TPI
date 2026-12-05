#include "I2CSlaveSim.h"
#include "Modulos/swm/swm.h"

namespace {
constexpr uint32_t CFG_SLVEN       = 1u << 1;
constexpr uint32_t STAT_SLVPENDING = 1u << 8;
constexpr uint32_t STAT_SLVDESEL   = 1u << 15;
constexpr uint32_t INT_SLVPENDING  = 1u << 8;
constexpr uint32_t INT_SLVDESEL    = 1u << 15;
constexpr uint32_t SLVCTL_CONTINUE = 1u << 0;

enum { SLV_ADDR = 0, SLV_RX = 1, SLV_TX = 2 };

constexpr uint8_t REG_SMPLRT_DIV   = 0x19;
constexpr uint8_t REG_CONFIG       = 0x1A;
constexpr uint8_t REG_ACCEL_CONFIG = 0x1C;
constexpr uint8_t REG_ACCEL_XOUT_H = 0x3B;
constexpr uint8_t REG_PWR_MGMT_1   = 0x6B;
constexpr uint8_t REG_WHO_AM_I     = 0x75;
}

I2CSlaveSim::I2CSlaveSim(I2C_Type *inst, uint8_t addr7)
    : i2c_(inst), addr_(addr7), ptr_(0), gotPtr_(false)
{
    for (int i = 0; i < 128; ++i) regs_[i] = 0;
}

void I2CSlaveSim::begin()
{
    // Clock de I2C1 (FCLKSEL[6], bit 21) e IOCON (bit 18)
    SYSCON->SYSAHBCLKCTRL0 |= (1u << 18);
    SYSCON->FCLKSEL[6] = 0;
    SYSCON->SYSAHBCLKCTRL0 |= (1u << 21);
    SYSCON->PRESETCTRL0    &= ~(1u << 21);
    SYSCON->PRESETCTRL0    |=  (1u << 21);

    // Pines moviles: SDA = PIO1_0, SCL = PIO1_1
    PINASSIGN_Config(PA_I2C1_SDA, 1, 0);
    PINASSIGN_Config(PA_I2C1_SCL, 1, 1);

    // Open-drain en IOCON (bit 10). Indices 36 y 37 segun tu tabla IOCON_INDEX_PIO1
    IOCON->PIO[36] |= (1u << 10);
    IOCON->PIO[37] |= (1u << 10);

    resetRegs();
    setAccelRaw(0, 0, 16384);                // 1 g en Z, sensor "apoyado"

    i2c_->CFG        = 0;
    i2c_->SLVADR[0]  = (uint32_t)(addr_ << 1);   // bit0 = 0 -> direccion habilitada
    i2c_->INTENCLR   = 0xFFFFFFFFu;
    i2c_->INTENSET   = INT_SLVPENDING | INT_SLVDESEL;
    i2c_->CFG        = CFG_SLVEN;

    NVIC->ISER[0] = (1u << I2C1_IRQn);       // IRQ 7
}

void I2CSlaveSim::resetRegs()
{
    regs_[REG_SMPLRT_DIV]   = 0;
    regs_[REG_CONFIG]       = 0;
    regs_[REG_ACCEL_CONFIG] = 0;
    regs_[REG_PWR_MGMT_1]   = 0x40;          // sleep por defecto, como el real
    regs_[REG_WHO_AM_I]     = 0x68;
}

void I2CSlaveSim::setAccelRaw(int16_t x, int16_t y, int16_t z)
{
    regs_[REG_ACCEL_XOUT_H + 0] = (uint8_t)((uint16_t)x >> 8);
    regs_[REG_ACCEL_XOUT_H + 1] = (uint8_t)x;
    regs_[REG_ACCEL_XOUT_H + 2] = (uint8_t)((uint16_t)y >> 8);
    regs_[REG_ACCEL_XOUT_H + 3] = (uint8_t)y;
    regs_[REG_ACCEL_XOUT_H + 4] = (uint8_t)((uint16_t)z >> 8);
    regs_[REG_ACCEL_XOUT_H + 5] = (uint8_t)z;
}

void I2CSlaveSim::writeReg(uint8_t r, uint8_t v)
{
    r &= 0x7F;
    if (r == REG_PWR_MGMT_1 && (v & 0x80)) { resetRegs(); return; }   // reset por software
    if (r == REG_WHO_AM_I) return;                                     // solo lectura
    regs_[r] = v;
}

void I2CSlaveSim::isr()
{
    uint32_t stat = i2c_->STAT;

    if (stat & STAT_SLVDESEL)
        i2c_->STAT = STAT_SLVDESEL;          // STOP detectado: limpiar flag

    if (!(stat & STAT_SLVPENDING)) return;

    switch ((stat >> 9) & 3) {
    case SLV_ADDR: {
        uint32_t a = i2c_->SLVDAT;           // direccion + R/W recibida
        if (!(a & 1)) gotPtr_ = false;       // escritura: el 1er byte es el registro
        i2c_->SLVCTL = SLVCTL_CONTINUE;      // ACK
        break;
    }
    case SLV_RX: {
        uint8_t d = (uint8_t)i2c_->SLVDAT;
        if (!gotPtr_) { ptr_ = d & 0x7F; gotPtr_ = true; }
        else          { writeReg(ptr_, d); ptr_ = (ptr_ + 1) & 0x7F; }
        i2c_->SLVCTL = SLVCTL_CONTINUE;
        break;
    }
    case SLV_TX:
        i2c_->SLVDAT = regs_[ptr_];
        ptr_ = (ptr_ + 1) & 0x7F;
        i2c_->SLVCTL = SLVCTL_CONTINUE;
        break;
    default:
        break;
    }
}
