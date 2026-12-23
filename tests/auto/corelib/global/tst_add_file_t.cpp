#include <QTest>
#include <QtTest/private/qcomparisontesthelper_p.h>
#include <private/fileman_p.hpp>

// NOLINTBEGIN(*magic-numbers)
// NOLINTBEGIN(*unnecessary-copy*)

class tst_add_file_t : public QObject
{
    Q_OBJECT

private slots:
    static auto initTestCase_data() noexcept -> void
    {
        QTest::addColumn<int>("status");
        QTest::addColumn<QUrl>("location");
        QTest::addColumn<QString>("id");

        QTest::newRow("default") << -1 << QUrl{ } << u""_s;
        QTest::newRow("control-1") << 10 << QUrl{ u"https://lotconn.org"_s } << u"7fd35baf"_s;
        QTest::newRow("control-2")
                << -32767 << QUrl{ u"https://qt.io"_s } << u"8097679f00da48609eac331bdce7cc85"_s;
    }

    static auto metaProperties() noexcept -> void
    {
        if (qstrcmp(QTest::currentGlobalDataTag(), "default") != 0)
            return;

        QCOMPARE(QMetaType::isRegistered(qMetaTypeId<add_file_t>()), true);

        const QMetaType    metaType = QMetaType::fromType<add_file_t>();
        const QMetaObject *metaObj  = metaType.metaObject();

        QCOMPARE(metaType.isValid(), true);
        QCOMPARE(metaObj->className(), "add_file_t");
        QCOMPARE(metaObj, &add_file_t::staticMetaObject);

        // ctors & dtors //////////////////////////////////////

        static_assert(QTypeInfo<add_file_t>::isComplex != 0U,
                      "Class must have non-trivial copy & destruction operations");

        QCOMPARE(metaType.isDefaultConstructible(), true);
        static_assert(std::is_constructible_v<add_file_t, int, const QUrl &, const QString &>,
                      "Class needs to be constructible with required signature");

        // Q_INVOKABLE tests
        QCOMPARE(metaObj->constructorCount(), 2);
        QCOMPARE_NE(metaObj->indexOfConstructor("add_file_t()"), -1);
        QCOMPARE_NE(metaObj->indexOfConstructor("add_file_t(int,QUrl,QString)"), -1);

        QCOMPARE(metaType.isCopyConstructible(), true);
        QCOMPARE(metaType.isMoveConstructible(), true);

        // These must not be Q_INVOKABLE annotated; covers both copy & move ctors
        QCOMPARE(metaObj->indexOfConstructor("add_file_t(add_file_t)"), -1);

        QCOMPARE(metaType.isDestructible(), true);

        // operators //////////////////////////////////////////

        static_assert(std::is_copy_assignable_v<add_file_t>,
                      "Class needs to have copy assignment operator");
        static_assert(std::is_move_assignable_v<add_file_t>,
                      "Class needs to have move assignment operator");

        QTestPrivate::testEqualityOperatorsCompile<add_file_t>();
        QCOMPARE(metaType.isOrdered(), false);

        // other class attributes /////////////////////////////

        // Q_RELOCATABLE_TYPE test
        static_assert(QTypeInfo<add_file_t>::isRelocatable != 0U,
                      "Class must be memory relocatable");
        // Q_GADGET test
        QCOMPARE(metaType.flags().testFlag(QMetaType::IsGadget), true);
        // QML_VALUE_TYPE(add_file_t) test
        QCOMPARE_NE(metaObj->indexOfClassInfo("QML.Element"), -1);
        QCOMPARE(metaObj->classInfo(metaObj->indexOfClassInfo("QML.Element")).value(),
                 "add_file_t");
        // QML_STRUCTURED_VALUE test
        QCOMPARE_NE(metaObj->indexOfClassInfo("QML.Creatable"), -1);
        QCOMPARE(metaObj->classInfo(metaObj->indexOfClassInfo("QML.Creatable")).value(), "true");
        QCOMPARE_NE(metaObj->indexOfClassInfo("QML.CreationMethod"), -1);
        QCOMPARE(metaObj->classInfo(metaObj->indexOfClassInfo("QML.CreationMethod")).value(),
                 "structured");

        // data member attributes /////////////////////////////

        static_assert(std::is_member_object_pointer_v<decltype(&add_file_t::d)>,
                      "This non-static class member must be available");
        static_assert(
                std::is_same_v<decltype(add_file_t::d), QSharedDataPointer<FileManPrivateData>>,
                "Member must be of the required type");
        static_assert(sizeof(add_file_t) == sizeof(void *),
                      "Class size must not exceed beyond the single d-pointer");

        // methods attributes /////////////////////////////////

        // Testing function signatures
        static_assert(std::is_same_v<decltype(&add_file_t::isNull), bool (add_file_t::*)() const>);
        static_assert(std::is_same_v<decltype(&add_file_t::status), int (add_file_t::*)() const>);
        static_assert(
                std::is_same_v<decltype(&add_file_t::location), QUrl (add_file_t::*)() const>);
        static_assert(std::is_same_v<decltype(&add_file_t::id), QString (add_file_t::*)() const>);
        static_assert(std::is_same_v<decltype(&add_file_t::setStatus), void (add_file_t::*)(int)>);
        static_assert(std::is_same_v<decltype(&add_file_t::setLocation),
                                     void (add_file_t::*)(const QUrl &)>);
        static_assert(std::is_same_v<decltype(&add_file_t::setId),
                                     void (add_file_t::*)(const QString &)>);

        // Number of Q_INVOKABLE methods
        QCOMPARE(metaObj->methodCount(), 1);

        const int idx = metaObj->indexOfMethod("isNull()");
        QCOMPARE_NE(idx, -1);
    }

