#ifndef FLOWFIELDWIDGET_H
#define FLOWFIELDWIDGET_H

#include "GUICalculateDialogAPI.h"
#include "GUICalculateWidgetBase.h"
#include <QVector>
#include <QMap>
#include <QString>

namespace Ui {
class FlowFieldWidget;
}

namespace EventOper {
class ParaWidgetInterfaceOperator;
}

namespace Interface {
class FITKAbsGeoCommand;
}

namespace GUI
{

class GUICalculateDialogAPI FlowFieldWidget : public GUICalculateWidgetBase
{
    Q_OBJECT

public:
    explicit FlowFieldWidget(EventOper::ParaWidgetInterfaceOperator* oper, QWidget* parent = nullptr);
    ~FlowFieldWidget();

    void init();
    void updateGeometryList();
    int getSelectedGeometryId();
    QVector<double> getBasePoint();
    QVector<double> getDimensions();
    QString getType();

private slots:
    void on_pushButton_AutoSize_clicked();
    void on_pushButton_BasePoint_clicked();
    void on_pushButton_Dimensions_clicked();
    void on_pushButton_Cancel_clicked();
    void on_pushButton_Create_clicked();
    void on_comboBox_Type_currentIndexChanged(int index);
    void on_comboBox_Geometry_currentIndexChanged(int index);

private:
    Ui::FlowFieldWidget* _ui;
    QMap<QString, int> _geometryIdMap;
};

}

#endif // FLOWFIELDWIDGET_H