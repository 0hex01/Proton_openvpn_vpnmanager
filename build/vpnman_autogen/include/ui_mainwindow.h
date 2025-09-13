/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.4.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout;
    QHBoxLayout *hboxLayout;
    QComboBox *protocolCombo;
    QPushButton *connectButton;
    QPushButton *disconnectButton;
    QPushButton *fastestButton;
    QListWidget *serverList;
    QTextEdit *outputText;
    QHBoxLayout *hboxLayout1;
    QCheckBox *autoSwitchCheck;
    QPushButton *clearCredsButton;
    QSpacerItem *horizontalSpacer;
    QLabel *statusLabel;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(800, 600);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        verticalLayout = new QVBoxLayout(centralwidget);
        verticalLayout->setObjectName("verticalLayout");
        hboxLayout = new QHBoxLayout();
        hboxLayout->setObjectName("hboxLayout");
        protocolCombo = new QComboBox(centralwidget);
        protocolCombo->addItem(QString());
        protocolCombo->addItem(QString());
        protocolCombo->addItem(QString());
        protocolCombo->addItem(QString());
        protocolCombo->setObjectName("protocolCombo");

        hboxLayout->addWidget(protocolCombo);

        connectButton = new QPushButton(centralwidget);
        connectButton->setObjectName("connectButton");

        hboxLayout->addWidget(connectButton);

        disconnectButton = new QPushButton(centralwidget);
        disconnectButton->setObjectName("disconnectButton");
        disconnectButton->setEnabled(false);

        hboxLayout->addWidget(disconnectButton);

        fastestButton = new QPushButton(centralwidget);
        fastestButton->setObjectName("fastestButton");

        hboxLayout->addWidget(fastestButton);


        verticalLayout->addLayout(hboxLayout);

        serverList = new QListWidget(centralwidget);
        serverList->setObjectName("serverList");

        verticalLayout->addWidget(serverList);

        outputText = new QTextEdit(centralwidget);
        outputText->setObjectName("outputText");
        outputText->setReadOnly(true);

        verticalLayout->addWidget(outputText);

        hboxLayout1 = new QHBoxLayout();
        hboxLayout1->setObjectName("hboxLayout1");
        autoSwitchCheck = new QCheckBox(centralwidget);
        autoSwitchCheck->setObjectName("autoSwitchCheck");

        hboxLayout1->addWidget(autoSwitchCheck);

        clearCredsButton = new QPushButton(centralwidget);
        clearCredsButton->setObjectName("clearCredsButton");

        hboxLayout1->addWidget(clearCredsButton);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        hboxLayout1->addItem(horizontalSpacer);

        statusLabel = new QLabel(centralwidget);
        statusLabel->setObjectName("statusLabel");

        hboxLayout1->addWidget(statusLabel);


        verticalLayout->addLayout(hboxLayout1);

        MainWindow->setCentralWidget(centralwidget);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);
        QObject::connect(connectButton, SIGNAL(clicked()), MainWindow, SLOT(on_connectButton_clicked()));
        QObject::connect(disconnectButton, SIGNAL(clicked()), MainWindow, SLOT(on_disconnectButton_clicked()));
        QObject::connect(fastestButton, SIGNAL(clicked()), MainWindow, SLOT(on_fastestButton_clicked()));
        QObject::connect(clearCredsButton, SIGNAL(clicked()), MainWindow, SLOT(on_clearCredsButton_clicked()));
        QObject::connect(autoSwitchCheck, SIGNAL(toggled(bool)), MainWindow, SLOT(on_autoSwitchCheck_toggled(bool)));
        QObject::connect(serverList, SIGNAL(itemClicked(QListWidgetItem*)), MainWindow, SLOT(on_serverList_itemClicked(QListWidgetItem*)));

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "VPN Manager", nullptr));
        protocolCombo->setItemText(0, QCoreApplication::translate("MainWindow", "TCP", nullptr));
        protocolCombo->setItemText(1, QCoreApplication::translate("MainWindow", "UDP", nullptr));
        protocolCombo->setItemText(2, QCoreApplication::translate("MainWindow", "Secure TCP", nullptr));
        protocolCombo->setItemText(3, QCoreApplication::translate("MainWindow", "Secure UDP", nullptr));

        connectButton->setText(QCoreApplication::translate("MainWindow", "Connect", nullptr));
        disconnectButton->setText(QCoreApplication::translate("MainWindow", "Disconnect", nullptr));
        fastestButton->setText(QCoreApplication::translate("MainWindow", "Connect Fastest", nullptr));
        autoSwitchCheck->setText(QCoreApplication::translate("MainWindow", "Auto-switch servers (15-59 min)", nullptr));
        clearCredsButton->setText(QCoreApplication::translate("MainWindow", "Clear Credentials", nullptr));
        statusLabel->setText(QCoreApplication::translate("MainWindow", "Disconnected", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
