#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>

#include "CalculatorEngine.h"

int main(int argc, char *argv[]) {
    QGuiApplication app(argc, argv);

    QQmlApplicationEngine engine;

    CalculatorEngine calcEngine;
    engine.rootContext()->setContextProperty("calcEngine", &calcEngine);

    const QUrl url(u"qrc:/Calculator/qml/Main.qml"_qs);
    QObject::connect(&engine, &QQmlApplicationEngine::objectCreated, &app, [url](QObject *obj, const QUrl &objUrl) {
        if (!obj && url == objUrl)
            QCoreApplication::exit(-1);
    }, Qt::QueuedConnection);
    engine.load(url);

    return app.exec();
}


