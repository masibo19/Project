/**********************************************************************
 * @file   SwitchParaViewDialog.h
 * @brief  边界参数创建对话框
 * @author WangKai (WangKai_Aurora@outlook.com)
 * @date   2025-03-15
 *********************************************************************/
#ifndef _SwitchParaViewDialog_H
#define _SwitchParaViewDialog_H

#include "GUIWidget/GUIDialogBase.h"
#include "GUICalculateDialogAPI.h"

namespace Ui {
    class SwitchParaViewDialog;
}

namespace EventOper {
    class ParaWidgetInterfaceOperator;
}

namespace GUI
{
    /**
     * @brief  边界参数创建对话框
     * @author WangKai (WangKai_Aurora@outlook.com)
     * @date   2025-03-15
     */
    class GUICalculateDialogAPI SwitchParaViewDialog : public GUIDialogBase
    {
        Q_OBJECT;
    public:
        /**
         * @brief    构造函数
         * @param[i] oper 操作器对象
         * @author   WangKai (WangKai_Aurora@outlook.com)
         * @date     2025-03-15
         */
        SwitchParaViewDialog(EventOper::ParaWidgetInterfaceOperator* oper);
        /**
         * @brief    析构函数
         * @author   WangKai (WangKai_Aurora@outlook.com)
         * @date     2025-03-15
         */
        ~SwitchParaViewDialog();
        /**
         * @brief    初始化
         * @author   WangKai (WangKai_Aurora@outlook.com)
         * @date     2025-03-15
         */
        void init();
    protected:
    private slots:
		void on_btn_Import_clicked();
        void on_pushButton_OK_clicked();

        void on_pushButton_Cancel_clicked();
	private:
		void loadPath();
		void savePath();
    private:
        /**
         * @brief  ui
         * @author WangKai (WangKai_Aurora@outlook.com)
         * @date   2025-03-15
         */
        Ui::SwitchParaViewDialog* _ui = nullptr;
        /**
         * @brief  操作器
         * @author WangKai (WangKai_Aurora@outlook.com)
         * @date   2025-03-15
         */
        EventOper::ParaWidgetInterfaceOperator* _oper = nullptr;
    };
}

#endif
