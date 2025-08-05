/********************************************************************************
** Form generated from reading UI file 'deliveriman.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_DELIVERIMAN_H
#define UI_DELIVERIMAN_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_deliveriman
{
public:

    void setupUi(QWidget *deliveriman)
    {
        if (deliveriman->objectName().isEmpty())
            deliveriman->setObjectName(QString::fromUtf8("deliveriman"));
        deliveriman->resize(400, 300);

        retranslateUi(deliveriman);

        QMetaObject::connectSlotsByName(deliveriman);
    } // setupUi

    void retranslateUi(QWidget *deliveriman)
    {
        deliveriman->setWindowTitle(QCoreApplication::translate("deliveriman", "Form", nullptr));
    } // retranslateUi

};

namespace Ui {
    class deliveriman: public Ui_deliveriman {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_DELIVERIMAN_H
