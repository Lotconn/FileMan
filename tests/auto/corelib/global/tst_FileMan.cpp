#include <QTest>

#include "private/fileman_p.hpp"

// NOLINTBEGIN(*magic-numbers)
// NOLINTBEGIN(*unnecessary-copy*)

class tst_FileMan : public QObject
{
    Q_OBJECT

private slots:
    static auto metaProperties() noexcept -> void;
    static auto enums() noexcept -> void;
    static auto flag_operators() noexcept -> void;
};

auto tst_FileMan::metaProperties() noexcept -> void
{
    static_assert(std::is_base_of_v<QObject, FileMan>, "Class needs to be QObject-derived");

    const auto  metaType = QMetaType::fromType<FileMan>();
    const auto *metaObj  = metaType.metaObject();

    // private:
    // Q_OBJECT test //////////////////////////////////////

    QCOMPARE(metaType.isValid(), true);
    QCOMPARE(metaObj->className(), "FileMan");
    QCOMPARE(metaObj, &FileMan::staticMetaObject);

    // Q_CLASSINFO() test /////////////////////////////////

    int idx = metaObj->indexOfClassInfo("RegisterEnumClassesUnscoped");
    QCOMPARE_NE(idx, -1);
    QCOMPARE(metaObj->classInfo(idx).value(), "false");

    // Q_DECLARE_PRIVATE() test ///////////////////////////

    using d_func       = FileManPrivate *(FileMan::*)() noexcept;
    using d_func_const = const FileManPrivate *(FileMan::*)() const noexcept;

    static_assert(std::is_same_v<decltype(static_cast<d_func>(&FileMan::d_func)), d_func>);
    static_assert(
            std::is_same_v<decltype(static_cast<d_func_const>(&FileMan::d_func)), d_func_const>);

    // Q_DISABLE_COPY_MOVE() test /////////////////////////

    static_assert(!std::is_copy_constructible_v<FileMan>);
    static_assert(!std::is_move_constructible_v<FileMan>);
    static_assert(!std::is_copy_assignable_v<FileMan>);
    static_assert(!std::is_move_assignable_v<FileMan>);

    // QML_ELEMENT test ///////////////////////////////////

    idx = metaObj->indexOfClassInfo("QML.Element");
    QCOMPARE_NE(idx, -1);
    QCOMPARE(metaObj->classInfo(idx).value(), "auto");

    // QML_SINGLETON test /////////////////////////////////

    idx = metaObj->indexOfClassInfo("QML.Singleton");
    QCOMPARE_NE(idx, -1);
    QCOMPARE(metaObj->classInfo(idx).value(), "true");

    // d_ptr test /////////////////////////////////////////
    static_assert(std::is_member_object_pointer_v<decltype(&FileMan::d_ptr)>);
    static_assert(std::is_same_v<decltype(FileMan::d_ptr), FileManPrivate *const>);

    // pubic:
    // ctors & dtors //////////////////////////////////////

    static_assert(QTypeInfo<FileMan>::isComplex != 0U);
    static_assert(std::is_default_constructible_v<FileMan>);
    static_assert(std::is_constructible_v<FileMan, QObject *>);
    static_assert(std::is_constructible_v<FileMan, const QDir &>);
    static_assert(std::is_constructible_v<FileMan, const QDir &, QObject *>);
    static_assert(std::is_constructible_v<FileMan, const QString &>);
    static_assert(std::is_constructible_v<FileMan, const QString &, QObject *>);
    static_assert(std::is_constructible_v<FileMan, const QString &, const QString &>);
    static_assert(std::is_constructible_v<FileMan, const QString &, const QString &, QObject *>);
    static_assert(std::is_destructible_v<FileMan>);

    // explicit tests
    static_assert(!std::is_convertible_v<QObject *, FileMan>);
    static_assert(!std::is_convertible_v<const QDir &, FileMan>);
    static_assert(!std::is_convertible_v<const QString &, FileMan>);

    // Methods attributes /////////////////////////////////

    // All overloads
    // addFile()
    using addFile_func_1 = add_file_t (FileMan::*)(const QUrl &, bool, FileMan::Categories);
    using addFile_func_2 = add_file_t (FileMan::*)(const QUrl &, FileMan::Categories);

    static_assert(std::is_same_v<decltype(static_cast<addFile_func_1>(&FileMan::addFile)),
                                 addFile_func_1>);
    static_assert(std::is_same_v<decltype(static_cast<addFile_func_2>(&FileMan::addFile)),
                                 addFile_func_2>);
    static_assert(requires(FileMan &fm, const QUrl &url, bool ow) {
        { fm.addFile(url, ow) } -> std::same_as<add_file_t>;
    });
    static_assert(requires(FileMan &fm, const QUrl &url) {
        { fm.addFile(url) } -> std::same_as<add_file_t>;
    });

    // rmFile()
    using rmFile_func_1 = rm_file_t (FileMan::*)(const QUrl &);
    using rmFile_func_2 = rm_file_t (FileMan::*)(const QString &);

    static_assert(
            std::is_same_v<decltype(static_cast<rmFile_func_1>(&FileMan::rmFile)), rmFile_func_1>);
    static_assert(
            std::is_same_v<decltype(static_cast<rmFile_func_2>(&FileMan::rmFile)), rmFile_func_2>);

    // toString()
    using toString_func_1 = QString (*)(FileMan::Category);
    using toString_func_2 = QString (*)(FileMan::Error);

    static_assert(std::is_same_v<decltype(static_cast<toString_func_1>(&FileMan::toString)),
                                 toString_func_1>);
    static_assert(std::is_same_v<decltype(static_cast<toString_func_2>(&FileMan::toString)),
                                 toString_func_2>);

    // The rest
    static_assert(std::is_same_v<decltype(&FileMan::categoryDir),
                                 QUrl (FileMan::*)(FileMan::Category) const>);
    static_assert(std::is_same_v<decltype(&FileMan::refreshStore), int (FileMan::*)()>);

    // All statics
    static_assert(std::is_same_v<decltype(&FileMan::storeDir), QUrl (FileMan::*)() const>);
    static_assert(
            std::is_same_v<decltype(&FileMan::categoryToString), QString (*)(FileMan::Category)>);
    static_assert(std::is_same_v<decltype(&FileMan::errorToString), QString (*)(FileMan::Error)>);
    static_assert(std::is_same_v<decltype(&FileMan::fileName), QString (*)(const QUrl &)>);
    static_assert(std::is_same_v<decltype(&FileMan::fromStringToCategory),
                                 FileMan::Category (*)(const QString &)>);
    static_assert(std::is_same_v<decltype(&FileMan::fromStringToError),
                                 FileMan::Error (*)(const QString &)>);
    static_assert(std::is_same_v<decltype(&FileMan::instance), FileMan &(*)()>);
    static_assert(std::is_same_v<decltype(&FileMan::instanceExists), bool (*)()>);

    // Q_INVOKABLE tests //////////////////////////////////

    // Number of Q_INVOKABLE methods; class declared methods start at methodOffset() which isn't
    // necessarily 0
    QCOMPARE(metaObj->methodCount() - metaObj->methodOffset(), 14);

    QCOMPARE_NE(metaObj->indexOfMethod("addFile(QUrl,bool,Categories)"), -1);
    QCOMPARE_NE(metaObj->indexOfMethod("addFile(QUrl,bool)"), -1);
    QCOMPARE_NE(metaObj->indexOfMethod("addFile(QUrl,Categories)"), -1);
    QCOMPARE_NE(metaObj->indexOfMethod("addFile(QUrl)"), -1);
    QCOMPARE_NE(metaObj->indexOfMethod("categoryDir(Category)"), -1);
    QCOMPARE_NE(metaObj->indexOfMethod("refreshStore()"), -1);
    QCOMPARE_NE(metaObj->indexOfMethod("rmFile(QUrl)"), -1);
    QCOMPARE_NE(metaObj->indexOfMethod("rmFile(QString)"), -1);
    QCOMPARE_NE(metaObj->indexOfMethod("storeDir()"), -1);
    QCOMPARE_NE(metaObj->indexOfMethod("categoryToString(Category)"), -1);
    QCOMPARE_NE(metaObj->indexOfMethod("errorToString(Error)"), -1);
    QCOMPARE_NE(metaObj->indexOfMethod("fileName(QUrl)"), -1);
    QCOMPARE_NE(metaObj->indexOfMethod("fromStringToCategory(QString)"), -1);
    QCOMPARE_NE(metaObj->indexOfMethod("fromStringToError(QString)"), -1);
}

