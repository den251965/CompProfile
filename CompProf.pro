QT       += core gui sql printsupport opengl svg

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

DEFINES += QCUSTOMPLOT_USE_OPENGL

CONFIG += c++20

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    Compute_Pofile/Form/AxisCoord/waycoord.cpp \
    Compute_Pofile/Form/CompDeltaInflectionPoints/deltainflectionpoints.cpp \
    Compute_Pofile/Form/CompStraightenedSlopes/straightenedslopes.cpp \
    Compute_Pofile/Form/FileData/dataprofile.cpp \
    Compute_Pofile/Form/FileData/loaderdatafile.cpp \
    Compute_Pofile/Form/FileData/saverdatafile.cpp \
    Compute_Pofile/Form/FileData/xmlsprobject.cpp \
    Compute_Pofile/Form/MarkingPlanWay/stasionway.cpp \
    Compute_Pofile/Form/MarkingUpCurves/curves_contextmenu.cpp \
    Compute_Pofile/Form/MarkingUpCurves/curves_processing.cpp \
    Compute_Pofile/Form/MarkingUpCurves/objectcurve.cpp \
    Compute_Pofile/Form/MarkingUpObject/object_contextmenu.cpp \
    Compute_Pofile/Form/MarkingUpObject/object_processing.cpp \
    Compute_Pofile/Form/MarkingUpObject/picborderway.cpp \
    Compute_Pofile/Form/MarkingUpProfile/profile_contextmenu.cpp \
    Compute_Pofile/Form/MarkingUpProfile/profile_processing.cpp \
    Compute_Pofile/Form/ReportKilometr/reportkilometr.cpp \
    Compute_Pofile/Form/ReportOjectProfile/object_profile.cpp \
    Compute_Pofile/Form/ReportPlan/reportplan.cpp \
    Compute_Pofile/Form/ReportPlanWay/reportstasionway.cpp \
    Compute_Pofile/Form/ReportStraightenedSlopes/reportstraightenedslopes.cpp \
    Compute_Pofile/Form/Scaled/keymovescaled.cpp \
    Compute_Pofile/Form/form.cpp \
    Compute_Pofile/Form/instrument.cpp \
    Compute_Pofile/data_apr.cpp \
    GenReport/generatorreport.cpp \
    SettView/bdradnas.cpp \
    Setting/setting.cpp \
    TableFilemodel/Menu/contextmenu.cpp \
    TableFilemodel/loadfiletable.cpp \
    TableFilemodel/tablemod.cpp \
    TableFilemodel/tablesortmodel.cpp \
    TreeWayModel/TreeSQLMod.cpp \
    TreeWayModel/loadtree.cpp \
    TreeWayModel/treesortmodelitms.cpp \
    bdconnector.cpp \
    main.cpp \
    compprofile.cpp \
    qcustomplot.cpp

HEADERS += \
    Compute_Pofile/Form/AxisCoord/waycoord.h \
    Compute_Pofile/Form/CompDeltaInflectionPoints/deltainflectionpoints.h \
    Compute_Pofile/Form/CompStraightenedSlopes/straightenedslopes.h \
    Compute_Pofile/Form/FileData/StructDataFile.h \
    Compute_Pofile/Form/FileData/dataprofile.h \
    Compute_Pofile/Form/FileData/loaderdatafile.h \
    Compute_Pofile/Form/FileData/saverdatafile.h \
    Compute_Pofile/Form/FileData/xmlsprobject.h \
    Compute_Pofile/Form/MarkingPlanWay/stasionway.h \
    Compute_Pofile/Form/MarkingUpCurves/curves_contextmenu.h \
    Compute_Pofile/Form/MarkingUpCurves/curves_processing.h \
    Compute_Pofile/Form/MarkingUpCurves/objectcurve.h \
    Compute_Pofile/Form/MarkingUpObject/object_contextmenu.h \
    Compute_Pofile/Form/MarkingUpObject/object_processing.h \
    Compute_Pofile/Form/MarkingUpObject/picborderway.h \
    Compute_Pofile/Form/MarkingUpProfile/profile_contextmenu.h \
    Compute_Pofile/Form/MarkingUpProfile/profile_processing.h \
    Compute_Pofile/Form/ReportKilometr/reportkilometr.h \
    Compute_Pofile/Form/ReportOjectProfile/object_profile.h \
    Compute_Pofile/Form/ReportPlan/reportplan.h \
    Compute_Pofile/Form/ReportPlanWay/reportstasionway.h \
    Compute_Pofile/Form/ReportStraightenedSlopes/reportstraightenedslopes.h \
    Compute_Pofile/Form/Scaled/keymovescaled.h \
    Compute_Pofile/Form/form.h \
    Compute_Pofile/Form/instrument.h \
    Compute_Pofile/data_apr.h \
    GenReport/generatorreport.h \
    SettView/bdradnas.h \
    Setting/setting.h \
    TableFilemodel/Menu/contextmenu.h \
    TableFilemodel/loadfiletable.h \
    TableFilemodel/tablemod.h \
    TableFilemodel/tablesortmodel.h \
    TreeWayModel/TreeSQLMod.h \
    TreeWayModel/loadtree.h \
    TreeWayModel/treesortmodelitms.h \
    bdconnector.h \
    compprofile.h \
    qcustomplot.h

FORMS += \
    Compute_Pofile/Form/form.ui \
    SettView/bdradnas.ui \
    compprofile.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    SettView/nastr.qrc \
    TreeWayModel/treeimg.qrc

# OpenGL библиотеки для разных платформ
win32:mingw: LIBS += -lopengl32 -lglu32
win32:msvc: LIBS += opengl32.lib glu32.lib
unix:!macx: LIBS += -lGL
macx: LIBS += -framework OpenGL
