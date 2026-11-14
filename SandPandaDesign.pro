QT       += core gui openglwidgets
greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# Nom de l'exécutable (utilisé aussi pour l'icône et le fichier .desktop)
TARGET = sandpandadesign

SOURCES += \
    Model/cone.cpp \
    Model/cuboid.cpp \
    Model/disk.cpp \
    Model/elbow.cpp \
    Model/granule.cpp \
    Model/importedgranule.cpp \
    Model/lattice.cpp \
    Model/linkedcells.cpp \
    Model/plan.cpp \
    Model/setup.cpp \
    Model/solid.cpp \
    Model/sphere.cpp \
    Model/stripeonsphere.cpp \
    Model/velocity.cpp \
    Presenter/conepresenter.cpp \
    Presenter/cuboidpresenter.cpp \
    Presenter/diskpresenter.cpp \
    Presenter/elbowpresenter.cpp \
    Presenter/latticepresenter.cpp \
    Presenter/messagepresenter.cpp \
    Presenter/planpresenter.cpp \
    Presenter/setupcontactmodelpresenter.cpp \
    Presenter/setupgraviptypresenter.cpp \
    Presenter/setuptimepresenter.cpp \
    Presenter/velocitiespresenter.cpp \
    Presenter/velocitypresenter.cpp \
    Repository/containerrepository.cpp \
    Repository/jsonserializer.cpp \
    Repository/sphererepository.cpp \
    Widgets/animationwidget.cpp \
    Widgets/conescombobox.cpp \
    Widgets/conetablewidget.cpp \
    Widgets/cuboidscombobox.cpp \
    Widgets/cuboidtablewidget.cpp \
    Widgets/disktablewidget.cpp \
    Widgets/elbowtablewidget.cpp \
    Widgets/latticetablewidget.cpp \
    Widgets/myglwidget.cpp \
    Widgets/plantablewidget.cpp \
    Widgets/saveloadexportwidget.cpp \
    Widgets/setupcontactmodelwidget.cpp \
    Widgets/setupgravitywidget.cpp \
    Widgets/setuptimewidget.cpp \
    Widgets/velocitiestabwidget.cpp \
    main.cpp \
    mainwindow.cpp

HEADERS += \
    Model/cone.h \
    Model/cuboid.h \
    Model/disk.h \
    Model/elbow.h \
    Model/granule.h \
    Model/importedgranule.h \
    Model/lattice.h \
    Model/linkedcells.h \
    Model/plan.h \
    Model/setup.h \
    Model/solid.h \
    Model/sphere.h \
    Model/stripeonsphere.h \
    Model/velocity.h \
    Presenter/conepresenter.h \
    Presenter/cuboidpresenter.h \
    Presenter/diskpresenter.h \
    Presenter/elbowpresenter.h \
    Presenter/latticepresenter.h \
    Presenter/messagepresenter.h \
    Presenter/planpresenter.h \
    Presenter/setupcontactmodelpresenter.h \
    Presenter/setupgraviptypresenter.h \
    Presenter/setuptimepresenter.h \
    Presenter/velocitiespresenter.h \
    Presenter/velocitypresenter.h \
    Repository/containerrepository.h \
    Repository/jsonserializer.h \
    Repository/sphererepository.h \
    Widgets/animationwidget.h \
    Widgets/conescombobox.h \
    Widgets/conetablewidget.h \
    Widgets/cuboidscombobox.h \
    Widgets/cuboidtablewidget.h \
    Widgets/disktablewidget.h \
    Widgets/elbowtablewidget.h \
    Widgets/latticetablewidget.h \
    Widgets/myglwidget.h \
    Widgets/plantablewidget.h \
    Widgets/saveloadexportwidget.h \
    Widgets/setupcontactmodelwidget.h \
    Widgets/setupgravitywidget.h \
    Widgets/setuptimewidget.h \
    Widgets/velocitiestablewidget.h \
    Widgets/velocitiestabwidget.h \
    mainwindow.h

INCLUDEPATH += Widgets

FORMS += \
    mainwindow.ui

# ---------------------------------------------------------------------------
#  Bibliothèques
# ---------------------------------------------------------------------------
unix {
    LIBS += -lGL -lGLU -lglut -ljsoncpp
    INCLUDEPATH += /usr/include/jsoncpp/
    DEPENDPATH  += /usr/include/jsoncpp/
}
win32 {
    LIBS += -lopengl32 -lglu32
    LIBS += -L$$PWD/../../../3rdparties/jsoncpp/lib/ -llibjsoncpp.dll
}

# ---------------------------------------------------------------------------
#  Installation Linux : "make install"
#  Par défaut dans ~/.local (pas besoin de sudo).
#  Pour une installation système :  qmake PREFIX=/usr/local  puis  sudo make install
# ---------------------------------------------------------------------------
unix:!android {
    isEmpty(PREFIX): PREFIX = $$(HOME)/.local

    # Fichier .desktop généré à partir du modèle (remplace $$PREFIX et $$TARGET)
    desktopfile.input  = $$PWD/deploy/sandpandadesign.desktop.in
    desktopfile.output = $$OUT_PWD/$${TARGET}.desktop
    QMAKE_SUBSTITUTES += desktopfile

    # Exécutable
    target.path = $$PREFIX/bin

    # Lanceur (menu des applications / dock)
    desktop.path  = $$PREFIX/share/applications
    desktop.files = $$OUT_PWD/$${TARGET}.desktop

    # Icône
    icon.path  = $$PREFIX/share/icons/hicolor/scalable/apps
    icon.files = $$PWD/deploy/$${TARGET}.svg

    # Rafraîchit les caches de GNOME après installation
    refresh.path  = $$PREFIX
    refresh.extra = update-desktop-database $$PREFIX/share/applications || true ; \
                    gtk-update-icon-cache -f -t $$PREFIX/share/icons/hicolor || true

    INSTALLS += target desktop icon refresh
}
