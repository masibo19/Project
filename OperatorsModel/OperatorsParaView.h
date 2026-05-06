/**
 *
 * @file OperatorsParaView.h
 * @brief 后处理相关参数操作器
 * @author WangKai (WangKai_Aurora@outlook.com)
 * @date 2025-03-15
 *
 */
#ifndef _OperatorsParaView_H
#define _OperatorsParaView_H

#include "OperManagerBase.h"

namespace ModelOper
{
	/**
	 * @brief 后处理相关参数操作器
	 * @author WangKai (WangKai_Aurora@outlook.com)
	 * @date 2025-03-15
	 */
	class OperatorsParaView :public OperManagerBase
	{
		Q_OBJECT;
	public:
		/**
		 * @brief Construct a new Operators Transport object
		 * @author WangKai (WangKai_Aurora@outlook.com)
		 * @date 2025-03-15
		 */
		OperatorsParaView();
		/**
		 * @brief Destroy the Operators Transport object
		 * @author WangKai (WangKai_Aurora@outlook.com)
		 * @date 2025-03-15
		 */
		~OperatorsParaView();
		/**
		 * @brief 执行
		 * @return true 成功
		 * @return false 失败
		 * @author WangKai (WangKai_Aurora@outlook.com)
		 * @date 2025-03-15
		 */
		virtual bool execGUI();
		/**
		 * @brief 执行结果处理
		 * @return true 成功
		 * @return false 失败
		 * @author WangKai (WangKai_Aurora@outlook.com)
		 * @date 2025-03-15
		 */
		virtual bool execProfession();
	};

	// 按钮注册相关操作
	Register2FITKOperatorRepo(actionParaView, OperatorsParaView);
}

#endif