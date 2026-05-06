#include "MeshQualityWidget.h"
#include "ui_MeshQualityWidget.h"

#include <QDebug>
#include <QFileDialog>
#include <QMessageBox>

// VTK headers
#include <vtkSmartPointer.h>
#include <vtkXMLUnstructuredGridReader.h>
#include <vtkUnstructuredGridReader.h>
#include <vtkUnstructuredGrid.h>
#include <vtkCellQuality.h>
#include <vtkDataArray.h>
#include <vtkDoubleArray.h>
#include <vtkCell.h>
#include <vtkCellData.h>
#include <vtkPolyData.h>
#include <vtkPolyDataReader.h>
#include <vtkXMLPolyDataReader.h>
#include <vtkDataSet.h>
#include <vtkDataSetMapper.h>

#include "FITK_Kernel/FITKAppFramework/FITKAppFrameworkAPI.h"

namespace GUI
{
    MeshQualityWidget::MeshQualityWidget(EventOper::ParaWidgetInterfaceOperator* oper, QWidget* parent)
        : GUICalculateWidgetBase(oper, parent), _ui(new Ui::MeshQualityWidget)
    {
        _ui->setupUi(this);
        setWindowTitle("Mesh Quality Assessment");
        
        // Initialize statistics
        _minSkewness = 0.0;
        _maxSkewness = 0.0;
        _avgSkewness = 0.0;
        _minAspectRatio = 0.0;
        _maxAspectRatio = 0.0;
        _avgAspectRatio = 0.0;
    }

    MeshQualityWidget::~MeshQualityWidget()
    {
        delete _ui;
    }

    void MeshQualityWidget::on_pushButton_LoadMesh_clicked()
    {
        QString filePath = QFileDialog::getOpenFileName(this, 
            "Select VTK Mesh File", 
            QString(), 
            "VTK Files (*.vtu *.vtk *.vtp *.xml)");
        
        if (!filePath.isEmpty())
        {
            _meshFilePath = filePath;
            _ui->lineEdit_FilePath->setText(filePath);
            _ui->pushButton_Evaluate->setEnabled(true);
        }
    }

    void MeshQualityWidget::on_pushButton_Evaluate_clicked()
    {
        if (_meshFilePath.isEmpty())
        {
            QMessageBox::warning(this, "Warning", "Please select a mesh file first");
            return;
        }
        
        _ui->textBrowser_Result->clear();
        _ui->textBrowser_Result->append("Evaluating mesh quality...");
        
        bool success = evaluateMeshQuality(_meshFilePath);
        
        if (success)
        {
            updateStatistics();
            _ui->textBrowser_Result->append("Mesh quality evaluation completed!");
        }
        else
        {
            _ui->textBrowser_Result->append("Mesh quality evaluation failed!");
            QMessageBox::warning(this, "Error", "Failed to read or evaluate mesh file");
        }
    }

    void MeshQualityWidget::on_pushButton_Close_clicked()
    {
        close();
    }

