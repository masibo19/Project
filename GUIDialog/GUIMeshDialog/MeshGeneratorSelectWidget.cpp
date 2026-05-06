/**
 *
 * @file MeshGeneratorSelectWidget.cpp
 * @brief Mesh Generator Selection Widget Implementation
 * @author LiBaojun (libaojunqd@foxmail.com)
 * @date 2024-07-17
 *
 */

#include "MeshGeneratorSelectWidget.h"
#include "ui_MeshGeneratorSelectWidget.h"
#include "GmshSurfaceMeshWidget.h"

#include "OperatorsInterface/ParaWidgetInterfaceOperator.h"
#include "FITK_Kernel/FITKAppFramework/FITKAppFramework.h"
#include "FITK_Kernel/FITKAppFramework/FITKAppSettings.h"

#include <QButtonGroup>
#include <QDialog>
#include <QPushButton>

namespace GUI
{
    MeshGeneratorSelectWidget::MeshGeneratorSelectWidget(EventOper::ParaWidgetInterfaceOperator* oper, QWidget* parent) :
        GUIWidgetBase(parent), _oper(oper)
    {
        _ui = new Ui::MeshGeneratorSelectWidget();
        _ui->setupUi(this);
        
        // Get the main layout
        _mainLayout = qobject_cast<QVBoxLayout*>(this->layout());
        
        // Create button group
        _buttonGroup = new QButtonGroup(this);
        _buttonGroup->addButton(_ui->radioButton_OpenFOAM, 0);
        _buttonGroup->addButton(_ui->radioButton_Gmsh, 1);
        
        // Connect signals
        connect(_buttonGroup, QOverload<int>::of(&QButtonGroup::buttonClicked),
                this, &MeshGeneratorSelectWidget::onGeneratorChanged);
        

        
        init();
    }

    MeshGeneratorSelectWidget::~MeshGeneratorSelectWidget()
    {
        if (_ui) {
            delete _ui;
            _ui = nullptr;
        }
        
        if (_gmshWidget) {
            delete _gmshWidget;
            _gmshWidget = nullptr;
        }
    }

    void MeshGeneratorSelectWidget::init()
    {
        // Always default to no selection, regardless of previous settings
        _ui->radioButton_OpenFOAM->setChecked(false);
        _ui->radioButton_Gmsh->setChecked(false);
        
        // Update UI based on initial selection
        onGeneratorChanged();
    }

    QString MeshGeneratorSelectWidget::getSelectedGenerator()
    {
        if (_ui->radioButton_OpenFOAM->isChecked()) {
            return "OpenFOAM";
        } else if (_ui->radioButton_Gmsh->isChecked()) {
            return "Gmsh";
        }
        return "";
    }

    void MeshGeneratorSelectWidget::setSelectedGenerator(const QString& generatorName)
    {
        if (generatorName == "Gmsh") {
            _ui->radioButton_Gmsh->setChecked(true);
        } else {
            _ui->radioButton_OpenFOAM->setChecked(true);
        }
    }

    void MeshGeneratorSelectWidget::onGeneratorChanged()
    {
        QString selectedGenerator = getSelectedGenerator();
        
        // Save selection to app settings
        if (FITKAPP->getAppSettings()) {
            FITKAPP->getAppSettings()->setValue("MeshGenerator", selectedGenerator);
        }
        
        
        
        // If Gmsh is selected, show GmshSurfaceMeshWidget in the sidebar
        if (selectedGenerator == "Gmsh") {
            if (!_gmshWidget) {
                // Create GmshSurfaceMeshWidget if it doesn't exist
                _gmshWidget = new GmshSurfaceMeshWidget(_oper, this);
                // Add to main layout at position 3 (after radio buttons, before spacer)
                if (_mainLayout) {
                    _mainLayout->insertWidget(3, _gmshWidget);
                }
            } else {
                // Show existing GmshSurfaceMeshWidget
                _gmshWidget->show();
            }
        } else {
            // Hide GmshSurfaceMeshWidget if OpenFOAM is selected or no selection
            if (_gmshWidget) {
                _gmshWidget->hide();
            }
        }
        
        // Notify operator to update
        if (_oper) {
            _oper->execProfession();
        }
    }


}
