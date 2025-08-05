/****************************************************************************
** Meta object code from reading C++ file 'deliveriman.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.14.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../../../waimaidiandan/client/delivery/deliveriman.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'deliveriman.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.14.2. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_deliveriman_t {
    QByteArrayData data[11];
    char stringdata0[152];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_deliveriman_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_deliveriman_t qt_meta_stringdata_deliveriman = {
    {
QT_MOC_LITERAL(0, 0, 11), // "deliveriman"
QT_MOC_LITERAL(1, 12, 16), // "jump_deliveriman"
QT_MOC_LITERAL(2, 29, 0), // ""
QT_MOC_LITERAL(3, 30, 17), // "get_order_clicked"
QT_MOC_LITERAL(4, 48, 20), // "choose_order_clicked"
QT_MOC_LITERAL(5, 69, 20), // "finish_order_clicked"
QT_MOC_LITERAL(6, 90, 10), // "setcontent"
QT_MOC_LITERAL(7, 101, 4), // "text"
QT_MOC_LITERAL(8, 106, 12), // "connect_slot"
QT_MOC_LITERAL(9, 119, 17), // "disconnected_slot"
QT_MOC_LITERAL(10, 137, 14) // "readyRead_slot"

    },
    "deliveriman\0jump_deliveriman\0\0"
    "get_order_clicked\0choose_order_clicked\0"
    "finish_order_clicked\0setcontent\0text\0"
    "connect_slot\0disconnected_slot\0"
    "readyRead_slot"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_deliveriman[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       8,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags
       1,    0,   54,    2, 0x0a /* Public */,
       3,    0,   55,    2, 0x0a /* Public */,
       4,    0,   56,    2, 0x0a /* Public */,
       5,    0,   57,    2, 0x0a /* Public */,
       6,    1,   58,    2, 0x0a /* Public */,
       8,    0,   61,    2, 0x0a /* Public */,
       9,    0,   62,    2, 0x0a /* Public */,
      10,    0,   63,    2, 0x0a /* Public */,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString,    7,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

void deliveriman::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<deliveriman *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->jump_deliveriman(); break;
        case 1: _t->get_order_clicked(); break;
        case 2: _t->choose_order_clicked(); break;
        case 3: _t->finish_order_clicked(); break;
        case 4: _t->setcontent((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 5: _t->connect_slot(); break;
        case 6: _t->disconnected_slot(); break;
        case 7: _t->readyRead_slot(); break;
        default: ;
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject deliveriman::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_meta_stringdata_deliveriman.data,
    qt_meta_data_deliveriman,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *deliveriman::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *deliveriman::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_deliveriman.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int deliveriman::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 8)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 8;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 8)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 8;
    }
    return _id;
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
