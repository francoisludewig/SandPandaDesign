#include "mainwindow.h"

#include <QApplication>
#include <QStyleFactory>
#include <QSurfaceFormat>

int main(int argc, char *argv[])
{
    QCoreApplication::setAttribute(Qt::AA_UseDesktopOpenGL);

    QSurfaceFormat format;
    format.setRenderableType(QSurfaceFormat::OpenGL);        // pas OpenGL ES
    format.setProfile(QSurfaceFormat::CompatibilityProfile); // pipeline fixe
    format.setDepthBufferSize(24);
    format.setStencilBufferSize(8);
    QSurfaceFormat::setDefaultFormat(format);

    QApplication app(argc, argv);
    std::setlocale(LC_NUMERIC, "C");
    QApplication::setStyle("fusion");
    QApplication::setStyle(QStyleFactory::create("Fusion"));
    QPalette p;
    p = qApp->palette();
    p.setColor(QPalette::Window, QColor(53,53,53));
    p.setColor(QPalette::Button, QColor(53,53,53));
    p.setColor(QPalette::Highlight, QColor(26, 117, 173));
    p.setColor(QPalette::ButtonText, QColor(255,255,255));
    p.setColor(QPalette::AlternateBase, QColor(26, 117, 117));
    qApp->setPalette(p);
    MainWindow w;
    w.show();
    return app.exec();
}
