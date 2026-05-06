#ifndef __OPERATORSFLUID_H__
#define __OPERATORSFLUID_H__

#include "OperManagerBase.h"
#include "FITK_Kernel/FITKCore/FITKOperatorRepo.h"

namespace ModelOper
{
    class OperatorsFluid : public OperManagerBase
    {
    public:
        OperatorsFluid();
        ~OperatorsFluid();

        virtual bool execGUI() override;
        virtual bool execProfession() override;
    };

    // 按钮注册相关操作
    Register2FITKOperatorRepo(actionFluidfield, OperatorsFluid);
    Register2FITKOperatorRepo(actionBoundarySet, OperatorsFluid);
    Register2FITKOperatorRepo(actionMeshQuality, OperatorsFluid);
}

#endif // !__OPERATORSFLUID_H__