    static auto constructors() noexcept -> void
    {
        QFETCH_GLOBAL(int, status);
        QFETCH_GLOBAL(QUrl, location);
        QFETCH_GLOBAL(QString, id);

        // Default constructor ////////////////////////////////
        if (qstrcmp(QTest::currentGlobalDataTag(), "default") == 0) {
            const add_file_t empty;

            QCOMPARE_NE(empty.d, nullptr);
            QCOMPARE(empty.d->m_status, status);
            QCOMPARE(empty.d->m_location, location);
            QCOMPARE(empty.d->m_id, id);

            // Heap allocation tests
            const std::unique_ptr<add_file_t> instance = std::make_unique<add_file_t>();

            QCOMPARE_NE(instance->d, nullptr);
            QCOMPARE_NE(instance->d, empty.d);
            QCOMPARE(instance->d->m_status, status);
            QCOMPARE(instance->d->m_location, location);
            QCOMPARE(instance->d->m_id, id);
            // Reference counts should be exactly 1 for `instance`
            QCOMPARE(instance->d->ref.loadRelaxed(), 1);

            return;
        }

        // Constructor with arguments /////////////////////////
        add_file_t  var{ status, location, id };
        const auto &c_var = var;

        QCOMPARE_NE(c_var.d, nullptr);
        QCOMPARE(c_var.d->m_status, status);
        QCOMPARE(c_var.d->m_location, location);
        QCOMPARE(c_var.d->m_id, id);

        // Copy constructor ///////////////////////////////////
        const auto var_cp{ var };

        QCOMPARE_NE(var_cp.d, nullptr);
        QCOMPARE(var_cp.d->m_status, status);
        QCOMPARE(var_cp.d->m_status, c_var.d->m_status);
        QCOMPARE(var_cp.d->m_location, location);
        QCOMPARE(var_cp.d->m_location, c_var.d->m_location);
        QCOMPARE(var_cp.d->m_id, id);
        QCOMPARE(var_cp.d->m_id, c_var.d->m_id);

        // Destructor /////////////////////////////////////////

        // Reference count before destruction must be 2, indicating shared copies
        QCOMPARE(var_cp.d->ref.loadRelaxed(), 2);
        {
            const auto var_mv{ std::move(var) };

            QCOMPARE(c_var.d, nullptr);
            QCOMPARE_NE(var_mv.d, nullptr);
            QCOMPARE(var_mv.d->m_status, status);
            QCOMPARE(var_mv.d->m_location, location);
            QCOMPARE(var_mv.d->m_id, id);
        }

        // Only var_cp should be remaining thus far
        QCOMPARE(var_cp.d->ref.loadRelaxed(), 1);
    }

