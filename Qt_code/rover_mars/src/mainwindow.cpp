// IWYU pragma: begin_exports
#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>
#include <QPixmap>
#include <QDebug>
// IWYU pragma: end_exports



MainWindow::MainWindow( QWidget *parent ) :
        QMainWindow( parent ),
        ui( new Ui::MainWindow ),
        timeTicker( new QCPAxisTickerTime ) {

    ui->setupUi(this);

    timer_elapsed_conection.start();

    SetupCamera();
    SetupConection();
    SetupRemoteControl();
    SetupGraphics();

    ui->label_estado->setText("Desconectado");
}


MainWindow::~MainWindow()
{
    delete ui;
}


void MainWindow::SetupCamera() {
    m_camara = new camara(this);

    connect( m_camara, &camara::nuevoFrame,
             this, &MainWindow::alRecibirImagen );
}


void MainWindow::SetupConection() {
    m_conexion = new conexion(this);

    connect( ui->pushButtonConectar, &QPushButton::clicked,
             this, &MainWindow::alHacerClickConectar );

    connect( m_conexion, &conexion::lineaRecibida,
             this, &MainWindow::alRecibirDatos );

    connect( m_conexion, &conexion::conectado,
             this, &MainWindow::alConectar );

    connect( m_conexion, &conexion::desconectado,
             this, &MainWindow::alDesconectar );

    connect( m_conexion, &conexion::errorSocket,
             this, &MainWindow::alFallarLaConexion );
}


void MainWindow::SetupRemoteControl() {
    controlRemoto_Atajos = new ControlRemoto( ui->tab_cam );

    connect( controlRemoto_Atajos, &ControlRemoto::SIGNAL_Comando_Teclado,
             m_conexion, &conexion::enviarComando );

    ui->pushButtonLed->setCheckable(true);
    ui->pushButtonLed->setChecked(false);
    ui->pushButtonLed->setText("Flash: OFF");
    ui->pushButtonLed->setFocusPolicy(Qt::NoFocus);

    connect( ui->pushButtonLed, &QPushButton::toggled, this, [this](bool encendido) {
        qDebug() << "Flash:" << encendido;   // para verificar que se dispare
        m_conexion->enviarComando( encendido ? comandos_t::COMANDO_LED_ON
                                            : comandos_t::COMANDO_LED_OFF );
        ui->pushButtonLed->setText( encendido ? "Flash: ON" : "Flash: OFF" );
    });
}


void MainWindow::SetupGraphics() {
    graficosAcelerometro = new QCPGraph*[N_AXIS];

    graficosAcelerometro[X_AXIS] = ui->widgetGrafico_Acelerometro_X->addGraph();
    graficosAcelerometro[Y_AXIS] = ui->widgetGrafico_Acelerometro_Y->addGraph();
    graficosAcelerometro[Z_AXIS] = ui->widgetGrafico_Acelerometro_Z->addGraph();

    graficoUltrasonido = ui->widgetGrafico_Ultrasonido->addGraph();

    if ( !graficoUltrasonido ) {
        return;
    }

    for ( uint8_t index = 0; index < N_AXIS; ++index ) {
        if ( !(graficosAcelerometro[index]) ) {
            return;
        }
    }

    // # Eje de abscisas en segundos #
    //QSharedPointer<QCPAxisTickerTime> timeTicker( new QCPAxisTickerTime );
    timeTicker->setTimeFormat( "%s" );

    ui->widgetGrafico_Acelerometro_X->xAxis->setTicker( timeTicker );
    ui->widgetGrafico_Acelerometro_X->xAxis->setLabel( "t [segundos]" );
    ui->widgetGrafico_Acelerometro_X->xAxis->setRange( 0, TAM_EJE, Qt::AlignLeft );
    ui->widgetGrafico_Acelerometro_X->setInteraction( QCP::iRangeDrag, true );

    ui->widgetGrafico_Acelerometro_Y->xAxis->setTicker( timeTicker );
    ui->widgetGrafico_Acelerometro_Y->xAxis->setLabel( "t [segundos]" );
    ui->widgetGrafico_Acelerometro_Y->xAxis->setRange( 0, TAM_EJE, Qt::AlignLeft );
    ui->widgetGrafico_Acelerometro_Y->setInteraction( QCP::iRangeDrag, true );

    ui->widgetGrafico_Acelerometro_Z->xAxis->setTicker( timeTicker );
    ui->widgetGrafico_Acelerometro_Z->xAxis->setLabel( "t [segundos]" );
    ui->widgetGrafico_Acelerometro_Z->xAxis->setRange( 0, TAM_EJE, Qt::AlignLeft );
    ui->widgetGrafico_Acelerometro_Z->setInteraction( QCP::iRangeDrag, true );

    ui->widgetGrafico_Ultrasonido->xAxis->setTicker( timeTicker );
    ui->widgetGrafico_Ultrasonido->xAxis->setLabel( "t [segundos]" );
    ui->widgetGrafico_Ultrasonido->xAxis->setRange( 0, TAM_EJE, Qt::AlignLeft );
    ui->widgetGrafico_Ultrasonido->setInteraction( QCP::iRangeDrag, true );

    connect( &timer_plot, &QTimer::timeout,
             this, &MainWindow::plotData );

    connect( &timer_debug, &QTimer::timeout,
            this, &MainWindow::debugUART );
}

