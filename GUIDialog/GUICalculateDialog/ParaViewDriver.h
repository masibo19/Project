/**********************************************************************
 * @file   ParaViewDriver.h
 * @brief  后处理第三方程序驱动类
 * @author WangKai (WangKai_Aurora@outlook.com)
 * @date   2025-03-15
 *********************************************************************/
#include "FITK_Kernel/FITKAppFramework/FITKExecProgramDriver.h"
#include "FITK_Kernel/FITKAppFramework/FITKProgramDriverFactory.h"

#include <QProcess>

namespace GUI
{
    class ParaViewDriver : public AppFrame::FITKAbstractProgramerDriver
    {
        Q_OBJECT;
    public:
        ParaViewDriver();
        ~ParaViewDriver();
        /**
         * @brief  设置可执行程序的名称
         * @param[i]  program       程序的路径和名称
         * @author WangKai (WangKai_Aurora@outlook.com)
         * @date   2025-03-15
         */
        void setExecProgram(const QString & program);
        /**
         * @brief  获取可执行程序的名称
         * @return QString      程序路径和名称
         * @author WangKai (WangKai_Aurora@outlook.com)
         * @date   2025-03-15
         */
        QString getExecProgram() const;
        virtual int getProgramType() override;
        virtual QString getProgramName() override;

        /**
        * @brief 启动程序
         * @author WangKai (WangKai_Aurora@outlook.com)
         * @date   2025-03-15
        */
        void start() override;
        /**
         * @brief 终止程序运行
         * @author WangKai (WangKai_Aurora@outlook.com)
         * @date   2025-03-15
         */
        void stop() override;
    private slots:
        ;
        void slotProcessOutput();
        void slotProcessOutputError();
        void slotProcessFinish(int exitCode, QProcess::ExitStatus exitStatus);
        void slotMainwindowClose();
    private:
        /**
         * @brief 可执行程序名称与路径
         * @author WangKai (WangKai_Aurora@outlook.com)
         * @date   2025-03-15
         */
        QString _program{};
        /**
         * @brief 进程对象
         * @author WangKai (WangKai_Aurora@outlook.com)
         * @date   2025-03-15
         */
        QProcess* _process{};
    };

    Register2FITKProgramDriverFactory(1, ParaViewDriver, ParaViewDriver)
} // namespace GUI

    