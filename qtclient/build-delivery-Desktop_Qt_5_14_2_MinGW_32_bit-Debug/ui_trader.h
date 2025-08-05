/********************************************************************************
** Form generated from reading UI file 'trader.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_TRADER_H
#define UI_TRADER_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_trader
{
public:

    void setupUi(QWidget *trader)
    {
        if (trader->objectName().isEmpty())
            trader->setObjectName(QString::fromUtf8("trader"));
        trader->resize(400, 300);

        retranslateUi(trader);

        QMetaObject::connectSlotsByName(trader);
    } // setupUi

    void retranslateUi(QWidget *trader)
    {
        trader->setWindowTitle(QCoreApplication::translate("trader", "Form", nullptr));
    } // retranslateUi

};

namespace Ui {
    class trader: public Ui_trader {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_TRADER_H
