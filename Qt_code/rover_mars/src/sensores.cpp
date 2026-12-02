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

    if (!o.contains("ultrasonido") || !o.contains("acel_x") ||
        !o.contains("acel_y")      || !o.contains("acel_z"))
        return false;

    m_ultrasonido    = (uint16_t) o["ultrasonido"].toInt();
    m_acelerometro_x = (float)    o["acel_x"].toDouble();
    m_acelerometro_y = (float)    o["acel_y"].toDouble();
    m_acelerometro_z = (float)    o["acel_z"].toDouble();

    return true;
}

uint16_t sensores::ultrasonido() const { return m_ultrasonido; }
float sensores::acelerometro_x() const { return m_acelerometro_x; }
float sensores::acelerometro_y() const { return m_acelerometro_y; }
float sensores::acelerometro_z() const { return m_acelerometro_z; }