    static auto operators() noexcept -> void
    {
        QFETCH_GLOBAL(int, status);
        QFETCH_GLOBAL(QUrl, location);
        QFETCH_GLOBAL(QString, id);

        static bool defaultTestsDone   = false;
        const bool  testingDefaultData = qstrcmp(QTest::currentGlobalDataTag(), "default") == 0;

        const add_file_t  empty;
        const add_file_t  ctrl{ status, location, id };
        QList<add_file_t> m_emptyList{ 3 };
        // this will be needed later below
        auto              variant1 = QVariant::fromValue(empty);

        // Default construction equality/inequality tests /////

        if (testingDefaultData) {
            if (!defaultTestsDone) {
                // Idempotence tests (const, mutable, reversed, and moves)
                QT_TEST_EQUALITY_OPS(empty, empty, true);
                QT_TEST_EQUALITY_OPS(empty, ctrl, true);

                // Copy assignment with brace instantiation
                const add_file_t lc_empty = { };

                QT_TEST_EQUALITY_OPS(lc_empty, empty, true);

                defaultTestsDone = true;
            }
        } else
            QT_TEST_EQUALITY_OPS(empty, ctrl, false);

        // Equal variable mutation inequality tests ///////////

        m_emptyList[0].d->m_status = status;
        QT_TEST_EQUALITY_OPS(m_emptyList.at(0), empty, testingDefaultData);

        m_emptyList[1].d->m_location = location;
        QT_TEST_EQUALITY_OPS(m_emptyList.at(1), empty, testingDefaultData);

        m_emptyList[2].d->m_id = id;
        QT_TEST_EQUALITY_OPS(m_emptyList.at(2), empty, testingDefaultData);

        // Non-const copy assingment operator with equality/inequality tests

        // Copy assignment with brace instantiation
        add_file_t  var      = { status, location, id };
        auto        var_cp   = var;
        const auto &c_var    = var;
        const auto &c_var_cp = var_cp;

        // var must not be made null
        QCOMPARE_NE(c_var.d, nullptr);

        // these will be needed later below
        auto variant2 = QVariant::fromValue(var);
        auto variant3 = QVariant::fromValue(var_cp);
        int  refCount = 4;

        // QSharedDataPointer equalities
        QCOMPARE(c_var.d, c_var_cp.d);
        QCOMPARE(c_var.d, qvariant_cast<add_file_t>(variant2).d.constData());
        QCOMPARE(c_var.d, qvariant_cast<add_file_t>(variant3).d.constData());

        // Ref count upto now should be exactly 4
        QCOMPARE(c_var.d->ref.loadRelaxed(), refCount);

        // equality tests
        QT_TEST_EQUALITY_OPS(var, ctrl, true);
        QT_TEST_EQUALITY_OPS(var, var_cp, true);
        // shared-data must not detach
        QCOMPARE(c_var.d->ref.loadRelaxed(), refCount);
        QCOMPARE(c_var.d, c_var_cp.d);

        // idempotence tests
        QT_TEST_EQUALITY_OPS(var, var, true);
        var = var;
        // idempotence ops must not detach
        QCOMPARE(c_var.d->ref.loadRelaxed(), refCount);
        QCOMPARE(c_var.d, c_var_cp.d);

        // inequality tests
        QT_TEST_EQUALITY_OPS(var, m_emptyList.at(0), testingDefaultData);
        // shared-data must not detach
        QCOMPARE(c_var.d->ref.loadRelaxed(), refCount);

        // Move assignment operator tests /////////////////////

        var = std::move(var);

        // Move idempotence must not detach
        QCOMPARE(c_var.d->ref.loadRelaxed(), refCount);
        QCOMPARE(c_var.d, c_var_cp.d);
        QCOMPARE_NE(c_var.d, nullptr);

        auto        var_mv   = std::move(var);
        const auto &c_var_mv = var_mv;

        // shared-data must not increase
        QCOMPARE(c_var_cp.d->ref.loadRelaxed(), refCount);
        QCOMPARE(c_var_cp.d, c_var_mv.d);
        QCOMPARE(c_var.d, nullptr);

        // Null copy assignment test //////////////////////////

        auto var_cp_null = var;

        QCOMPARE(var_cp_null.d.constData(), nullptr);
        QT_TEST_EQUALITY_OPS(var, var_cp_null, true);
        // shared-data must not increase
        QCOMPARE(c_var_cp.d->ref.loadRelaxed(), refCount);

        // Empty-vs-null objects inequality test //////////////

        QT_TEST_EQUALITY_OPS(var, empty, false);
        // shared-data must not detach
        QCOMPARE(c_var_cp.d->ref.loadRelaxed(), refCount);

        // Populated-vs-null objects inequality test //////////

        QT_TEST_EQUALITY_OPS(var, var_cp, false);
        // shared-data must not detach
        QCOMPARE(c_var_cp.d->ref.loadRelaxed(), refCount);

        // Null objects equality test /////////////////////////

        // The following shouldn't be segfaulting;
        var_cp.d.reset();
        QT_TEST_EQUALITY_OPS(var, var_cp, true);

        // Null objects reuse test ////////////////////////////

        var_cp = var_mv;
        QCOMPARE_NE(c_var_cp.d, nullptr);
        // shared-data must increment now for the copy, but balanced by the removal of one ref
        // earlier
        QCOMPARE(c_var_mv.d->ref.loadRelaxed(), refCount);
        QCOMPARE(c_var_cp.d, c_var_mv.d);

        var = std::move(var_mv);
        QCOMPARE(c_var_mv.d, nullptr);
        QCOMPARE_NE(c_var.d, nullptr);
        // shared-data must not detach
        QCOMPARE(c_var_cp.d->ref.loadRelaxed(), refCount);
        QCOMPARE(c_var.d, c_var_cp.d);

        // QVariant comparisons ///////////////////////////////

        if (testingDefaultData)
            QCOMPARE(variant1, variant2);
        else
            QCOMPARE_NE(variant1, variant2);

        QCOMPARE(variant2, variant3);
    }

