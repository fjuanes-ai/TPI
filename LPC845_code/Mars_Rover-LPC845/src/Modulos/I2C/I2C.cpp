#include "Modulos/I2C/I2C.h"

namespace {

// --- Bits de registros (UM11029) ---
constexpr uint32_t CFG_MSTEN        = 1u << 0;
constexpr uint32_t STAT_MSTPENDING  = 1u << 0;
constexpr uint32_t STAT_MSTSTATE_SH = 1;
constexpr uint32_t STAT_MSTSTATE_MK = 7u << 1;
constexpr uint32_t STAT_MSTARBLOSS  = 1u << 4;
constexpr uint32_t STAT_MSTSTSTPERR = 1u << 6;
constexpr uint32_t MSTCTL_CONTINUE  = 1u << 0;
constexpr uint32_t MSTCTL_START     = 1u << 1;
constexpr uint32_t MSTCTL_STOP      = 1u << 2;

enum : uint32_t {
    ST_IDLE = 0, ST_RX_READY = 1, ST_TX_READY = 2,
    ST_NACK_ADDR = 3, ST_NACK_DATA = 4
};

uint32_t instanceIndex(const I2C_Type *inst)
{
    if (inst == LPC_I2C0) return 0;
    if (inst == LPC_I2C1) return 1;
    if (inst == LPC_I2C2) return 2;
    return 3;
}

} // namespace

// ---------------------------------------------------------------------------
// Publico
// ---------------------------------------------------------------------------

I2C::I2C(I2C_Type *inst, uint32_t srcClockHz)
    : i2c_(inst), srcHz_(srcClockHz), timeout_(200000)
{
}

void I2C::begin(uint32_t baud)
{
    if (baud == 0) baud = 100000;

    const uint32_t n   = instanceIndex(i2c_);
    const uint32_t bit = (n == 0) ? (1u << 5) : (1u << (20 + n));  // bits 5, 21, 22, 23

    SYSCON->FCLKSEL[5 + n]  = 0;         // 0 = FRO 12 MHz
    SYSCON->SYSAHBCLKCTRL0 |= bit;
    SYSCON->PRESETCTRL0    &= ~bit;
    SYSCON->PRESETCTRL0    |=  bit;

    if (i2c_ == LPC_I2C0) {
        SYSCON->SYSAHBCLKCTRL0 |= SYSCON_SYSAHBCLKCTRL0_SWM_MASK;
        SWM0->PINENABLE0 &= ~(SWM_PINENABLE0_I2C0_SDA_MASK | SWM_PINENABLE0_I2C0_SCL_MASK);
    }

    i2c_->CFG = 0;

    uint32_t div = (srcHz_ + baud * 4u - 1u) / (baud * 4u);   // redondeo hacia arriba
    if (div < 1)      div = 1;
    if (div > 65536u) div = 65536u;

    i2c_->CLKDIV  = div - 1;
    i2c_->MSTTIME = 0;                   // SCLLOW = SCLHIGH = 2 clocks
    i2c_->STAT    = STAT_MSTARBLOSS | STAT_MSTSTSTPERR;
    i2c_->CFG     = CFG_MSTEN;
}

void I2C::setTimeout(uint32_t loops)
{
    timeout_ = loops;
}

int I2C::write(uint8_t addr7, const uint8_t *data, uint32_t len, bool stop)
{
    int rc = start(addr7, false);
    for (uint32_t i = 0; rc == OK && i < len; ++i)
        rc = txByte(data[i]);
    finish(rc, stop);
    return rc;
}

int I2C::read(uint8_t addr7, uint8_t *buf, uint32_t len, bool stop)
{
    if (len == 0) {
        if (stop) doStop();
        return OK;
    }

    int rc = start(addr7, true);
    for (uint32_t i = 0; rc == OK && i < len; ++i) {
        buf[i] = (uint8_t)i2c_->MSTDAT;
        if (i == len - 1) {
            if (stop) doStop();          // NACK + STOP (o bus retenido si !stop)
        } else {
            i2c_->MSTCTL = MSTCTL_CONTINUE;  // ACK + siguiente byte
            if (!waitStat(STAT_MSTPENDING, STAT_MSTPENDING)) { rc = ERR_TIMEOUT; break; }
            rc = checkState(ST_RX_READY);
        }
    }
    if (rc != OK) finish(rc, true);
    return rc;
}

