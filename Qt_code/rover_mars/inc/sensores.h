#ifndef SENSORES_H
#define SENSORES_H

#include "qt_includes.h"
#include <cstdint>


#define ULTRASONIDO_JSON_STRING     "ultrasonido"
#define ACELERACION_X_JSON_STRING   "acel_x"
#define ACELERACION_Y_JSON_STRING   "acel_y"
#define ACELERACION_Z_JSON_STRING   "acel_z"
#define JSON_END                    ((char) '\n')

class sensores
{
public:
    typedef enum partes_json_e {
        PARTES = 4
    } partes_json_t;

    sensores();

    bool parsear(const QByteArray &linea);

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
