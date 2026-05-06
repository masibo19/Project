/********************************************************************************
** Form generated from reading UI file 'FlowFieldWidget.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FLOWFIELDWIDGET_H
#define UI_FLOWFIELDWIDGET_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_FlowFieldWidget
{
public:
    QVBoxLayout *verticalLayout;
    QHBoxLayout *horizontalLayout_Type;
    QLabel *label_Type;
    QComboBox *comboBox_Type;
    QGroupBox *groupBox_Geometry;
    QGridLayout *gridLayout_Geometry;
    QSpacerItem *horizontalSpacer;
    QComboBox *comboBox_Geometry;
    QPushButton *pushButton_AutoSize;
    QLabel *label_BasePoint;
    QLabel *label_Dimensions;
    QLabel *label_Geometry;
    QHBoxLayout *horizontalLayout_BasePoint;
    QLineEdit *lineEdit_BasePointX;
    QLineEdit *lineEdit_BasePointY;
    QLineEdit *lineEdit_BasePointZ;
    QPushButton *pushButton_BasePoint;
    QHBoxLayout *horizontalLayout_Dimensions;
    QLineEdit *lineEdit_DimensionsX;
    QLineEdit *lineEdit_DimensionsY;
    QLineEdit *lineEdit_DimensionsZ;
    QHBoxLayout *horizontalLayout_Buttons;
    QPushButton *pushButton_Cancel;
    QSpacerItem *horizontalSpacer_2;
    QPushButton *pushButton_Create;
    QSpacerItem *verticalSpacer;

    void setupUi(QWidget *FlowFieldWidget)
    {
        if (FlowFieldWidget->objectName().isEmpty())
            FlowFieldWidget->setObjectName(QString::fromUtf8("FlowFieldWidget"));
        FlowFieldWidget->resize(421, 280);
        verticalLayout = new QVBoxLayout(FlowFieldWidget);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        horizontalLayout_Type = new QHBoxLayout();
        horizontalLayout_Type->setObjectName(QString::fromUtf8("horizontalLayout_Type"));
        label_Type = new QLabel(FlowFieldWidget);
        label_Type->setObjectName(QString::fromUtf8("label_Type"));

        horizontalLayout_Type->addWidget(label_Type);

        comboBox_Type = new QComboBox(FlowFieldWidget);
        comboBox_Type->addItem(QString());
        comboBox_Type->setObjectName(QString::fromUtf8("comboBox_Type"));
        comboBox_Type->setEditable(false);

        horizontalLayout_Type->addWidget(comboBox_Type);


        verticalLayout->addLayout(horizontalLayout_Type);

        groupBox_Geometry = new QGroupBox(FlowFieldWidget);
        groupBox_Geometry->setObjectName(QString::fromUtf8("groupBox_Geometry"));
        gridLayout_Geometry = new QGridLayout(groupBox_Geometry);
        gridLayout_Geometry->setObjectName(QString::fromUtf8("gridLayout_Geometry"));
        horizontalSpacer = new QSpacerItem(100, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        gridLayout_Geometry->addItem(horizontalSpacer, 3, 0, 1, 2);

        comboBox_Geometry = new QComboBox(groupBox_Geometry);
        comboBox_Geometry->setObjectName(QString::fromUtf8("comboBox_Geometry"));

        gridLayout_Geometry->addWidget(comboBox_Geometry, 0, 1, 1, 1);

        pushButton_AutoSize = new QPushButton(groupBox_Geometry);
        pushButton_AutoSize->setObjectName(QString::fromUtf8("pushButton_AutoSize"));

        gridLayout_Geometry->addWidget(pushButton_AutoSize, 3, 2, 1, 1);

        label_BasePoint = new QLabel(groupBox_Geometry);
        label_BasePoint->setObjectName(QString::fromUtf8("label_BasePoint"));

        gridLayout_Geometry->addWidget(label_BasePoint, 1, 0, 1, 1);

        label_Dimensions = new QLabel(groupBox_Geometry);
        label_Dimensions->setObjectName(QString::fromUtf8("label_Dimensions"));

        gridLayout_Geometry->addWidget(label_Dimensions, 2, 0, 1, 1);

        label_Geometry = new QLabel(groupBox_Geometry);
        label_Geometry->setObjectName(QString::fromUtf8("label_Geometry"));

        gridLayout_Geometry->addWidget(label_Geometry, 0, 0, 1, 1);

        horizontalLayout_BasePoint = new QHBoxLayout();
        horizontalLayout_BasePoint->setObjectName(QString::fromUtf8("horizontalLayout_BasePoint"));
        lineEdit_BasePointX = new QLineEdit(groupBox_Geometry);
        lineEdit_BasePointX->setObjectName(QString::fromUtf8("lineEdit_BasePointX"));

        horizontalLayout_BasePoint->addWidget(lineEdit_BasePointX);

        lineEdit_BasePointY = new QLineEdit(groupBox_Geometry);
        lineEdit_BasePointY->setObjectName(QString::fromUtf8("lineEdit_BasePointY"));

        horizontalLayout_BasePoint->addWidget(lineEdit_BasePointY);

        lineEdit_BasePointZ = new QLineEdit(groupBox_Geometry);
        lineEdit_BasePointZ->setObjectName(QString::fromUtf8("lineEdit_BasePointZ"));

        horizontalLayout_BasePoint->addWidget(lineEdit_BasePointZ);

        pushButton_BasePoint = new QPushButton(groupBox_Geometry);
        pushButton_BasePoint->setObjectName(QString::fromUtf8("pushButton_BasePoint"));
        pushButton_BasePoint->setMinimumSize(QSize(24, 24));
        pushButton_BasePoint->setMaximumSize(QSize(24, 24));

        horizontalLayout_BasePoint->addWidget(pushButton_BasePoint);


        gridLayout_Geometry->addLayout(horizontalLayout_BasePoint, 1, 1, 1, 2);

        horizontalLayout_Dimensions = new QHBoxLayout();
        horizontalLayout_Dimensions->setObjectName(QString::fromUtf8("horizontalLayout_Dimensions"));
        lineEdit_DimensionsX = new QLineEdit(groupBox_Geometry);
        lineEdit_DimensionsX->setObjectName(QString::fromUtf8("lineEdit_DimensionsX"));

        horizontalLayout_Dimensions->addWidget(lineEdit_DimensionsX);

        lineEdit_DimensionsY = new QLineEdit(groupBox_Geometry);
        lineEdit_DimensionsY->setObjectName(QString::fromUtf8("lineEdit_DimensionsY"));

        horizontalLayout_Dimensions->addWidget(lineEdit_DimensionsY);

        lineEdit_DimensionsZ = new QLineEdit(groupBox_Geometry);
        lineEdit_DimensionsZ->setObjectName(QString::fromUtf8("lineEdit_DimensionsZ"));

        horizontalLayout_Dimensions->addWidget(lineEdit_DimensionsZ);


        gridLayout_Geometry->addLayout(horizontalLayout_Dimensions, 2, 1, 1, 2);


        verticalLayout->addWidget(groupBox_Geometry);

        horizontalLayout_Buttons = new QHBoxLayout();
        horizontalLayout_Buttons->setObjectName(QString::fromUtf8("horizontalLayout_Buttons"));
        pushButton_Cancel = new QPushButton(FlowFieldWidget);
        pushButton_Cancel->setObjectName(QString::fromUtf8("pushButton_Cancel"));

        horizontalLayout_Buttons->addWidget(pushButton_Cancel);

        horizontalSpacer_2 = new QSpacerItem(100, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_Buttons->addItem(horizontalSpacer_2);

        pushButton_Create = new QPushButton(FlowFieldWidget);
        pushButton_Create->setObjectName(QString::fromUtf8("pushButton_Create"));

        horizontalLayout_Buttons->addWidget(pushButton_Create);


        verticalLayout->addLayout(horizontalLayout_Buttons);

        verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout->addItem(verticalSpacer);


        retranslateUi(FlowFieldWidget);

        QMetaObject::connectSlotsByName(FlowFieldWidget);
    } // setupUi

    void retranslateUi(QWidget *FlowFieldWidget)
    {
        FlowFieldWidget->setWindowTitle(QCoreApplication::translate("FlowFieldWidget", "Flow Field", nullptr));
        label_Type->setText(QCoreApplication::translate("FlowFieldWidget", "Type:", nullptr));
        comboBox_Type->setItemText(0, QCoreApplication::translate("FlowFieldWidget", "Box", nullptr));

        groupBox_Geometry->setTitle(QCoreApplication::translate("FlowFieldWidget", "Geometry", nullptr));
        pushButton_AutoSize->setText(QCoreApplication::translate("FlowFieldWidget", "AutoSize", nullptr));
        label_BasePoint->setText(QCoreApplication::translate("FlowFieldWidget", "Basic Point:", nullptr));
        label_Dimensions->setText(QCoreApplication::translate("FlowFieldWidget", "Dimensions:", nullptr));
        label_Geometry->setText(QCoreApplication::translate("FlowFieldWidget", "Geometry:", nullptr));
        lineEdit_BasePointX->setText(QCoreApplication::translate("FlowFieldWidget", "0", nullptr));
        lineEdit_BasePointY->setText(QCoreApplication::translate("FlowFieldWidget", "0", nullptr));
        lineEdit_BasePointZ->setText(QCoreApplication::translate("FlowFieldWidget", "0", nullptr));
        lineEdit_DimensionsX->setText(QCoreApplication::translate("FlowFieldWidget", "10", nullptr));
        lineEdit_DimensionsY->setText(QCoreApplication::translate("FlowFieldWidget", "10", nullptr));
        lineEdit_DimensionsZ->setText(QCoreApplication::translate("FlowFieldWidget", "10", nullptr));
        pushButton_Cancel->setText(QCoreApplication::translate("FlowFieldWidget", "Cancel", nullptr));
        pushButton_Create->setText(QCoreApplication::translate("FlowFieldWidget", "Create", nullptr));
    } // retranslateUi

};

namespace Ui {
    class FlowFieldWidget: public Ui_FlowFieldWidget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FLOWFIELDWIDGET_H
