#ifndef CONTROLREMOTO_H
#define CONTROLREMOTO_H


// IWYU pragma: begin_exports
#include "qt_includes.h"
#include "conexion.h"
#include <QKeySequence>
#include <QShortcut>
// IWYU pragma: end_exports


class ControlRemoto : public QObject {
    Q_OBJECT

    // ## VARIABLES MIEMBRO ##
private:
    QShortcut *teclaAvanzar;
    QShortcut *teclaRetroceder;
    QShortcut *teclaDerecha;
    QShortcut *teclaIzquierda;
    QShortcut *teclaFrenar;
    QShortcut *teclaFlash;
    bool flashOn;


    // ## MÉTODOS ##
public slots:
    void SLOT_Avance();
    void SLOT_Retroceso();
    void SLOT_Derecha();
    void SLOT_Izquierda();
    void SLOT_Frenado();
    void SLOT_Flash();

signals:
    void SIGNAL_Comando_Teclado( comandos_t );
    // void SIGNAL_ComandoAvanzar( comandos_t );
    // void SIGNAL_ComandoRetroceder( comandos_t );
    // void SIGNAL_ComandoDerecha( comandos_t );
    // void SIGNAL_ComandoIzquierda( comandos_t );
    // void SIGNAL_ComandoFrenado( comandos_t );


public:
    ControlRemoto( QObject *parent );    // Constructor
};

#endif // CONTROLREMOTO_H
