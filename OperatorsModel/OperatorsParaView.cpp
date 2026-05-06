#include "OperatorsParaView.h"

#include "GUIFrame/PropertyWidget.h"
#include "OperatorsInterface/TreeEventOperator.h"
#include "GUIDialog/GUICalculateDialog/SwitchParaViewDialog.h"

#include "FITK_Kernel/FITKAppFramework/FITKAppFramework.h"
#include "FITK_Kernel/FITKAppFramework/FITKGlobalData.h"

namespace ModelOper
{
	OperatorsParaView::OperatorsParaView()
	{

	}

	OperatorsParaView::~OperatorsParaView()
	{

	}

	bool OperatorsParaView::execGUI()
	{
		GUI::SwitchParaViewDialog* dialog = new GUI::SwitchParaViewDialog(this);
		dialog->show();

		return true;
	}

	bool OperatorsParaView::execProfession()
	{
		return false;
	}
}

