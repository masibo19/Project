#ifndef GmshSurfaceMeshWidget_H
#define GmshSurfaceMeshWidget_H

#include "GUIMeshDialogAPI.h"
#include <QWidget>

namespace Ui {
    class GmshSurfaceMeshWidget;
}

namespace EventOper {
    class ParaWidgetInterfaceOperator;
}

namespace GraphData {
    class PickedDataProvider;
}

namespace GUI
{
    class GUIMeshDialogAPI GmshSurfaceMeshWidget : public QWidget
    {
        Q_OBJECT
    public:
        GmshSurfaceMeshWidget(EventOper::ParaWidgetInterfaceOperator* oper, QWidget* parent = nullptr);
        ~GmshSurfaceMeshWidget();
        
        // Getters for surface selection
        int getSelectedSurfaceCount() const;
        bool isSelectAllChecked() const;
        bool isSelectVisibleChecked() const;
        QList<int> getSelectedFaceIDs() const;
        
        // Getters for mesh type
        bool isTriangleMesh() const;
        bool isQuadMesh() const;
        int getMeshOrder() const;
        
        // Getters for mesh parameters
        QString getMeshMethod() const;
        double getSizeFactor() const;
        double getMinSize() const;
        double getMaxSize() const;
        int getSmoothIterations() const;
        
        // Getters for options
        bool isGeometryCleanupEnabled() const;
        bool isMeshConnectivityEnabled() const;
        
        // Setters
        void setSelectedSurfaceCount(int count);
        void setMeshOrder(int order);
        
    signals:
        void meshGenerationRequested();
        
    private slots:
        void on_pushButton_OK_clicked();
        void on_pushButton_Cancel_clicked();
        void on_pushButton_SelectSurface_clicked();
        void on_checkBox_SelectAll_stateChanged(int state);
        void on_checkBox_SelectVisible_stateChanged(int state);
        void on_pushButton_LocalDensity_clicked();
        void slotSurfaceSelected();
        void finishSurfaceSelection();
        
    private:
        void init();
        EventOper::ParaWidgetInterfaceOperator* _oper = nullptr;
        Ui::GmshSurfaceMeshWidget* _ui = nullptr;
        int _selectedSurfaceCount = 0;
        QList<int> _selectedFaceIDs;
        GraphData::PickedDataProvider* _pickDataProvider = nullptr;
    };
}

#endif
