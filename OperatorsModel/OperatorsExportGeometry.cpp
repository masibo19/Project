#include "OperatorsExportGeometry.h"
#include "FITK_Kernel/FITKAppFramework/FITKAppFramework.h"
#include "FITK_Kernel/FITKAppFramework/FITKGlobalData.h"
#include "FITK_Kernel/FITKAppFramework/FITKAppSettings.h"
#include "FITK_Kernel/FITKAppFramework/FITKMessage.h"
#include "FITK_Component/FITKGeoCompOCC/FITKOCCModelExport.h"
#include <QFileDialog>

namespace ModelOper
{
    OperatorsExportGeometry::OperatorsExportGeometry()
    {
    }

    OperatorsExportGeometry::~OperatorsExportGeometry()
    {
    }

    bool OperatorsExportGeometry::execGUI()
    {
        this->clearArgs();
        
        QWidget* mw = FITKAPP->getGlobalData()->getMainWindow();
        
        AppFrame::FITKAppSettings* settings = FITKAPP->getAppSettings();
        QString wk = settings ? settings->getWorkingDir() : QString();
        
        QFileDialog dlg(mw, QObject::tr("Export Geometry"), wk, 
            "STEP Files (*.stp *.step)");
        dlg.setAcceptMode(QFileDialog::AcceptSave);
        dlg.show();
        
        bool accept = false;
        QEventLoop loop;
        connect(&dlg, &QFileDialog::accepted, [&] {loop.quit(); accept = true;});
        connect(&dlg, &QFileDialog::rejected, [&] {loop.quit(); accept = false;});
        loop.exec();
        
        if (!accept) return false;
        
        QStringList files = dlg.selectedFiles();
        if (files.isEmpty()) return false;
        
        QString fileName = files.at(0);
        if (fileName.isEmpty()) return false;
        
        // Auto add file extension if not present
        if (!fileName.contains(".", Qt::CaseInsensitive)) {
            fileName += ".step";
        }
        
        this->setArgs("FileName", fileName);
        return true;
    }

    bool OperatorsExportGeometry::execProfession()
    {
        QString fileName;
        bool ok = this->argValue<QString>("FileName", fileName);
        if (!ok || fileName.isEmpty()) return false;
        
        OCC::FITKOCCModelExport* exportCmd = new OCC::FITKOCCModelExport();
        exportCmd->setFileName(fileName);
        
        bool success = exportCmd->update();
        
        if (success) {
            AppFrame::FITKMessageNormal(QString(tr("Export geometry to %1")).arg(fileName));
        } else {
            AppFrame::FITKMessageError(QString(tr("Failed to export geometry to %1")).arg(fileName));
        }
        
        delete exportCmd;
        return success;
    }

    void OperatorsExportGeometry::exportThreadFinishedSlot(bool status)
    {
        Q_UNUSED(status)
    }
}
