/**
 *
 * @file FITKGmshMeshProcessor.h
 * @brief Gmsh mesh processor
 * @author LiBaojun (libaojunqd@foxmail.com)
 * @date 2024-07-17
 *
 */
#ifndef _FITK_GMSH_MESH_PROCESSOR_H___
#define _FITK_GMSH_MESH_PROCESSOR_H___

#include "FITKMeshGenGmshAPI.h"
#include "FITK_Interface/FITKInterfaceMeshGen/FITKAbstractMeshProcessor.h"

namespace Gmsh
{
    /**
     * @brief Gmsh mesh processor
     * @author LiBaojun (libaojunqd@foxmail.com)
     * @date 2024-07-17
     */
    class FITKMeshGenGmshAPI FITKGmshMeshProcessor : public Interface::FITKAbstractMeshProcessor
    {
    public:
        /**
         * @brief Construct a new FITKGmshMeshProcessor object
         * @author LiBaojun (libaojunqd@foxmail.com)
         * @date 2024-07-17
         */
        explicit FITKGmshMeshProcessor();
        /**
         * @brief Destroy the FITKGmshMeshProcessor object
         * @author LiBaojun (libaojunqd@foxmail.com)
         * @date 2024-07-17
         */
        virtual ~FITKGmshMeshProcessor() override;

        /**
         * @brief Start mesh processing
         * @param info Additional information
         * @author LiBaojun (libaojunqd@foxmail.com)
         * @date 2024-07-17
         */
        virtual void start(QStringList info = QStringList()) override;

    private:
        /**
         * @brief Working directory
         * @author LiBaojun (libaojunqd@foxmail.com)
         * @date 2024-07-17
         */
        QString _workDir;
    };
}

#endif