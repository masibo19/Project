TEMPLATE    =  lib
CONFIG     +=  c++11
CONFIG     +=  qt
TARGET      =  FITKMeshGenGmsh
QT         +=  core widgets gui
DEFINES    +=  FITKMeshGenGmsh_API

unix:!mac{ QMAKE_LFLAGS += "-Wl,-rpath,'\$$ORIGIN/'" }

include(./FITKMeshGenGmsh.pri)

win32{

    INCLUDEPATH    +=  ./   \
                       ../  \
                       ../../ \
                       ../../Tools/Win64/gmsh/include \

    Release:DESTDIR         = ../../output/bin
    Release:MOC_DIR         = ../generate/FITKMeshGenGmsh/release/moc
    Release:RCC_DIR         = ../generate/FITKMeshGenGmsh/release/rcc
    Release:UI_DIR          = ../generate/FITKMeshGenGmsh/release/qui
    Release:OBJECTS_DIR     = ../generate/FITKMeshGenGmsh/release/obj
    Release:LIBS +=  \
        -L../../output/bin  \
        -lFITKAppFramework \
        -lFITKCore \
        -lFITKInterfaceMeshGen \
        -lFITKInterfaceGeometry \
        -lFITKInterfaceMesh \
        -L../../Tools/Win64/gmsh/lib \
        -lgmsh \

    Debug:CONFIG            +=  console
    Debug:DESTDIR         = ../../output/bin_d
    Debug:MOC_DIR         = ../generate/FITKMeshGenGmsh/debug/moc
    Debug:RCC_DIR         = ../generate/FITKMeshGenGmsh/debug/rcc
    Debug:UI_DIR          = ../generate/FITKMeshGenGmsh/debug/qui
    Debug:OBJECTS_DIR     = ../generate/FITKMeshGenGmsh/debug/obj
    Debug:LIBS +=  \
        -L../../output/bin_d  \
        -lFITKAppFramework \
        -lFITKCore \
        -lFITKInterfaceMeshGen \
        -lFITKInterfaceGeometry \
        -lFITKInterfaceMesh \
        -L../../Tools/Win64/gmsh/lib \
        -lgmsh \

    message("Windows FITKMeshGenGmsh generated")
}

unix{

    INCLUDEPATH    +=  ./   \
                       ../  \
                       ../../ \

    CONFIG          += console
    CONFIG          += plugin
    DESTDIR         = ../output/bin
    MOC_DIR         = ../generate/FITKMeshGenGmsh/release/moc
    UI_DIR          = ../generate/FITKMeshGenGmsh/release/qui
    RCC_DIR         = ../generate/FITKMeshGenGmsh/release/rcc
    OBJECTS_DIR     = ../generate/FITKMeshGenGmsh/release/obj
    LIBS += \
        -L../output/bin  \
        -lFITKAppFramework \
        -lFITKCore \
        -lFITKInterfaceMeshGen \

    message("Unix FITKMeshGenGmsh generated")
}
