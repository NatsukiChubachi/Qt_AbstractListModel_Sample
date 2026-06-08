/**
 * @file main.cpp
 * @brief メインプログラムの開始点
 */
#include <QGuiApplication>
#include <QQmlApplicationEngine>


/**
 * @brief main関数
 * @param argc
 * @param argv
 * @return
 */
int main(int argc, char *argv[])
{

    // アプリケーション開始準備
    QGuiApplication app(argc, argv);

    QQmlApplicationEngine engine;
    const QUrl url(QStringLiteral("qrc:/Qt_AbstractListModel_Sample/main.qml"));
    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreated,
        &app,
        [url](QObject *obj, const QUrl &objUrl) {
            if (!obj && url == objUrl)
                QCoreApplication::exit(-1);
        },
        Qt::QueuedConnection);

    // QMLファイルの読込とQtアプリケーションの開始
    engine.load(url);

    return app.exec();
}
