#include "FITKMeshGenGmshInterface.h"
#include "FITKGmshMesherDriver.h"
#include "FITKGmshMeshProcessor.h"
#include "FITK_Kernel/FITKAppFramework/FITKComponents.h"
#include "FITK_Interface/FITKInterfaceMeshGen/FITKMeshGenInterface.h"

namespace Gmsh
{
    FITKMeshGenGmshInterface::FITKMeshGenGmshInterface()
    {
    }

    QString FITKMeshGenGmshInterface::getComponentName()
    {
        return "FITKMeshGenGmsh";
    }

    bool FITKMeshGenGmshInterface::exec(const int indexPort)
    {
        // Register Gmsh mesher driver and processor
        auto meshGenInterface = Interface::FITKMeshGenInterface::getInstance();
        
        // Create and register Gmsh mesher driver
        auto gmshDriver = new FITKGmshMesherDriver();
        meshGenInterface->regMesherDriver(gmshDriver, "Gmsh");
        
        // Create and register Gmsh mesh processor
        auto gmshProcessor = new FITKGmshMeshProcessor();
        meshGenInterface->regMeshProcessor(gmshProcessor, "Gmsh");
        
        return true;
    }
}