    static auto accessMethods_data() noexcept -> void
    {
        QTest::addColumn<int>("tst_status");
        QTest::addColumn<QUrl>("tst_location");
        QTest::addColumn<QString>("tst_id");

        QTest::newRow("test") << 3 << QUrl{ u"samba://nowhere.dir/"_s } << "nowhere share";
    }

    static auto accessMethods() noexcept -> void
    {
        QFETCH_GLOBAL(int, status);
        QFETCH_GLOBAL(QUrl, location);
        QFETCH_GLOBAL(QString, id);
        QFETCH(int, tst_status);
        QFETCH(QUrl, tst_location);
        QFETCH(QString, tst_id);

        add_file_t        var;
        QList<add_file_t> vars;
        constexpr int     idx_null    = 0;
        const bool testingDefaultData = (qstrcmp(QTest::currentGlobalDataTag(), "default") == 0);

        vars.append(var);

        // [NOTE] Using QList::operator[] over QList::at() affects only QList's implicit sharing,
        // not add_file_t's as long as data() is not (implicitly) called. Tests are not conducted
        // for this Qt behavior.

        // [NOTE] vars.at(idx) is same as using a const reference to vars[idx]

        QCOMPARE(vars.at(idx_null).isNull(), false);

        vars[idx_null].d.reset();
        QCOMPARE(vars.at(idx_null).isNull(), true);

        if (testingDefaultData) {
            QCOMPARE(vars.at(idx_null).status(), status);
            QCOMPARE(vars.at(idx_null).location(), location);
            QCOMPARE(vars.at(idx_null).id(), id);
        } else {
            QCOMPARE_NE(vars.at(idx_null).status(), status);
            QCOMPARE_NE(vars.at(idx_null).location(), location);
            QCOMPARE_NE(vars.at(idx_null).id(), id);
        }

        vars.append({ status, location, id });
        constexpr int idx_ctrl = 1;
        vars.append(vars.at(idx_ctrl));
        vars.append(vars.at(idx_ctrl));
        vars.append(vars.at(idx_ctrl));
        constexpr int idx_cp_0 = 2;
        constexpr int idx_cp_1 = 3;
        constexpr int idx_cp_2 = 4;

        // Base should be implicitly shared, having refcount of 4
        int refCount = vars.at(idx_ctrl).d->ref.loadRelaxed();
        QCOMPARE(refCount, 4);

        // Read accessor tests ////////////////////////////////

        // Const accessors must not change refCount; using QList::operator[] to expose `d` as
        // non-const, incurring a shared-data detach in QList in the process. Using either at() or
        // [] is virtually the same onwards, except when calling data() on add_file_t's d pointer
        QCOMPARE(vars[idx_ctrl].isNull(), false);
        QCOMPARE(vars.at(idx_ctrl).d->ref.loadRelaxed(), refCount);

        QCOMPARE(vars[idx_ctrl].status(), status);
        QCOMPARE(vars.at(idx_ctrl).d->ref.loadRelaxed(), refCount);

        QCOMPARE(vars[idx_ctrl].location(), location);
        QCOMPARE(vars.at(idx_ctrl).d->ref.loadRelaxed(), refCount);

        QCOMPARE(vars[idx_ctrl].id(), id);
        QCOMPARE(vars.at(idx_ctrl).d->ref.loadRelaxed(), refCount);

        vars.append(std::move(vars[idx_cp_0]));
        constexpr int idx_mv = 5;

        QCOMPARE(vars.at(idx_cp_0).isNull(), true);
        QCOMPARE(vars.at(idx_mv).isNull(), false);
        QCOMPARE(vars.at(idx_ctrl).d->ref.loadRelaxed(), refCount);

        // Assignment through read accessors test
        vars[idx_ctrl].location() = tst_location;
        QCOMPARE(vars[idx_ctrl].location(), location);
        QCOMPARE(vars.at(idx_ctrl).d->ref.loadRelaxed(), refCount);

        vars[idx_ctrl].id() = tst_id;
        QCOMPARE(vars[idx_ctrl].id(), id);
        QCOMPARE(vars.at(idx_ctrl).d->ref.loadRelaxed(), refCount);

        // Write accessors tests //////////////////////////////

        if (testingDefaultData) {
            vars[idx_null].setStatus(tst_status);
            QCOMPARE(vars.at(idx_null).status(), status);
            QCOMPARE(vars.at(idx_ctrl).d->ref.loadRelaxed(), refCount);

            vars[idx_null].setLocation(tst_location);
            QCOMPARE(vars.at(idx_null).location(), location);
            QCOMPARE(vars.at(idx_ctrl).d->ref.loadRelaxed(), refCount);

            vars[idx_null].setId(tst_id);
            QCOMPARE(vars.at(idx_null).id(), id);
            QCOMPARE(vars.at(idx_ctrl).d->ref.loadRelaxed(), refCount);
        }

        // Identical values must not be assigned and thus leaving shared data unchanged
        vars[idx_mv].setStatus(status);
        QCOMPARE(vars[idx_mv].status(), status);
        QCOMPARE(vars[idx_mv], vars[idx_ctrl]);
        QCOMPARE(vars.at(idx_mv).d, vars.at(idx_ctrl).d);
        QCOMPARE(vars.at(idx_ctrl).d->ref.loadRelaxed(), refCount);

        vars[idx_mv].setStatus(tst_status);
        QCOMPARE(vars[idx_mv].status(), tst_status);
        QCOMPARE_NE(vars[idx_mv], vars[idx_ctrl]);
        QCOMPARE_NE(vars[idx_mv], vars[idx_cp_1]);
        QCOMPARE_NE(vars[idx_mv], vars[idx_cp_2]);
        QCOMPARE_NE(vars[idx_mv].status(), vars[idx_ctrl].status());
        QCOMPARE(vars[idx_mv].location(), vars[idx_ctrl].location());
        QCOMPARE(vars[idx_mv].id(), vars[idx_ctrl].id());
        QCOMPARE(vars.at(idx_ctrl).d->ref.loadRelaxed(), --refCount);

        vars[idx_cp_1].setLocation(location);
        QCOMPARE(vars[idx_cp_1].location(), location);
        QCOMPARE(vars[idx_cp_1], vars[idx_ctrl]);
        QCOMPARE(vars.at(idx_cp_1).d, vars.at(idx_ctrl).d);
        QCOMPARE(vars.at(idx_ctrl).d->ref.loadRelaxed(), refCount);

        vars[idx_cp_1].setLocation(tst_location);
        QCOMPARE(vars[idx_cp_1].location(), tst_location);
        QCOMPARE_NE(vars[idx_cp_1], vars[idx_ctrl]);
        QCOMPARE_NE(vars[idx_cp_1], vars[idx_mv]);
        QCOMPARE_NE(vars[idx_cp_1], vars[idx_cp_2]);
        QCOMPARE(vars[idx_cp_1].status(), vars[idx_ctrl].status());
        QCOMPARE_NE(vars[idx_cp_1].location(), vars[idx_ctrl].location());
        QCOMPARE(vars[idx_cp_1].id(), vars[idx_ctrl].id());
        QCOMPARE(vars.at(idx_ctrl).d->ref.loadRelaxed(), --refCount);

        vars[idx_cp_2].setId(id);
        QCOMPARE(vars[idx_cp_2].id(), id);
        QCOMPARE(vars[idx_cp_2], vars[idx_ctrl]);
        QCOMPARE(vars.at(idx_cp_2).d, vars.at(idx_ctrl).d);
        QCOMPARE(vars.at(idx_ctrl).d->ref.loadRelaxed(), refCount);

        vars[idx_cp_2].setId(tst_id);
        QCOMPARE(vars[idx_cp_2].id(), tst_id);
        QCOMPARE_NE(vars[idx_cp_2], vars[idx_ctrl]);
        QCOMPARE_NE(vars[idx_cp_2], vars[idx_mv]);
        QCOMPARE_NE(vars[idx_cp_2], vars[idx_cp_1]);
        QCOMPARE(vars[idx_cp_2].status(), vars[idx_ctrl].status());
        QCOMPARE(vars[idx_cp_2].location(), vars[idx_ctrl].location());
        QCOMPARE_NE(vars[idx_cp_2].id(), vars[idx_ctrl].id());
        QCOMPARE(vars.at(idx_ctrl).d->ref.loadRelaxed(), --refCount);
    }

