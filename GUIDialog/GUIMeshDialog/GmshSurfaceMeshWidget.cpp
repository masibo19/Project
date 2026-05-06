#include "GmshSurfaceMeshWidget.h"
#include "ui_GmshSurfaceMeshWidget.h"

#include "FITK_Kernel/FITKAppFramework/FITKAppFramework.h"
#include "FITK_Kernel/FITKAppFramework/FITKGlobalData.h"
#include "FITK_Kernel/FITKCore/FITKOperatorRepo.h"
#include "FITK_Interface/FITKInterfaceGeometry/FITKGeoCommandList.h"
#include "GUIWidget/PickedData.h"
#include "GUIWidget/PickedDataProvider.h"
#include "GUIWidget/WidgetOCCEvent.h"
#include "GUIWidget/GUIPickInfo.h"

#include "FITK_Component/FITKRenderWindowVTK/FITKGraphOperator.h"
#include "OperatorsInterface/GraphEventOperator.h"
#include "OperatorsGUI/OperGmshSurfaceMesh.h"

#include <QMessageBox>
#include <QDebug>

namespace GUI
{
    GmshSurfaceMeshWidget::GmshSurfaceMeshWidget(EventOper::ParaWidgetInterfaceOperator* oper, QWidget* parent)
        : QWidget(parent), _oper(oper)
    {
        _ui = new Ui::GmshSurfaceMeshWidget();
        _ui->setupUi(this);
        init();
        
        // 获取拾取数据提供者
        _pickDataProvider = GraphData::PickedDataProvider::getInstance();
    }

    GmshSurfaceMeshWidget::~GmshSurfaceMeshWidget()
    {
        if (_ui) {
            delete _ui;
            _ui = nullptr;
        }
    }

    void GmshSurfaceMeshWidget::init()
    {
        // Initialize surface selection
        _ui->label_SelectedSurface->setText(QStringLiteral("已选曲面(%1)").arg(_selectedSurfaceCount));
        
        // Initialize mesh type
        _ui->radioButton_Triangle->setChecked(true);
        
        // Initialize mesh parameters
        _ui->comboBox_Method->setCurrentIndex(0);
        _ui->doubleSpinBox_SizeFactor->setValue(1.0);
        _ui->doubleSpinBox_MinSize->setValue(0.0);
        _ui->doubleSpinBox_MaxSize->setValue(100.0);
        _ui->spinBox_SmoothIterations->setValue(20);
        
        // Initialize options
        _ui->checkBox_GeometryCleanup->setChecked(true);
        _ui->checkBox_MeshConnectivity->setChecked(false);
    }

    int GmshSurfaceMeshWidget::getSelectedSurfaceCount() const
    {
        return _selectedSurfaceCount;
    }

    bool GmshSurfaceMeshWidget::isSelectAllChecked() const
    {
        return _ui->checkBox_SelectAll->isChecked();
    }

    bool GmshSurfaceMeshWidget::isSelectVisibleChecked() const
    {
        return _ui->checkBox_SelectVisible->isChecked();
    }

    bool GmshSurfaceMeshWidget::isTriangleMesh() const
    {
        return _ui->radioButton_Triangle->isChecked();
    }

    bool GmshSurfaceMeshWidget::isQuadMesh() const
    {
        return _ui->radioButton_Quad->isChecked();
    }

    int GmshSurfaceMeshWidget::getMeshOrder() const
    {
        return _ui->comboBox_Order->currentIndex() + 1; // 0: 一阶, 1: 二阶
    }

    QString GmshSurfaceMeshWidget::getMeshMethod() const
    {
        return _ui->comboBox_Method->currentText();
    }

    double GmshSurfaceMeshWidget::getSizeFactor() const
    {
        return _ui->doubleSpinBox_SizeFactor->value();
    }

    double GmshSurfaceMeshWidget::getMinSize() const
    {
        return _ui->doubleSpinBox_MinSize->value();
    }

    double GmshSurfaceMeshWidget::getMaxSize() const
    {
        return _ui->doubleSpinBox_MaxSize->value();
    }

    int GmshSurfaceMeshWidget::getSmoothIterations() const
    {
        return _ui->spinBox_SmoothIterations->value();
    }

    bool GmshSurfaceMeshWidget::isGeometryCleanupEnabled() const
    {
        return _ui->checkBox_GeometryCleanup->isChecked();
    }

    bool GmshSurfaceMeshWidget::isMeshConnectivityEnabled() const
    {
        return _ui->checkBox_MeshConnectivity->isChecked();
    }

    void GmshSurfaceMeshWidget::setSelectedSurfaceCount(int count)
    {
        _selectedSurfaceCount = count;
        _ui->label_SelectedSurface->setText(QStringLiteral("已选曲面(%1)").arg(count));
    }

