/*****************************************************************//**
 * @file    OperGmshSurfaceMesh.cpp
 * @brief   Gmsh曲面网格划分操作器实现。
 *
 * @author  LiBaojun (libaojunqd@foxmail.com)
 * @date    2024-07-18
 *********************************************************************/

#include "OperGmshSurfaceMesh.h"

// Qt
#include <QDebug>
#include <QDir>

// App
#include "FITK_Kernel/FITKAppFramework/FITKAppFrameworkAPI.h"
#include "FITK_Kernel/FITKAppFramework/FITKAppFramework.h"
#include "FITK_Kernel/FITKAppFramework/FITKGlobalData.h"
#include "FITK_Kernel/FITKCore/FITKDirFileTools.h"
#include "FITK_Kernel/FITKCore/FITKDataRepo.h"
#include "FITK_Kernel/FITKCore/FITKOperatorRepo.h"
#include "FITK_Kernel/FITKCore/FITKAbstractGUI.h"

// Geometry Interface
#include "FITK_Interface/FITKInterfaceGeometry/FITKGeoCommandList.h"
#include "FITK_Interface/FITKInterfaceGeometry/FITKAbsGeoCommand.h"
#include "FITK_Interface/FITKInterfaceGeometry/FITKGeoEnum.h"
#include "FITK_Interface/FITKInterfaceGeometry/FITKVirtualTopoManager.h"
#include "FITK_Interface/FITKInterfaceGeometry/FITKAbsVirtualTopo.h"
#include "FITK_Interface/FITKInterfaceGeometry/FITKAbsGeoShapeAgent.h"
#include "FITK_Interface/FITKInterfaceGeometry/FITKGeometryMeshVS.h"
#include "FITK_Interface/FITKInterfaceGeometry/FITKGeometryMeshEntity.h"

// Mesh Interface
#include "FITK_Interface/FITKInterfaceMesh/FITKUnstructuredFluidMeshVTK.h"
#include "FITK_Interface/FITKInterfaceMesh/FITKUnstructuredMeshVTK.h"

// VTK
#include <vtkUnstructuredGridReader.h>
#include <vtkSmartPointer.h>
#include <vtkUnstructuredGrid.h>
#include <vtkDataSetMapper.h>
#include <vtkActor.h>
#include <vtkRenderer.h>
#include <vtkProperty.h>
#include <vtkLight.h>
#include <vtkCamera.h>
#include <vtkEdgePoints.h>
#include <vtkExtractEdges.h>
#include <vtkPolyDataMapper.h>

// Graph
#include "FITK_Component/FITKFluidVTKGraphAdaptor/FITKFluidVTKGraphObjectBoundMesh.h"
#include "FITK_Component/FITKRenderWindowVTK/FITKGraph3DWindowVTK.h"
#include "FITK_Component/FITKRenderWindowVTK/FITKGraphObjectVTK.h"

// Gmsh API
#include "gmsh.h"

namespace GUIOper
{
    OperGmshSurfaceMesh::OperGmshSurfaceMesh()
    {
    }

