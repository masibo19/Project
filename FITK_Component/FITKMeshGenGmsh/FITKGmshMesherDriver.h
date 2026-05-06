/**
 *
 * @file FITKGmshMesherDriver.h
 * @brief Gmsh mesh driver declaration
 * @author LiBaojun (libaojunqd@foxmail.com)
 * @date 2024-07-18
 *
 */
#ifndef __FITK_MESHER_DRIVER_GMSH_H___
#define __FITK_MESHER_DRIVER_GMSH_H___

#include "FITKMeshGenGmshAPI.h"
#include "FITK_Interface/FITKInterfaceMeshGen/FITKAbstractMesherDriver.h"

namespace Gmsh
{
    /**
     * @brief Gmsh mesh driver
     * @author LiBaojun (libaojunqd@foxmail.com)
     * @date 2024-07-18
     */
    class FITKMeshGenGmshAPI FITKGmshMesherDriver : public Interface::FITKAbstractMesherDriver
    {
        Q_OBJECT
    public:
        /**
         * @brief Construct a new FITKGmshMesherDriver object
         * @author LiBaojun (libaojunqd@foxmail.com)
         * @date 2024-07-18
         */
        explicit FITKGmshMesherDriver() = default;
        /**
         * @brief Destroy the FITKGmshMesherDriver object
         * @author LiBaojun (libaojunqd@foxmail.com)
         * @date 2024-07-18
         */
        virtual ~FITKGmshMesherDriver() = default;
        /**
         * @brief Start meshing process
         * @param[i]  info           Additional information
         * @author LiBaojun (libaojunqd@foxmail.com)
         * @date 2024-07-18
         */
        virtual void startMesher(QStringList info = QStringList()) override;
        /**
         * @brief Stop meshing process
         * @param[i]  info           Additional information
         * @author LiBaojun (libaojunqd@foxmail.com)
         * @date 2024-07-18
         */
        virtual void stopMesher(QStringList info = QStringList()) override;

    private slots:
        /**
         * @brief Meshing finished slot
         * @author liuzhonghua (liuzhonghuaszch@163.com)
         * @date   2024-08-28
         */
        void mesherFinishedSlot();

    public:
        /**
         * @brief Set selected face IDs for surface mesh generation
         * @param faceIDs List of selected face IDs
         * @author LiBaojun (libaojunqd@foxmail.com)
         * @date 2024-07-18
         */
        void setSelectedFaceIDs(const QList<int>& faceIDs);

    private:
        /**
         * @brief Initialize Gmsh
         * @return bool Whether successful
         */
        bool initializeGmsh();
        /**
         * @brief Generate mesh
         * @param workDir Working directory
         * @return bool Whether successful
         */
        bool generateMesh(const QString& workDir);
        /**
         * @brief Generate surface mesh for selected faces
         * @param workDir Working directory
         * @return bool Whether successful
         */
        bool generateSurfaceMesh(const QString& workDir);

    private:
        QList<int> _selectedFaceIDs;
    };
}

#endif
