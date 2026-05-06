#include "SwitchParaViewDialog.h"
#include "ui_SwitchParaViewDialog.h"
#include "ParaViewDriver.h"
#include "ParaViewInputInfo.h"
#include "OperatorsInterface/GraphEventOperator.h"
#include "OperatorsInterface/ParaWidgetInterfaceOperator.h"
#include "FITK_Kernel/FITKCore/FITKOperatorRepo.h"
#include "FITK_Kernel/FITKAppFramework/FITKAppFramework.h"
#include "FITK_Kernel/FITKAppFramework/FITKGlobalData.h"
#include "FITK_Kernel/FITKAppFramework/FITKAppSettings.h"
#include "FITK_Kernel/FITKAppFramework/FITKProgramTaskManager.h"
#include "FITK_Kernel/FITKCore/FITKDirFileTools.h"

#include <QJsonObject>
#include <QJsonDocument>
#include <QFileDialog>
#include <QDebug>


namespace GUI
{
    SwitchParaViewDialog::SwitchParaViewDialog(EventOper::ParaWidgetInterfaceOperator * oper) :
        GUIDialogBase(FITKAPP->getGlobalData()->getMainWindow()), _oper(oper)
    {
        _ui = new Ui::SwitchParaViewDialog();
        _ui->setupUi(this);
        init();

        this->setWindowTitle(tr("Switch to ParaView"));
    }

    SwitchParaViewDialog::~SwitchParaViewDialog()
    {
        if (_ui)delete _ui;
    }

    void SwitchParaViewDialog::init()
    {
		loadPath();
    }

	void SwitchParaViewDialog::on_btn_Import_clicked()
	{
		QString defaultDir = QApplication::applicationDirPath() + "/../Paraview";

		QDir dir(defaultDir);
		if (!dir.exists()) {
			// 创建路径
			if (!dir.mkpath(".")) {
				return;
			}
		}

		QString fileName = QFileDialog::getOpenFileName(this,
			tr("Open ParaView"), defaultDir,
			tr("Executable files (*.exe);;All files (*)"));
		_ui->lineEdit_Name->setText(fileName);
		savePath();
		
	}

    void SwitchParaViewDialog::on_pushButton_OK_clicked()
    {
		auto app = dynamic_cast<AppFrame::FITKApplication*>(qApp);
		auto proGramManager = FITKAPP->getProgramTaskManager();
		AppFrame::FITKProgramInputInfo* info = new PostProcess::ParaViewInputInfo();
		//QStringList args;
		//args << "-i" << newFilePath;
		//info->setArgs(args);
		auto progam = proGramManager->createProgram(1, "ParaViewDriver", info);
		if (!progam) return;
		ParaViewDriver* calDriver = dynamic_cast<ParaViewDriver*>(progam);
		if (calDriver)calDriver->setExecProgram(_ui->lineEdit_Name->text());
		//启动进程
		progam->start();

        this->accept();
    }

    void SwitchParaViewDialog::on_pushButton_Cancel_clicked()
    {
        this->reject();
    }
	void SwitchParaViewDialog::loadPath()
	{
		QString ParaViewDir = QApplication::applicationDirPath() + "/../ParaView/";
		QFile file(ParaViewDir +"ParaViewPath.json");
		if (file.open(QIODevice::ReadOnly)) {
			QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
			QJsonObject obj = doc.object();
			_ui->lineEdit_Name->setText(obj["path"].toString());
		}
	}
	void SwitchParaViewDialog::savePath()
	{
		QString ParaViewDir = QApplication::applicationDirPath() + "/../ParaView/";
		QFile file(ParaViewDir +"ParaViewPath.json");
		if (file.open(QIODevice::WriteOnly)) {
			QJsonObject obj;
			obj["path"] = _ui->lineEdit_Name->text();
			QJsonDocument doc(obj);
			file.write(doc.toJson());
		}
	}
}