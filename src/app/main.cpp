#include <QtCore/QCoreApplication>
#include <QtCore/QObject>
#include <QtCore/Qt>
#include <QtGui/QGuiApplication>
#include <QtQml/QQmlApplicationEngine>

int main(int argc, char *argv[]) {
    QGuiApplication app(argc, argv);

    QQmlApplicationEngine engine;
    QObject::connect(
        &engine, &QQmlApplicationEngine::objectCreationFailed, &app, []() { QCoreApplication::exit(-1); }, Qt::QueuedConnection
    );

    engine.loadFromModule("MemoRe", "Main");
    return app.exec();
}
