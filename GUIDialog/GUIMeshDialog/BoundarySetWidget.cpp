#include "BoundarySetWidget.h"
#include "ui_BoundarySetWidget.h"

#include "FITK_Kernel/FITKAppFramework/FITKAppFramework.h"
#include "FITK_Kernel/FITKAppFramework/FITKGlobalData.h"
#include "FITK_Kernel/FITKCore/FITKOperatorRepo.h"
#include "FITK_Interface/FITKInterfaceGeometry/FITKGeoCommandList.h"
#include "FITK_Interface/FITKInterfaceGeometry/FITKAbsGeoCommand.h"

#include "OperatorsGUI/OperGmshSolidMesh.h"

#include <QMessageBox>
#include <QDebug>

namespace GUI
{
    BoundarySetWidget::BoundarySetWidget(EventOper::TreeEventOperator* oper, QWidget* parent)
        : QWidget(parent), _oper(oper), _selectedEntityCount(0)
    {
        _ui = new Ui::BoundarySetWidget();
        _ui->setupUi(this);
        init();

        updateGeometryComboBox();
    }

    BoundarySetWidget::~BoundarySetWidget()
    {
        if (_ui) {
            delete _ui;
            _ui = nullptr;
        }
    }

    void BoundarySetWidget::init()
    {
        _ui->label_SelectedEntity->setText(QStringLiteral("已选实体数(%1)").arg(_selectedEntityCount));

        _ui->radioButton_Tetrahedron->setChecked(true);

        _ui->comboBox_Order->setCurrentIndex(0);

        _ui->comboBox_Method->setCurrentIndex(0);
        _ui->doubleSpinBox_SizeFactor->setValue(1.0);
        _ui->doubleSpinBox_MinSize->setValue(0.0);
        _ui->doubleSpinBox_MaxSize->setValue(100.0);

        _ui->checkBox_GeometryCleanup->setChecked(true);
        _ui->checkBox_MeshConnectivity->setChecked(false);

        _ui->checkBox_SelectAll->setChecked(false);
        _ui->checkBox_SelectVisible->setChecked(false);
    }

    void BoundarySetWidget::updateGeometryComboBox()
    {
        _ui->comboBox_Geometry->clear();
        _ui->comboBox_Geometry->addItem(tr("None"), -1);

        Interface::FITKGeoCommandList* geometryData = FITKAPP->getGlobalData()->getGeometryData<Interface::FITKGeoCommandList>();
        if (geometryData == nullptr) return;

        for (int i = 0; i < geometryData->getDataCount(); i++) {
            Interface::FITKAbsGeoCommand* geoObj = geometryData->getDataByIndex(i);
            if (geoObj == nullptr) continue;
            QString name = geoObj->getDataObjectName();
            int id = geoObj->getDataObjectID();
            _ui->comboBox_Geometry->addItem(name, id);
        }
    }

    void BoundarySetWidget::updateSelectedGeometryCount()
    {
        _ui->label_SelectedEntity->setText(QStringLiteral("已选实体数(%1)").arg(_selectedEntityCount));
    }

    void BoundarySetWidget::on_comboBox_Geometry_currentIndexChanged(int index)
    {
        if (index < 0) return;

        int geoId = _ui->comboBox_Geometry->currentData().toInt();
        if (geoId == -1) return;

        if (!_selectedEntityIds.contains(geoId)) {
            _selectedEntityIds.append(geoId);
            _selectedEntityCount++;
            updateSelectedGeometryCount();
            qDebug() << "Geometry selected, ID:" << geoId << "Total:" << _selectedEntityCount;
        }
    }

    void BoundarySetWidget::on_checkBox_SelectAll_stateChanged(int state)
    {
        if (state == Qt::Checked) {
            qDebug() << "Select All checkbox checked";

            _ui->checkBox_SelectVisible->setChecked(false);

            _selectedEntityCount = 0;
            _selectedEntityIds.clear();

            Interface::FITKGeoCommandList* geometryData = FITKAPP->getGlobalData()->getGeometryData<Interface::FITKGeoCommandList>();
            if (geometryData != nullptr) {
                for (int i = 0; i < geometryData->getDataCount(); i++) {
                    Interface::FITKAbsGeoCommand* geoObj = geometryData->getDataByIndex(i);
                    if (geoObj == nullptr) continue;
                    int id = geoObj->getDataObjectID();
                    _selectedEntityIds.append(id);
                    _selectedEntityCount++;
                }
            }

            updateSelectedGeometryCount();
            qDebug() << "Select All completed, selected" << _selectedEntityCount << "entities";
        }
    }

