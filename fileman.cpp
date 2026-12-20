#include <private/fileman_p.hpp>

static QAtomicPointer<FileMan> s_singletonInstance; // NOLINT(*avoid-non-const-global-variables)

FileMan::FileMan(const QDir &storeDir, QObject *parent)
    : QObject{ parent }, d_ptr{ new FileManPrivate{ this } }
{
    Q_D(FileMan);
    d->initPathsAndDicts(storeDir);
    d->p_storeLock = std::make_unique<QLockFile>(
            QDir{ d->m_storeDirPath }.absoluteFilePath(".fileman.lock"_L1));

    if (!s_singletonInstance.testAndSetRelease(nullptr, this))
        logFatal << "A second FileMan instance was constructed; only one instance may exist per "
                    "process";
}

FileMan::FileMan(const QString &appName, QObject *parent)
    : FileMan{ FileManPrivate::resolveDataDir(appName), parent }
{
}

FileMan::FileMan(const QString &orgName, const QString &appName, QObject *parent)
    : FileMan{ FileManPrivate::resolveDataDir(orgName, appName), parent }
{
}

FileMan::FileMan(QObject *parent) : FileMan{ FileManPrivate::resolveDataDir(), parent } { }

FileMan::~FileMan()
{
    s_singletonInstance.storeRelease(nullptr);
}

auto FileMan::instance() -> FileMan &
{
    FileMan *const self = s_singletonInstance.loadAcquire();

    if (self == nullptr)
        logFatal << "No instance constructed. FileMan must be explicitly instantiated before "
                    "invoking the instance";

    return *self;
}

auto FileMan::instanceExists() -> bool
{
    return (s_singletonInstance.loadAcquire() != nullptr);
}