    void GmshSurfaceMeshWidget::setMeshOrder(int order)
    {
        if (order == 1) {
            _ui->comboBox_Order->setCurrentIndex(0);
        } else if (order == 2) {
            _ui->comboBox_Order->setCurrentIndex(1);
        }
    }

    void GmshSurfaceMeshWidget::on_pushButton_OK_clicked()
    {
        Interface::FITKGeoCommandList* geometryData = FITKAPP->getGlobalData()->getGeometryData<Interface::FITKGeoCommandList>();
        if (geometryData == nullptr || geometryData->getDataCount() == 0) {
            QMessageBox::warning(this, QStringLiteral("警告"), QStringLiteral("没有可用的几何数据！"));
            return;
        }

        if (_selectedSurfaceCount == 0) {
            QMessageBox::warning(this, QStringLiteral("警告"), QStringLiteral("请选择要划分网格的曲面！"));
            return;
        }

        qDebug() << "开始Gmsh曲面网格划分：";
        qDebug() << "已选曲面数：" << _selectedSurfaceCount;
        qDebug() << "网格类型：" << (isTriangleMesh() ? "三角形" : "四边形");
        qDebug() << "网格阶数：" << getMeshOrder() << "阶";
        qDebug() << "网格方法：" << getMeshMethod();
        qDebug() << "尺寸因子：" << getSizeFactor();
        qDebug() << "最小单元尺寸：" << getMinSize();
        qDebug() << "最大单元尺寸：" << getMaxSize();
        qDebug() << "光滑迭代次数：" << getSmoothIterations();
        qDebug() << "几何清理：" << (isGeometryCleanupEnabled() ? "启用" : "禁用");
        qDebug() << "网格连贯：" << (isMeshConnectivityEnabled() ? "启用" : "禁用");

        // 获取Gmsh曲面网格划分操作符
        GUIOper::OperGmshSurfaceMesh* meshOper = FITKOPERREPO->getOperatorT<GUIOper::OperGmshSurfaceMesh>("GmshSurfaceMesh");
        if (meshOper == nullptr) {
            QMessageBox::critical(this, QStringLiteral("错误"), QStringLiteral("无法获取Gmsh曲面网格划分操作符！"));
            return;
        }

        // 执行网格划分
        int meshType = isTriangleMesh() ? 0 : 1;
        bool success = meshOper->generateSurfaceMesh(
            _selectedFaceIDs,
            meshType,
            getMeshOrder(),
            getMeshMethod(),
            getSizeFactor(),
            getMinSize(),
            getMaxSize(),
            getSmoothIterations(),
            isGeometryCleanupEnabled(),
            isMeshConnectivityEnabled()
        );

        if (success) {
            QMessageBox::information(this, QStringLiteral("提示"), QStringLiteral("Gmsh曲面网格划分已开始，请等待完成..."));
        } else {
            QMessageBox::warning(this, QStringLiteral("警告"), QStringLiteral("Gmsh曲面网格划分启动失败！"));
        }

        // 发出信号，通知其他组件执行网格划分
        emit meshGenerationRequested();
    }

    void GmshSurfaceMeshWidget::on_pushButton_Cancel_clicked()
    {
        // 清除选择
        _selectedFaceIDs.clear();
        setSelectedSurfaceCount(0);
    }

    void GmshSurfaceMeshWidget::on_pushButton_SelectSurface_clicked()
    {
        // 不清除之前的选择，支持多选
        // _selectedFaceIDs.clear();
        // setSelectedSurfaceCount(0);
        
        // 拾取信息设置
        GUI::GUIPickInfoStru pinfo;
        pinfo._pickObjType = GUI::GUIPickInfo::PickObjType::POBJFace;
        pinfo._pickMethod = GUI::GUIPickInfo::PickMethod::PMIndividually;
        // 保存参数
        GUI::GUIPickInfo::SetPickInfo(pinfo);

        // 拾取对象获取事件绑定
        if (_pickDataProvider != nullptr) {
            connect(_pickDataProvider, SIGNAL(sig_dataPicked()), this, SLOT(slotSurfaceSelected()));
        }

        // 刷新渲染窗口
        EventOper::GraphEventOperator* graphOper = FITKOPERREPO->getOperatorT<EventOper::GraphEventOperator>("GraphPreprocess");
        if (graphOper != nullptr) {
            graphOper->reRender();
        }
        
        qDebug() << "进入曲面选择模式，请用左键点击选择曲面，按ESC键结束选择";
    }