    void BoundarySetWidget::on_checkBox_SelectVisible_stateChanged(int state)
    {
        if (state == Qt::Checked) {
            qDebug() << "Select Visible checkbox checked";

            _ui->checkBox_SelectAll->setChecked(false);

            _selectedEntityCount = 0;
            _selectedEntityIds.clear();

            Interface::FITKGeoCommandList* geometryData = FITKAPP->getGlobalData()->getGeometryData<Interface::FITKGeoCommandList>();
            if (geometryData != nullptr) {
                for (int i = 0; i < geometryData->getDataCount(); i++) {
                    Interface::FITKAbsGeoCommand* geoObj = geometryData->getDataByIndex(i);
                    if (geoObj == nullptr) continue;
                    int id = geoObj->getDataObjectID();
                    _selectedEntityIds.append(id);
                    _selectedEntityCount++;
                }
            }

            updateSelectedGeometryCount();
            qDebug() << "Select Visible completed, selected" << _selectedEntityCount << "entities";
        }
    }

    void BoundarySetWidget::on_pushButton_OK_clicked()
    {
        Interface::FITKGeoCommandList* geometryData = FITKAPP->getGlobalData()->getGeometryData<Interface::FITKGeoCommandList>();
        if (geometryData == nullptr || geometryData->getDataCount() == 0) {
            QMessageBox::warning(this, "Warning", "No geometry data available!");
            return;
        }

        if (_selectedEntityCount == 0) {
            QMessageBox::warning(this, "Warning", "Please select entities to set boundary!");
            return;
        }

        qDebug() << "Start setting boundary:";
        qDebug() << "Selected entity count:" << _selectedEntityCount;
        qDebug() << "Selected entity IDs:" << _selectedEntityIds;
        qDebug() << "Mesh type:" << (_ui->radioButton_Tetrahedron->isChecked() ? "Tetrahedron" : "Hexahedron");
        qDebug() << "Order:" << (_ui->comboBox_Order->currentIndex() + 1) << "order";
        qDebug() << "Method:" << _ui->comboBox_Method->currentText();
        qDebug() << "Size factor:" << _ui->doubleSpinBox_SizeFactor->value();
        qDebug() << "Minimum element size:" << _ui->doubleSpinBox_MinSize->value();
        qDebug() << "Maximum element size:" << _ui->doubleSpinBox_MaxSize->value();
        qDebug() << "Geometry cleanup:" << (_ui->checkBox_GeometryCleanup->isChecked() ? "Enabled" : "Disabled");
        qDebug() << "Mesh connectivity:" << (_ui->checkBox_MeshConnectivity->isChecked() ? "Enabled" : "Disabled");

        // Get Gmsh solid mesh operator
        GUIOper::OperGmshSolidMesh* meshOper = new GUIOper::OperGmshSolidMesh();
        if (meshOper == nullptr) {
            QMessageBox::critical(this, "Error", "Failed to create Gmsh solid mesh operator!");
            return;
        }

        // Generate solid mesh
        bool success = meshOper->generateSolidMesh(
            _selectedEntityIds,
            _ui->radioButton_Tetrahedron->isChecked() ? 0 : 1, // 0: Tetrahedron, 1: Hexahedron
            _ui->comboBox_Order->currentIndex() + 1, // 1: 1st order, 2: 2nd order
            _ui->comboBox_Method->currentText(),
            _ui->doubleSpinBox_SizeFactor->value(),
            _ui->doubleSpinBox_MinSize->value(),
            _ui->doubleSpinBox_MaxSize->value(),
            _ui->checkBox_GeometryCleanup->isChecked(),
            _ui->checkBox_MeshConnectivity->isChecked()
        );

        delete meshOper;

        if (success) {
            QMessageBox::information(this, "Information", "Solid mesh generation completed successfully!");
        } else {
            QMessageBox::warning(this, "Warning", "Failed to generate solid mesh!");
        }
    }

    void BoundarySetWidget::on_pushButton_Cancel_clicked()
    {
        _selectedEntityCount = 0;
        _selectedEntityIds.clear();
        _ui->checkBox_SelectAll->setChecked(false);
        _ui->checkBox_SelectVisible->setChecked(false);
        _ui->comboBox_Geometry->setCurrentIndex(0);
        updateSelectedGeometryCount();
        qDebug() << "Selection cleared";
    }
}