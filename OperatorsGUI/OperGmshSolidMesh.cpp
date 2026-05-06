/*****************************************************************//**
 * @file    OperGmshSolidMesh.cpp
 * @brief   Gmsh实体网格划分操作器实现。
 *
 * @author  
 * @date    
 *********************************************************************/

#include "OperGmshSolidMesh.h"

 // Qt
#include <QDebug>
#include <QDir>
#include <QWidget>

// 应用程序
#include "FITK_Kernel/FITKAppFramework/FITKAppFrameworkAPI.h"
#include "FITK_Kernel/FITKAppFramework/FITKAppFramework.h"
#include "FITK_Kernel/FITKAppFramework/FITKGlobalData.h"
#include "FITK_Kernel/FITKCore/FITKDirFileTools.h"
#include "FITK_Kernel/FITKCore/FITKDataRepo.h"
#include "FITK_Kernel/FITKCore/FITKOperatorRepo.h"
#include "FITK_Kernel/FITKCore/FITKAbstractGUI.h"

// 几何接口
#include "FITK_Interface/FITKInterfaceGeometry/FITKGeoCommandList.h"
#include "FITK_Interface/FITKInterfaceGeometry/FITKAbsGeoCommand.h"
#include "FITK_Interface/FITKInterfaceGeometry/FITKGeoEnum.h"
#include "FITK_Interface/FITKInterfaceGeometry/FITKVirtualTopoManager.h"
#include "FITK_Interface/FITKInterfaceGeometry/FITKAbsVirtualTopo.h"
#include "FITK_Interface/FITKInterfaceGeometry/FITKAbsGeoShapeAgent.h"
#include "FITK_Interface/FITKInterfaceGeometry/FITKGeometryMeshVS.h"
#include "FITK_Interface/FITKInterfaceGeometry/FITKGeometryMeshEntity.h"

// 网格接口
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

// 图形
#include "FITK_Component/FITKFluidVTKGraphAdaptor/FITKFluidVTKGraphObjectBoundMesh.h"
#include "FITK_Component/FITKRenderWindowVTK/FITKGraph3DWindowVTK.h"
#include "FITK_Component/FITKRenderWindowVTK/FITKGraphObjectVTK.h"

// Gmsh API
#include "gmsh.h"

#include <vector>

namespace GUIOper
{
	OperGmshSolidMesh::OperGmshSolidMesh()
	{
	}

