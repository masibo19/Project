#ifndef OPER_GMSH_SOLID_MESH_H
#define OPER_GMSH_SOLID_MESH_H

#include "OperatorsGUIAPI.h"

#include <QList>
#include <QString>

namespace GUIOper
{
    class OperatorsGUIAPI OperGmshSolidMesh
    {
    public:
        OperGmshSolidMesh();
        
        bool generateSolidMesh(const QList<int>& solidIDs,
                              int meshType,
                              int meshOrder,
                              const QString& meshMethod,
                              double sizeFactor,
                              double minSize,
                              double maxSize,
                              bool geometryCleanup,
                              bool meshConnectivity);
    };
}

#endif // OPER_GMSH_SOLID_MESH_H