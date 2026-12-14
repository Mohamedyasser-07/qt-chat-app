#include "widget.h"
#include "ui_widget.h"

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);

    tcpSocket = new QTcpSocket(this);

    // signals and slots
    connect(tcpSocket, &QTcpSocket::connected, this, &Widget::onConnected);
    connect(tcpSocket, &QTcpSocket::readyRead, this, &Widget::onReadyRead);
    connect(tcpSocket, &QTcpSocket::disconnected, this, &Widget::onDisconnected);

    ui->statusLabel->setText("Connecting to Orange Pi...");

    // try to connect to orange pi
    QString ipAddress = "192.168.10.237";
    tcpSocket->connectToHost(ipAddress, 8080);

    // send message to orange pi
    connect(ui->sendButton, &QPushButton::clicked, this, &Widget::onSendButtonClicked);
    ui->messageInput->setFocus();
}

Widget::~Widget()
{
    delete ui;
}

// when connected
void Widget::onConnected()
{
    ui->statusLabel->setText("Connected to Orange Pi successfully!");
}

// when message recieved
void Widget::onReadyRead()
{
    QByteArray data = tcpSocket->readAll();
    ui->messageTextEdit->append("Received from Board: " + QString(data));
}

// when disconnected
void Widget::onDisconnected()
{
    ui->statusLabel->setText("Disconnected from Orange Pi.");
}

void Widget::onSendButtonClicked()
{
    QString message = ui->messageInput->text();

    // when message is not empty -> send to orange pi
    if (!message.isEmpty() && tcpSocket->state() == QAbstractSocket::ConnectedState) {
        tcpSocket->write(message.toUtf8());

        // print laptop message in the chat box
        ui->messageTextEdit->append("Me (Laptop): " + message);
        ui->messageInput->clear();
    }
}