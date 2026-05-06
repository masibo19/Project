#pragma once

#include <QObject>
#include <QWidget>
#include "GUIMeshDialogAPI.h"
#include "ui_BoundarySetWidget.h"

namespace EventOper {
    class TreeEventOperator;
}

namespace GraphData {
    class PickedDataProvider;
}

namespace GUI
{
    class GUIMeshDialogAPI BoundarySetWidget : public QWidget
    {
        Q_OBJECT
    public:
        explicit BoundarySetWidget(EventOper::TreeEventOperator* oper, QWidget* parent = nullptr);
        ~BoundarySetWidget();

    private slots:
        void on_pushButton_OK_clicked();
        void on_pushButton_Cancel_clicked();
        void on_checkBox_SelectAll_stateChanged(int state);
        void on_checkBox_SelectVisible_stateChanged(int state);
        void on_comboBox_Geometry_currentIndexChanged(int index);

    private:
        void init();
        void updateGeometryComboBox();
        void updateSelectedGeometryCount();

    private:
        Ui::BoundarySetWidget* _ui;
        EventOper::TreeEventOperator* _oper;
        int _selectedEntityCount = 0;
        QList<int> _selectedEntityIds;
    };
}