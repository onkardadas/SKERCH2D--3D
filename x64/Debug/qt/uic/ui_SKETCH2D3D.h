/********************************************************************************
** Form generated from reading UI file 'SKETCH2D3D.ui'
**
** Created by: Qt User Interface Compiler version 6.10.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_SKETCH2D3D_H
#define UI_SKETCH2D3D_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QToolBar>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_SKETCH2D3DClass
{
public:
    QMenuBar *menuBar;
    QToolBar *mainToolBar;
    QWidget *centralWidget;
    QStatusBar *statusBar;

    void setupUi(QMainWindow *SKETCH2D3DClass)
    {
        if (SKETCH2D3DClass->objectName().isEmpty())
            SKETCH2D3DClass->setObjectName("SKETCH2D3DClass");
        SKETCH2D3DClass->resize(600, 400);
        menuBar = new QMenuBar(SKETCH2D3DClass);
        menuBar->setObjectName("menuBar");
        SKETCH2D3DClass->setMenuBar(menuBar);
        mainToolBar = new QToolBar(SKETCH2D3DClass);
        mainToolBar->setObjectName("mainToolBar");
        SKETCH2D3DClass->addToolBar(mainToolBar);
        centralWidget = new QWidget(SKETCH2D3DClass);
        centralWidget->setObjectName("centralWidget");
        SKETCH2D3DClass->setCentralWidget(centralWidget);
        statusBar = new QStatusBar(SKETCH2D3DClass);
        statusBar->setObjectName("statusBar");
        SKETCH2D3DClass->setStatusBar(statusBar);

        retranslateUi(SKETCH2D3DClass);

        QMetaObject::connectSlotsByName(SKETCH2D3DClass);
    } // setupUi

    void retranslateUi(QMainWindow *SKETCH2D3DClass)
    {
        SKETCH2D3DClass->setWindowTitle(QCoreApplication::translate("SKETCH2D3DClass", "SKETCH2D3D", nullptr));
    } // retranslateUi

};

namespace Ui {
    class SKETCH2D3DClass: public Ui_SKETCH2D3DClass {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_SKETCH2D3D_H
