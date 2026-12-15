#include "conexion.h"
#include "sensores.h"

//#define TAM_TRAMA_COMANDO       3
#define SOCKET_TIMEOUT_MS   5000


conexion::conexion( QObject *parent ) :
        QObject( parent ),
        m_socket( new QTcpSocket(this) ) {

    connect( m_socket, &QTcpSocket::readyRead,
             this, &conexion::onReadyRead );

    connect( m_socket, &QTcpSocket::connected,
             this, &conexion::onConnected );

    connect( m_socket, &QTcpSocket::disconnected,
             this, &conexion::onDisconnected );

    connect( m_socket, &QTcpSocket::errorOccurred,
             this, &conexion::onErrorOccurred );
}

void conexion::conectar(const QString &host, uint32_t puerto)
{
    if ( m_socket->state() == QAbstractSocket::ConnectedState )
        return;

    m_buffer = new QByteArray;

    m_socket->connectToHost( host, puerto );

    QTimer::singleShot( SOCKET_TIMEOUT_MS, this, &conexion::timedOut );
}


void conexion::timedOut() {
    QString temp_err = "Superó timeout conexión: ";

    if ( !(m_socket->waitForConnected(1)) ) {
        this->desconectar();

        temp_err.append( QString::number( SOCKET_TIMEOUT_MS, 10 ) );
        emit errorSocket( temp_err );
    }
}


void conexion::desconectar()
{
    m_socket->write( CLOSE_MSG );
    m_socket->disconnectFromHost();
    m_buffer->clear();
}

bool conexion::estaConectado() const
{
    return m_socket->state() == QAbstractSocket::ConnectedState;
}

void conexion::onReadyRead()
{
    *m_buffer += m_socket->readAll();
    int idx;

    while ( (idx = m_buffer->indexOf(JSON_END)) != -1 ) {
        QByteArray linea = m_buffer->left(idx).trimmed();
        m_buffer->remove(0, idx + 1);

        if (!linea.isEmpty())
            emit lineaRecibida((const QByteArray &) linea);
    }

    // m_buffer->clear();
    // m_buffer = new QByteArray;
}

void conexion::onConnected()
{
    emit conectado();
}

void conexion::onDisconnected()
{
    emit desconectado();
}

void conexion::onErrorOccurred(QAbstractSocket::SocketError socketError)
{
    Q_UNUSED(socketError);
    this->desconectar();

    emit errorSocket(m_socket->errorString());
}


/* # Mapa de Controles #
 * Son iguales con las flechas.
 * 'W': Adelante.
 * 'A': Izquierda.
 * 'S': Atrás.
 * 'D': Derecha.
 * ' ': Frenado (espacio).
 */
void conexion::enviarComando( comandos_t comando ) {
    char trama[TAM_TRAMA_COMANDO];


    if ( m_socket->state() == QAbstractSocket::ConnectedState ) {

        ArmarTrama( trama, TAM_TRAMA_COMANDO, trama_t::INICIO_TRAMA, trama_t::FIN_TRAMA );

        trama[1] = (char) comando;

        m_socket->write( trama, TAM_TRAMA_COMANDO );
    }
}


void conexion::ArmarTrama( char *arrayBytes, uint32_t nBytes, trama_t inicioDeTrama, trama_t finDeTrama ) {

    if ( (!arrayBytes) || (nBytes == 0) ) {
        return;
    }

    arrayBytes[0] = inicioDeTrama;
    arrayBytes[nBytes - 1] = finDeTrama;
}

