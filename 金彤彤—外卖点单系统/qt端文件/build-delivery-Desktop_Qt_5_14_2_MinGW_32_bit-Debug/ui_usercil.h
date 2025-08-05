/********************************************************************************
** Form generated from reading UI file 'usercil.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_USERCIL_H
#define UI_USERCIL_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_usercil
{
public:

    void setupUi(QWidget *usercil)
    {
        if (usercil->objectName().isEmpty())
            usercil->setObjectName(QString::fromUtf8("usercil"));
        usercil->resize(400, 300);

        retranslateUi(usercil);

        QMetaObject::connectSlotsByName(usercil);
    } // setupUi

    void retranslateUi(QWidget *usercil)
    {
        usercil->setWindowTitle(QCoreApplication::translate("usercil", "Form", nullptr));
    } // retranslateUi

};

namespace Ui {
    class usercil: public Ui_usercil {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_USERCIL_H