void MainWindow::alHacerClickConectar()
{
    if (m_conexion->estaConectado())
    {
        m_conexion->desconectar();
        m_camara->detener();
        timer_debug.start(100);
    }
    else
    {
        ui->label_estado->setText( "Conectando..." );
        m_conexion->conectar( ESP_IP, puerto_esp_webserver_t::ESP_PORT );
        m_camara->iniciar();

        timer_plot.stop();
        timer_debug.stop();
        timer_elapsed_conection.restart();
        lastPointKey = 0;

        ui->widgetGrafico_Acelerometro_X->graph( 0 )->rescaleValueAxis();
        ui->widgetGrafico_Acelerometro_X->replot();

        ui->widgetGrafico_Acelerometro_Y->graph( 0 )->rescaleValueAxis();
        ui->widgetGrafico_Acelerometro_Y->replot();

        ui->widgetGrafico_Acelerometro_Z->graph( 0 )->rescaleValueAxis();
        ui->widgetGrafico_Acelerometro_Z->replot();

        ui->widgetGrafico_Ultrasonido->graph( 0 )->rescaleValueAxis();
        ui->widgetGrafico_Ultrasonido->replot();
    }
}


void MainWindow::alRecibirDatos( const QByteArray &linea ) {

    if ( m_sensores.parsear(linea) ) {
        plotData();
    }
}


void MainWindow::debugUART() {
    // m_conexion->enviarComando( comandos_t::COMANDO_AVANZAR );
}


void MainWindow::plotData() {
    double key = timer_elapsed_conection.elapsed() / 1000.0;
    // static double lastPointKey = 0;

    if( key - lastPointKey > 0.1 ) {
        graficosAcelerometro[X_AXIS]->addData( key, (double)m_sensores.acelerometro_x() );
        graficosAcelerometro[Y_AXIS]->addData( key, (double)m_sensores.acelerometro_y() );
        graficosAcelerometro[Z_AXIS]->addData( key, (double)m_sensores.acelerometro_z() );
        graficoUltrasonido->addData( key, (double)m_sensores.ultrasonido() );
        lastPointKey = key;
    }

    ui->widgetGrafico_Acelerometro_X->graph( 0 )->rescaleValueAxis();
    ui->widgetGrafico_Acelerometro_X->replot();

    ui->widgetGrafico_Acelerometro_Y->graph( 0 )->rescaleValueAxis();
    ui->widgetGrafico_Acelerometro_Y->replot();

    ui->widgetGrafico_Acelerometro_Z->graph( 0 )->rescaleValueAxis();
    ui->widgetGrafico_Acelerometro_Z->replot();

    ui->widgetGrafico_Ultrasonido->graph( 0 )->rescaleValueAxis();
    ui->widgetGrafico_Ultrasonido->replot();

    // Reacomodamiento de ejes.
    if ( key >= TAM_EJE ) {
        ui->widgetGrafico_Acelerometro_X->xAxis->setRange( key, TAM_EJE, Qt::AlignRight );
        ui->widgetGrafico_Acelerometro_Y->xAxis->setRange( key, TAM_EJE, Qt::AlignRight );
        ui->widgetGrafico_Acelerometro_Z->xAxis->setRange( key, TAM_EJE, Qt::AlignRight );
         ui->widgetGrafico_Ultrasonido->xAxis->setRange( key, TAM_EJE, Qt::AlignRight );
    }
}


void MainWindow::alConectar()
{
    ui->label_estado->setText("Conectado");
    ui->pushButtonConectar->setText("Desconectar");

    // Repite constantemente el timer.
    timer_plot.start( UPDATE_TIME_MSEC );
}

void MainWindow::alDesconectar()
{
    ui->label_estado->setText("Desconectado");
    ui->pushButtonConectar->setText("Conectar");
    ui->pushButtonLed->setChecked(false);

    timer_plot.stop();
}

void MainWindow::alFallarLaConexion(const QString &mensaje)
{
    ui->label_estado->setText(">>> Error: " + mensaje + " <<<");
    ui->pushButtonConectar->setText("Conectar");

    m_camara->detener();
}

void MainWindow::alRecibirImagen(const QImage &imagen)
{
    ui->label_camara->setPixmap(QPixmap::fromImage(imagen).scaled(
        ui->label_camara->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
}




