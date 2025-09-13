#include "mainwindow.h"
#include <QApplication>
#include <QStyleFactory>
#include <QFile>
#include <QSettings>

void setDarkTheme(QApplication &app) {
    app.setStyle(QStyleFactory::create("Fusion"));
    
    QPalette darkPalette;
    darkPalette.setColor(QPalette::Window, QColor(53, 53, 53));
    darkPalette.setColor(QPalette::WindowText, Qt::white);
    darkPalette.setColor(QPalette::Base, QColor(35, 35, 35));
    darkPalette.setColor(QPalette::AlternateBase, QColor(53, 53, 53));
    darkPalette.setColor(QPalette::ToolTipBase, Qt::white);
    darkPalette.setColor(QPalette::ToolTipText, Qt::white);
    darkPalette.setColor(QPalette::Text, Qt::white);
    darkPalette.setColor(QPalette::Button, QColor(53, 53, 53));
    darkPalette.setColor(QPalette::ButtonText, Qt::white);
    darkPalette.setColor(QPalette::BrightText, Qt::red);
    darkPalette.setColor(QPalette::Link, QColor(42, 130, 218));
    darkPalette.setColor(QPalette::Highlight, QColor(42, 130, 218));
    darkPalette.setColor(QPalette::HighlightedText, Qt::black);
    
    app.setPalette(darkPalette);
    
    // Set style sheet
    app.setStyleSheet(
        "QToolTip { color: #ffffff; background-color: #2a82da; border: 1px solid white; }"
        "QPushButton { background-color: #2a82da; color: white; border: none; padding: 5px 10px; border-radius: 3px; }"
        "QPushButton:hover { background-color: #3a92ea; }"
        "QPushButton:disabled { background-color: #505050; }"
        "QLineEdit, QComboBox { background-color: #353535; color: white; border: 1px solid #555; padding: 3px; }"
        "QTextEdit { background-color: #353535; color: white; border: 1px solid #555; }"
        "QCheckBox { color: white; }"
        "QGroupBox { border: 1px solid #555; border-radius: 3px; margin-top: 1em; }"
        "QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 0 3px 0 3px; }"
    );
}

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    
    // Set application info
    QCoreApplication::setOrganizationName("VPNMan");
    QCoreApplication::setApplicationName("VPN Manager");
    QCoreApplication::setApplicationVersion("1.0.0");
    
    // Set dark theme
    setDarkTheme(app);
    
    // Create and show main window
    MainWindow w;
    w.show();
    
    return app.exec();
}