auto tst_FileMan::enums() noexcept -> void
{
    const auto *metaObj = &FileMan::staticMetaObject;

    // Category enum tests ////////////////////////////

    static_assert(std::is_enum_v<FileMan::Category>);
    static_assert(std::is_same_v<std::underlying_type_t<FileMan::Category>, quint8>);

    // Value tests
    static_assert(qToUnderlying(FileMan::None) == 0x00);
    static_assert(qToUnderlying(FileMan::Audio) == 0x01);
    static_assert(qToUnderlying(FileMan::Image) == 0x02);
    static_assert(qToUnderlying(FileMan::Video) == 0x04);
    static_assert(qToUnderlying(FileMan::All) == 0x07);

    // Q_DECLARE_FLAGS() tests
    static_assert(std::is_same_v<FileMan::Categories, QFlags<FileMan::Category>>);

    // Q_FLAG() tests
    int idx = metaObj->indexOfEnumerator("Categories");
    QCOMPARE_NE(idx, -1);
    QCOMPARE(metaObj->enumerator(idx).isValid(), true);
    QCOMPARE(metaObj->enumerator(idx).isFlag(), true);

    // Error enum tests ///////////////////////////////

    static_assert(std::is_enum_v<FileMan::Error>);
    static_assert(std::is_same_v<std::underlying_type_t<FileMan::Error>, quint8>);

    // Value tests
    static_assert(qToUnderlying(FileMan::Success) == 0);
    static_assert(qToUnderlying(FileMan::Busy) == EBUSY);
    static_assert(qToUnderlying(FileMan::Canceled) == ECANCELED);
    static_assert(qToUnderlying(FileMan::Exists) == EEXIST);
    static_assert(qToUnderlying(FileMan::FileTooBig) == EFBIG);
    static_assert(qToUnderlying(FileMan::Invalid) == EINVAL);
    static_assert(qToUnderlying(FileMan::IOError) == EIO);
    static_assert(qToUnderlying(FileMan::Loop) == ELOOP);
    static_assert(qToUnderlying(FileMan::NotADir) == ENOTDIR);
    static_assert(qToUnderlying(FileMan::NotFound) == ENOENT);
    static_assert(qToUnderlying(FileMan::NotPermitted) == EPERM);
    static_assert(qToUnderlying(FileMan::NotSupported) == EOPNOTSUPP);
    static_assert(qToUnderlying(FileMan::NotUnique) == 76);
    static_assert(qToUnderlying(FileMan::PermissionDenied) == EACCES);
    static_assert(qToUnderlying(FileMan::TryAgain) == EAGAIN);

    // Q_ENUM() tests
    idx = metaObj->indexOfEnumerator("Error");
    QCOMPARE_NE(idx, -1);
    QCOMPARE(metaObj->enumerator(idx).isValid(), true);
    QCOMPARE(metaObj->enumerator(idx).isFlag(), false);
}

auto tst_FileMan::flag_operators() noexcept -> void
{
    static_assert(std::is_same_v<decltype(FileMan::Audio | FileMan::Image), FileMan::Categories>);
    static_assert(std::is_same_v<decltype(FileMan::Audio & FileMan::Image), FileMan::Categories>);
    static_assert(std::is_same_v<decltype(FileMan::Audio ^ FileMan::Image), FileMan::Categories>);
}

QTEST_MAIN(tst_FileMan)
#include "tst_FileMan.moc"

// NOLINTEND(*unnecessary-copy*)
// NOLINTEND(*magic-numbers)