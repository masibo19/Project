/********************************************************************************
** Form generated from reading UI file 'GmshSurfaceMeshWidget.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_GMSHSURFACEMESHWIDGET_H
#define UI_GMSHSURFACEMESHWIDGET_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDoubleSpinBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QRadioButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_GmshSurfaceMeshWidget
{
public:
    QVBoxLayout *verticalLayout;
    QGroupBox *groupBox_Surface;
    QVBoxLayout *verticalLayout_Surface;
    QWidget *widget_SurfaceList;
    QHBoxLayout *horizontalLayout_Surface;
    QLabel *label_SelectedSurface;
    QPushButton *pushButton_SelectSurface;
    QHBoxLayout *horizontalLayout_SelectOptions;
    QCheckBox *checkBox_SelectAll;
    QCheckBox *checkBox_SelectVisible;
    QGroupBox *groupBox_MeshType;
    QVBoxLayout *verticalLayout_MeshType;
    QHBoxLayout *horizontalLayout_MeshType;
    QRadioButton *radioButton_Triangle;
    QRadioButton *radioButton_Quad;
    QHBoxLayout *horizontalLayout_Order;
    QLabel *label_Order;
    QComboBox *comboBox_Order;
    QGroupBox *groupBox_Parameters;
    QGridLayout *gridLayout_Parameters;
    QLabel *label_Method;
    QComboBox *comboBox_Method;
    QLabel *label_SizeFactor;
    QDoubleSpinBox *doubleSpinBox_SizeFactor;
    QLabel *label_MinSize;
    QDoubleSpinBox *doubleSpinBox_MinSize;
    QLabel *label_MaxSize;
    QDoubleSpinBox *doubleSpinBox_MaxSize;
    QLabel *label_SmoothIterations;
    QSpinBox *spinBox_SmoothIterations;
    QHBoxLayout *horizontalLayout_Options;
    QCheckBox *checkBox_GeometryCleanup;
    QCheckBox *checkBox_MeshConnectivity;
    QHBoxLayout *horizontalLayout_Buttons;
    QPushButton *pushButton_LocalDensity;
    QSpacerItem *horizontalSpacer;
    QPushButton *pushButton_OK;
    QPushButton *pushButton_Cancel;

    void setupUi(QWidget *GmshSurfaceMeshWidget)
    {
        if (GmshSurfaceMeshWidget->objectName().isEmpty())
            GmshSurfaceMeshWidget->setObjectName(QString::fromUtf8("GmshSurfaceMeshWidget"));
        GmshSurfaceMeshWidget->resize(450, 500);
        verticalLayout = new QVBoxLayout(GmshSurfaceMeshWidget);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        groupBox_Surface = new QGroupBox(GmshSurfaceMeshWidget);
        groupBox_Surface->setObjectName(QString::fromUtf8("groupBox_Surface"));
        verticalLayout_Surface = new QVBoxLayout(groupBox_Surface);
        verticalLayout_Surface->setObjectName(QString::fromUtf8("verticalLayout_Surface"));
        widget_SurfaceList = new QWidget(groupBox_Surface);
        widget_SurfaceList->setObjectName(QString::fromUtf8("widget_SurfaceList"));
        horizontalLayout_Surface = new QHBoxLayout(widget_SurfaceList);
        horizontalLayout_Surface->setObjectName(QString::fromUtf8("horizontalLayout_Surface"));
        label_SelectedSurface = new QLabel(widget_SurfaceList);
        label_SelectedSurface->setObjectName(QString::fromUtf8("label_SelectedSurface"));

        horizontalLayout_Surface->addWidget(label_SelectedSurface);

        pushButton_SelectSurface = new QPushButton(widget_SurfaceList);
        pushButton_SelectSurface->setObjectName(QString::fromUtf8("pushButton_SelectSurface"));

        horizontalLayout_Surface->addWidget(pushButton_SelectSurface);


        verticalLayout_Surface->addWidget(widget_SurfaceList);

        horizontalLayout_SelectOptions = new QHBoxLayout();
        horizontalLayout_SelectOptions->setObjectName(QString::fromUtf8("horizontalLayout_SelectOptions"));
        checkBox_SelectAll = new QCheckBox(groupBox_Surface);
        checkBox_SelectAll->setObjectName(QString::fromUtf8("checkBox_SelectAll"));

        horizontalLayout_SelectOptions->addWidget(checkBox_SelectAll);

        checkBox_SelectVisible = new QCheckBox(groupBox_Surface);
        checkBox_SelectVisible->setObjectName(QString::fromUtf8("checkBox_SelectVisible"));

        horizontalLayout_SelectOptions->addWidget(checkBox_SelectVisible);


        verticalLayout_Surface->addLayout(horizontalLayout_SelectOptions);


        verticalLayout->addWidget(groupBox_Surface);

        groupBox_MeshType = new QGroupBox(GmshSurfaceMeshWidget);
        groupBox_MeshType->setObjectName(QString::fromUtf8("groupBox_MeshType"));
        verticalLayout_MeshType = new QVBoxLayout(groupBox_MeshType);
        verticalLayout_MeshType->setObjectName(QString::fromUtf8("verticalLayout_MeshType"));
        horizontalLayout_MeshType = new QHBoxLayout();
        horizontalLayout_MeshType->setObjectName(QString::fromUtf8("horizontalLayout_MeshType"));
        radioButton_Triangle = new QRadioButton(groupBox_MeshType);
        radioButton_Triangle->setObjectName(QString::fromUtf8("radioButton_Triangle"));
        radioButton_Triangle->setChecked(true);

        horizontalLayout_MeshType->addWidget(radioButton_Triangle);

        radioButton_Quad = new QRadioButton(groupBox_MeshType);
        radioButton_Quad->setObjectName(QString::fromUtf8("radioButton_Quad"));

        horizontalLayout_MeshType->addWidget(radioButton_Quad);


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

        groupBox_Parameters = new QGroupBox(GmshSurfaceMeshWidget);
        groupBox_Parameters->setObjectName(QString::fromUtf8("groupBox_Parameters"));
        gridLayout_Parameters = new QGridLayout(groupBox_Parameters);
        gridLayout_Parameters->setObjectName(QString::fromUtf8("gridLayout_Parameters"));
        label_Method = new QLabel(groupBox_Parameters);
        label_Method->setObjectName(QString::fromUtf8("label_Method"));

        gridLayout_Parameters->addWidget(label_Method, 0, 0, 1, 1);

        comboBox_Method = new QComboBox(groupBox_Parameters);
        comboBox_Method->addItem(QString());
        comboBox_Method->addItem(QString());
        comboBox_Method->addItem(QString());
        comboBox_Method->setObjectName(QString::fromUtf8("comboBox_Method"));

        gridLayout_Parameters->addWidget(comboBox_Method, 0, 1, 1, 1);

        label_SizeFactor = new QLabel(groupBox_Parameters);
        label_SizeFactor->setObjectName(QString::fromUtf8("label_SizeFactor"));

        gridLayout_Parameters->addWidget(label_SizeFactor, 1, 0, 1, 1);

        doubleSpinBox_SizeFactor = new QDoubleSpinBox(groupBox_Parameters);
        doubleSpinBox_SizeFactor->setObjectName(QString::fromUtf8("doubleSpinBox_SizeFactor"));
        doubleSpinBox_SizeFactor->setValue(1.000000000000000);

        gridLayout_Parameters->addWidget(doubleSpinBox_SizeFactor, 1, 1, 1, 1);

        label_MinSize = new QLabel(groupBox_Parameters);
        label_MinSize->setObjectName(QString::fromUtf8("label_MinSize"));

        gridLayout_Parameters->addWidget(label_MinSize, 2, 0, 1, 1);

        doubleSpinBox_MinSize = new QDoubleSpinBox(groupBox_Parameters);
        doubleSpinBox_MinSize->setObjectName(QString::fromUtf8("doubleSpinBox_MinSize"));
        doubleSpinBox_MinSize->setValue(0.000000000000000);

        gridLayout_Parameters->addWidget(doubleSpinBox_MinSize, 2, 1, 1, 1);

        label_MaxSize = new QLabel(groupBox_Parameters);
        label_MaxSize->setObjectName(QString::fromUtf8("label_MaxSize"));

        gridLayout_Parameters->addWidget(label_MaxSize, 3, 0, 1, 1);

        doubleSpinBox_MaxSize = new QDoubleSpinBox(groupBox_Parameters);
        doubleSpinBox_MaxSize->setObjectName(QString::fromUtf8("doubleSpinBox_MaxSize"));
        doubleSpinBox_MaxSize->setValue(100.000000000000000);

        gridLayout_Parameters->addWidget(doubleSpinBox_MaxSize, 3, 1, 1, 1);

        label_SmoothIterations = new QLabel(groupBox_Parameters);
        label_SmoothIterations->setObjectName(QString::fromUtf8("label_SmoothIterations"));

        gridLayout_Parameters->addWidget(label_SmoothIterations, 4, 0, 1, 1);

        spinBox_SmoothIterations = new QSpinBox(groupBox_Parameters);
        spinBox_SmoothIterations->setObjectName(QString::fromUtf8("spinBox_SmoothIterations"));
        spinBox_SmoothIterations->setValue(20);

        gridLayout_Parameters->addWidget(spinBox_SmoothIterations, 4, 1, 1, 1);


        verticalLayout->addWidget(groupBox_Parameters);

        horizontalLayout_Options = new QHBoxLayout();
        horizontalLayout_Options->setObjectName(QString::fromUtf8("horizontalLayout_Options"));
        checkBox_GeometryCleanup = new QCheckBox(GmshSurfaceMeshWidget);
        checkBox_GeometryCleanup->setObjectName(QString::fromUtf8("checkBox_GeometryCleanup"));
        checkBox_GeometryCleanup->setChecked(true);

        horizontalLayout_Options->addWidget(checkBox_GeometryCleanup);

        checkBox_MeshConnectivity = new QCheckBox(GmshSurfaceMeshWidget);
        checkBox_MeshConnectivity->setObjectName(QString::fromUtf8("checkBox_MeshConnectivity"));

        horizontalLayout_Options->addWidget(checkBox_MeshConnectivity);


        verticalLayout->addLayout(horizontalLayout_Options);

        horizontalLayout_Buttons = new QHBoxLayout();
        horizontalLayout_Buttons->setObjectName(QString::fromUtf8("horizontalLayout_Buttons"));
        pushButton_LocalDensity = new QPushButton(GmshSurfaceMeshWidget);
        pushButton_LocalDensity->setObjectName(QString::fromUtf8("pushButton_LocalDensity"));

        horizontalLayout_Buttons->addWidget(pushButton_LocalDensity);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_Buttons->addItem(horizontalSpacer);

        pushButton_OK = new QPushButton(GmshSurfaceMeshWidget);
        pushButton_OK->setObjectName(QString::fromUtf8("pushButton_OK"));

        horizontalLayout_Buttons->addWidget(pushButton_OK);

        pushButton_Cancel = new QPushButton(GmshSurfaceMeshWidget);
        pushButton_Cancel->setObjectName(QString::fromUtf8("pushButton_Cancel"));

        horizontalLayout_Buttons->addWidget(pushButton_Cancel);


        verticalLayout->addLayout(horizontalLayout_Buttons);


        retranslateUi(GmshSurfaceMeshWidget);
        QObject::connect(pushButton_OK, SIGNAL(clicked()), GmshSurfaceMeshWidget, SLOT(on_pushButton_OK_clicked()));
        QObject::connect(pushButton_Cancel, SIGNAL(clicked()), GmshSurfaceMeshWidget, SLOT(on_pushButton_Cancel_clicked()));

        QMetaObject::connectSlotsByName(GmshSurfaceMeshWidget);
    } // setupUi

    void retranslateUi(QWidget *GmshSurfaceMeshWidget)
    {
        GmshSurfaceMeshWidget->setWindowTitle(QCoreApplication::translate("GmshSurfaceMeshWidget", "\346\233\262\351\235\242\347\275\221\346\240\274\345\210\222\345\210\206", nullptr));
        groupBox_Surface->setTitle(QCoreApplication::translate("GmshSurfaceMeshWidget", "\346\233\262\351\235\242", nullptr));
        label_SelectedSurface->setText(QCoreApplication::translate("GmshSurfaceMeshWidget", "\345\267\262\351\200\211\346\233\262\351\235\242(0)", nullptr));
        pushButton_SelectSurface->setText(QCoreApplication::translate("GmshSurfaceMeshWidget", "\351\200\211\346\213\251", nullptr));
        checkBox_SelectAll->setText(QCoreApplication::translate("GmshSurfaceMeshWidget", "\345\205\250\351\200\211", nullptr));
        checkBox_SelectVisible->setText(QCoreApplication::translate("GmshSurfaceMeshWidget", "\351\200\211\346\213\251\345\217\257\350\247\201\351\241\271", nullptr));
        groupBox_MeshType->setTitle(QCoreApplication::translate("GmshSurfaceMeshWidget", "\347\275\221\346\240\274\347\261\273\345\236\213", nullptr));
        radioButton_Triangle->setText(QCoreApplication::translate("GmshSurfaceMeshWidget", "\344\270\211\350\247\222\345\275\242", nullptr));
        radioButton_Quad->setText(QCoreApplication::translate("GmshSurfaceMeshWidget", "\345\233\233\350\276\271\345\275\242", nullptr));
        label_Order->setText(QCoreApplication::translate("GmshSurfaceMeshWidget", "\351\230\266\346\254\241\357\274\232", nullptr));
        comboBox_Order->setItemText(0, QCoreApplication::translate("GmshSurfaceMeshWidget", "\344\270\200\351\230\266", nullptr));
        comboBox_Order->setItemText(1, QCoreApplication::translate("GmshSurfaceMeshWidget", "\344\272\214\351\230\266", nullptr));

        groupBox_Parameters->setTitle(QCoreApplication::translate("GmshSurfaceMeshWidget", "\345\217\202\346\225\260", nullptr));
        label_Method->setText(QCoreApplication::translate("GmshSurfaceMeshWidget", "\346\226\271\346\263\225\357\274\232", nullptr));
        comboBox_Method->setItemText(0, QCoreApplication::translate("GmshSurfaceMeshWidget", "Auto", nullptr));
        comboBox_Method->setItemText(1, QCoreApplication::translate("GmshSurfaceMeshWidget", "MeshSizeFromCurvature", nullptr));
        comboBox_Method->setItemText(2, QCoreApplication::translate("GmshSurfaceMeshWidget", "MeshSizeFromPoints", nullptr));

        label_SizeFactor->setText(QCoreApplication::translate("GmshSurfaceMeshWidget", "\345\260\272\345\257\270\345\233\240\345\255\220\357\274\232", nullptr));
        label_MinSize->setText(QCoreApplication::translate("GmshSurfaceMeshWidget", "\346\234\200\345\260\217\345\215\225\345\205\203\345\260\272\345\257\270\357\274\232", nullptr));
        label_MaxSize->setText(QCoreApplication::translate("GmshSurfaceMeshWidget", "\346\234\200\345\244\247\345\215\225\345\205\203\345\260\272\345\257\270\357\274\232", nullptr));
        label_SmoothIterations->setText(QCoreApplication::translate("GmshSurfaceMeshWidget", "\345\205\211\346\273\221\350\277\255\344\273\243\346\254\241\346\225\260\357\274\232", nullptr));
        checkBox_GeometryCleanup->setText(QCoreApplication::translate("GmshSurfaceMeshWidget", "\345\207\240\344\275\225\346\270\205\347\220\206", nullptr));
        checkBox_MeshConnectivity->setText(QCoreApplication::translate("GmshSurfaceMeshWidget", "\347\275\221\346\240\274\350\277\236\350\264\257", nullptr));
        pushButton_LocalDensity->setText(QCoreApplication::translate("GmshSurfaceMeshWidget", "\345\261\200\351\203\250\345\257\206\345\272\246", nullptr));
        pushButton_OK->setText(QCoreApplication::translate("GmshSurfaceMeshWidget", "OK", nullptr));
        pushButton_Cancel->setText(QCoreApplication::translate("GmshSurfaceMeshWidget", "Cancel", nullptr));
    } // retranslateUi

};

namespace Ui {
    class GmshSurfaceMeshWidget: public Ui_GmshSurfaceMeshWidget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_GMSHSURFACEMESHWIDGET_H