    static auto properties_data() noexcept -> void
    {
        QFETCH_GLOBAL(int, status);
        QFETCH_GLOBAL(QUrl, location);
        QFETCH_GLOBAL(QString, id);

        QTest::addColumn<QString>("propName");
        QTest::addColumn<QMetaType::Type>("typeId");
        QTest::addColumn<QVariant>("defaultValue");
        QTest::addColumn<QVariant>("newValue");

        QTest::newRow("statusProp")
                << u"status"_s << QMetaType::Int << QVariant{ -1 } << QVariant{ status };
        QTest::newRow("locationProp")
                << u"location"_s << QMetaType::QUrl << QVariant{ QUrl{ } } << QVariant{ location };
        QTest::newRow("idProp") << u"id"_s << QMetaType::QString << QVariant{ u""_s }
                                << QVariant{ id };
    }

    static auto properties() noexcept -> void
    {
        QFETCH(QString, propName);
        QFETCH(QMetaType::Type, typeId);
        QFETCH(QVariant, defaultValue);
        QFETCH(QVariant, newValue);

        const QMetaObject *metaObj = &add_file_t::staticMetaObject;

        // Exactly three properties available
        QCOMPARE(metaObj->propertyCount(), 3);

        const int propIndex = metaObj->indexOfProperty(qPrintable(propName));
        QCOMPARE_NE(propIndex, -1);

        const QMetaProperty prop = metaObj->property(propIndex);

        QCOMPARE(prop.typeId(), typeId);
        QCOMPARE(prop.isReadable(), true);
        QCOMPARE(prop.isWritable(), true);

        add_file_t  gadget;
        const auto &c_gadget = gadget;

        QCOMPARE(prop.readOnGadget(&c_gadget), defaultValue);
        prop.writeOnGadget(&gadget, newValue);
        QCOMPARE(prop.readOnGadget(&c_gadget), newValue);
    }
};

QTEST_MAIN(tst_add_file_t)
#include "tst_add_file_t.moc"

// NOLINTEND(*unnecessary-copy*)
// NOLINTEND(*magic-numbers)