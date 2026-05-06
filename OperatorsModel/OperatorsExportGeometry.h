#ifndef _OperatorsExportGeometry_H
#define _OperatorsExportGeometry_H

#include "OperManagerBase.h"

namespace ModelOper
{
    class OperatorsExportGeometry : public Core::FITKActionOperator
    {
        Q_OBJECT
    public:
        OperatorsExportGeometry();
        ~OperatorsExportGeometry();

        virtual bool execGUI();

        virtual bool execProfession();

    private slots:
        void exportThreadFinishedSlot(bool status);
    };

    Register2FITKOperatorRepo(actionExportGeometry, OperatorsExportGeometry);
}

#endif
