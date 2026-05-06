/********************************************************************************
** Form generated from reading UI file 'BoundarySetWidget.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_BOUNDARYSETWIDGET_H
#define UI_BOUNDARYSETWIDGET_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDoubleSpinBox>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QRadioButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_BoundarySetWidget
{
public:
    QVBoxLayout *verticalLayout;
    QGroupBox *groupBox_Entity;
    QVBoxLayout *verticalLayout_Entity;
    QHBoxLayout *horizontalLayout_Entity;
    QLabel *label_Geometry;
    QComboBox *comboBox_Geometry;
    QWidget *widget_EntityList;
    QHBoxLayout *horizontalLayout_Selected;
    QLabel *label_SelectedEntity;
    QHBoxLayout *horizontalLayout_Select;
    QCheckBox *checkBox_SelectAll;
    QCheckBox *checkBox_SelectVisible;
    QGroupBox *groupBox_MeshType;
    QVBoxLayout *verticalLayout_MeshType;
    QHBoxLayout *horizontalLayout_MeshType;
    QRadioButton *radioButton_Tetrahedron;
    QRadioButton *radioButton_Hexahedron;
    QHBoxLayout *horizontalLayout_Order;
    QLabel *label_Order;
    QComboBox *comboBox_Order;
    QGroupBox *groupBox_Parameters;
    QVBoxLayout *verticalLayout_Parameters;
    QHBoxLayout *horizontalLayout_Method;
    QLabel *label_Method;
    QComboBox *comboBox_Method;
    QHBoxLayout *horizontalLayout_SizeFactor;
    QLabel *label_SizeFactor;
    QDoubleSpinBox *doubleSpinBox_SizeFactor;
    QHBoxLayout *horizontalLayout_MinSize;
    QLabel *label_MinSize;
    QDoubleSpinBox *doubleSpinBox_MinSize;
    QHBoxLayout *horizontalLayout_MaxSize;
    QLabel *label_MaxSize;
    QDoubleSpinBox *doubleSpinBox_MaxSize;
    QHBoxLayout *horizontalLayout_Options;
    QCheckBox *checkBox_GeometryCleanup;
    QCheckBox *checkBox_MeshConnectivity;
    QHBoxLayout *horizontalLayout_Buttons;
    QPushButton *pushButton_LocalDensity;
    QSpacerItem *horizontalSpacer;
    QPushButton *pushButton_OK;
    QPushButton *pushButton_Cancel;
    QSpacerItem *verticalSpacer;

    void setupUi(QWidget *BoundarySetWidget)
    {
        if (BoundarySetWidget->objectName().isEmpty())
            BoundarySetWidget->setObjectName(QString::fromUtf8("BoundarySetWidget"));
        BoundarySetWidget->resize(310, 502);
        verticalLayout = new QVBoxLayout(BoundarySetWidget);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        groupBox_Entity = new QGroupBox(BoundarySetWidget);
        groupBox_Entity->setObjectName(QString::fromUtf8("groupBox_Entity"));
        verticalLayout_Entity = new QVBoxLayout(groupBox_Entity);
        verticalLayout_Entity->setObjectName(QString::fromUtf8("verticalLayout_Entity"));
        horizontalLayout_Entity = new QHBoxLayout();
        horizontalLayout_Entity->setObjectName(QString::fromUtf8("horizontalLayout_Entity"));
        label_Geometry = new QLabel(groupBox_Entity);
        label_Geometry->setObjectName(QString::fromUtf8("label_Geometry"));

        horizontalLayout_Entity->addWidget(label_Geometry);

        comboBox_Geometry = new QComboBox(groupBox_Entity);
        comboBox_Geometry->setObjectName(QString::fromUtf8("comboBox_Geometry"));
        comboBox_Geometry->setMinimumSize(QSize(150, 0));

        horizontalLayout_Entity->addWidget(comboBox_Geometry);


        verticalLayout_Entity->addLayout(horizontalLayout_Entity);

        widget_EntityList = new QWidget(groupBox_Entity);
        widget_EntityList->setObjectName(QString::fromUtf8("widget_EntityList"));
        horizontalLayout_Selected = new QHBoxLayout(widget_EntityList);
        horizontalLayout_Selected->setObjectName(QString::fromUtf8("horizontalLayout_Selected"));
        label_SelectedEntity = new QLabel(widget_EntityList);
        label_SelectedEntity->setObjectName(QString::fromUtf8("label_SelectedEntity"));

        horizontalLayout_Selected->addWidget(label_SelectedEntity);


        verticalLayout_Entity->addWidget(widget_EntityList);

        horizontalLayout_Select = new QHBoxLayout();
        horizontalLayout_Select->setObjectName(QString::fromUtf8("horizontalLayout_Select"));
        checkBox_SelectAll = new QCheckBox(groupBox_Entity);
        checkBox_SelectAll->setObjectName(QString::fromUtf8("checkBox_SelectAll"));

        horizontalLayout_Select->addWidget(checkBox_SelectAll);

        checkBox_SelectVisible = new QCheckBox(groupBox_Entity);
        checkBox_SelectVisible->setObjectName(QString::fromUtf8("checkBox_SelectVisible"));

        horizontalLayout_Select->addWidget(checkBox_SelectVisible);


        verticalLayout_Entity->addLayout(horizontalLayout_Select);


        verticalLayout->addWidget(groupBox_Entity);

        groupBox_MeshType = new QGroupBox(BoundarySetWidget);
        groupBox_MeshType->setObjectName(QString::fromUtf8("groupBox_MeshType"));
        verticalLayout_MeshType = new QVBoxLayout(groupBox_MeshType);
        verticalLayout_MeshType->setObjectName(QString::fromUtf8("verticalLayout_MeshType"));
        horizontalLayout_MeshType = new QHBoxLayout();
        horizontalLayout_MeshType->setObjectName(QString::fromUtf8("horizontalLayout_MeshType"));
        radioButton_Tetrahedron = new QRadioButton(groupBox_MeshType);
        radioButton_Tetrahedron->setObjectName(QString::fromUtf8("radioButton_Tetrahedron"));
        radioButton_Tetrahedron->setChecked(true);

        horizontalLayout_MeshType->addWidget(radioButton_Tetrahedron);

        radioButton_Hexahedron = new QRadioButton(groupBox_MeshType);
        radioButton_Hexahedron->setObjectName(QString::fromUtf8("radioButton_Hexahedron"));

        horizontalLayout_MeshType->addWidget(radioButton_Hexahedron);


        verticalLayout_MeshType->addLayout(horizontalLayout_MeshType);

        horizontalLayout_Order = new QHBoxLayout();
        horizontalLayout_Order->setObjectName(QString::fromUtf8("horizontalLayout_Order"));
        label_Order = new QLabel(groupBox_MeshType);
        label_Order->setObjectName(QString::fromUtf8("label_Order"));

        horizontalLayout_Order->addWidget(label_Order);

        comboBox_Order = new QComboBox(groupBox_MeshType);
        comboBox_Order->addItem(QString());
        comboBox_Order->addItem(QString());
        comboBox_Order->setObjectName(QString::fromUtf8("comboBox_Order"));

        horizontalLayout_Order->addWidget(comboBox_Order);


        verticalLayout_MeshType->addLayout(horizontalLayout_Order);


        verticalLayout->addWidget(groupBox_MeshType);

        groupBox_Parameters = new QGroupBox(BoundarySetWidget);
        groupBox_Parameters->setObjectName(QString::fromUtf8("groupBox_Parameters"));
        verticalLayout_Parameters = new QVBoxLayout(groupBox_Parameters);
        verticalLayout_Parameters->setObjectName(QString::fromUtf8("verticalLayout_Parameters"));
        horizontalLayout_Method = new QHBoxLayout();
        horizontalLayout_Method->setObjectName(QString::fromUtf8("horizontalLayout_Method"));
        label_Method = new QLabel(groupBox_Parameters);
        label_Method->setObjectName(QString::fromUtf8("label_Method"));

        horizontalLayout_Method->addWidget(label_Method);

        comboBox_Method = new QComboBox(groupBox_Parameters);
        comboBox_Method->addItem(QString());
        comboBox_Method->setObjectName(QString::fromUtf8("comboBox_Method"));

        horizontalLayout_Method->addWidget(comboBox_Method);


        verticalLayout_Parameters->addLayout(horizontalLayout_Method);

        horizontalLayout_SizeFactor = new QHBoxLayout();
        horizontalLayout_SizeFactor->setObjectName(QString::fromUtf8("horizontalLayout_SizeFactor"));
        label_SizeFactor = new QLabel(groupBox_Parameters);
        label_SizeFactor->setObjectName(QString::fromUtf8("label_SizeFactor"));

        horizontalLayout_SizeFactor->addWidget(label_SizeFactor);

        doubleSpinBox_SizeFactor = new QDoubleSpinBox(groupBox_Parameters);
        doubleSpinBox_SizeFactor->setObjectName(QString::fromUtf8("doubleSpinBox_SizeFactor"));
        doubleSpinBox_SizeFactor->setMinimum(0.100000000000000);
        doubleSpinBox_SizeFactor->setMaximum(10.000000000000000);
        doubleSpinBox_SizeFactor->setValue(1.000000000000000);

        horizontalLayout_SizeFactor->addWidget(doubleSpinBox_SizeFactor);


        verticalLayout_Parameters->addLayout(horizontalLayout_SizeFactor);

        horizontalLayout_MinSize = new QHBoxLayout();
        horizontalLayout_MinSize->setObjectName(QString::fromUtf8("horizontalLayout_MinSize"));
        label_MinSize = new QLabel(groupBox_Parameters);
        label_MinSize->setObjectName(QString::fromUtf8("label_MinSize"));

        horizontalLayout_MinSize->addWidget(label_MinSize);

        doubleSpinBox_MinSize = new QDoubleSpinBox(groupBox_Parameters);
        doubleSpinBox_MinSize->setObjectName(QString::fromUtf8("doubleSpinBox_MinSize"));
        doubleSpinBox_MinSize->setMinimum(0.000000000000000);
        doubleSpinBox_MinSize->setMaximum(500.000000000000000);
        doubleSpinBox_MinSize->setValue(0.000000000000000);

        horizontalLayout_MinSize->addWidget(doubleSpinBox_MinSize);


        verticalLayout_Parameters->addLayout(horizontalLayout_MinSize);

        horizontalLayout_MaxSize = new QHBoxLayout();
        horizontalLayout_MaxSize->setObjectName(QString::fromUtf8("horizontalLayout_MaxSize"));
        label_MaxSize = new QLabel(groupBox_Parameters);
        label_MaxSize->setObjectName(QString::fromUtf8("label_MaxSize"));

        horizontalLayout_MaxSize->addWidget(label_MaxSize);

        doubleSpinBox_MaxSize = new QDoubleSpinBox(groupBox_Parameters);
        doubleSpinBox_MaxSize->setObjectName(QString::fromUtf8("doubleSpinBox_MaxSize"));
        doubleSpinBox_MaxSize->setMinimum(0.000000000000000);
        doubleSpinBox_MaxSize->setMaximum(5000.000000000000000);
        doubleSpinBox_MaxSize->setValue(100.000000000000000);

        horizontalLayout_MaxSize->addWidget(doubleSpinBox_MaxSize);


        verticalLayout_Parameters->addLayout(horizontalLayout_MaxSize);


        verticalLayout->addWidget(groupBox_Parameters);

        horizontalLayout_Options = new QHBoxLayout();
        horizontalLayout_Options->setObjectName(QString::fromUtf8("horizontalLayout_Options"));
        checkBox_GeometryCleanup = new QCheckBox(BoundarySetWidget);
        checkBox_GeometryCleanup->setObjectName(QString::fromUtf8("checkBox_GeometryCleanup"));
        checkBox_GeometryCleanup->setChecked(true);

        horizontalLayout_Options->addWidget(checkBox_GeometryCleanup);

        checkBox_MeshConnectivity = new QCheckBox(BoundarySetWidget);
        checkBox_MeshConnectivity->setObjectName(QString::fromUtf8("checkBox_MeshConnectivity"));

        horizontalLayout_Options->addWidget(checkBox_MeshConnectivity);


        verticalLayout->addLayout(horizontalLayout_Options);

        horizontalLayout_Buttons = new QHBoxLayout();
        horizontalLayout_Buttons->setObjectName(QString::fromUtf8("horizontalLayout_Buttons"));
        pushButton_LocalDensity = new QPushButton(BoundarySetWidget);
        pushButton_LocalDensity->setObjectName(QString::fromUtf8("pushButton_LocalDensity"));
        pushButton_LocalDensity->setAutoRepeatDelay(297);

        horizontalLayout_Buttons->addWidget(pushButton_LocalDensity);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_Buttons->addItem(horizontalSpacer);

        pushButton_OK = new QPushButton(BoundarySetWidget);
        pushButton_OK->setObjectName(QString::fromUtf8("pushButton_OK"));

        horizontalLayout_Buttons->addWidget(pushButton_OK);

        pushButton_Cancel = new QPushButton(BoundarySetWidget);
        pushButton_Cancel->setObjectName(QString::fromUtf8("pushButton_Cancel"));

        horizontalLayout_Buttons->addWidget(pushButton_Cancel);


        verticalLayout->addLayout(horizontalLayout_Buttons);

        verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout->addItem(verticalSpacer);


        retranslateUi(BoundarySetWidget);

        QMetaObject::connectSlotsByName(BoundarySetWidget);
    } // setupUi

    void retranslateUi(QWidget *BoundarySetWidget)
    {
        BoundarySetWidget->setWindowTitle(QCoreApplication::translate("BoundarySetWidget", "Boundary Set", nullptr));
        groupBox_Entity->setTitle(QCoreApplication::translate("BoundarySetWidget", "\345\207\240\344\275\225\344\275\223", nullptr));
        label_Geometry->setText(QCoreApplication::translate("BoundarySetWidget", "\345\207\240\344\275\225\344\275\223\357\274\232", nullptr));
        label_SelectedEntity->setText(QCoreApplication::translate("BoundarySetWidget", "\345\267\262\351\200\211\345\207\240\344\275\225\344\275\223(0)", nullptr));
        checkBox_SelectAll->setText(QCoreApplication::translate("BoundarySetWidget", "\345\205\250\351\200\211", nullptr));
        checkBox_SelectVisible->setText(QCoreApplication::translate("BoundarySetWidget", "\351\200\211\346\213\251\345\217\257\350\247\201\351\241\271", nullptr));
        groupBox_MeshType->setTitle(QCoreApplication::translate("BoundarySetWidget", "\347\275\221\346\240\274\347\261\273\345\236\213", nullptr));
        radioButton_Tetrahedron->setText(QCoreApplication::translate("BoundarySetWidget", "\345\233\233\351\235\242\344\275\223", nullptr));
        radioButton_Hexahedron->setText(QCoreApplication::translate("BoundarySetWidget", "\345\205\255\351\235\242\344\275\223", nullptr));
        label_Order->setText(QCoreApplication::translate("BoundarySetWidget", "\351\230\266\346\254\241\357\274\232", nullptr));
        comboBox_Order->setItemText(0, QCoreApplication::translate("BoundarySetWidget", "\344\270\200\351\230\266", nullptr));
        comboBox_Order->setItemText(1, QCoreApplication::translate("BoundarySetWidget", "\344\272\214\351\230\266", nullptr));

        groupBox_Parameters->setTitle(QCoreApplication::translate("BoundarySetWidget", "\345\217\202\346\225\260", nullptr));
        label_Method->setText(QCoreApplication::translate("BoundarySetWidget", "\346\226\271\346\263\225\357\274\232", nullptr));
        comboBox_Method->setItemText(0, QCoreApplication::translate("BoundarySetWidget", "Delaunay", nullptr));

        label_SizeFactor->setText(QCoreApplication::translate("BoundarySetWidget", "\345\260\272\345\257\270\345\233\240\345\255\220\357\274\232", nullptr));
        label_MinSize->setText(QCoreApplication::translate("BoundarySetWidget", "\346\234\200\345\260\217\345\215\225\345\205\203\345\260\272\345\257\270\357\274\232", nullptr));
        label_MaxSize->setText(QCoreApplication::translate("BoundarySetWidget", "\346\234\200\345\244\247\345\215\225\345\205\203\345\260\272\345\257\270\357\274\232", nullptr));
        checkBox_GeometryCleanup->setText(QCoreApplication::translate("BoundarySetWidget", "\345\207\240\344\275\225\346\270\205\347\220\206", nullptr));
        checkBox_MeshConnectivity->setText(QCoreApplication::translate("BoundarySetWidget", "\347\275\221\346\240\274\350\277\236\350\264\257", nullptr));
        pushButton_LocalDensity->setText(QCoreApplication::translate("BoundarySetWidget", "\345\261\200\351\203\250\345\257\206\345\272\246", nullptr));
        pushButton_OK->setText(QCoreApplication::translate("BoundarySetWidget", "OK", nullptr));
        pushButton_Cancel->setText(QCoreApplication::translate("BoundarySetWidget", "Cancel", nullptr));
    } // retranslateUi

};

namespace Ui {
    class BoundarySetWidget: public Ui_BoundarySetWidget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_BOUNDARYSETWIDGET_H
