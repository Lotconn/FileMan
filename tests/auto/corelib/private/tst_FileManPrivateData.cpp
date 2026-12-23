#include <QTest>
#include <private/fileman_p.hpp>

// NOLINTBEGIN(*magic-numbers)
// NOLINTBEGIN(*unnecessary-copy*)

class tst_FileManPrivateData : public QObject
{
    Q_OBJECT

private slots:
    static auto metaProperties() noexcept -> void
    {
        const QMetaType metaType = QMetaType::fromType<FileManPrivateData>();

        QCOMPARE(metaType.isValid(), true);

        static_assert(std::is_base_of_v<QSharedData, FileManPrivateData>,
                      "Class must be derived fro QSharedData");
        static_assert(QTypeInfo<FileManPrivateData>::isComplex != 0U,
                      "Class must have non-trivial copy & destruction operations");

        // ctors & dtors //////////////////////////////////////

        QCOMPARE(metaType.isDefaultConstructible(), true);
        QCOMPARE(metaType.isCopyConstructible(), true);
        QCOMPARE(metaType.isDestructible(), true);

        // operators //////////////////////////////////////////

        static_assert(!std::is_copy_assignable_v<FileManPrivateData>,
                      "Class must not have copy assignment operators");
        static_assert(!std::is_move_assignable_v<FileManPrivateData>,
                      "Class must not have move assignment operators");

        QCOMPARE(metaType.isEqualityComparable(), false);
        QCOMPARE(metaType.isOrdered(), false);

        // data member attributes /////////////////////////////

        static_assert(std::is_same_v<decltype(FileManPrivateData::m_id), QString>,
                      "Member must be of the required type");
        static_assert(std::is_same_v<decltype(FileManPrivateData::m_location), QUrl>,
                      "Member must be of the required type");
        static_assert(std::is_same_v<decltype(FileManPrivateData::m_status), int>,
                      "Member must be of the required type");
        static_assert(std::is_same_v<decltype(FileManPrivateData::m_status_b), int>,
                      "Member must be of the required type");
        static_assert(std::is_same_v<decltype(FileManPrivateData::m_status_l), int>,
                      "Member must be of the required type");
        static_assert(std::is_member_object_pointer_v<decltype(&FileManPrivateData::m_id)>,
                      "This non-static class member must be available");
        static_assert(std::is_member_object_pointer_v<decltype(&FileManPrivateData::m_location)>,
                      "This non-static class member must be available");
        static_assert(std::is_member_object_pointer_v<decltype(&FileManPrivateData::m_status)>,
                      "This non-static class member must be available");
        static_assert(std::is_member_object_pointer_v<decltype(&FileManPrivateData::m_status_b)>,
                      "This non-static class member must be available");
        static_assert(std::is_member_object_pointer_v<decltype(&FileManPrivateData::m_status_l)>,
                      "This non-static class member must be available");
    }

    static auto constructors() noexcept -> void
    {
        // Default constructor ////////////////////////////////
        const FileManPrivateData c_obj;

        QCOMPARE(c_obj.m_id, u""_s);
        QCOMPARE(c_obj.m_location, QUrl{ });
        QCOMPARE(c_obj.m_status, -1);
        QCOMPARE(c_obj.m_status_b, -1);
        QCOMPARE(c_obj.m_status_l, -1);
    }
};

QTEST_MAIN(tst_FileManPrivateData)
#include "tst_FileManPrivateData.moc"

// NOLINTEND(*unnecessary-copy*)
// NOLINTEND(*magic-numbers)