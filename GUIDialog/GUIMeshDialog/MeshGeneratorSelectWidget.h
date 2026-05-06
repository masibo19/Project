/**
 *
 * @file MeshGeneratorSelectWidget.h
 * @brief 网格生成器选择界面
 * @author LiBaojun (libaojunqd@foxmail.com)
 * @date 2024-07-17
 *
 */
#ifndef _MESH_GENERATOR_SELECT_WIDGET_H___
#define _MESH_GENERATOR_SELECT_WIDGET_H___

#include "GUIMeshDialogAPI.h"
#include "GUIWidget/GUIWidgetBase.h"

QT_BEGIN_NAMESPACE
namespace Ui {
    class MeshGeneratorSelectWidget;
}
QT_END_NAMESPACE

class QVBoxLayout;
class QRadioButton;
class QButtonGroup;

namespace EventOper {
    class ParaWidgetInterfaceOperator;
}

namespace GUI {
    class GmshSurfaceMeshWidget;
}

namespace GUI
{
    /**
     * @brief 网格生成器选择界面
     * @author LiBaojun (libaojunqd@foxmail.com)
     * @date 2024-07-17
     */
    class GUIMeshDialogAPI MeshGeneratorSelectWidget : public GUIWidgetBase
    {
        Q_OBJECT
    public:
        /**
         * @brief Construct a new Mesh Generator Select Widget object
         * @param[i]  oper           操作器对象
         * @param[i]  parent         父对象
         * @author LiBaojun (libaojunqd@foxmail.com)
         * @date 2024-07-17
         */
        MeshGeneratorSelectWidget(EventOper::ParaWidgetInterfaceOperator* oper, QWidget* parent = nullptr);
        /**
         * @brief Destroy the Mesh Generator Select Widget object
         * @author LiBaojun (libaojunqd@foxmail.com)
         * @date 2024-07-17
         */
        ~MeshGeneratorSelectWidget();
        /**
         * @brief 初始化界面
         * @author LiBaojun (libaojunqd@foxmail.com)
         * @date 2024-07-17
         */
        void init();
        /**
         * @brief 获取当前选择的网格生成器名称
         * @return QString 网格生成器名称
         * @author LiBaojun (libaojunqd@foxmail.com)
         * @date 2024-07-17
         */
        QString getSelectedGenerator();
        /**
         * @brief 设置当前选择的网格生成器
         * @param[i]  generatorName 网格生成器名称
         * @author LiBaojun (libaojunqd@foxmail.com)
         * @date 2024-07-17
         */
        void setSelectedGenerator(const QString& generatorName);
    private slots:
        /**
         * @brief 网格生成器选择改变槽函数
         * @author LiBaojun (libaojunqd@foxmail.com)
         * @date 2024-07-17
         */
        void onGeneratorChanged();

    private:
        /**
         * @brief 操作器对象
         * @author LiBaojun (libaojunqd@foxmail.com)
         * @date 2024-07-17
         */
        EventOper::ParaWidgetInterfaceOperator* _oper = nullptr;
        /**
         * @brief ui对象
         * @author LiBaojun (libaojunqd@foxmail.com)
         * @date 2024-07-17
         */
        Ui::MeshGeneratorSelectWidget* _ui = nullptr;
        /**
         * @brief 按钮组
         * @author LiBaojun (libaojunqd@foxmail.com)
         * @date 2024-07-17
         */
        QButtonGroup* _buttonGroup = nullptr;
        /**
         * @brief Gmsh曲面网格设置界面
         * @author LiBaojun (libaojunqd@foxmail.com)
         * @date 2024-07-17
         */
        GmshSurfaceMeshWidget* _gmshWidget = nullptr;
        /**
         * @brief 主布局
         * @author LiBaojun (libaojunqd@foxmail.com)
         * @date 2024-07-17
         */
        QVBoxLayout* _mainLayout = nullptr;
    };
}

#endif