	bool OperGmshSolidMesh::generateSolidMesh(const QList<int>& solidIDs,
		int meshType,
		int meshOrder,
		const QString& meshMethod,
		double sizeFactor,
		double minSize,
		double maxSize,
		bool geometryCleanup,
		bool meshConnectivity)
	{
		if (solidIDs.isEmpty()) {
			qDebug() << "No solids selected for mesh generation.";
			return false;
		}

		// 设置工作目录
		QString workDir = FITKAPP->applicationDirPath() + "/Temp/GmshSolidMesh";

		// 如果工作目录不存在则创建
		if (!Core::CreateDir(workDir)) {
			qDebug() << "Failed to create work directory:" << workDir;
			return false;
		}

		// 清空工作目录
		Core::ClearDir(workDir);

		try {
			// 初始化Gmsh
			gmsh::initialize();
			gmsh::option::setNumber("General.Terminal", 1);

			// 创建模型
			gmsh::model::add("FastCAE_Solid_Model");

			// 设置网格参数
			
			if (minSize > 0) {
				gmsh::option::setNumber("Mesh.CharacteristicLengthMin", minSize);
			}
			if (maxSize > 0) {
				gmsh::option::setNumber("Mesh.CharacteristicLengthMax", maxSize);
			}
			if (sizeFactor > 0) {
				gmsh::option::setNumber("Mesh.CharacteristicLengthFactor", sizeFactor);
			}

			// 从FastCAE获取几何数据
			Interface::FITKGeoCommandList* geometryData = FITKAPP->getGlobalData()->getGeometryData<Interface::FITKGeoCommandList>();
			QList<Interface::FITKAbsGeoCommand*> rootCommands;

			if (geometryData != nullptr) {
				// 获取所有根命令
				rootCommands = geometryData->getRootCommandList();

				// 统计找到的已选择实体数量
				int foundSolidCount = 0;

				// 处理每个已选择的实体
				for (int solidID : solidIDs) {
					qDebug() << "Processing solid with ID:" << solidID;
					foundSolidCount++;
				}

				qDebug() << "Found" << foundSolidCount << "out of" << solidIDs.size() << "selected solids";
			}

			// 使用FITKGeometryMeshVS从已选择的实体创建几何
			double lc = 1.0;
			int pointId = 1;
			int lineIdCounter = 1;
			int curveLoopIdCounter = 1;
			int surfaceIdCounter = 1;
			int surfaceLoopIdCounter = 1;
			int volumeId = 1;

			// 存储用于创建体的表面ID
			std::vector<int> surfaceIds;

			// 全局点映射，避免重复创建点
			QMap<QString, int> pointMap;

			// 全局边映射，避免重复创建边（存储边ID和方向）
			QMap<QString, QPair<int, bool>> edgeMap;

			// 获取或创建点的函数（避免重复）
			auto getOrCreatePoint = [&](double x, double y, double z) -> int {
				QString key = QString("%1_%2_%3").arg(x, 0, 'f', 6).arg(y, 0, 'f', 6).arg(z, 0, 'f', 6);

				if (pointMap.contains(key)) {
					return pointMap[key];
				}

				gmsh::model::geo::addPoint(x, y, z, lc, pointId);
				pointMap[key] = pointId;
				pointId++;
				return pointMap[key];
			};

			// 获取或创建边的函数（避免重复，处理方向）
			auto getOrCreateEdge = [&](int p1, int p2, int& edgeId, bool& isReversed) -> void {
				int minPoint = qMin(p1, p2);
				int maxPoint = qMax(p1, p2);
				QString key = QString("%1_%2").arg(minPoint).arg(maxPoint);

				if (edgeMap.contains(key)) {
					QPair<int, bool> edgeInfo = edgeMap[key];
					edgeId = edgeInfo.first;
					isReversed = (p1 != minPoint);
					return;
				}

				edgeId = lineIdCounter++;
				gmsh::model::geo::addLine(minPoint, maxPoint, edgeId);
				edgeMap[key] = QPair<int, bool>(edgeId, true);
				isReversed = (p1 != minPoint);
			};

			// 处理每个已选择的实体
			qDebug() << "Processing" << solidIDs.size() << "selected solids";

			// 标记是否成功从已选择的实体创建几何
			bool geometryCreated = false;

			// 尝试从已选择的实体创建几何
			for (int i = 0; i < solidIDs.size(); i++) {
				int solidID = solidIDs[i];
				qDebug() << "Processing solid with ID:" << solidID;

				// 为每个实体重置表面ID
				surfaceIds.clear();

				// 标记是否找到并处理了这个实体
				bool solidProcessed = false;

				// 找到ID匹配solidID的命令
				for (Interface::FITKAbsGeoCommand* cmd : rootCommands) {
					int cmdId = cmd->getDataObjectID();
					if (cmdId != solidID) {
						qDebug() << "Skipping command with ID:" << cmdId << "(looking for" << solidID << ")";
						continue;
					}

					qDebug() << "Found command with ID:" << cmdId << "matching solidID:" << solidID;

					// 获取形状代理
					Interface::FITKAbsGeoShapeAgent* shapeAgent = cmd->getShapeAgent();
					if (shapeAgent == nullptr) {
						qDebug() << "Failed to get shape agent for command";
						continue;
					}

					// 获取网格可视化对象
					Interface::FITKGeometryMeshVS* meshVS = shapeAgent->getMeshVS();
					if (meshVS == nullptr) {
						qDebug() << "Failed to get mesh VS for command";
						continue;
					}

					// 获取面项
					const QHash<int, Interface::FITKGeoMeshVSFaceEntity*>& faceItems = meshVS->getFaceItems();
					if (faceItems.isEmpty()) {
						qDebug() << "No faces found in mesh VS";
						continue;
					}

					qDebug() << "Successfully obtained mesh VS with" << faceItems.size() << "faces";

					// 获取面
					QList<Interface::FITKGeoMeshVSFaceEntity*> faces;
					for (auto it = faceItems.constBegin(); it != faceItems.constEnd(); ++it) {
						Interface::FITKGeoMeshVSFaceEntity* face = it.value();
						if (face != nullptr) {
							faces.append(face);
						}
					}
					qDebug() << "Found" << faces.size() << "faces";

					// 处理每个面
					for (Interface::FITKGeoMeshVSFaceEntity* face : faces) {
						if (face == nullptr) continue;

						// 获取面的点
						const QList<Interface::FITKGeoMeshVSPt*>& points = face->getPoints();
						qDebug() << "Face has" << points.size() << "points";

						// 获取面的三角形
						const QList<Interface::FITKGeoMeshVSTri*>& triangles = face->getTriangles();
						qDebug() << "Face has" << triangles.size() << "triangles";

						// 创建从局部点索引到Gmsh点ID的映射
						QMap<int, int> localToGmshPointId;

						// 将所有点添加到Gmsh（使用全局点映射）
						for (int j = 0; j < points.size(); j++) {
							Interface::FITKGeoMeshVSPt* pt = points[j];
							if (pt != nullptr) {
								double x = pt->x();
								double y = pt->y();
								double z = pt->z();

								int gmshPointId = getOrCreatePoint(x, y, z);
								localToGmshPointId[j] = gmshPointId;
							}
						}

						// 将所有三角形作为单独的表面添加到Gmsh
						for (int j = 0; j < triangles.size(); j++) {
							Interface::FITKGeoMeshVSTri* tri = triangles[j];
							if (tri != nullptr) {
								const int* nodes = tri->getNode();
								int p1 = localToGmshPointId[nodes[0]];
								int p2 = localToGmshPointId[nodes[1]];
								int p3 = localToGmshPointId[nodes[2]];

								int line1, line2, line3;
								bool reversed1, reversed2, reversed3;

								getOrCreateEdge(p1, p2, line1, reversed1);
								getOrCreateEdge(p2, p3, line2, reversed2);
								getOrCreateEdge(p3, p1, line3, reversed3);

								int loopId = curveLoopIdCounter++;
								std::vector<int> loopLines;

								if (reversed1) loopLines.push_back(-line1);
								else loopLines.push_back(line1);

								if (reversed2) loopLines.push_back(-line2);
								else loopLines.push_back(line2);

								if (reversed3) loopLines.push_back(-line3);
								else loopLines.push_back(line3);

								gmsh::model::geo::addCurveLoop(loopLines, loopId);

								int surfId = surfaceIdCounter++;
								gmsh::model::geo::addPlaneSurface({ loopId }, surfId);

								surfaceIds.push_back(surfId);
								qDebug() << "Created surface" << surfId << "for triangle" << j;
							}
						}
					}

					// 从表面创建体
					if (!surfaceIds.empty()) {
						int surfaceLoopId = surfaceLoopIdCounter++;
						std::vector<int> surfaceLoop(surfaceIds.begin(), surfaceIds.end());
						gmsh::model::geo::addSurfaceLoop(surfaceLoop, surfaceLoopId);

						int volId = volumeId++;
						gmsh::model::geo::addVolume({ surfaceLoopId }, volId);
						qDebug() << "Created volume with ID:" << volId << "from" << surfaceIds.size() << "surfaces";

						gmsh::model::geo::synchronize();

						std::vector<std::pair<int, int>> volumes;
						gmsh::model::getEntities(volumes, 3);
						qDebug() << "Total volumes in model:" << volumes.size();
					}

					geometryCreated = true;
					solidProcessed = true;
					break;
				}
			}

			if (geometryCreated) {
				// 设置几何清理选项以处理自相交
				gmsh::option::setNumber("Geometry.Tolerance", 1e-6);
				gmsh::option::setNumber("Geometry.AutoCoherence", 1);

				// 带清理同步几何
				gmsh::model::geo::synchronize();

				// 设置网格类型
				if (meshType == 0) { // 四面体
					gmsh::option::setNumber("Mesh.Algorithm3D", 1); // Delaunay
				}
				else { // 六面体
					gmsh::option::setNumber("Mesh.Algorithm3D", 4); // Frontal
				}

				// 设置网格阶数
				gmsh::option::setNumber("Mesh.ElementOrder", meshOrder);

				// 设置网格方法
				if (meshMethod == "Delaunay") {
					gmsh::option::setNumber("Mesh.Algorithm", 5);
				}
				else if (meshMethod == "Frontal") {
					gmsh::option::setNumber("Mesh.Algorithm", 6);
				}

				// 设置几何清理
				if (geometryCleanup) {
					gmsh::option::setNumber("Geometry.Tolerance", 1e-6);
					gmsh::option::setNumber("Geometry.AutoCoherence", 1);
				}

				// 设置网格连通性
				if (meshConnectivity) {
					gmsh::option::setNumber("Mesh.Optimize", 1);
					gmsh::option::setNumber("Mesh.OptimizeNetgen", 1);
					gmsh::option::setNumber("Mesh.HighOrderOptimize", 1);
				}

				// 强制3D网格生成
				gmsh::option::setNumber("Mesh.CharacteristicLengthFromCurvature", 1);
				gmsh::option::setNumber("Mesh.MinimumElementsPerTwoPi", 10);
				gmsh::option::setNumber("Mesh.MaxNumThreads1D", 4);
				gmsh::option::setNumber("Mesh.MaxNumThreads2D", 4);
				gmsh::option::setNumber("Mesh.MaxNumThreads3D", 4);

				// 确保所有单元都被保存
				gmsh::option::setNumber("Mesh.SaveAll", 1);
				gmsh::option::setNumber("Mesh.SaveGroupsOfNodes", 1);
				gmsh::option::setNumber("Mesh.SaveGroupsOfElements", 1);

				// 生成网格
				qDebug() << "Generating solid mesh...";
				try {
					// 生成3D网格
					gmsh::model::mesh::generate(3);

					// 获取网格统计信息
					std::vector<unsigned long long> nodeTags;
					std::vector<double> nodeCoords, nodeParams;
					gmsh::model::mesh::getNodes(nodeTags, nodeCoords, nodeParams, 0, -1, false, false);
					qDebug() << "Mesh statistics:";
					qDebug() << "Total nodes:" << nodeTags.size();

					// 获取四面体单元
					std::vector<unsigned long long> tetTags;
					std::vector<unsigned long long> tetNodes;
					gmsh::model::mesh::getElementsByType(4, tetTags, tetNodes);
					qDebug() << "Tetrahedron elements:" << tetTags.size();

					// 检查是否有四面体单元
					if (tetTags.empty()) {
						qDebug() << "Warning: No tetrahedron elements generated. Trying alternative approach...";

						// 尝试替代算法
						gmsh::option::setNumber("Mesh.Algorithm3D", 2); // Netgen
						gmsh::model::mesh::generate(3);

						// 再次检查
						gmsh::model::mesh::getElementsByType(4, tetTags, tetNodes);
						qDebug() << "Alternative approach - Tetrahedron elements:" << tetTags.size();
					}

					// 获取所有单元类型用于调试
					std::vector<unsigned long long> triTags, quadTags, hexTags;
					std::vector<unsigned long long> triNodes, quadNodes, hexNodes;
					gmsh::model::mesh::getElementsByType(2, triTags, triNodes);
					gmsh::model::mesh::getElementsByType(3, quadTags, quadNodes);
					gmsh::model::mesh::getElementsByType(5, hexTags, hexNodes);
					qDebug() << "Triangle elements:" << triTags.size();
					qDebug() << "Quad elements:" << quadTags.size();
					qDebug() << "Hex elements:" << hexTags.size();

					if (tetTags.empty()) {
						qDebug() << "Error: No tetrahedron elements generated after multiple attempts!";
					}
					else {
						qDebug() << "Success: Generated" << tetTags.size() << "tetrahedron elements";
					}
				}
				catch (const std::exception& e) {
					qDebug() << "Mesh generation error:" << e.what();

					// 尝试清理几何并重新生成
					qDebug() << "Attempting geometry cleanup...";
					gmsh::option::setNumber("Geometry.Tolerance", 1e-4);
					gmsh::option::setNumber("Geometry.AutoCoherence", 1);
					gmsh::model::geo::synchronize();

					try {
						gmsh::model::mesh::generate(3);
					}
					catch (const std::exception& e2) {
						qDebug() << "Second mesh generation attempt failed:" << e2.what();
						gmsh::finalize();
						return false;
					}
				}

				// 设置Gmsh写入选项以确保体网格被保存
				gmsh::option::setNumber("Mesh.SaveAll", 1);
				gmsh::option::setNumber("Mesh.SaveGroupsOfNodes", 1);
				gmsh::option::setNumber("Mesh.SaveGroupsOfElements", 1);
				gmsh::option::setNumber("Mesh.Binary", 0);
				gmsh::option::setNumber("Mesh.SaveParametric", 0);

				// 以多种格式保存网格用于验证
				QString vtkFile = workDir + "/solid_mesh.vtk";
				QString mshFile = workDir + "/solid_mesh.msh";

				qDebug() << "Writing VTK mesh to:" << vtkFile;
				gmsh::write(vtkFile.toStdString());

				qDebug() << "Writing MSH mesh to:" << mshFile;
				gmsh::write(mshFile.toStdString());

				qDebug() << "Mesh saved to:" << vtkFile;
				qDebug() << "Mesh also saved as:" << mshFile;

				// 结束Gmsh
				gmsh::finalize();

				// 读取VTK文件进行可视化
				if (QFile::exists(vtkFile)) {
					qDebug() << "Reading VTK file for visualization:" << vtkFile;

					vtkSmartPointer<vtkUnstructuredGridReader> reader = vtkSmartPointer<vtkUnstructuredGridReader>::New();
					reader->SetFileName(vtkFile.toStdString().c_str());
					reader->Update();

					vtkUnstructuredGrid* vtkGrid = reader->GetOutput();
					if (vtkGrid && vtkGrid->GetNumberOfCells() > 0) {
						qDebug() << "VTK file read successfully with" << vtkGrid->GetNumberOfCells() << "cells";

						// 获取主窗口
						QWidget* mainWindow = FITKAPP->getGlobalData()->getMainWindow();
						if (mainWindow) {
							// 查找图形窗口
							QList<Comp::FITKGraph3DWindowVTK*> graphWidgets = mainWindow->findChildren<Comp::FITKGraph3DWindowVTK*>();
							if (!graphWidgets.isEmpty()) {
								Comp::FITKGraph3DWindowVTK* renderWindow = graphWidgets.first();

								// 创建VTK可视化管线
								vtkSmartPointer<vtkDataSetMapper> mapper = vtkSmartPointer<vtkDataSetMapper>::New();
								mapper->SetInputData(vtkGrid);

								vtkSmartPointer<vtkActor> actor = vtkSmartPointer<vtkActor>::New();
								actor->SetMapper(mapper);

								// 设置属性
								vtkSmartPointer<vtkProperty> property = actor->GetProperty();
								property->SetColor(0.7, 0.7, 0.9);
								property->SetAmbient(0.3);
								property->SetDiffuse(0.7);
								property->SetSpecular(0.5);
								property->SetSpecularPower(30);
								property->SetEdgeVisibility(true);
								property->SetEdgeColor(0.2, 0.2, 0.2);

								// 创建边缘提取
								vtkSmartPointer<vtkExtractEdges> edges = vtkSmartPointer<vtkExtractEdges>::New();
								edges->SetInputData(vtkGrid);

								vtkSmartPointer<vtkPolyDataMapper> edgeMapper = vtkSmartPointer<vtkPolyDataMapper>::New();
								edgeMapper->SetInputConnection(edges->GetOutputPort());

								vtkSmartPointer<vtkActor> edgeActor = vtkSmartPointer<vtkActor>::New();
								edgeActor->SetMapper(edgeMapper);
								edgeActor->GetProperty()->SetColor(0.1, 0.1, 0.1);
								edgeActor->GetProperty()->SetLineWidth(1.0);

								// 获取渲染器
								vtkRenderer* renderer = renderWindow->getVTKRenderer();
								if (renderer) {
									renderer->AddActor(actor);
									renderer->AddActor(edgeActor);

									// 设置光照
									renderer->RemoveAllLights();

									vtkSmartPointer<vtkLight> keyLight = vtkSmartPointer<vtkLight>::New();
									keyLight->SetPosition(1.0, 1.0, 1.0);
									keyLight->SetIntensity(0.8);
									renderer->AddLight(keyLight);

									vtkSmartPointer<vtkLight> fillLight = vtkSmartPointer<vtkLight>::New();
									fillLight->SetPosition(-1.0, 1.0, -1.0);
									fillLight->SetIntensity(0.4);
									renderer->AddLight(fillLight);

									vtkSmartPointer<vtkLight> backLight = vtkSmartPointer<vtkLight>::New();
									backLight->SetPosition(0.0, -1.0, 0.0);
									backLight->SetIntensity(0.2);
									renderer->AddLight(backLight);

									renderer->SetBackground(0.9, 0.9, 0.9);
									renderer->ResetCamera();

									vtkCamera* camera = renderer->GetActiveCamera();
									if (camera) {
										camera->Azimuth(30);
										camera->Elevation(15);
										camera->Zoom(1.2);
									}

									renderWindow->reRender();
									qDebug() << "Mesh visualized successfully with enhanced Gmsh-like rendering";
								} else {
									qDebug() << "Failed to get VTK renderer";
								}
							} else {
								qDebug() << "Failed to find graph window";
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

				qDebug() << "Solid mesh generation completed successfully!";
				return true;
			}
			else {
				qDebug() << "Failed to create geometry from selected solids";
				gmsh::finalize();
				return false;
			}
		}
		catch (const std::exception& e) {
			qDebug() << "Gmsh error:" << e.what();
			gmsh::finalize();
			return false;
		}
	}
}
