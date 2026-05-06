/*****************************************************************//**
 * @file    OperGmshSurfaceMesh.h
 * @brief   Gmsh曲面网格划分操作器。
 *
 * @author  LiBaojun (libaojunqd@foxmail.com)
 * @date    2024-07-18
 *********************************************************************/

#ifndef _OPERGMSHSURFACEMESH_H__
#define _OPERGMSHSURFACEMESH_H__

#include "OperatorsGUIAPI.h"
#include "FITK_Kernel/FITKCore/FITKAbstractOperator.h"
#include "FITK_Kernel/FITKCore/FITKOperatorRepo.h"

namespace GUIOper
{
    /**
     * @brief   Gmsh曲面网格划分操作器。
     * @author  LiBaojun (libaojunqd@foxmail.com)
     * @date    2024-07-18
     */
    class OperatorsGUIAPI OperGmshSurfaceMesh : public Core::FITKAbstractOperator
    {
        Q_OBJECT

    public:
        /**
         * @brief   构造函数。
         * @author  LiBaojun (libaojunqd@foxmail.com)
         * @date    2024-07-18
         */
        explicit OperGmshSurfaceMesh();

        /**
         * @brief   析构函数。
         * @author  LiBaojun (libaojunqd@foxmail.com)
         * @date    2024-07-18
         */
        ~OperGmshSurfaceMesh() = default;

        /**
         * @brief   执行Gmsh曲面网格划分。
         * @param   faceIDs：选择的曲面ID列表
         * @param   meshType：网格类型（0-三角形，1-四边形）
         * @param   meshOrder：网格阶数（1-一阶，2-二阶）
         * @param   meshMethod：网格方法
         * @param   sizeFactor：尺寸因子
         * @param   minSize：最小单元尺寸
         * @param   maxSize：最大单元尺寸
         * @param   smoothIterations：光滑迭代次数
         * @param   geometryCleanup：是否启用几何清理
         * @param   meshConnectivity：是否启用网格连贯
         * @return  是否执行成功
         * @author  LiBaojun (libaojunqd@foxmail.com)
         * @date    2024-07-18
         */
        bool generateSurfaceMesh(const QList<int>& faceIDs,
                                 int meshType,
                                 int meshOrder,
                                 const QString& meshMethod,
                                 double sizeFactor,
                                 double minSize,
                                 double maxSize,
                                 int smoothIterations,
                                 bool geometryCleanup,
                                 bool meshConnectivity);

    signals:
        /**
         * @brief   网格划分完成信号。
         * @author  LiBaojun (libaojunqd@foxmail.com)
         * @date    2024-07-18
         */
        void meshGenerationFinished(bool success);

    };

    Register2FITKOperatorRepo(GmshSurfaceMesh, OperGmshSurfaceMesh);

}  // namespace GUIOper

#endif  // _OPERGMSHSURFACEMESH_H__
