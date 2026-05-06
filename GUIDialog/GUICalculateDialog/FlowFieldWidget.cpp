#include "FlowFieldWidget.h"
#include "ui_FlowFieldWidget.h"

#include <QDebug>
#include <QVector>
#include <QMap>
#include <QVariant>
#include <cmath>

#include "OperatorsInterface/ParaWidgetInterfaceOperator.h"
#include "OperatorsInterface/GraphEventOperator.h"
#include "OperatorsInterface/TreeEventOperator.h"
#include "FITK_Kernel/FITKAppFramework/FITKAppFrameworkAPI.h"
#include "FITK_Kernel/FITKAppFramework/FITKGlobalData.h"
#include "FITK_Kernel/FITKCore/FITKOperatorRepo.h"
#include "FITK_Interface/FITKInterfaceGeometry/FITKGeoCommandList.h"
#include "FITK_Interface/FITKInterfaceGeometry/FITKAbsGeoCommand.h"
#include "FITK_Interface/FITKInterfaceGeometry/FITKAbsGeoModelBox.h"
#include "FITK_Interface/FITKInterfaceGeometry/FITKGeoInterfaceFactory.h"

namespace GUI
{
    FlowFieldWidget::FlowFieldWidget(EventOper::ParaWidgetInterfaceOperator* oper, QWidget* parent)
        : GUICalculateWidgetBase(oper, parent), _ui(new Ui::FlowFieldWidget)
    {
        _ui->setupUi(this);
        init();
    }

    FlowFieldWidget::~FlowFieldWidget()
    {
        delete _ui;
    }

    void FlowFieldWidget::init()
    {
        updateGeometryList();
        qDebug() << "FlowFieldWidget initialized";
    }

    void FlowFieldWidget::updateGeometryList()
    {
        _ui->comboBox_Geometry->clear();
        _geometryIdMap.clear();

        _ui->comboBox_Geometry->addItem("All", QVariant(-1));
        _geometryIdMap["All"] = -1;

        Interface::FITKGeoCommandList* geometryData = FITKAPP->getGlobalData()->getGeometryData<Interface::FITKGeoCommandList>();

        if (geometryData != nullptr)
        {
            QList<Interface::FITKAbsGeoCommand*> rootCommands = geometryData->getRootCommandList();

            for (int i = 0; i < rootCommands.size(); i++)
            {
                Interface::FITKAbsGeoCommand* cmd = rootCommands.at(i);
                int geoId = cmd->getDataObjectID();
                QString geoName = QString("Geometry_%1").arg(geoId);

                _ui->comboBox_Geometry->addItem(geoName, QVariant(geoId));
                _geometryIdMap[geoName] = geoId;
            }
        }
    }

    int FlowFieldWidget::getSelectedGeometryId()
    {
        QString selectedText = _ui->comboBox_Geometry->currentText();
        if (_geometryIdMap.contains(selectedText))
        {
            return _geometryIdMap[selectedText];
        }
        return -1;
    }

    QVector<double> FlowFieldWidget::getBasePoint()
    {
        QVector<double> point(3);
        point[0] = _ui->lineEdit_BasePointX->text().toDouble();
        point[1] = _ui->lineEdit_BasePointY->text().toDouble();
        point[2] = _ui->lineEdit_BasePointZ->text().toDouble();
        return point;
    }

    QVector<double> FlowFieldWidget::getDimensions()
    {
        QVector<double> dims(3);
        dims[0] = _ui->lineEdit_DimensionsX->text().toDouble();
        dims[1] = _ui->lineEdit_DimensionsY->text().toDouble();
        dims[2] = _ui->lineEdit_DimensionsZ->text().toDouble();
        return dims;
    }

    QString FlowFieldWidget::getType()
    {
        return _ui->comboBox_Type->currentText();
    }