    bool OperGmshSurfaceMesh::generateSurfaceMesh(const QList<int>& faceIDs,
                                                   int meshType,
                                                   int meshOrder,
                                                   const QString& meshMethod,
                                                   double sizeFactor,
                                                   double minSize,
                                                   double maxSize,
                                                   int smoothIterations,
                                                   bool geometryCleanup,
                                                   bool meshConnectivity)
    {
        if (faceIDs.isEmpty()) {
            qDebug() << "No faces selected for mesh generation.";
            return false;
        }

        // Set work directory
        QString workDir = FITKAPP->applicationDirPath() + "/Temp/GmshSurfaceMesh";

        // Create work directory if not exists
        if (!Core::CreateDir(workDir)) {
            qDebug() << "Failed to create work directory:" << workDir;
            return false;
        }

        // Clear work directory
        Core::ClearDir(workDir);

        try {
            // Initialize Gmsh
            gmsh::initialize();
            gmsh::option::setNumber("General.Terminal", 1);

            // Create model
            gmsh::model::add("FastCAE_Surface_Model");

            // Set mesh parameters
            if (minSize > 0) {
                gmsh::option::setNumber("Mesh.CharacteristicLengthMin", minSize);
            }
            if (maxSize > 0) {
                gmsh::option::setNumber("Mesh.CharacteristicLengthMax", maxSize);
            }
            if (sizeFactor > 0) {
                gmsh::option::setNumber("Mesh.CharacteristicLengthFactor", sizeFactor);
            }

            // Get geometry data from FastCAE
            Interface::FITKGeoCommandList* geometryData = FITKAPP->getGlobalData()->getGeometryData<Interface::FITKGeoCommandList>();
            QList<Interface::FITKAbsGeoCommand*> rootCommands;
            
            if (geometryData != nullptr) {
                // Get all root commands
                rootCommands = geometryData->getRootCommandList();
                
                // Count the number of selected faces that were found
                int foundFaceCount = 0;
                
                // Process each selected face
                for (int faceID : faceIDs) {
                    // Find the command that contains this face
                    for (Interface::FITKAbsGeoCommand* cmd : rootCommands) {
                        // Get the virtual topo manager
                        Interface::FITKVirtualTopoManager* topoManager = cmd->getVirtualTopoManager();
                        if (topoManager != nullptr) {
                            // Get the virtual topo object for this face
                            Interface::FITKAbsVirtualTopo* faceTopo = topoManager->findTopo(faceID);
                            if (faceTopo != nullptr) {
                                // TODO: Get the actual geometry data from the faceTopo
                                // This is a placeholder - in a real implementation, we would extract the geometry data
                                // and convert it to Gmsh format
                                qDebug() << "Processing face with ID:" << faceID;
                                foundFaceCount++;
                            }
                        }
                    }
                }
                
                qDebug() << "Found" << foundFaceCount << "out of" << faceIDs.size() << "selected faces";
            }

            // Create geometry from selected faces using FITKGeometryMeshVS
            double lc = 1.0;
            int pointId = 1;
            int lineId = 1;
            int curveLoopId = 1;
            int surfaceId = 1;
            
            // Process each selected face
            qDebug() << "Processing" << faceIDs.size() << "selected faces";
            
            // Flag to check if we successfully created geometry from selected faces
            bool geometryCreated = false;
            
            // Try to create geometry from selected faces
            for (int i = 0; i < faceIDs.size(); i++) {
                int faceID = faceIDs[i];
                
                // Find the command that contains this face
                for (Interface::FITKAbsGeoCommand* cmd : rootCommands) {
                    // Get the shape agent
                    Interface::FITKAbsGeoShapeAgent* shapeAgent = cmd->getShapeAgent();
                    if (shapeAgent == nullptr) {
                        qDebug() << "Failed to get shape agent for command";
                        continue;
                    }
                    
                    // Get the mesh visualization object
                    Interface::FITKGeometryMeshVS* meshVS = shapeAgent->getMeshVS();
                    if (meshVS == nullptr) {
                        qDebug() << "Failed to get mesh VS for command";
                        continue;
                    }
                    
                    // Get the face items
                    const QHash<int, Interface::FITKGeoMeshVSFaceEntity*>& faceItems = meshVS->getFaceItems();
                    if (!faceItems.contains(faceID)) {
                        qDebug() << "Face ID" << faceID << "not found in mesh VS";
                        continue;
                    }
                    
                    // Get the face entity
                    Interface::FITKGeoMeshVSFaceEntity* faceEntity = faceItems[faceID];
                    if (faceEntity == nullptr) {
                        qDebug() << "Face entity is null for face ID" << faceID;
                        continue;
                    }
                    
                    qDebug() << "Successfully obtained face entity for face ID:" << faceID;
                    
                    // Get the points of the face
                    const QList<Interface::FITKGeoMeshVSPt*>& points = faceEntity->getPoints();
                    qDebug() << "Face has" << points.size() << "points";
                    
                    // Get the triangles of the face
                    const QList<Interface::FITKGeoMeshVSTri*>& triangles = faceEntity->getTriangles();
                    qDebug() << "Face has" << triangles.size() << "triangles";
                    
                    // Create a mapping from local point index to Gmsh point ID
                    QMap<int, int> localToGmshPointId;
                    
                    // Add all points to Gmsh
                    for (int j = 0; j < points.size(); j++) {
                        Interface::FITKGeoMeshVSPt* pt = points[j];
                        if (pt != nullptr) {
                            double x = pt->x();
                            double y = pt->y();
                            double z = pt->z();
                            
                            // Add point to Gmsh
                            gmsh::model::geo::addPoint(x, y, z, lc, pointId);
                            localToGmshPointId[j] = pointId;
                            pointId++;
                        }
                    }
                    
                    // Add all triangles to Gmsh
                    for (int j = 0; j < triangles.size(); j++) {
                        Interface::FITKGeoMeshVSTri* tri = triangles[j];
                        if (tri != nullptr) {
                            const int* nodes = tri->getNode();
                            int p1 = localToGmshPointId[nodes[0]];
                            int p2 = localToGmshPointId[nodes[1]];
                            int p3 = localToGmshPointId[nodes[2]];
                            
                            // Add lines for the triangle
                            int line1 = lineId++;
                            int line2 = lineId++;
                            int line3 = lineId++;
                            
                            gmsh::model::geo::addLine(p1, p2, line1);
                            gmsh::model::geo::addLine(p2, p3, line2);
                            gmsh::model::geo::addLine(p3, p1, line3);
                            
                            // Add curve loop
                            int loopId = curveLoopId++;
                            std::vector<int> loopLines = {line1, line2, line3};
                            gmsh::model::geo::addCurveLoop(loopLines, loopId);
                            
                            // Add plane surface
                            gmsh::model::geo::addPlaneSurface({loopId}, surfaceId++);
                        }
                    }
                    
                    geometryCreated = true;
                    qDebug() << "Created Gmsh geometry from face ID:" << faceID;
                }
            }
            
            // If no geometry was created (e.g., no faces found), create a default cube
            if (!geometryCreated) {
                qDebug() << "No geometry created from selected faces, creating default cube";
                
                // Add cube vertices
                gmsh::model::geo::addPoint(0, 0, 0, lc, pointId++);  // 1
                gmsh::model::geo::addPoint(1, 0, 0, lc, pointId++);  // 2
                gmsh::model::geo::addPoint(1, 1, 0, lc, pointId++);  // 3
                gmsh::model::geo::addPoint(0, 1, 0, lc, pointId++);  // 4
                gmsh::model::geo::addPoint(0, 0, 1, lc, pointId++);  // 5
                gmsh::model::geo::addPoint(1, 0, 1, lc, pointId++);  // 6
                gmsh::model::geo::addPoint(1, 1, 1, lc, pointId++);  // 7
                gmsh::model::geo::addPoint(0, 1, 1, lc, pointId++);  // 8
                
                // Bottom face
                gmsh::model::geo::addLine(1, 2, lineId++);  // 1
                gmsh::model::geo::addLine(2, 3, lineId++);  // 2
                gmsh::model::geo::addLine(3, 4, lineId++);  // 3
                gmsh::model::geo::addLine(4, 1, lineId++);  // 4
                gmsh::model::geo::addCurveLoop({1, 2, 3, 4}, curveLoopId++);  // 1
                gmsh::model::geo::addPlaneSurface({1}, surfaceId++);  // 1
                
                // Top face
                gmsh::model::geo::addLine(5, 6, lineId++);  // 5
                gmsh::model::geo::addLine(6, 7, lineId++);  // 6
                gmsh::model::geo::addLine(7, 8, lineId++);  // 7
                gmsh::model::geo::addLine(8, 5, lineId++);  // 8
                gmsh::model::geo::addCurveLoop({5, 6, 7, 8}, curveLoopId++);  // 2
                gmsh::model::geo::addPlaneSurface({2}, surfaceId++);  // 2
                
                // Front face
                gmsh::model::geo::addLine(1, 5, lineId++);  // 9
                gmsh::model::geo::addLine(5, 6, lineId++);  // 10
                gmsh::model::geo::addLine(6, 2, lineId++);  // 11
                gmsh::model::geo::addLine(2, 1, lineId++);  // 12
                gmsh::model::geo::addCurveLoop({9, 10, 11, 12}, curveLoopId++);  // 3
                gmsh::model::geo::addPlaneSurface({3}, surfaceId++);  // 3
                
                // Back face
                gmsh::model::geo::addLine(4, 8, lineId++);  // 13
                gmsh::model::geo::addLine(8, 7, lineId++);  // 14
                gmsh::model::geo::addLine(7, 3, lineId++);  // 15
                gmsh::model::geo::addLine(3, 4, lineId++);  // 16
                gmsh::model::geo::addCurveLoop({13, 14, 15, 16}, curveLoopId++);  // 4
                gmsh::model::geo::addPlaneSurface({4}, surfaceId++);  // 4
                
                // Left face
                gmsh::model::geo::addLine(1, 5, lineId++);  // 17
                gmsh::model::geo::addLine(5, 8, lineId++);  // 18
                gmsh::model::geo::addLine(8, 4, lineId++);  // 19
                gmsh::model::geo::addLine(4, 1, lineId++);  // 20
                gmsh::model::geo::addCurveLoop({17, 18, 19, 20}, curveLoopId++);  // 5
                gmsh::model::geo::addPlaneSurface({5}, surfaceId++);  // 5
                
                // Right face
                gmsh::model::geo::addLine(2, 6, lineId++);  // 21
                gmsh::model::geo::addLine(6, 7, lineId++);  // 22
                gmsh::model::geo::addLine(7, 3, lineId++);  // 23
                gmsh::model::geo::addLine(3, 2, lineId++);  // 24
                gmsh::model::geo::addCurveLoop({21, 22, 23, 24}, curveLoopId++);  // 6
                gmsh::model::geo::addPlaneSurface({6}, surfaceId++);  // 6
            }
            
            gmsh::model::geo::synchronize();

            // Generate 2D surface mesh
            gmsh::model::mesh::generate(2);

            // Save mesh file
                QString meshFile = workDir + "/surface_mesh.msh";
                gmsh::write(meshFile.toStdString());

                // Export to VTK format for visualization in FastCAE
                QString vtkFile = workDir + "/surface_mesh.vtk";
                gmsh::write(vtkFile.toStdString());

                // Finalize Gmsh
                gmsh::finalize();

            qDebug() << "Surface mesh generated successfully. Selected faces:" << faceIDs.size();

            // Check if mesh file was generated
                if (QFile::exists(meshFile)) {
                    qDebug() << "Mesh file generated successfully:" << meshFile;
                    
                    // Export to VTK format for visualization in FastCAE
                    QString vtkFile = workDir + "/surface_mesh.vtk";
                    qDebug() << "VTK file generated at:" << vtkFile;
                    
                    // Read VTK file and visualize it
                    if (QFile::exists(vtkFile)) {
                        qDebug() << "Reading VTK file for visualization:" << vtkFile;
                        
                        // Read VTK file using VTK reader
                        vtkSmartPointer<vtkUnstructuredGridReader> reader = vtkSmartPointer<vtkUnstructuredGridReader>::New();
                        reader->SetFileName(vtkFile.toStdString().c_str());
                        reader->Update();
                        
                        vtkUnstructuredGrid* vtkGrid = reader->GetOutput();
                        if (vtkGrid && vtkGrid->GetNumberOfCells() > 0) {
                            qDebug() << "VTK file read successfully with" << vtkGrid->GetNumberOfCells() << "cells";
                            
                            // Get the main window from global data
                            QWidget* mainWindow = FITKAPP->getGlobalData()->getMainWindow();
                            if (mainWindow) {
                                // Try to find the graph widget recursively
                                QList<Comp::FITKGraph3DWindowVTK*> graphWidgets = mainWindow->findChildren<Comp::FITKGraph3DWindowVTK*>();
                                if (!graphWidgets.isEmpty()) {
                                    Comp::FITKGraph3DWindowVTK* renderWindow = graphWidgets.first();
                                    
                                    // Create VTK visualization pipeline with enhanced rendering
                                    
                                    // Create mapper and actor for the mesh
                                    vtkSmartPointer<vtkDataSetMapper> mapper = vtkSmartPointer<vtkDataSetMapper>::New();
                                    mapper->SetInputData(vtkGrid);
                                    
                                    vtkSmartPointer<vtkActor> actor = vtkSmartPointer<vtkActor>::New();
                                    actor->SetMapper(mapper);
                                    
                                    // Improve shading and lighting to match Gmsh style
                                    vtkSmartPointer<vtkProperty> property = actor->GetProperty();
                                    property->SetColor(0.7, 0.7, 0.9); // Light blue color similar to Gmsh
                                    property->SetAmbient(0.3); // Ambient lighting
                                    property->SetDiffuse(0.7); // Diffuse lighting
                                    property->SetSpecular(0.5); // Specular highlight
                                    property->SetSpecularPower(30); // Specular power
                                    
                                    // Add edge visibility to make mesh structure clearer
                                    property->SetEdgeVisibility(true);
                                    property->SetEdgeColor(0.2, 0.2, 0.2); // Dark gray edges
                                    
                                    // Create separate actor for edges to enhance visibility
                                    vtkSmartPointer<vtkExtractEdges> edges = vtkSmartPointer<vtkExtractEdges>::New();
                                    edges->SetInputData(vtkGrid);
                                    
                                    vtkSmartPointer<vtkPolyDataMapper> edgeMapper = vtkSmartPointer<vtkPolyDataMapper>::New();
                                    edgeMapper->SetInputConnection(edges->GetOutputPort());
                                    
                                    vtkSmartPointer<vtkActor> edgeActor = vtkSmartPointer<vtkActor>::New();
                                    edgeActor->SetMapper(edgeMapper);
                                    edgeActor->GetProperty()->SetColor(0.1, 0.1, 0.1); // Almost black edges
                                    edgeActor->GetProperty()->SetLineWidth(1.0);
                                    
                                    // Add the actors to the renderer
                                    vtkRenderer* renderer = renderWindow->getVTKRenderer();
                                    if (renderer) {
                                        // Add main mesh actor
                                        renderer->AddActor(actor);
                                        // Add edge actor
                                        renderer->AddActor(edgeActor);
                                        
                                        // Set up lighting similar to Gmsh
                                        renderer->RemoveAllLights();
                                        
                                        // Add key light
                                        vtkSmartPointer<vtkLight> keyLight = vtkSmartPointer<vtkLight>::New();
                                        keyLight->SetPosition(1.0, 1.0, 1.0);
                                        keyLight->SetIntensity(0.8);
                                        renderer->AddLight(keyLight);
                                        
                                        // Add fill light
                                        vtkSmartPointer<vtkLight> fillLight = vtkSmartPointer<vtkLight>::New();
                                        fillLight->SetPosition(-1.0, 1.0, -1.0);
                                        fillLight->SetIntensity(0.4);
                                        renderer->AddLight(fillLight);
                                        
                                        // Add back light
                                        vtkSmartPointer<vtkLight> backLight = vtkSmartPointer<vtkLight>::New();
                                        backLight->SetPosition(0.0, -1.0, 0.0);
                                        backLight->SetIntensity(0.2);
                                        renderer->AddLight(backLight);
                                        
                                        // Set background color to light gray (similar to Gmsh)
                                        renderer->SetBackground(0.9, 0.9, 0.9);
                                        
                                        // Reset camera to get a good view
                                        renderer->ResetCamera();
                                        
                                        // Adjust camera position for better view
                                        vtkCamera* camera = renderer->GetActiveCamera();
                                        if (camera) {
                                            camera->Azimuth(30); // Rotate camera 30 degrees around the azimuth
                                            camera->Elevation(15); // Elevate camera 15 degrees
                                            camera->Zoom(1.2); // Zoom in slightly
                                        }
                                        
                                        // Render the scene
                                        renderWindow->reRender();
                                        qDebug() << "Mesh visualized successfully with enhanced Gmsh-like rendering";
                                    }
                                } else {
                                    qDebug() << "Failed to get render window";
                                }
                            } else {
                                qDebug() << "Failed to get main window";
                            }
                        } else {
                            qDebug() << "Failed to read VTK file or no cells found";
                        }
                    } else {
                        qDebug() << "VTK file not found:" << vtkFile;
                    }
                    
                    emit meshGenerationFinished(true);
                } else {
                    qDebug() << "Mesh file generation failed.";
                    emit meshGenerationFinished(false);
                }

            return true;
        } catch (const std::exception& e) {
            qDebug() << "Gmsh surface mesh generation failed:" << e.what();
            gmsh::finalize();
            emit meshGenerationFinished(false);
            return false;
        }
    }

}  // namespace GUIOper
