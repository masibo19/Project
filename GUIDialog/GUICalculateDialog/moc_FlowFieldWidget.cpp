/****************************************************************************
** Meta object code from reading C++ file 'FlowFieldWidget.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.14.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "FlowFieldWidget.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'FlowFieldWidget.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.14.2. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_GUI__FlowFieldWidget_t {
    QByteArrayData data[10];
    char stringdata0[260];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_GUI__FlowFieldWidget_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_GUI__FlowFieldWidget_t qt_meta_stringdata_GUI__FlowFieldWidget = {
    {
QT_MOC_LITERAL(0, 0, 20), // "GUI::FlowFieldWidget"
QT_MOC_LITERAL(1, 21, 30), // "on_pushButton_AutoSize_clicked"
QT_MOC_LITERAL(2, 52, 0), // ""
QT_MOC_LITERAL(3, 53, 31), // "on_pushButton_BasePoint_clicked"
QT_MOC_LITERAL(4, 85, 32), // "on_pushButton_Dimensions_clicked"
QT_MOC_LITERAL(5, 118, 28), // "on_pushButton_Cancel_clicked"
QT_MOC_LITERAL(6, 147, 28), // "on_pushButton_Create_clicked"
QT_MOC_LITERAL(7, 176, 36), // "on_comboBox_Type_currentIndex..."
QT_MOC_LITERAL(8, 213, 5), // "index"
QT_MOC_LITERAL(9, 219, 40) // "on_comboBox_Geometry_currentI..."

    },
    "GUI::FlowFieldWidget\0"
    "on_pushButton_AutoSize_clicked\0\0"
    "on_pushButton_BasePoint_clicked\0"
    "on_pushButton_Dimensions_clicked\0"
    "on_pushButton_Cancel_clicked\0"
    "on_pushButton_Create_clicked\0"
    "on_comboBox_Type_currentIndexChanged\0"
    "index\0on_comboBox_Geometry_currentIndexChanged"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_GUI__FlowFieldWidget[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       7,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags
       1,    0,   49,    2, 0x08 /* Private */,
       3,    0,   50,    2, 0x08 /* Private */,
       4,    0,   51,    2, 0x08 /* Private */,
       5,    0,   52,    2, 0x08 /* Private */,
       6,    0,   53,    2, 0x08 /* Private */,
       7,    1,   54,    2, 0x08 /* Private */,
       9,    1,   57,    2, 0x08 /* Private */,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,    8,
    QMetaType::Void, QMetaType::Int,    8,

       0        // eod
};

void GUI::FlowFieldWidget::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<FlowFieldWidget *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->on_pushButton_AutoSize_clicked(); break;
        case 1: _t->on_pushButton_BasePoint_clicked(); break;
        case 2: _t->on_pushButton_Dimensions_clicked(); break;
        case 3: _t->on_pushButton_Cancel_clicked(); break;
        case 4: _t->on_pushButton_Create_clicked(); break;
        case 5: _t->on_comboBox_Type_currentIndexChanged((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 6: _t->on_comboBox_Geometry_currentIndexChanged((*reinterpret_cast< int(*)>(_a[1]))); break;
        default: ;
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject GUI::FlowFieldWidget::staticMetaObject = { {
    QMetaObject::SuperData::link<GUICalculateWidgetBase::staticMetaObject>(),
    qt_meta_stringdata_GUI__FlowFieldWidget.data,
    qt_meta_data_GUI__FlowFieldWidget,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *GUI::FlowFieldWidget::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *GUI::FlowFieldWidget::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_GUI__FlowFieldWidget.stringdata0))
        return static_cast<void*>(this);
    return GUICalculateWidgetBase::qt_metacast(_clname);
}

int GUI::FlowFieldWidget::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = GUICalculateWidgetBase::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 7)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 7;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 7)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 7;
    }
    return _id;
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