    bool MeshQualityWidget::evaluateMeshQuality(const QString& filePath)
    {
        // Read VTK file
        vtkSmartPointer<vtkXMLUnstructuredGridReader> xmlReader = vtkSmartPointer<vtkXMLUnstructuredGridReader>::New();
        vtkSmartPointer<vtkUnstructuredGridReader> legacyReader = vtkSmartPointer<vtkUnstructuredGridReader>::New();
        vtkSmartPointer<vtkXMLPolyDataReader> xmlPolyReader = vtkSmartPointer<vtkXMLPolyDataReader>::New();
        vtkSmartPointer<vtkPolyDataReader> legacyPolyReader = vtkSmartPointer<vtkPolyDataReader>::New();
        
        vtkUnstructuredGrid* grid = nullptr;
        
        qDebug() << "Attempting to read mesh file: " << filePath;
        qDebug() << "File extension: " << filePath.right(4);
        
        // Try XML unstructured grid format (.vtu)
        if (filePath.endsWith(".vtu", Qt::CaseInsensitive))
        {
            qDebug() << "Trying vtkXMLUnstructuredGridReader (.vtu)";
            xmlReader->SetFileName(filePath.toStdString().c_str());
            xmlReader->Update();
            grid = xmlReader->GetOutput();
            
            if (!grid || grid->GetNumberOfCells() == 0)
            {
                qDebug() << "XML reader failed: Number of cells = " << (grid ? grid->GetNumberOfCells() : -1);
                qDebug() << "XML reader error: " << xmlReader->GetErrorCode();
            }
        }
        
        // Try legacy unstructured grid format (.vtk)
        if ((!grid || grid->GetNumberOfCells() == 0) && 
            filePath.endsWith(".vtk", Qt::CaseInsensitive))
        {
            qDebug() << "Trying vtkUnstructuredGridReader (.vtk)";
            legacyReader->SetFileName(filePath.toStdString().c_str());
            legacyReader->Update();
            grid = legacyReader->GetOutput();
            
            if (!grid || grid->GetNumberOfCells() == 0)
            {
                qDebug() << "Legacy reader failed: Number of cells = " << (grid ? grid->GetNumberOfCells() : -1);
                qDebug() << "Legacy reader error: " << legacyReader->GetErrorCode();
            }
        }
        
        // Try XML polydata format (.vtp)
        if ((!grid || grid->GetNumberOfCells() == 0) && 
            filePath.endsWith(".vtp", Qt::CaseInsensitive))
        {
            qDebug() << "Trying vtkXMLPolyDataReader (.vtp)";
            xmlPolyReader->SetFileName(filePath.toStdString().c_str());
            xmlPolyReader->Update();
            
            vtkPolyData* polyData = xmlPolyReader->GetOutput();
            if (polyData && polyData->GetNumberOfCells() > 0)
            {
                qDebug() << "PolyData has " << polyData->GetNumberOfCells() << " cells";
                QMessageBox::warning(this, "Warning", "PolyData format is not supported for volume mesh quality evaluation. Please use unstructured grid format (.vtu or .vtk).");
                return false;
            }
        }
        
        // Try legacy polydata format (.vtk - could also be polydata)
        if ((!grid || grid->GetNumberOfCells() == 0) && 
            filePath.endsWith(".vtk", Qt::CaseInsensitive))
        {
            qDebug() << "Trying vtkPolyDataReader (.vtk as polydata)";
            legacyPolyReader->SetFileName(filePath.toStdString().c_str());
            legacyPolyReader->Update();
            
            vtkPolyData* polyData = legacyPolyReader->GetOutput();
            if (polyData && polyData->GetNumberOfCells() > 0)
            {
                qDebug() << "PolyData has " << polyData->GetNumberOfCells() << " cells";
                QMessageBox::warning(this, "Warning", "PolyData format is not supported for volume mesh quality evaluation. Please use unstructured grid format (.vtu or .vtk).");
                return false;
            }
        }
        
        if (!grid)
        {
            qDebug() << "Failed to get grid object - all readers failed";
            QMessageBox::warning(this, "Error", "Failed to read the mesh file. The file format may not be supported.");
            return false;
        }
        
        if (grid->GetNumberOfCells() == 0)
        {
            qDebug() << "No cells found in the mesh file";
            qDebug() << "Number of points: " << grid->GetNumberOfPoints();
            QMessageBox::warning(this, "Error", "The mesh file contains no cells.");
            return false;
        }
        
        qDebug() << "Successfully read mesh file";
        qDebug() << "Number of cells: " << grid->GetNumberOfCells();
        qDebug() << "Number of points: " << grid->GetNumberOfPoints();
        
        _totalCells = grid->GetNumberOfCells();
        
        // Calculate Skewness
        vtkSmartPointer<vtkCellQuality> qualityFilter = vtkSmartPointer<vtkCellQuality>::New();
        qualityFilter->SetInputData(grid);
        qualityFilter->SetQualityMeasureToSkew();
        qualityFilter->Update();
        
        qDebug() << "Skewness filter error code: " << qualityFilter->GetErrorCode();
        
        vtkUnstructuredGrid* skewnessOutput = static_cast<vtkUnstructuredGrid*>(qualityFilter->GetOutput());
        vtkCellData* skewnessCellData = skewnessOutput->GetCellData();
        qDebug() << "Number of arrays in skewness output: " << skewnessCellData->GetNumberOfArrays();
        
        for (int j = 0; j < skewnessCellData->GetNumberOfArrays(); j++)
        {
            qDebug() << "Array " << j << ": " << QString(skewnessCellData->GetArrayName(j));
        }
        
        vtkDoubleArray* skewnessArray = vtkDoubleArray::SafeDownCast(
            skewnessCellData->GetArray("Quality"));
        
        if (!skewnessArray)
        {
            skewnessArray = vtkDoubleArray::SafeDownCast(skewnessCellData->GetArray(0));
            if (skewnessArray)
            {
                qDebug() << "Found array at index 0";
            }
        }
        
        // Calculate Aspect Ratio
        vtkSmartPointer<vtkCellQuality> aspectFilter = vtkSmartPointer<vtkCellQuality>::New();
        aspectFilter->SetInputData(grid);
        aspectFilter->SetQualityMeasureToAspectRatio();
        aspectFilter->Update();
        
        qDebug() << "Aspect ratio filter error code: " << aspectFilter->GetErrorCode();
        
        vtkUnstructuredGrid* aspectOutput = static_cast<vtkUnstructuredGrid*>(aspectFilter->GetOutput());
        vtkCellData* aspectCellData = aspectOutput->GetCellData();
        qDebug() << "Number of arrays in aspect ratio output: " << aspectCellData->GetNumberOfArrays();
        
        for (int j = 0; j < aspectCellData->GetNumberOfArrays(); j++)
        {
            qDebug() << "Array " << j << ": " << QString(aspectCellData->GetArrayName(j));
        }
        
        vtkDoubleArray* aspectArray = vtkDoubleArray::SafeDownCast(
            aspectCellData->GetArray("Quality"));
        
        if (!aspectArray)
        {
            aspectArray = vtkDoubleArray::SafeDownCast(aspectCellData->GetArray(0));
            if (aspectArray)
            {
                qDebug() << "Found array at index 0";
            }
        }
        
        if (!skewnessArray || !aspectArray)
        {
            qDebug() << "Failed to get quality arrays";
            qDebug() << "Skewness array: " << (skewnessArray ? "OK" : "NULL");
            qDebug() << "Aspect array: " << (aspectArray ? "OK" : "NULL");
            return false;
        }
        
        // Initialize extrema
        _minSkewness = 1.0;
        _maxSkewness = 0.0;
        _avgSkewness = 0.0;
        _minAspectRatio = 1e10;
        _maxAspectRatio = 0.0;
        _avgAspectRatio = 0.0;
        
        _excellentCells = 0;
        _goodCells = 0;
        _fairCells = 0;
        _poorCells = 0;
        
        // Iterate through all cells
        int i = 0;
        for (i = 0; i < _totalCells; ++i)
        {
            double skewness = skewnessArray->GetValue(i);
            double aspectRatio = aspectArray->GetValue(i);
            
            // Update extrema
            if (skewness < _minSkewness) _minSkewness = skewness;
            if (skewness > _maxSkewness) _maxSkewness = skewness;
            _avgSkewness += skewness;
            
            if (aspectRatio < _minAspectRatio) _minAspectRatio = aspectRatio;
            if (aspectRatio > _maxAspectRatio) _maxAspectRatio = aspectRatio;
            _avgAspectRatio += aspectRatio;
            
            // Count quality levels
            QString level = getQualityLevel(skewness, aspectRatio);
            if (level == "Excellent") _excellentCells++;
            else if (level == "Good") _goodCells++;
            else if (level == "Fair") _fairCells++;
            else _poorCells++;
        }
        
        // Calculate averages
        if (_totalCells > 0)
        {
            _avgSkewness /= _totalCells;
            _avgAspectRatio /= _totalCells;
        }
        
        return true;
    }

