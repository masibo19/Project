#include "OperatorsMeshGeneratorSelectManager.h"

#include "GUIFrame/MainWindow.h"
#include "GUIFrame/PropertyWidget.h"
#include "GUIDialog/GUIMeshDialog/MeshGeneratorSelectWidget.h"

#include "FITK_Kernel/FITKAppFramework/FITKAppFramework.h"
#include "FITK_Kernel/FITKAppFramework/FITKGlobalData.h"

namespace ModelOper
{
    OperatorsMeshGeneratorSelectManager::OperatorsMeshGeneratorSelectManager()
    {

    }

    OperatorsMeshGeneratorSelectManager::~OperatorsMeshGeneratorSelectManager()
    {

    }

    bool OperatorsMeshGeneratorSelectManager::execGUI()
    {
        if (_senderName != "actionMeshGeneratorSelect") return false;
        
        GUI::MainWindow* mainWindow = dynamic_cast<GUI::MainWindow*>(FITKAPP->getGlobalData()->getMainWindow());
        if (mainWindow == nullptr) return false;
        
        GUI::PropertyWidget* propertyWidget = mainWindow->getPropertyWidget();
        if (propertyWidget == nullptr) return false;

        GUI::MeshGeneratorSelectWidget* widget = new GUI::MeshGeneratorSelectWidget(this);
        propertyWidget->setWidget(widget);
        
        return true;
    }

    bool OperatorsMeshGeneratorSelectManager::execProfession()
    {
        return true;
    }
}