    void FlowFieldWidget::on_pushButton_AutoSize_clicked()
    {
        int geoId = getSelectedGeometryId();

        Interface::FITKGeoCommandList* geometryData = FITKAPP->getGlobalData()->getGeometryData<Interface::FITKGeoCommandList>();
        if (geometryData == nullptr)
        {
            _ui->lineEdit_BasePointX->setText("0");
            _ui->lineEdit_BasePointY->setText("0");
            _ui->lineEdit_BasePointZ->setText("0");
            _ui->lineEdit_DimensionsX->setText("10");
            _ui->lineEdit_DimensionsY->setText("10");
            _ui->lineEdit_DimensionsZ->setText("10");
            return;
        }

        double minPt[3] = { 0, 0, 0 };
        double maxPt[3] = { 10, 10, 10 };

        if (geoId == -1)
        {
            geometryData->getBoundaryBox(minPt, maxPt);
        }
        else
        {
            Interface::FITKAbsGeoCommand* cmd = geometryData->getDataByID(geoId);
            if (cmd != nullptr)
            {
                Interface::FITKGeoCommandList* singleGeoList = new Interface::FITKGeoCommandList();
                singleGeoList->appendDataObj(cmd);
                singleGeoList->getBoundaryBox(minPt, maxPt);
                delete singleGeoList;
            }
        }

        double dx = maxPt[0] - minPt[0];
        double dy = maxPt[1] - minPt[1];
        double dz = maxPt[2] - minPt[2];

        double diagonal = sqrt(dx * dx + dy * dy + dz * dz);
        double spacingRatio = 0.10;
        double autoSpacing = diagonal * spacingRatio;

        double minSpacing = 2.0;
        double maxSpacing = 50.0;
        autoSpacing = qMax(minSpacing, qMin(maxSpacing, autoSpacing));

        double baseX = minPt[0] - autoSpacing;
        double baseY = minPt[1] - autoSpacing;
        double baseZ = minPt[2] - autoSpacing;
        double dimX = dx + 2 * autoSpacing;
        double dimY = dy + 2 * autoSpacing;
        double dimZ = dz + 2 * autoSpacing;

        _ui->lineEdit_BasePointX->setText(QString::number(baseX));
        _ui->lineEdit_BasePointY->setText(QString::number(baseY));
        _ui->lineEdit_BasePointZ->setText(QString::number(baseZ));
        _ui->lineEdit_DimensionsX->setText(QString::number(dimX));
        _ui->lineEdit_DimensionsY->setText(QString::number(dimY));
        _ui->lineEdit_DimensionsZ->setText(QString::number(dimZ));
    }

    void FlowFieldWidget::on_pushButton_BasePoint_clicked()
    {
        qDebug() << "Base Point button clicked";
    }

    void FlowFieldWidget::on_pushButton_Dimensions_clicked()
    {
        qDebug() << "Dimensions button clicked";
    }

    void FlowFieldWidget::on_pushButton_Cancel_clicked()
    {
        qDebug() << "Cancel button clicked";
        close();
    }

    void FlowFieldWidget::on_pushButton_Create_clicked()
    {
        qDebug() << "=== FlowFieldWidget::on_pushButton_Create_clicked() ===";

        QVector<double> basePoint = getBasePoint();
        QVector<double> dimensions = getDimensions();

        Interface::FITKGeoCommandList* geometryData = FITKAPP->getGlobalData()->getGeometryData<Interface::FITKGeoCommandList>();
        if (geometryData == nullptr)
        {
            qDebug() << "ERROR: Failed to get geometry data";
            return;
        }

        QString name = "FlowField_Box";
        if (geometryData->getDataByName(name)) {
            int count = 1;
            while (geometryData->getDataByName(name + QString::number(count))) {
                count++;
            }
            name = name + QString::number(count);
        }

        Interface::FITKInterfaceGeometryFactory* geofactory = Interface::FITKInterfaceGeometryFactory::getInstance();
        if (geofactory == nullptr)
        {
            qDebug() << "ERROR: Failed to get geometry factory";
            return;
        }

        Interface::FITKAbsGeoModelBox* boxCmd = geofactory->createCommandT<Interface::FITKAbsGeoModelBox>(Interface::FITKGeoEnum::FITKGeometryComType::FGTBox);
        if (boxCmd == nullptr)
        {
            qDebug() << "ERROR: Failed to create box command";
            return;
        }

        double pt1[3] = { basePoint[0], basePoint[1], basePoint[2] };
        double len[3] = { dimensions[0], dimensions[1], dimensions[2] };

        boxCmd->setPoint1(pt1);
        boxCmd->setLength(len);
        boxCmd->setDataObjectName(name);

        if (!boxCmd->update())
        {
            qDebug() << "ERROR: Failed to update box command";
            delete boxCmd;
            return;
        }

        geometryData->appendDataObj(boxCmd);

        EventOper::GraphEventOperator* graphOper = Core::FITKOperatorRepo::getInstance()->getOperatorT<EventOper::GraphEventOperator>("GraphPreprocess");
        EventOper::TreeEventOperator* treeOper = Core::FITKOperatorRepo::getInstance()->getOperatorT<EventOper::TreeEventOperator>("ModelTreeEvent");

        if (graphOper != nullptr)
        {
            graphOper->updateGraph(boxCmd->getDataObjectID());
            graphOper->reRender(true);
        }

        if (treeOper != nullptr)
        {
            treeOper->updateTree();
        }

        if (_oper != nullptr)
        {
            _oper->setArgs("objID", boxCmd->getDataObjectID());
            _oper->execProfession();
        }

        close();
    }

    void FlowFieldWidget::on_comboBox_Type_currentIndexChanged(int index)
    {
        QString type = _ui->comboBox_Type->itemText(index);
        qDebug() << "Flow field type changed to:" << type;
    }

    void FlowFieldWidget::on_comboBox_Geometry_currentIndexChanged(int index)
    {
        QString geoName = _ui->comboBox_Geometry->itemText(index);
        int geoId = _ui->comboBox_Geometry->itemData(index).toInt();
        qDebug() << "Geometry selected:" << geoName << "(ID:" << geoId << ")";
    }
}