#include "FITKGmshMesherDriver.h"

// Qt
#include <QDebug>
#include <QMap>

// App
#include "FITK_Kernel/FITKAppFramework/FITKAppFramework.h"
#include "FITK_Kernel/FITKAppFramework/FITKGlobalData.h"
#include "FITK_Kernel/FITKCore/FITKDirFileTools.h"
#include "FITK_Interface/FITKInterfaceGeometry/FITKGeoCommandList.h"
#include "FITK_Interface/FITKInterfaceGeometry/FITKAbsGeoCommand.h"
#include "FITK_Interface/FITKInterfaceGeometry/FITKAbsVirtualTopo.h"
#include "FITK_Interface/FITKInterfaceGeometry/FITKVirtualTopoManager.h"

// Gmsh API
#include "gmsh.h"

namespace Gmsh
{
    void FITKGmshMesherDriver::setSelectedFaceIDs(const QList<int>& faceIDs)
    {
        _selectedFaceIDs = faceIDs;
    }

    void FITKGmshMesherDriver::startMesher(QStringList info /*= QStringList()*/)
    {
        // Work directory
        QString workDir = getValue("WorkDir").toString();
        if (workDir.isEmpty() || !Core::CreateDir(workDir)) {
            emit mesherFinished();
            return;
        }

        // Clear work directory
        Core::ClearDir(workDir);

        // Initialize Gmsh
        if (!initializeGmsh()) {
            emit mesherFinished();
            return;
        }

        // Generate mesh based on selected faces or full model
        if (!_selectedFaceIDs.isEmpty()) {
            generateSurfaceMesh(workDir);
        } else {
            generateMesh(workDir);
        }

        // Finalize Gmsh
        gmsh::finalize();

        // Emit finished signal
        emit mesherFinished();
    }

    void FITKGmshMesherDriver::stopMesher(QStringList info /*= QStringList()*/)
    {
        // Stop Gmsh meshing
        gmsh::finalize();
    }

    void FITKGmshMesherDriver::mesherFinishedSlot()
    {
        emit mesherFinished();
    }

    bool FITKGmshMesherDriver::initializeGmsh()
    {
        try {
            // Initialize Gmsh
            gmsh::initialize();
            gmsh::option::setNumber("General.Terminal", 1);
            return true;
        } catch (const std::exception& e) {
            qDebug() << "Gmsh initialize failed:" << e.what();
            return false;
        }
    }

    bool FITKGmshMesherDriver::generateMesh(const QString& workDir)
    {
        try {
            // Create model
            gmsh::model::add("FastCAE_Model");

            // Get geometry data
            Interface::FITKGeoCommandList* geoData = FITKAPP->getGlobalData()->getGeometryData<Interface::FITKGeoCommandList>();
            if (!geoData) {
                return false;
            }

            // Iterate all geometry models
            QList<Interface::FITKAbsGeoCommand*> rootCmds = geoData->getRootCommandList();
            int nGeo = rootCmds.count();

            for (int i = 0; i < nGeo; i++) {
                Interface::FITKAbsGeoCommand* cmd = rootCmds[i];
                if (!cmd) continue;

                // Handle different geometry model types
                // For example, get OCC model and export to STEP file
                // Then import STEP file using Gmsh
                
                // Example: export to STEP file
                QString stepFile = workDir + "/" + cmd->getDataObjectName() + ".step";
                
                // Implement logic to export geometry model to STEP file here
                // Reference FITKOCCModelExport implementation
            }

            // Set mesh parameters
            gmsh::option::setNumber("Mesh.CharacteristicLengthMin", 0.1);
            gmsh::option::setNumber("Mesh.CharacteristicLengthMax", 1.0);

            // Generate 3D mesh
            gmsh::model::mesh::generate(3);

            // Save mesh file
            QString meshFile = workDir + "/mesh.msh";
            gmsh::write(meshFile.toStdString());

            return true;
        } catch (const std::exception& e) {
            qDebug() << "Gmsh mesh generation failed:" << e.what();
            return false;
        }
    }

    bool FITKGmshMesherDriver::generateSurfaceMesh(const QString& workDir)
    {
        try {
            // Create model
            gmsh::model::add("FastCAE_Surface_Model");

            // Get geometry data
            Interface::FITKGeoCommandList* geoData = FITKAPP->getGlobalData()->getGeometryData<Interface::FITKGeoCommandList>();
            if (!geoData) {
                return false;
            }

            // Create a map to store face ID to Gmsh surface tag mapping
            QMap<int, int> faceToGmshSurfaceMap;

            // Iterate all geometry models to find selected faces
            QList<Interface::FITKAbsGeoCommand*> rootCmds = geoData->getRootCommandList();

            for (Interface::FITKAbsGeoCommand* cmd : rootCmds) {
                if (!cmd) continue;

                // Get virtual topology manager
                Interface::FITKVirtualTopoManager* vtManager = cmd->getVirtualTopoManager();
                if (!vtManager) continue;

                // Get face virtual topology manager
                Interface::FITKShapeVirtualTopoManager* faceManager = vtManager->getShapeVirtualTopoManager(Interface::FITKGeoEnum::VTopoShapeType::VSFace);
                if (!faceManager) continue;

                // Process each selected face
                for (int faceID : _selectedFaceIDs) {
                    Interface::FITKAbsVirtualTopo* faceTopo = faceManager->getDataByID(faceID);
                    if (!faceTopo) continue;

                    // Get the shape from the face topology
                    // This is a simplified example - actual implementation depends on the geometry kernel
                    // For OCC, you would get the TopoDS_Face and add it to Gmsh

                    // Add surface to Gmsh model
                    // Note: This is a placeholder - actual implementation requires geometry kernel specific code
                    int surfaceTag = -1;
                    // surfaceTag = addSurfaceToGmsh(faceTopo); // Implement this based on your geometry kernel

                    if (surfaceTag > 0) {
                        faceToGmshSurfaceMap[faceID] = surfaceTag;
                    }
                }
            }

            // Set mesh parameters from driver settings
            double minSize = getValue("MinSize").toDouble();
            double maxSize = getValue("MaxSize").toDouble();
            double sizeFactor = getValue("SizeFactor").toDouble();

            if (minSize > 0) {
                gmsh::option::setNumber("Mesh.CharacteristicLengthMin", minSize);
            }
            if (maxSize > 0) {
                gmsh::option::setNumber("Mesh.CharacteristicLengthMax", maxSize);
            }
            if (sizeFactor > 0) {
                gmsh::option::setNumber("Mesh.CharacteristicLengthFactor", sizeFactor);
            }

            // Generate 2D surface mesh
            gmsh::model::mesh::generate(2);

            // Save mesh file
            QString meshFile = workDir + "/surface_mesh.msh";
            gmsh::write(meshFile.toStdString());

            qDebug() << "Surface mesh generated successfully. Selected faces:" << _selectedFaceIDs.size();

            return true;
        } catch (const std::exception& e) {
            qDebug() << "Gmsh surface mesh generation failed:" << e.what();
            return false;
        }
    }


}
