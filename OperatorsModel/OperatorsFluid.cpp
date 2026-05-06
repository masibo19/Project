#include "OperatorsFluid.h"

#include "GUIFrame/PropertyWidget.h"
#include "GUIDialog/GUIMeshDialog/BoundarySetWidget.h"
#include "GUIDialog/GUICalculateDialog/FlowFieldWidget.h"
#include "GUIDialog/GUICalculateDialog/MeshQualityWidget.h"

#include "FITK_Kernel/FITKAppFramework/FITKAppFramework.h"
#include "FITK_Kernel/FITKAppFramework/FITKGlobalData.h"
#include "FITK_Interface/FITKInterfaceFlowOF/FITKOFPhysicsData.h"

namespace ModelOper
{
    OperatorsFluid::OperatorsFluid()
    {

    }

    OperatorsFluid::~OperatorsFluid()
    {

    }

    bool OperatorsFluid::execGUI()
    {
        GUI::MainWindow* mainWindow = dynamic_cast<GUI::MainWindow*>(FITKAPP->getGlobalData()->getMainWindow());
        if (mainWindow == nullptr)return false;
        GUI::PropertyWidget* propertyWidget = mainWindow->getPropertyWidget();
        if (propertyWidget == nullptr)return false;
        auto physicsData = FITKAPP->getGlobalData()->getPhysicsData<Interface::FITKOFPhysicsData>();
        if (physicsData == nullptr)return false;

        if (_senderName == "actionFluidfield") {
            GUI::FlowFieldWidget* flowFieldWidget = new GUI::FlowFieldWidget(this);
            propertyWidget->setWidget(flowFieldWidget);
            propertyWidget->setTitle("流场设置");
        }
        else if (_senderName == "actionBoundarySet") {
            GUI::BoundarySetWidget* boundarySetWidget = new GUI::BoundarySetWidget(nullptr);
            propertyWidget->setWidget(boundarySetWidget);
            propertyWidget->setTitle("实体网格划分");
        }
        else if (_senderName == "actionMeshQuality") {
            GUI::MeshQualityWidget* qualityWidget = new GUI::MeshQualityWidget(this);
            qualityWidget->show();
        }

        return true;
    }

    bool OperatorsFluid::execProfession()
    {
        return true;
    }
}
