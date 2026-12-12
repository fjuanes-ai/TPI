#include "controlremoto.h"


ControlRemoto::ControlRemoto( QObject *parent ) {
    flashOn = false;

    teclaAvanzar = new QShortcut(QKeySequence("W"), parent  );
    teclaRetroceder = new QShortcut(QKeySequence("S"), parent );
    teclaDerecha = new QShortcut(QKeySequence("D"), parent );
    teclaIzquierda = new QShortcut(QKeySequence("A"), parent );
    teclaFrenar = new QShortcut(QKeySequence(" "), parent );
    teclaFlash = new QShortcut(QKeySequence("L"), parent );


    QObject::connect( teclaAvanzar, &QShortcut::activated,
                      this, &ControlRemoto::SLOT_Avance );

    QObject::connect( teclaRetroceder, &QShortcut::activated,
                      this, &ControlRemoto::SLOT_Retroceso );

    QObject::connect( teclaDerecha, &QShortcut::activated,
                      this, &ControlRemoto::SLOT_Derecha );

    QObject::connect( teclaIzquierda, &QShortcut::activated,
                      this, &ControlRemoto::SLOT_Izquierda );

    QObject::connect( teclaFrenar, &QShortcut::activated,
                      this, &ControlRemoto::SLOT_Frenado );

    QObject::connect( teclaFlash, &QShortcut::activated,
                      this, &ControlRemoto::SLOT_Flash );
}


void ControlRemoto::SLOT_Avance() { emit SIGNAL_Comando_Teclado( comandos_t::COMANDO_AVANZAR ); }
void ControlRemoto::SLOT_Retroceso() { emit SIGNAL_Comando_Teclado( comandos_t::COMANDO_RETROCEDER ); }
void ControlRemoto::SLOT_Derecha() { emit SIGNAL_Comando_Teclado( comandos_t::COMANDO_DERECHA ); }
void ControlRemoto::SLOT_Izquierda() { emit SIGNAL_Comando_Teclado( comandos_t::COMANDO_IZQUIERDA ); }
void ControlRemoto::SLOT_Frenado() { emit SIGNAL_Comando_Teclado( comandos_t::COMANDO_FRENAR ); }

void ControlRemoto::SLOT_Flash() {
    flashOn = !flashOn;
    emit SIGNAL_Comando_Teclado( (flashOn) ? comandos_t::COMANDO_LED_ON : comandos_t::COMANDO_LED_OFF );
}
