#include "Drivers/I2C/I2C.h"

namespace {

// --- Bits de registros (UM11029) ---
constexpr uint32_t INT_MSTPENDING = 1u << 0;
constexpr uint32_t INT_MSTARBLOSS = 1u << 4;
constexpr uint32_t INT_MSTSTSTPERR = 1u << 6;
constexpr uint32_t INT_ALL = INT_MSTPENDING | INT_MSTARBLOSS | INT_MSTSTSTPERR;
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
I2C* I2C::inst_[4] = { nullptr, nullptr, nullptr, nullptr };

I2C::I2C(I2C_Type *inst, uint32_t srcClockHz)
    : i2c_(inst), srcHz_(srcClockHz), timeout_(200000)
{
	InstalarPerifericoTemporizado(this);
}

I2C::I2C( I2C_channel_t canalI2C,
		  uint32_t srcClockHz,
		  uint32_t baudRate,
		  uint8_t portSDA, uint8_t pinSDA,
		  uint8_t portSCL, uint8_t pinSCL,
		  uint32_t msecTimeout ) :
		srcHz_(srcClockHz),
		baudrate_(baudRate),
		port_SDA(portSDA), pin_SDA(pinSDA),
		port_SCL(portSCL), pin_SCL(pinSCL),
		timeout_(msecTimeout) {

	switch ( canalI2C ) {
		default:
		case I2C0:	// Canal fijo a pines PIO0_10/0_11.
			i2c_ = LPC_I2C0;
	        PINENABLE_Config( PE_I2C0_SDA, true );
	        PINENABLE_Config( PE_I2C0_SCL, true );
	        port_SCL = port_SDA = 0;
	        pin_SCL = 10;
	        pin_SDA = 11;
			break;

		case I2C1:
			i2c_ = LPC_I2C1;
	        PINASSIGN_Config( PA_I2C1_SDA, port_SDA, pin_SDA );
	        PINASSIGN_Config( PA_I2C1_SCL, port_SCL, pin_SCL );
			break;

		case I2C2:
			i2c_ = LPC_I2C2;
	        PINASSIGN_Config( PA_I2C2_SDA, port_SDA, pin_SDA );
	        PINASSIGN_Config( PA_I2C2_SCL, port_SCL, pin_SCL );
			break;

		case I2C3:
			i2c_ = LPC_I2C3;
	        PINASSIGN_Config( PA_I2C3_SDA, port_SDA, pin_SDA );
	        PINASSIGN_Config( PA_I2C3_SCL, port_SCL, pin_SCL );
			break;
	}

	InstalarPerifericoTemporizado(this);
}

void I2C::HandlerDelPeriferico() {

}

void I2C::begin(uint32_t baud)
{
    if (baud == 0)
    	baud = 100000;

    const uint32_t n   = instanceIndex(i2c_);
    const uint32_t bit = (n == 0) ? (1u << 5) : (1u << (20 + n));  // bits 5, 21, 22, 23

    SYSCON->FCLKSEL[5 + n]  = 0;         // 0 = FRO 12 MHz
    SYSCON->SYSAHBCLKCTRL0 |= bit;
    SYSCON->PRESETCTRL0    &= ~bit;
    SYSCON->PRESETCTRL0    |=  bit;

//    if (i2c_ == LPC_I2C0) {
////        SYSCON->SYSAHBCLKCTRL0 |= SYSCON_SYSAHBCLKCTRL0_SWM_MASK;
////        SWM0->PINENABLE0 &= ~(SWM_PINENABLE0_I2C0_SDA_MASK | SWM_PINENABLE0_I2C0_SCL_MASK);
////        SYSCON->SYSAHBCLKCTRL0 &= ~SYSCON_SYSAHBCLKCTRL0_SWM_MASK;
//    	// TODO: Implementar PINASSING_Config para los canales distintos al LPC_I2C0.
//        PINENABLE_Config( PE_I2C0_SDA, true );
//        PINENABLE_Config( PE_I2C0_SCL, true );
//    }

    i2c_->CFG = 0;

    uint32_t div = (srcHz_ + baud * 4u - 1u) / (baud * 4u);   // redondeo hacia arriba
    if (div < 1)      div = 1;
    if (div > 65536u) div = 65536u;

    inst_[n] = this;
    //static const IRQn_Type irq[4] = { I2C0_IRQn, I2C1_IRQn, I2C2_IRQn, I2C3_IRQn };
    static const uint8_t slot[4] = { 8, 7, 21, 22 };   // I2C0, I2C1, I2C2, I2C3
    NVIC->ISER[0] = (1u << slot[n]);

    i2c_->CLKDIV  = div - 1;
    i2c_->MSTTIME = 0;                   // SCLLOW = SCLHIGH = 2 clocks
    i2c_->STAT    = STAT_MSTARBLOSS | STAT_MSTSTSTPERR;
    i2c_->CFG     = CFG_MSTEN;
}

void I2C::setTimeout(uint32_t msec)
{
    timeout_ = msec;
}

int I2C::write(uint8_t addr7, const uint8_t *data, uint32_t len, bool stop)
{
    return transfer(addr7, nullptr, data, len, false, stop);
}

int I2C::read(uint8_t addr7, uint8_t *buf, uint32_t len, bool stop)
{
    if (len == 0) { if (stop) doStop(); return OK; }
    return transfer(addr7, buf, nullptr, len, true, stop);
}

int I2C::writeReg(uint8_t addr7, uint8_t reg, const uint8_t *data, uint32_t len)
{
    uint8_t tmp[17];
    if (len > 16) return ERR_BUS;
    tmp[0] = reg;
    for (uint32_t i = 0; i < len; ++i) tmp[i + 1] = data[i];
    return write(addr7, tmp, len + 1, true);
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
void I2C::irqHandler()
{
    uint32_t stat = i2c_->STAT;

    if (stat & STAT_MSTARBLOSS)  { i2c_->STAT = STAT_MSTARBLOSS;  complete(ERR_ARBLOSS); return; }
    if (stat & STAT_MSTSTSTPERR) { i2c_->STAT = STAT_MSTSTSTPERR; complete(ERR_BUS);     return; }
    if (!(stat & STAT_MSTPENDING)) return;

    uint32_t st = (stat & STAT_MSTSTATE_MK) >> STAT_MSTSTATE_SH;

    switch (phase_) {
    case PH_ADDR:
        if (st == ST_NACK_ADDR) { result_ = ERR_NACK_ADDR; stopBus(); break; }
        if (st != (rd_ ? ST_RX_READY : ST_TX_READY)) { result_ = ERR_BUS; stopBus(); break; }
        phase_ = PH_DATA;
        if (rd_) readStep(); else writeStep();
        break;

    case PH_DATA:
        if (rd_) {
            if (st == ST_RX_READY) readStep(); else { result_ = ERR_BUS; stopBus(); }
        } else {
            if      (st == ST_TX_READY) writeStep();
            else if (st == ST_NACK_DATA) { result_ = ERR_NACK_DATA; stopBus(); }
            else                         { result_ = ERR_BUS;       stopBus(); }
        }
        break;

    case PH_STOP:
        complete(result_);
        break;

    default:
        i2c_->INTENCLR = INT_ALL;
        break;
    }
}

extern "C" void I2C0_IRQHandler(void) { if (I2C::inst_[0]) I2C::inst_[0]->irqHandler(); }
extern "C" void I2C1_IRQHandler(void) { if (I2C::inst_[1]) I2C::inst_[1]->irqHandler(); }
extern "C" void I2C2_IRQHandler(void) { if (I2C::inst_[2]) I2C::inst_[2]->irqHandler(); }
extern "C" void I2C3_IRQHandler(void) { if (I2C::inst_[3]) I2C::inst_[3]->irqHandler(); }


// ---------------------------------------------------------------------------
// Privado
// ---------------------------------------------------------------------------

int I2C::transfer(uint8_t addr7, uint8_t *rx, const uint8_t *tx,
                  uint32_t len, bool rd, bool stop)
{
    if (!waitStat(STAT_MSTPENDING, STAT_MSTPENDING)) { recover(); return ERR_TIMEOUT; }

    rxBuf_ = rx;  txBuf_ = tx;  len_ = len;
    rd_ = rd;     stop_ = stop; idx_ = 0;
    result_ = OK; done_ = false;  phase_ = PH_ADDR;

    i2c_->MSTDAT   = (uint32_t)((addr7 << 1) | (rd ? 1u : 0u));
    i2c_->MSTCTL   = MSTCTL_START;      // limpia MSTPENDING
    i2c_->INTENSET = INT_ALL;           // ahora sí

    uint32_t t = timeout_ * (len + 2);
    while (!done_) {
    	--t;
        if (t == 0) {
            i2c_->INTENCLR = INT_ALL;
            phase_ = PH_IDLE;
            recover();
            return ERR_TIMEOUT;
        }
    }
    return result_;
}

void I2C::stopBus()
{
    phase_ = PH_STOP;             // result_ ya tiene OK o el error a informar
    i2c_->MSTCTL = MSTCTL_STOP;   // al terminar vuelve a levantar MSTPENDING
}

void I2C::writeStep()
{
    if (idx_ < len_) {
        i2c_->MSTDAT = txBuf_[idx_++];
        i2c_->MSTCTL = MSTCTL_CONTINUE;
    } else if (stop_) {
        stopBus();
    } else {
        complete(OK);
    }
}

void I2C::complete(int rc)
{
    i2c_->INTENCLR = INT_ALL;     // si no, MSTPENDING (que queda en 1) dispara sin parar
    result_ = rc;
    phase_  = PH_IDLE;
    done_   = true;
}



void I2C::readStep()
{
    rxBuf_[idx_++] = (uint8_t)i2c_->MSTDAT;
    if (idx_ == len_) {
        if (stop_) stopBus(); else complete(OK);
    } else {
        i2c_->MSTCTL = MSTCTL_CONTINUE;   // ACK y siguiente byte
    }
}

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