int I2C::writeReg(uint8_t addr7, uint8_t reg, const uint8_t *data, uint32_t len)
{
    int rc = start(addr7, false);
    if (rc == OK) rc = txByte(reg);
    for (uint32_t i = 0; rc == OK && i < len; ++i)
        rc = txByte(data[i]);
    finish(rc, true);
    return rc;
}

int I2C::readReg(uint8_t addr7, uint8_t reg, uint8_t *buf, uint32_t len)
{
    if (len == 0) return write(addr7, &reg, 1, true);
    int rc = write(addr7, &reg, 1, false);
    if (rc != OK) return rc;
    return read(addr7, buf, len, true);
}

bool I2C::probe(uint8_t addr7)
{
    return write(addr7, nullptr, 0, true) == OK;
}

uint32_t I2C::scan(uint8_t *found, uint32_t maxFound)
{
    if (!found) return 0;
    uint32_t n = 0;
    for (uint8_t a = 0x08; a < 0x78 && n < maxFound; ++a) {
        if (probe(a)) found[n++] = a;
    }
    return n;
}

// ---------------------------------------------------------------------------
// Privado
// ---------------------------------------------------------------------------

bool I2C::waitStat(uint32_t mask, uint32_t expected)
{
    uint32_t t = timeout_;
    while ((i2c_->STAT & mask) != expected) {
        if (t-- == 0) return false;
    }
    return true;
}

void I2C::recover()
{
    i2c_->CFG  = 0;                                   // MSTEN = 0 -> maquina de estados a idle
    i2c_->STAT = STAT_MSTARBLOSS | STAT_MSTSTSTPERR;
    i2c_->CFG  = CFG_MSTEN;
}

void I2C::doStop()
{
    if (((i2c_->STAT & STAT_MSTSTATE_MK) >> STAT_MSTSTATE_SH) == ST_IDLE) return;
    i2c_->MSTCTL = MSTCTL_STOP;
    if (!waitStat(STAT_MSTPENDING | STAT_MSTSTATE_MK, STAT_MSTPENDING))
        recover();
}

void I2C::finish(int rc, bool stop)
{
    if (rc == ERR_TIMEOUT) { recover(); return; }
    if (rc == ERR_ARBLOSS) return;
    if (stop || rc != OK) doStop();
}

int I2C::start(uint8_t addr7, bool rd)
{
    if (!waitStat(STAT_MSTPENDING, STAT_MSTPENDING)) return ERR_TIMEOUT;
    i2c_->MSTDAT = (uint32_t)((addr7 << 1) | (rd ? 1u : 0u));
    i2c_->MSTCTL = MSTCTL_START;                      // START o repeated START
    if (!waitStat(STAT_MSTPENDING, STAT_MSTPENDING)) return ERR_TIMEOUT;
    return checkState(rd ? ST_RX_READY : ST_TX_READY);
}

int I2C::txByte(uint8_t byte)
{
    i2c_->MSTDAT = byte;
    i2c_->MSTCTL = MSTCTL_CONTINUE;
    if (!waitStat(STAT_MSTPENDING, STAT_MSTPENDING)) return ERR_TIMEOUT;
    return checkState(ST_TX_READY);
}

int I2C::checkState(uint32_t expected)
{
    uint32_t stat = i2c_->STAT;
    if (stat & STAT_MSTARBLOSS)  { i2c_->STAT = STAT_MSTARBLOSS;  return ERR_ARBLOSS; }
    if (stat & STAT_MSTSTSTPERR) { i2c_->STAT = STAT_MSTSTSTPERR; return ERR_BUS; }

    uint32_t st = (stat & STAT_MSTSTATE_MK) >> STAT_MSTSTATE_SH;
    if (st == expected)     return OK;
    if (st == ST_NACK_ADDR) return ERR_NACK_ADDR;
    if (st == ST_NACK_DATA) return ERR_NACK_DATA;
    return ERR_BUS;
}
