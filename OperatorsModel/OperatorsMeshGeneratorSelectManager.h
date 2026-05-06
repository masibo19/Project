/**
 * 
 * @file OperatorsMeshGeneratorSelectManager.h
 * @brief 网格生成器选择操作器
 * @author LiBaojun (libaojunqd@foxmail.com)
 * @date 2024-07-17
 * 
 */
#ifndef _OperatorsMeshGeneratorSelectManager_H
#define _OperatorsMeshGeneratorSelectManager_H

#include "OperManagerBase.h"

namespace ModelOper
{
    /**
     * @brief 网格生成器选择操作器
     * @author LiBaojun (libaojunqd@foxmail.com)
     * @date 2024-07-17
     */
    class OperatorsMeshGeneratorSelectManager :public OperManagerBase
    {
        Q_OBJECT;
    public:
        /**
         * @brief Construct a new Operators Mesh Generator Select Manager object
         * @author LiBaojun (libaojunqd@foxmail.com)
         * @date 2024-07-17
         */
        OperatorsMeshGeneratorSelectManager();
        /**
         * @brief Destroy the Operators Mesh Generator Select Manager object
         * @author LiBaojun (libaojunqd@foxmail.com)
         * @date 2024-07-17
         */
        ~OperatorsMeshGeneratorSelectManager();
        /**
         * @brief 执行
         * @return true 成功
         * @return false 失败
         * @author LiBaojun (libaojunqd@foxmail.com)
         * @date 2024-07-17
         */
        virtual bool execGUI();
        /**
         * @brief 执行结果处理
         * @return true 成功
         * @return false 失败
         * @author LiBaojun (libaojunqd@foxmail.com)
         * @date 2024-07-17
         */
        virtual bool execProfession();
    };

    // 按钮注册相关操作
    Register2FITKOperatorRepo(actionMeshGeneratorSelect, OperatorsMeshGeneratorSelectManager);
}

#endif
