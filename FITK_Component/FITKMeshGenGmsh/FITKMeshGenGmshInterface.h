/**
 *
 * @file FITKMeshGenGmshInterface.h
 * @brief Gmsh mesh generation interface
 * @author LiBaojun (libaojunqd@foxmail.com)
 * @date 2024-07-17
 *
 */
#ifndef _FITK_MESHGEN_GMSH_INTERFACE_H___
#define _FITK_MESHGEN_GMSH_INTERFACE_H___

#include "FITKMeshGenGmshAPI.h"
#include "FITK_Kernel/FITKAppFramework/FITKComponentInterface.h"

namespace Gmsh
{
    /**
     * @brief Gmsh mesh generation component interface
     * @author LiBaojun (libaojunqd@foxmail.com)
     * @date 2024-07-17
     */
    class FITKMeshGenGmshAPI FITKMeshGenGmshInterface :
        public AppFrame::FITKComponentInterface
    {
    public:
        /**
         * @brief Construct a new FITKMeshGenGmshInterface object
         * @author LiBaojun (libaojunqd@foxmail.com)
         * @date 2024-07-17
         */
        explicit FITKMeshGenGmshInterface();
        /**
         * @brief Destroy the FITKMeshGenGmshInterface object
         * @author LiBaojun (libaojunqd@foxmail.com)
         * @date 2024-07-17
         */
        virtual ~FITKMeshGenGmshInterface() = default;

        /**
        * @brief Get component name, cannot be repeated  return "FITKMeshGenGmsh"
        * @return QString
        * @author LiBaojun (libaojunqd@foxmail.com)
        * @date 2024-03-04
        */
        virtual QString getComponentName() override;

        /**
         * @brief Execute read or write
         * @author LiBaojun (libaojunqd@foxmail.com)
         * @date 2024-03-07
         */
        virtual bool exec(const int indexPort) override;

    };
}

#endif
