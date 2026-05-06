/**
 *
 * @file    ParaViewInputInfo
 * @brief   ParaViewParaView输入参数类
 * @author  WangKai (WangKai_Aurora@outlook.com)
 * @date    2025-03-15
 *
 */
#ifndef ParaViewInputInfo_H
#define ParaViewInputInfo_H
#include "FITK_Kernel/FITKAppFramework/FITKAbstractProgramDriver.h"
#include <QStringList>

namespace PostProcess
{
    class ParaViewInputInfo : public AppFrame::FITKProgramInputInfo
    {
    public:
        explicit ParaViewInputInfo() = default;
        virtual ~ParaViewInputInfo() = default;

        /**
         * @brief   设置ParaView启动参数
         * @param   args  启动参数
         * @author  WangKai (WangKai_Aurora@outlook.com)
         * @date    2024-07-02
         */
        void setArgs(const QStringList &args) override;

        /**
         * @brief   获取启动参数
         * @return  QStringList
         * @author  WangKai (WangKai_Aurora@outlook.com)
         * @date    2024-07-02
         */
        QStringList args() override;


        /**
         * @brief 设置监控文件
         * @return QStringList
         * @author libaojun (libaojunqd@Foxmail.com)
         * @date 2024-06-15
         */
        virtual void setMonitorPath(QStringList &monitorpath) override;


        /**
         * @brief   获取监控的目录
         * @return  QStringList
         * @author  WangKai (WangKai_Aurora@outlook.com)
         * @date    2024-07-02
         */
        QStringList getMonitorPath() override;

        /**
         * @brief 设置监控文件
         * @return QStringList
         * @author libaojun (libaojunqd@Foxmail.com)
         * @date 2024-06-15
         */
        virtual void setMonitorFiles(QStringList &monitorFiles) override;

        /**
         * @brief   获取监控文件
         * @return  QStringList
         * @author  WangKai (WangKai_Aurora@outlook.com)
         * @date    2024-07-02
         */
        QStringList getMonitorFiles() override;

    private:
        /**
        * @brief 启动参数
        * @author  WangKai (WangKai_Aurora@outlook.com)
        * @date    2025-03-15
        */
        QStringList _args;

        /**
         * @brief 监控文件
         * @author  WangKai (WangKai_Aurora@outlook.com)
         * @date    2025-03-15
         */
        QStringList _monitorFiles;

        /**
         * @brief 监控的目录
         * @author  WangKai (WangKai_Aurora@outlook.com)
         * @date    2025-03-15
         */
        QStringList _monitorPaths;
    };
}

#endif // ParaViewInputInfo_H
