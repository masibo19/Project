/********************************************************************************
** Form generated from reading UI file 'MeshQualityWidget.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MESHQUALITYWIDGET_H
#define UI_MESHQUALITYWIDGET_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QTextBrowser>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MeshQualityWidget
{
public:
    QVBoxLayout *verticalLayout;
    QHBoxLayout *horizontalLayout_FilePath;
    QLabel *label_FilePath;
    QLineEdit *lineEdit_FilePath;
    QPushButton *pushButton_LoadMesh;
    QTextBrowser *textBrowser_Result;
    QHBoxLayout *horizontalLayout_Buttons;
    QSpacerItem *horizontalSpacer;
    QPushButton *pushButton_Evaluate;
    QPushButton *pushButton_Close;

    void setupUi(QWidget *MeshQualityWidget)
    {
        if (MeshQualityWidget->objectName().isEmpty())
            MeshQualityWidget->setObjectName(QString::fromUtf8("MeshQualityWidget"));
        MeshQualityWidget->resize(500, 400);
        verticalLayout = new QVBoxLayout(MeshQualityWidget);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        horizontalLayout_FilePath = new QHBoxLayout();
        horizontalLayout_FilePath->setObjectName(QString::fromUtf8("horizontalLayout_FilePath"));
        label_FilePath = new QLabel(MeshQualityWidget);
        label_FilePath->setObjectName(QString::fromUtf8("label_FilePath"));

        horizontalLayout_FilePath->addWidget(label_FilePath);

        lineEdit_FilePath = new QLineEdit(MeshQualityWidget);
        lineEdit_FilePath->setObjectName(QString::fromUtf8("lineEdit_FilePath"));
        lineEdit_FilePath->setReadOnly(true);

        horizontalLayout_FilePath->addWidget(lineEdit_FilePath);

        pushButton_LoadMesh = new QPushButton(MeshQualityWidget);
        pushButton_LoadMesh->setObjectName(QString::fromUtf8("pushButton_LoadMesh"));

        horizontalLayout_FilePath->addWidget(pushButton_LoadMesh);


        verticalLayout->addLayout(horizontalLayout_FilePath);

        textBrowser_Result = new QTextBrowser(MeshQualityWidget);
        textBrowser_Result->setObjectName(QString::fromUtf8("textBrowser_Result"));

        verticalLayout->addWidget(textBrowser_Result);

        horizontalLayout_Buttons = new QHBoxLayout();
        horizontalLayout_Buttons->setObjectName(QString::fromUtf8("horizontalLayout_Buttons"));
        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_Buttons->addItem(horizontalSpacer);

        pushButton_Evaluate = new QPushButton(MeshQualityWidget);
        pushButton_Evaluate->setObjectName(QString::fromUtf8("pushButton_Evaluate"));
        pushButton_Evaluate->setEnabled(false);

        horizontalLayout_Buttons->addWidget(pushButton_Evaluate);

        pushButton_Close = new QPushButton(MeshQualityWidget);
        pushButton_Close->setObjectName(QString::fromUtf8("pushButton_Close"));

        horizontalLayout_Buttons->addWidget(pushButton_Close);


        verticalLayout->addLayout(horizontalLayout_Buttons);


        retranslateUi(MeshQualityWidget);

        QMetaObject::connectSlotsByName(MeshQualityWidget);
    } // setupUi

    void retranslateUi(QWidget *MeshQualityWidget)
    {
        MeshQualityWidget->setWindowTitle(QCoreApplication::translate("MeshQualityWidget", "\347\275\221\346\240\274\350\264\250\351\207\217\350\257\204\344\274\260", nullptr));
        label_FilePath->setText(QCoreApplication::translate("MeshQualityWidget", "\347\275\221\346\240\274\346\226\207\344\273\266:", nullptr));
        pushButton_LoadMesh->setText(QCoreApplication::translate("MeshQualityWidget", "\351\200\211\346\213\251\346\226\207\344\273\266", nullptr));
        pushButton_Evaluate->setText(QCoreApplication::translate("MeshQualityWidget", "\350\257\204\344\274\260\350\264\250\351\207\217", nullptr));
        pushButton_Close->setText(QCoreApplication::translate("MeshQualityWidget", "\345\205\263\351\227\255", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MeshQualityWidget: public Ui_MeshQualityWidget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MESHQUALITYWIDGET_H