    QString MeshQualityWidget::getQualityLevel(double skewness, double aspectRatio)
    {
        // Skewness criteria: < 0.25 = Excellent, 0.25-0.5 = Good, 0.5-0.75 = Fair, > 0.75 = Poor
        // Aspect Ratio criteria: < 1.5 = Excellent, 1.5-3.0 = Good, 3.0-5.0 = Fair, > 5.0 = Poor
        
        QString skewnessLevel;
        if (skewness < 0.25) skewnessLevel = "Excellent";
        else if (skewness < 0.5) skewnessLevel = "Good";
        else if (skewness < 0.75) skewnessLevel = "Fair";
        else skewnessLevel = "Poor";
        
        QString aspectLevel;
        if (aspectRatio < 1.5) aspectLevel = "Excellent";
        else if (aspectRatio < 3.0) aspectLevel = "Good";
        else if (aspectRatio < 5.0) aspectLevel = "Fair";
        else aspectLevel = "Poor";
        
        // Return the worse level
        if (skewnessLevel == "Poor" || aspectLevel == "Poor") return "Poor";
        if (skewnessLevel == "Fair" || aspectLevel == "Fair") return "Fair";
        if (skewnessLevel == "Good" || aspectLevel == "Good") return "Good";
        return "Excellent";
    }

    void MeshQualityWidget::updateStatistics()
    {
        QString result;
        
        // Skewness statistics
        result += "=== Skewness ===\n";
        result += QString("Minimum: %1\n").arg(_minSkewness, 0, 'f', 4);
        result += QString("Maximum: %1\n").arg(_maxSkewness, 0, 'f', 4);
        result += QString("Average: %1\n\n").arg(_avgSkewness, 0, 'f', 4);
        
        // Aspect Ratio statistics
        result += "=== Aspect Ratio ===\n";
        result += QString("Minimum: %1\n").arg(_minAspectRatio, 0, 'f', 4);
        result += QString("Maximum: %1\n").arg(_maxAspectRatio, 0, 'f', 4);
        result += QString("Average: %1\n\n").arg(_avgAspectRatio, 0, 'f', 4);
        
        // Cell statistics
        result += "=== Cell Statistics ===\n";
        result += QString("Total Cells: %1\n").arg(_totalCells);
        
        double excellentPercent = _totalCells > 0 ? (double)_excellentCells / _totalCells * 100 : 0;
        result += QString("Excellent: %1 (%2%)\n").arg(_excellentCells).arg(excellentPercent, 0, 'f', 1);
        
        double goodPercent = _totalCells > 0 ? (double)_goodCells / _totalCells * 100 : 0;
        result += QString("Good: %1 (%2%)\n").arg(_goodCells).arg(goodPercent, 0, 'f', 1);
        
        double fairPercent = _totalCells > 0 ? (double)_fairCells / _totalCells * 100 : 0;
        result += QString("Fair: %1 (%2%)\n").arg(_fairCells).arg(fairPercent, 0, 'f', 1);
        
        double poorPercent = _totalCells > 0 ? (double)_poorCells / _totalCells * 100 : 0;
        result += QString("Poor: %1 (%2%)\n").arg(_poorCells).arg(poorPercent, 0, 'f', 1);
        
        _ui->textBrowser_Result->append(result);
    }
}