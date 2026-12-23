#include "mainwindow.h"
#include "./ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent):
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    qDebug() << "Welcome to the serial test app!\n\n";
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::drawData(QPainter &painter, Config *config, int dataPoint[600][2]) {
    int offset = t - 600;

    if(offset < 0) {
        offset = 0;
    }
    //qDebug() << offset;
    for(int i = 0; i < 599; i++) {
        if(readed[i] == true && readed[i + 1] == true && (dataPoint[i][0] - dataPoint[i+1][0] < 2)) {
            painter.drawLine(config->getStartX() + dataPoint[i][0] - offset, config->getStartY() +  (1024 - dataPoint[i][1])  * config->getCanvasY() / 1024
                             , config->getStartX() + dataPoint[i+1][0] - offset, config->getStartY() + (1024 - dataPoint[i+1][1])  * config->getCanvasY() / 1024);
        }
    }
}

void MainWindow::drawAxis(QPainter &painter, Config *config) {

    //x axis
    painter.drawLine(config->getStartX(), config->getStartY() + config->getCanvasY(), config->getStartX() + config->getCanvasX()
                     , config->getStartY() + config->getCanvasY());
    painter.drawText(config->getStartX() + config->getLetterSpace() + config->getCanvasX(), config->getStartY() + config->getCanvasY(), "Time(s)");
    //y axis
    painter.drawLine(config->getStartX(), config->getStartY(), config->getStartX(), config->getStartY() + config->getCanvasY());
    painter.drawText(config->getStartX(), config->getStartY() - config->getLetterSpace(), "Voltage(mV)");

    for(int i = 0; i <= config->getInterval(); i++) {
        if(i % 2) {
            config->setScaleLength(5);
        }else {
            config->setScaleLength(15);
        }
        //x axis
        painter.drawLine(config->getStartX() + config->getCanvasX()/config->getInterval()*i, config->getStartY() + config->getCanvasY() - config->getScaleLength()
                         , config->getStartX() + config->getCanvasX()/config->getInterval()*i, config->getStartY() + config->getCanvasY()); //draw scale
        painter.drawText(config->getStartX() + config->getCanvasX()/config->getInterval()*i, config->getStartY() + config->getLetterSpace() + config->getCanvasY()
                         , QString::number(config->getScopeX()/config->getInterval()*i)); //scale number
        //y axis
        painter.drawLine(config->getStartX(), config->getStartY() + config->getCanvasY()/config->getInterval()*i, config->getStartX() + config->getScaleLength()
                         , config->getStartY() + config->getCanvasY()/config->getInterval()*i);
        painter.drawText(config->getStartX() - config->getLetterSpace() * 1.5, config->getStartY() + config->getCanvasY()/config->getInterval()*i
                         , QString::number(config->getScopeY() - config->getScopeY()/config->getInterval()*i));
    }
}

void MainWindow::updateData(char incomingData[256] , Config *config, int &t, Serial *SP) {
    t++;
    y = t % config->getCanvasX();

    //int tt = ((QTime::currentTime().msecsSinceStartOfDay() - startTime) / 1000) % config->getCanvasX();
    //qDebug() << y;
    int readResult = 0, dataLength = 255;
    readResult = SP->ReadData(incomingData,dataLength);

    for(int i=0; i < 256; i++) {
        if(incomingData[i]==':') {
            dataPoint[y][0] = t;
            dataPoint[y][1] = (incomingData[i+3] - 48) * 1000 + (incomingData[i+4] - 48) * 100
                    + (incomingData[i+5] - 48) * 10 + incomingData[i+6] - 48;
            readed[y] = true;
            break;
        }
    }
}
void MainWindow::update() {
    updateData(incomingData , config, t, SP);
    //qDebug() << "update";

    repaint();
}
void MainWindow::paintEvent(QPaintEvent *event) {
    QPainter painter(this);
    QPen linepen(Qt::SolidLine);
    painter.setRenderHint(QPainter::Antialiasing,true); //抗鋸齒

    //set the configeration of the plot
    config->setStartX(100);
    config->setStartY(100);
    config->setScopeX(20); //second
    config->setScopeY(5000);
    config->setCanvasX(600);
    config->setCanvasY(400);
    config->setLetterSpace(20);
    config->setInterval(10);
    config->setScaleLength(15);

    //draw axis below
    linepen.setWidth(2);
    linepen.setColor(Qt::black);
    painter.setPen(linepen);
    drawAxis(painter, config);

    //draw data below
    linepen.setColor(Qt::red);
    linepen.setCapStyle(Qt::RoundCap);
    linepen.setWidth(3);
    painter.setPen(linepen);
    //data[t][0] = (incomingData[2] - 48) * 100 + (incomingData[3] - 48) * 10 + incomingData[4] - 48;


    if(initPaint == true) {
        SP = new Serial("COM3");
        if (SP->IsConnected()) {
            qDebug() << "We're connected";
            timer = new QTimer(this);
            startTime = QTime::currentTime().msecsSinceStartOfDay();
            connect (timer, SIGNAL(timeout()), this, SLOT( update() ));
            timer->start(config->getScopeX() * 1000 / config->getCanvasX() ); // notice that this is not perfect timing.
            initPaint = false;
        }
    }else {
        if (SP->IsConnected()) {
            drawData(painter, config, dataPoint);
        }
    }
}







