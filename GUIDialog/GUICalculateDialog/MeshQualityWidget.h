#ifndef MESHQUALITYWIDGET_H
#define MESHQUALITYWIDGET_H

#include "GUICalculateDialogAPI.h"
#include "GUICalculateWidgetBase.h"
#include <QVector>
#include <QString>

namespace Ui {
class MeshQualityWidget;
}

namespace EventOper {
class ParaWidgetInterfaceOperator;
}

namespace GUI
{

class GUICalculateDialogAPI MeshQualityWidget : public GUICalculateWidgetBase
{
    Q_OBJECT

public:
    explicit MeshQualityWidget(EventOper::ParaWidgetInterfaceOperator* oper, QWidget* parent = nullptr);
    ~MeshQualityWidget();

private slots:
    void on_pushButton_LoadMesh_clicked();
    void on_pushButton_Evaluate_clicked();
    void on_pushButton_Close_clicked();

private:
    Ui::MeshQualityWidget* _ui;
    
    QString _meshFilePath;
    
    // Quality statistics
    double _minSkewness;
    double _maxSkewness;
    double _avgSkewness;
    double _minAspectRatio;
    double _maxAspectRatio;
    double _avgAspectRatio;
    
    int _totalCells;
    int _excellentCells;
    int _goodCells;
    int _fairCells;
    int _poorCells;
    
    // Evaluate mesh quality
    bool evaluateMeshQuality(const QString& filePath);
    
    // Get quality level
    QString getQualityLevel(double skewness, double aspectRatio);
    
    // Update statistics display
    void updateStatistics();
};

}

#endif // MESHQUALITYWIDGET_H