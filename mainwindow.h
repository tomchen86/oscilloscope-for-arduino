#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPainter>
#include "SerialClass.h"
#include <QTimer>
#include <QDebug>
#include <QTime>
#include "config.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow *ui;
    QTimer *timer;
    QTime time = QTime::currentTime();
    Serial *SP;
    Config  *config = new Config();
    char incomingData[256] = "";
    int t = 0;
    int y = 0;
    int startTime;
    bool initPaint = true;
    int dataPoint[600][2]= {0};
    bool readed[600] = {false};
    void paintEvent(QPaintEvent *event);
    void updateData(char incomingData[256] , Config *config, int &t, Serial *SP);
    void drawData(QPainter &painter, Config *config, int dataPoint[600][2]);
    void drawAxis(QPainter &painter, Config *config);

private slots:
    void update();

};
#endif // MAINWINDOW_H
