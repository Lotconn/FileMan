#ifndef FILEMAN_HPP
#define FILEMAN_HPP

#include <QDir>
#include <QObject>
#include <QQmlEngine>
#include <QSharedDataPointer>

#include <fileman_versiontagging.hpp>

class FileManPrivate;
class FileManPrivateData;

class tst_add_file_t;
class tst_rm_file_t;
class tst_FileMan;

class FM_EXPORT add_file_t
{
    Q_GADGET
    QML_VALUE_TYPE(add_file_t)
    QML_STRUCTURED_VALUE

    Q_PROPERTY(int status READ status WRITE setStatus)
    Q_PROPERTY(QUrl location READ location WRITE setLocation)
    Q_PROPERTY(QString id READ id WRITE setId)

    friend tst_add_file_t;
    friend FM_EXPORT auto comparesEqual(const add_file_t &lhs, const add_file_t &rhs) noexcept
            -> bool;

    Q_DECLARE_EQUALITY_COMPARABLE(add_file_t)

    QSharedDataPointer<FileManPrivateData> d;

public:
    Q_INVOKABLE add_file_t();
    Q_INVOKABLE add_file_t(int status, const QUrl &location, const QString &id);

    add_file_t(const add_file_t &other);
    add_file_t(add_file_t &&other) noexcept;

    ~add_file_t();

    auto operator=(const add_file_t &other) -> add_file_t &;
    auto operator=(add_file_t &&other) noexcept -> add_file_t &;

    Q_INVOKABLE [[nodiscard]] auto isNull() const -> bool;

    [[nodiscard]] auto id() const -> QString;
    [[nodiscard]] auto location() const -> QUrl;
    auto               setStatus(int status) -> void;
    auto               setLocation(const QUrl &location) -> void;
    auto               setId(const QString &id) -> void;
    [[nodiscard]] auto status() const -> int;
};
Q_DECLARE_TYPEINFO(add_file_t, Q_RELOCATABLE_TYPE);

class FM_EXPORT rm_file_t
{
    Q_GADGET
    QML_VALUE_TYPE(rm_file_t)
    QML_STRUCTURED_VALUE

    Q_PROPERTY(int status_l READ status_l WRITE setStatus_l)
    Q_PROPERTY(int status_b READ status_b WRITE setStatus_b)

    friend tst_rm_file_t;
    friend FM_EXPORT auto comparesEqual(const rm_file_t &lhs, const rm_file_t &rhs) noexcept
            -> bool;

    Q_DECLARE_EQUALITY_COMPARABLE(rm_file_t)

    QSharedDataPointer<FileManPrivateData> d;

public:
    Q_INVOKABLE rm_file_t();
    Q_INVOKABLE rm_file_t(int status_l, int status_b);

    rm_file_t(const rm_file_t &other);
    rm_file_t(rm_file_t &&other) noexcept;

    ~rm_file_t();

    auto operator=(const rm_file_t &other) -> rm_file_t &;
    auto operator=(rm_file_t &&other) noexcept -> rm_file_t &;

    Q_INVOKABLE [[nodiscard]] auto isNull() const -> bool;

    auto               setStatus_b(int status_b) -> void;
    auto               setStatus_l(int status_l) -> void;
    [[nodiscard]] auto status_l() const -> int;
    [[nodiscard]] auto status_b() const -> int;
};
Q_DECLARE_TYPEINFO(rm_file_t, Q_RELOCATABLE_TYPE);

class FM_EXPORT FileMan : public QObject
{
    Q_OBJECT
    Q_CLASSINFO("RegisterEnumClassesUnscoped", "false")
    Q_DECLARE_PRIVATE(FileMan)
    Q_DISABLE_COPY_MOVE(FileMan)
    QML_ELEMENT
    QML_SINGLETON

    friend tst_FileMan;
    FileManPrivate *const d_ptr;

public:
    explicit FileMan(QObject *parent = nullptr);
    explicit FileMan(const QDir &storeDir, QObject *parent = nullptr);
    explicit FileMan(const QString &appName, QObject *parent = nullptr);
    FileMan(const QString &orgName, const QString &appName, QObject *parent = nullptr);
    ~FileMan() override;

    ////////////////////////////////////////////////////////////////////////////////////////////////
    //  Type/Enum definitions
    ////////////////////////////////////////////////////////////////////////////////////////////////

    enum Category : quint8 {
        None  = 0x00,
        Audio = 0x01,
        Image = 0x02,
        Video = 0x04,
        All   = Audio | Image | Video,
        // ceiling is 0xFF
    };
    Q_DECLARE_FLAGS(Categories, Category)
    Q_FLAG(Categories)

    enum Error : quint8 {
        Success          = 0,
        Busy             = EBUSY,
        Canceled         = ECANCELED,
        Exists           = EEXIST,
        FileTooBig       = EFBIG,
        Invalid          = EINVAL,
        IOError          = EIO,
        Loop             = ELOOP,
        NotADir          = ENOTDIR,
        NotFound         = ENOENT,
        NotPermitted     = EPERM,
        NotSupported     = EOPNOTSUPP,
        NotUnique        = 76, // This is ENOTUNIQ
        PermissionDenied = EACCES,
        TryAgain         = EAGAIN,
        // ceiling is 0xFF
    };
    Q_ENUM(Error)

    ////////////////////////////////////////////////////////////////////////////////////////////////
    //  Function definitions
    ////////////////////////////////////////////////////////////////////////////////////////////////

    Q_INVOKABLE auto addFile(const QUrl &fileUrl, bool overwrite,
                             Categories categories = Category::All) -> add_file_t;
    Q_INVOKABLE auto addFile(const QUrl &fileUrl, Categories categories = Category::All)
            -> add_file_t;
    Q_INVOKABLE [[nodiscard]] auto categoryDir(Category category) const -> QUrl;
    Q_INVOKABLE auto               refreshStore() -> int;
    Q_INVOKABLE auto               rmFile(const QUrl &fileUrl) -> rm_file_t;
    Q_INVOKABLE auto               rmFile(const QString &fileId) -> rm_file_t;
    Q_INVOKABLE [[nodiscard]] auto storeDir() const -> QUrl;

    // Statics //

    Q_INVOKABLE static auto categoryToString(Category category) -> QString;
    Q_INVOKABLE static auto errorToString(Error error) -> QString;
    Q_INVOKABLE static auto fileName(const QUrl &fileUrl) -> QString;
    Q_INVOKABLE static auto fromStringToCategory(const QString &categoryName) -> Category;
    Q_INVOKABLE static auto fromStringToError(const QString &errorName) -> Error;
    static auto             instance() -> FileMan &;
    static auto             instanceExists() -> bool;
    static auto             toString(Category category) -> QString;
    static auto             toString(Error error) -> QString;
};
Q_DECLARE_OPERATORS_FOR_FLAGS(FileMan::Categories)

#endif /* FILEMAN_HPP */