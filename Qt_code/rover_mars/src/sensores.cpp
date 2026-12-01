#include "sensores.h"
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonParseError>

sensores::sensores() :
        m_ultrasonido(0), m_acelerometro_x(0), m_acelerometro_y(0), m_acelerometro_z(0)
{

}

/* Formato JSON de entrada:
 * {"ultrasonido":<valor_u>,"acel_x":<valor_a_x>,"acel_y":<valor_a_y>,"acel_z":<valor_a_z>}\n
 */

bool sensores::parsear(const QByteArray &linea)
{
    bool ok_u = false, ok_ax = false, ok_ay = false, ok_az = false,
        resultado = false;
    uint16_t temp_ultrasonido = 0;
    float temp_acelerometro_x = 0;
    float temp_acelerometro_y = 0;
    float temp_acelerometro_z = 0;

    QString texto = QString::fromUtf8(linea).trimmed();
    QStringList partes = texto.split(',');

    if( partes.size() == sensores::partes_json_t::PARTES ) {
        temp_ultrasonido    = partes.at(0).toInt(&ok_u);
        temp_acelerometro_x = partes.at(1).toFloat(&ok_ax);
        temp_acelerometro_y = partes.at(2).toFloat(&ok_ay);
        temp_acelerometro_z = partes.at(3).toFloat(&ok_az);

        if(ok_u && ok_ax && ok_ay && ok_az) {
            m_ultrasonido = temp_ultrasonido;
            m_acelerometro_x = temp_acelerometro_x;
            m_acelerometro_y = temp_acelerometro_y;
            m_acelerometro_z = temp_acelerometro_z;
            resultado = true;
        }
    }

    return resultado;
}

uint16_t sensores::ultrasonido() const { return m_ultrasonido; }
float sensores::acelerometro_x() const { return m_acelerometro_x; }
float sensores::acelerometro_y() const { return m_acelerometro_y; }
float sensores::acelerometro_z() const { return m_acelerometro_z; }

