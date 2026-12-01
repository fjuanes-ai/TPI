#ifndef SENSORES_H
#define SENSORES_H

// #include <QByteArray>
#include "qt_includes.h"

#define US_MIN_DISTANCE 20
#define US_MAX_DISTANCE 2000


class sensores
{
    public:
        typedef enum partes_json_e {
            PARTES = 4
        } partes_json_t;


        sensores();

        bool parsear(const QByteArray &linea);   // intenta interpretar una línea json; devuelve true si tuvo éxito

        uint16_t ultrasonido() const;
        float acelerometro_x() const;
        float acelerometro_y() const;
        float acelerometro_z() const;

    private:
        uint16_t m_ultrasonido;
        float m_acelerometro_x;
        float m_acelerometro_y;
        float m_acelerometro_z;
};

#endif // SENSORES_H