    void GmshSurfaceMeshWidget::on_checkBox_SelectAll_stateChanged(int state)
    {
        if (state == Qt::Checked) {
            qDebug() << "全选 checkbox 被选中";
            
            // 实现全选逻辑
            _selectedFaceIDs.clear();
            
            // 获取几何数据
            Interface::FITKGeoCommandList* geometryData = FITKAPP->getGlobalData()->getGeometryData<Interface::FITKGeoCommandList>();
            if (geometryData != nullptr) {
                // 遍历所有几何对象，获取所有曲面
                int dataCount = geometryData->getDataCount();
                for (int i = 0; i < dataCount; ++i) {
                    Interface::FITKAbsGeoCommand* cmd = dynamic_cast<Interface::FITKAbsGeoCommand*>(geometryData->getDataByIndex(i));
                    if (cmd != nullptr) {
                        // 获取虚拓扑管理器
                        Interface::FITKVirtualTopoManager* vtManager = cmd->getVirtualTopoManager();
                        if (vtManager != nullptr) {
                            // 获取面类型的虚拓扑管理器
                            Interface::FITKShapeVirtualTopoManager* faceManager = vtManager->getShapeVirtualTopoManager(Interface::FITKGeoEnum::VTopoShapeType::VSFace);
                            if (faceManager != nullptr) {
                                int faceCount = faceManager->getDataCount();
                                for (int j = 0; j < faceCount; ++j) {
                                    Interface::FITKAbsVirtualTopo* face = dynamic_cast<Interface::FITKAbsVirtualTopo*>(faceManager->getDataByIndex(j));
                                    if (face != nullptr) {
                                        int faceID = face->getDataObjectID();
                                        if (!_selectedFaceIDs.contains(faceID)) {
                                            _selectedFaceIDs.append(faceID);
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            
            // 更新选择计数
            setSelectedSurfaceCount(_selectedFaceIDs.size());
            qDebug() << "全选完成，共选择了" << _selectedFaceIDs.size() << "个曲面";
        }
    }

    void GmshSurfaceMeshWidget::on_checkBox_SelectVisible_stateChanged(int state)
    {
        if (state == Qt::Checked) {
            qDebug() << "选择可见项 checkbox 被选中";
            // 这里应该实现选择可见项逻辑
            setSelectedSurfaceCount(3); // 模拟选择了3个可见曲面
        }
    }

    void GmshSurfaceMeshWidget::on_pushButton_LocalDensity_clicked()
    {
        qDebug() << "局部密度按钮点击";
        // 这里应该实现局部密度设置逻辑
        QMessageBox::information(this, "提示", "局部密度功能暂未实现");
    }

    void GmshSurfaceMeshWidget::slotSurfaceSelected()
    {
        if (_pickDataProvider == nullptr) return;
        
        // 不断开信号连接，支持连续多选
        // disconnect(_pickDataProvider, SIGNAL(sig_dataPicked()), this, SLOT(slotSurfaceSelected()));

        // 获取选择的曲面
        QList<GraphData::PickedData*> pickData = _pickDataProvider->getPickedList();
        QList<int> newFaceIDs = GUI::WidgetOCCEvent::getFaces(pickData);
        
        // 将新选择的曲面添加到已选列表中（支持多选）
        for (int faceID : newFaceIDs) {
            if (!_selectedFaceIDs.contains(faceID)) {
                _selectedFaceIDs.append(faceID);
            }
        }
        
        // 更新选择计数
        setSelectedSurfaceCount(_selectedFaceIDs.size());
        
        // 清除拾取数据
        _pickDataProvider->clearPickedData();
        
        // 刷新渲染窗口
        EventOper::GraphEventOperator* graphOper = FITKOPERREPO->getOperatorT<EventOper::GraphEventOperator>("GraphPreprocess");
        if (graphOper != nullptr) {
            graphOper->reRender();
        }
        
        qDebug() << "曲面选择完成，共选择了" << _selectedFaceIDs.size() << "个曲面";
    }

    void GmshSurfaceMeshWidget::finishSurfaceSelection()
    {
        // 断开信号连接
        if (_pickDataProvider != nullptr) {
            disconnect(_pickDataProvider, SIGNAL(sig_dataPicked()), this, SLOT(slotSurfaceSelected()));
        }

        // 拾取信息设置为无，退出选择模式
        GUI::GUIPickInfoStru pinfo;
        pinfo._pickObjType = GUI::GUIPickInfo::PickObjType::POBJNone;
        pinfo._pickMethod = GUI::GUIPickInfo::PickMethod::PMNone;
        GUI::GUIPickInfo::SetPickInfo(pinfo);

        // 刷新渲染窗口
        EventOper::GraphEventOperator* graphOper = FITKOPERREPO->getOperatorT<EventOper::GraphEventOperator>("GraphPreprocess");
        if (graphOper != nullptr) {
            graphOper->reRender();
        }

        qDebug() << "结束曲面选择模式，共选择了" << _selectedFaceIDs.size() << "个曲面";
    }

    QList<int> GmshSurfaceMeshWidget::getSelectedFaceIDs() const
    {
        return _selectedFaceIDs;
    }
}
