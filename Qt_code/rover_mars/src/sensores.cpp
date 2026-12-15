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
    QJsonParseError err;
    QJsonDocument doc = QJsonDocument::fromJson(linea, &err);

    if (err.error != QJsonParseError::NoError || !doc.isObject())
        return false;

    QJsonObject o = doc.object();

    if ( !o.contains(ULTRASONIDO_JSON_STRING)   ||
         !o.contains(ACELERACION_X_JSON_STRING) ||
         !o.contains(ACELERACION_Y_JSON_STRING) ||
         !o.contains(ACELERACION_Z_JSON_STRING) )
        return false;

    m_ultrasonido    = (uint16_t) o[ULTRASONIDO_JSON_STRING].toInt();
    m_acelerometro_x = (float)    o[ACELERACION_X_JSON_STRING].toDouble();
    m_acelerometro_y = (float)    o[ACELERACION_Y_JSON_STRING].toDouble();
    m_acelerometro_z = (float)    o[ACELERACION_Z_JSON_STRING].toDouble();

    return true;
}

uint16_t sensores::ultrasonido() const { return m_ultrasonido; }
float sensores::acelerometro_x() const { return m_acelerometro_x; }
float sensores::acelerometro_y() const { return m_acelerometro_y; }
float sensores::acelerometro_z() const { return m_acelerometro_z; }

