#include <FileMan>
#include <QQmlContext>
#include <QtQuickTest/quicktest.h>

namespace {

using Qt::StringLiterals::operator""_L1;

class Setup : public QObject
{
    Q_OBJECT

public:
    explicit Setup(QObject *parent = nullptr) : QObject{ parent } { }

    // NOLINTNEXTLINE(*redundant-access-specifiers)
public slots:
    static auto applicationAvailable() -> void
    {
        qmlRegisterTypesAndRevisions<add_file_t>("Lotconn.FileMan", FM_VERSION_MAJOR);
        qmlRegisterTypesAndRevisions<rm_file_t>("Lotconn.FileMan", FM_VERSION_MAJOR);
    }

    static auto qmlEngineAvailable(QQmlEngine *engine) -> void
    {
        QStringList paths;

        for (const auto &path : engine->importPathList()) {
            if (path != "qrc:/qt/qml" && !path.contains("tests/qml") && !path.contains("build")) {
                paths.append(path);
            }
        }

        engine->setImportPathList(paths);

        if (!FileMan::instanceExists())
            new FileMan{ engine };

        engine->rootContext()->setContextProperty("FileMan"_L1, &FileMan::instance());
    }
};
} // namespace

QUICK_TEST_MAIN_WITH_SETUP(FileManQmlRootCtxTests, Setup)
#include "main_rootCtx.moc"
