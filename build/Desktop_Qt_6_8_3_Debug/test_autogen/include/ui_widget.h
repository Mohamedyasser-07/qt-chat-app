/********************************************************************************
** Form generated from reading UI file 'widget.ui'
**
** Created by: Qt User Interface Compiler version 6.8.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_WIDGET_H
#define UI_WIDGET_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_Widget
{
public:
    QLabel *statusLabel;
    QTextEdit *messageTextEdit;
    QPushButton *sendButton;
    QLineEdit *messageInput;

    void setupUi(QWidget *Widget)
    {
        if (Widget->objectName().isEmpty())
            Widget->setObjectName("Widget");
        Widget->resize(800, 600);
        statusLabel = new QLabel(Widget);
        statusLabel->setObjectName("statusLabel");
        statusLabel->setGeometry(QRect(210, 40, 311, 61));
        QFont font;
        font.setFamilies({QString::fromUtf8("Noto Sans Caucasian Albanian")});
        statusLabel->setFont(font);
        statusLabel->setLayoutDirection(Qt::LayoutDirection::LeftToRight);
        statusLabel->setAlignment(Qt::AlignmentFlag::AlignCenter);
        messageTextEdit = new QTextEdit(Widget);
        messageTextEdit->setObjectName("messageTextEdit");
        messageTextEdit->setGeometry(QRect(150, 110, 461, 151));
        sendButton = new QPushButton(Widget);
        sendButton->setObjectName("sendButton");
        sendButton->setGeometry(QRect(290, 440, 151, 61));
        messageInput = new QLineEdit(Widget);
        messageInput->setObjectName("messageInput");
        messageInput->setGeometry(QRect(110, 300, 541, 81));

        retranslateUi(Widget);

        QMetaObject::connectSlotsByName(Widget);
    } // setupUi

    void retranslateUi(QWidget *Widget)
    {
        Widget->setWindowTitle(QCoreApplication::translate("Widget", "Widget", nullptr));
        statusLabel->setText(QCoreApplication::translate("Widget", "Server is Listening... ", nullptr));
        sendButton->setText(QCoreApplication::translate("Widget", "Send", nullptr));
    } // retranslateUi

};

namespace Ui {
    class Widget: public Ui_Widget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_WIDGET_H
