/********************************************************************************
** Form generated from reading UI file 'ReVox.ui'
**
** Created by: Qt User Interface Compiler version 6.9.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_REVOX_H
#define UI_REVOX_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QToolBar>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_ReVoxClass
{
public:
    QMenuBar *menuBar;
    QToolBar *mainToolBar;
    QWidget *centralWidget;
    QStatusBar *statusBar;

    void setupUi(QMainWindow *ReVoxClass)
    {
        if (ReVoxClass->objectName().isEmpty())
            ReVoxClass->setObjectName("ReVoxClass");
        ReVoxClass->resize(600, 400);
        menuBar = new QMenuBar(ReVoxClass);
        menuBar->setObjectName("menuBar");
        ReVoxClass->setMenuBar(menuBar);
        mainToolBar = new QToolBar(ReVoxClass);
        mainToolBar->setObjectName("mainToolBar");
        ReVoxClass->addToolBar(mainToolBar);
        centralWidget = new QWidget(ReVoxClass);
        centralWidget->setObjectName("centralWidget");
        ReVoxClass->setCentralWidget(centralWidget);
        statusBar = new QStatusBar(ReVoxClass);
        statusBar->setObjectName("statusBar");
        ReVoxClass->setStatusBar(statusBar);

        retranslateUi(ReVoxClass);

        QMetaObject::connectSlotsByName(ReVoxClass);
    } // setupUi

    void retranslateUi(QMainWindow *ReVoxClass)
    {
        ReVoxClass->setWindowTitle(QCoreApplication::translate("ReVoxClass", "ReVox", nullptr));
    } // retranslateUi

};

namespace Ui {
    class ReVoxClass: public Ui_ReVoxClass {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_REVOX_H
