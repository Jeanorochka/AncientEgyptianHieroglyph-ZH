#include "Engine.h"
#include <QDir>
#include <QFontDatabase>
#include <QGuiApplication>
#include <QIcon>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QQuickStyle>
#include <QQuickWindow>
#include <QSettings>
#include <QTemporaryDir>
#include <QTimer>

int main(int argc, char **argv) {
    const bool smoke = argc > 1 && QByteArray(argv[1]) == "--smoke-test";
    if (smoke) {
        if (qEnvironmentVariableIsEmpty("QT_QPA_PLATFORM"))
            qputenv("QT_QPA_PLATFORM", "offscreen");
        qputenv("QT_QUICK_BACKEND", "software");
    }
    QGuiApplication app(argc, argv);
    app.setOrganizationName("Jeanorochka");
    app.setOrganizationDomain("jeanorochka.github.io");
    app.setApplicationName("Translator");
    app.setApplicationVersion(TRANSLATOR_VERSION);
    app.setWindowIcon(QIcon(":/assets/translator.png"));
    QQuickStyle::setStyle("Basic");

    // The test must not overwrite any user settings.
    QTemporaryDir scratch;
    if (smoke) {
        QSettings::setDefaultFormat(QSettings::IniFormat);
        QSettings::setPath(QSettings::IniFormat, QSettings::UserScope, scratch.path());
    }
    auto registerFont = [](QString file, QChar::Script script) {
        int id = QFontDatabase::addApplicationFont(":/assets/" + file);
        auto families = QFontDatabase::applicationFontFamilies(id);
        if (families.isEmpty())
            return false;
        QFontDatabase::addApplicationFallbackFontFamily(script, families.first());
        return true;
    };
    if (!registerFont("NotoSansEgyptianHieroglyphs-Regular.ttf", QChar::Script_EgyptianHieroglyphs) ||
        !registerFont("NotoSansCJKsc-subset.otf", QChar::Script_Han)) {
        qCritical("Unable to load bundled fonts");
        return 2;
    }
    Engine engine;
    QQmlApplicationEngine qml;
    qml.rootContext()->setContextProperty("engine", &engine);
    qml.load(QUrl("qrc:/ui/Main.qml"));
    if (qml.rootObjects().isEmpty())
        return 3;
    if (smoke) {
        auto window = qobject_cast<QQuickWindow *>(qml.rootObjects().front());
        if (!window || engine.translate("我的名字", "auto")["output"] != QString("𓂋𓈖𓀀"))
            return 4;
        QTimer::singleShot(400, &app, [&app, window] {
            auto out = qEnvironmentVariable("TRANSLATOR_TEST_SCREENSHOT");
            if (!out.isEmpty() && !window->grabWindow().save(out))
                app.exit(5);
            else
                app.quit();
        });
    }
    return app.exec();
}
