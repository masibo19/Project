/**
 *
 * @file FITKGmshMeshProcessor.cpp
 * @brief Gmsh mesh processor implementation
 * @author LiBaojun (libaojunqd@foxmail.com)
 * @date 2024-07-17
 *
 */

#include "FITKGmshMeshProcessor.h"
#include "FITK_Kernel/FITKAppFramework/FITKAppFramework.h"
#include "FITK_Kernel/FITKAppFramework/FITKGlobalData.h"
#include "FITK_Interface/FITKInterfaceMesh/FITKUnstructuredFluidMeshVTK.h"

namespace Gmsh
{
    FITKGmshMeshProcessor::FITKGmshMeshProcessor() : _workDir("")
    {
    }

    FITKGmshMeshProcessor::~FITKGmshMeshProcessor()
    {
    }

    void FITKGmshMeshProcessor::start(QStringList info)
    {
        // Get working directory from parameters
        _workDir = getValue("WorkDir").toString();
        
        // Get global mesh data
        auto globalData = FITKAPP->getGlobalData();
        if (globalData == nullptr) return;
        
        Interface::FITKUnstructuredFluidMeshVTK* meshData = globalData->getMeshData<Interface::FITKUnstructuredFluidMeshVTK>();
        if (meshData == nullptr) return;
        
        // TODO: Read Gmsh mesh file and populate mesh data
        // Example: Read mesh from _workDir + "/mesh.msh"
        // For now, just clear existing mesh
        meshData->clearMesh();
        
        // TODO: Implement actual mesh reading logic
    }
}
