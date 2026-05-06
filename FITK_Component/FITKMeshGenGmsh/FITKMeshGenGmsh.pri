HEADERS += \
    $$PWD/FITKMeshGenGmshAPI.h \
    $$PWD/FITKMeshGenGmshInterface.h \
    $$PWD/FITKGmshMesherDriver.h \
    $$PWD/FITKGmshMeshProcessor.h \

SOURCES += \
    $$PWD/FITKMeshGenGmshInterface.cpp \
    $$PWD/FITKGmshMesherDriver.cpp \
    $$PWD/FITKGmshMeshProcessor.cpp \

INCLUDEPATH += \
    $$PWD \
    $$PWD/../.. \
    $$PWD/../../Tools/Win64/gmsh/include \

LIBS += \
    -L$$PWD/../../Tools/Win64/gmsh/lib \
    -lgmsh \
