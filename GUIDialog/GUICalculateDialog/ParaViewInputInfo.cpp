#include "ParaViewInputInfo.h"

namespace PostProcess
{
    void ParaViewInputInfo::setArgs(const QStringList &args)
    {
        //设置参数列表
        _args = args;
    }

    QStringList ParaViewInputInfo::args()
    {
        //获取参数列表
        return _args;
    }

    void ParaViewInputInfo::setMonitorPath(QStringList & monitorpath)
    {
        //设置监控目录
        _monitorPaths = monitorpath;
    }

    QStringList ParaViewInputInfo::getMonitorPath()
    {
        //获取监控目录
        return _monitorPaths;
    }

    void ParaViewInputInfo::setMonitorFiles(QStringList & monitorFiles)
    {
        //设置监控文件列表
        _monitorFiles = monitorFiles;
    }

    QStringList ParaViewInputInfo::getMonitorFiles()
    {
        //获取监控文件列表
        return _monitorFiles;
    }
}
