#include <QTest>
#include <QtTest/private/qcomparisontesthelper_p.h>
#include <private/fileman_p.hpp>

// NOLINTBEGIN(*magic-numbers)
// NOLINTBEGIN(*unnecessary-copy*)

class tst_rm_file_t : public QObject
{
    Q_OBJECT

private slots:
    static auto initTestCase_data() noexcept -> void
    {
        QTest::addColumn<int>("status_l");
        QTest::addColumn<int>("status_b");

        QTest::newRow("default") << -1 << -1;
        QTest::newRow("control-1") << 192 << 192;
        QTest::newRow("control-2") << -192 << -192;
        QTest::newRow("control-3") << 49152 << 49152;
        QTest::newRow("control-4") << -49152 << -49152;
    }

    static auto metaProperties() noexcept -> void
    {
        if (qstrcmp(QTest::currentGlobalDataTag(), "default") != 0)
            return;

        QCOMPARE(QMetaType::isRegistered(qMetaTypeId<rm_file_t>()), true);

        const QMetaType    metaType = QMetaType::fromType<rm_file_t>();
        const QMetaObject *metaObj  = metaType.metaObject();

        QCOMPARE(metaType.isValid(), true);
        QCOMPARE(metaObj->className(), "rm_file_t");
        QCOMPARE(metaObj, &rm_file_t::staticMetaObject);

        // ctors & dtors //////////////////////////////////////

        static_assert(QTypeInfo<rm_file_t>::isComplex != 0U,
                      "Class must have non-trivial copy & destruction operations");

        QCOMPARE(metaType.isDefaultConstructible(), true);
        static_assert(std::is_constructible_v<rm_file_t, int, int>,
                      "Class needs to be constructible with required signature");

        // Q_INVOKABLE tests
        QCOMPARE(metaObj->constructorCount(), 2);
        QCOMPARE_NE(metaObj->indexOfConstructor("rm_file_t()"), -1);
        QCOMPARE_NE(metaObj->indexOfConstructor("rm_file_t(int,int)"), -1);

        QCOMPARE(metaType.isCopyConstructible(), true);
        QCOMPARE(metaType.isMoveConstructible(), true);

        // These must not be Q_INVOKABLE annotated; covers both copy & move ctors
        QCOMPARE(metaObj->indexOfConstructor("rm_file_t(rm_file_t)"), -1);

        QCOMPARE(metaType.isDestructible(), true);

        // operators //////////////////////////////////////////

        static_assert(std::is_copy_assignable_v<rm_file_t>,
                      "Class needs to have copy assignment operator");
        static_assert(std::is_move_assignable_v<rm_file_t>,
                      "Class needs to have move assignment operator");

        QTestPrivate::testEqualityOperatorsCompile<rm_file_t>();
        QCOMPARE(metaType.isOrdered(), false);

        // other class attributes /////////////////////////////

        // Q_RELOCATABLE_TYPE test
        static_assert(QTypeInfo<rm_file_t>::isRelocatable != 0U,
                      "Class must be memory relocatable");
        // Q_GADGET test
        QCOMPARE(metaType.flags().testFlag(QMetaType::IsGadget), true);
        // QML_VALUE_TYPE(rm_file_t) test
        QCOMPARE_NE(metaObj->indexOfClassInfo("QML.Element"), -1);
        QCOMPARE(metaObj->classInfo(metaObj->indexOfClassInfo("QML.Element")).value(), "rm_file_t");
        // QML_STRUCTURED_VALUE test
        QCOMPARE_NE(metaObj->indexOfClassInfo("QML.Creatable"), -1);
        QCOMPARE(metaObj->classInfo(metaObj->indexOfClassInfo("QML.Creatable")).value(), "true");
        QCOMPARE_NE(metaObj->indexOfClassInfo("QML.CreationMethod"), -1);
        QCOMPARE(metaObj->classInfo(metaObj->indexOfClassInfo("QML.CreationMethod")).value(),
                 "structured");

        // data member attributes /////////////////////////////

        static_assert(std::is_member_object_pointer_v<decltype(&rm_file_t::d)>,
                      "This non-static class member must be available");
        static_assert(
                std::is_same_v<decltype(rm_file_t::d), QSharedDataPointer<FileManPrivateData>>,
                "Member must be of the required type");
        static_assert(sizeof(rm_file_t) == sizeof(void *),
                      "Class size must not exceed beyond the single d-pointer");

        // methods attributes /////////////////////////////////

        // Testing function signatures
        static_assert(std::is_same_v<decltype(&rm_file_t::isNull), bool (rm_file_t::*)() const>);
        static_assert(std::is_same_v<decltype(&rm_file_t::status_l), int (rm_file_t::*)() const>);
        static_assert(std::is_same_v<decltype(&rm_file_t::status_b), int (rm_file_t::*)() const>);
        static_assert(std::is_same_v<decltype(&rm_file_t::setStatus_l), void (rm_file_t::*)(int)>);
        static_assert(std::is_same_v<decltype(&rm_file_t::setStatus_b), void (rm_file_t::*)(int)>);

        // Number of Q_INVOKABLE methods
        QCOMPARE(metaObj->methodCount(), 1);

        const int idx = metaObj->indexOfMethod("isNull()");
        QCOMPARE_NE(idx, -1);
    }

    static auto constructors() noexcept -> void
    {
        QFETCH_GLOBAL(int, status_l);
        QFETCH_GLOBAL(int, status_b);

        // Default constructor ////////////////////////////////
        if (qstrcmp(QTest::currentGlobalDataTag(), "default") == 0) {
            const rm_file_t empty;

            QCOMPARE_NE(empty.d, nullptr);
            QCOMPARE(empty.d->m_status_l, status_l);
            QCOMPARE(empty.d->m_status_b, status_b);

            // Heap allocation tests
            const std::unique_ptr<rm_file_t> instance = std::make_unique<rm_file_t>();

            QCOMPARE_NE(instance->d, nullptr);
            QCOMPARE_NE(instance->d, empty.d);
            QCOMPARE(instance->d->m_status_l, status_l);
            QCOMPARE(instance->d->m_status_b, status_b);
            // Reference counts should be exactly 1 for `instance`
            QCOMPARE(instance->d->ref.loadRelaxed(), 1);

            return;
        }

        // Constructor with arguments /////////////////////////
        rm_file_t   var{ status_l, status_b };
        const auto &c_var = var;

        QCOMPARE_NE(c_var.d, nullptr);
        QCOMPARE(c_var.d->m_status_l, status_l);
        QCOMPARE(c_var.d->m_status_b, status_b);

        // Copy constructor ///////////////////////////////////
        const auto var_cp{ var };

        QCOMPARE_NE(var_cp.d, nullptr);
        QCOMPARE(var_cp.d->m_status_l, status_l);
        QCOMPARE(var_cp.d->m_status_l, c_var.d->m_status_l);
        QCOMPARE(var_cp.d->m_status_b, status_b);
        QCOMPARE(var_cp.d->m_status_b, c_var.d->m_status_b);

        // Destructor /////////////////////////////////////////

        // Reference count before destruction must be 2, indicating shared copies
        QCOMPARE(var_cp.d->ref.loadRelaxed(), 2);
        {
            const auto var_mv{ std::move(var) };

            QCOMPARE(c_var.d, nullptr);
            QCOMPARE_NE(var_mv.d, nullptr);
            QCOMPARE(var_mv.d->m_status_l, status_l);
            QCOMPARE(var_mv.d->m_status_b, status_b);
        }

        // Only var_cp should be remaining thus far
        QCOMPARE(var_cp.d->ref.loadRelaxed(), 1);
    }

    static auto operators() noexcept -> void
    {
        QFETCH_GLOBAL(int, status_l);
        QFETCH_GLOBAL(int, status_b);

        static bool defaultTestsDone   = false;
        const bool  testingDefaultData = qstrcmp(QTest::currentGlobalDataTag(), "default") == 0;

        const rm_file_t  empty;
        const rm_file_t  ctrl{ status_l, status_b };
        QList<rm_file_t> m_emptyList{ 2 };
        // this will be needed later below
        auto             variant1 = QVariant::fromValue(empty);

        // Default construction equality/inequality tests /////

        if (testingDefaultData) {
            if (!defaultTestsDone) {
                // Idempotence tests (const, mutable, reversed, and moves)
                QT_TEST_EQUALITY_OPS(empty, empty, true);
                QT_TEST_EQUALITY_OPS(empty, ctrl, true);

                // Copy assignment with brace instantiation
                const rm_file_t lc_empty = { };

                QT_TEST_EQUALITY_OPS(lc_empty, empty, true);

                defaultTestsDone = true;
            }
        } else
            QT_TEST_EQUALITY_OPS(empty, ctrl, false);

        // Equal variable mutation inequality tests ///////////

        m_emptyList[0].d->m_status_l = status_l;
        QT_TEST_EQUALITY_OPS(m_emptyList.at(0), empty, testingDefaultData);

        m_emptyList[1].d->m_status_b = status_b;
        QT_TEST_EQUALITY_OPS(m_emptyList.at(1), empty, testingDefaultData);

        // Non-const copy assingment operator with equality/inequality tests

        // Copy assignment with brace instantiation
        rm_file_t   var      = { status_l, status_b };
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
        QCOMPARE(c_var.d, qvariant_cast<rm_file_t>(variant2).d.constData());
        QCOMPARE(c_var.d, qvariant_cast<rm_file_t>(variant3).d.constData());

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
        QTest::addColumn<int>("tst_status_b");
        QTest::addColumn<int>("tst_status_l");

        QTest::newRow("test") << 3 << -30;
    }

    static auto accessMethods() noexcept -> void
    {
        QFETCH_GLOBAL(int, status_l);
        QFETCH_GLOBAL(int, status_b);
        QFETCH(int, tst_status_b);
        QFETCH(int, tst_status_l);

        rm_file_t        var;
        QList<rm_file_t> vars;
        constexpr int    idx_null     = 0;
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
            QCOMPARE(vars.at(idx_null).status_l(), status_l);
            QCOMPARE(vars.at(idx_null).status_b(), status_b);
        } else {
            QCOMPARE_NE(vars.at(idx_null).status_l(), status_l);
            QCOMPARE_NE(vars.at(idx_null).status_b(), status_b);
        }

        vars.append({ status_l, status_b });
        constexpr int idx_ctrl = 1;
        vars.append(vars.at(idx_ctrl));
        vars.append(vars.at(idx_ctrl));
        constexpr int idx_cp_0 = 2;
        constexpr int idx_cp_1 = 3;

        // Base should be implicitly shared, having refcount of 3
        int refCount = vars.at(idx_ctrl).d->ref.loadRelaxed();
        QCOMPARE(refCount, 3);

        // Read accessor tests ////////////////////////////////

        // Const accessors must not change refCount; using QList::operator[] to expose `d` as
        // non-const, incurring a shared-data detach in QList in the process. Using either at() or
        // [] is virtually the same onwards, except when calling data() on add_file_t's d pointer
        QCOMPARE(vars[idx_ctrl].isNull(), false);
        QCOMPARE(vars.at(idx_ctrl).d->ref.loadRelaxed(), refCount);

        QCOMPARE(vars[idx_ctrl].status_l(), status_l);
        QCOMPARE(vars.at(idx_ctrl).d->ref.loadRelaxed(), refCount);

        QCOMPARE(vars[idx_ctrl].status_b(), status_b);
        QCOMPARE(vars.at(idx_ctrl).d->ref.loadRelaxed(), refCount);

        vars.append(std::move(vars[idx_cp_0]));
        constexpr int idx_mv = 4;

        QCOMPARE(vars.at(idx_cp_0).isNull(), true);
        QCOMPARE(vars.at(idx_mv).isNull(), false);
        QCOMPARE(vars.at(idx_ctrl).d->ref.loadRelaxed(), refCount);

        // Write accessors tests //////////////////////////////

        if (testingDefaultData) {
            vars[idx_null].setStatus_l(tst_status_l);
            QCOMPARE(vars.at(idx_null).status_l(), status_l);
            QCOMPARE(vars.at(idx_ctrl).d->ref.loadRelaxed(), refCount);

            vars[idx_null].setStatus_b(tst_status_b);
            QCOMPARE(vars.at(idx_null).status_b(), status_b);
            QCOMPARE(vars.at(idx_ctrl).d->ref.loadRelaxed(), refCount);
        }

        // Identical values must not be assigned and thus leaving refCount unchanged
        vars[idx_mv].setStatus_l(status_l);
        QCOMPARE(vars[idx_mv].status_l(), status_l);
        QCOMPARE(vars[idx_mv], vars[idx_ctrl]);
        QCOMPARE(vars.at(idx_mv).d, vars.at(idx_ctrl).d);
        QCOMPARE(vars.at(idx_ctrl).d->ref.loadRelaxed(), refCount);

        vars[idx_mv].setStatus_l(tst_status_l);
        QCOMPARE(vars[idx_mv].status_l(), tst_status_l);
        QCOMPARE_NE(vars[idx_mv], vars[idx_ctrl]);
        QCOMPARE_NE(vars[idx_mv], vars[idx_cp_1]);
        QCOMPARE_NE(vars[idx_mv].status_l(), vars[idx_ctrl].status_l());
        QCOMPARE(vars[idx_mv].status_b(), vars[idx_ctrl].status_b());
        QCOMPARE(vars.at(idx_ctrl).d->ref.loadRelaxed(), --refCount);

        vars[idx_cp_1].setStatus_b(status_b);
        QCOMPARE(vars[idx_cp_1].status_b(), status_b);
        QCOMPARE(vars[idx_cp_1], vars[idx_ctrl]);
        QCOMPARE(vars.at(idx_cp_1).d, vars.at(idx_ctrl).d);
        QCOMPARE(vars.at(idx_ctrl).d->ref.loadRelaxed(), refCount);

        vars[idx_cp_1].setStatus_b(tst_status_b);
        QCOMPARE(vars[idx_cp_1].status_b(), tst_status_b);
        QCOMPARE_NE(vars[idx_cp_1], vars[idx_ctrl]);
        QCOMPARE_NE(vars[idx_cp_1], vars[idx_mv]);
        QCOMPARE(vars[idx_cp_1].status_l(), vars[idx_ctrl].status_l());
        QCOMPARE_NE(vars[idx_cp_1].status_b(), vars[idx_ctrl].status_b());
        QCOMPARE(vars.at(idx_ctrl).d->ref.loadRelaxed(), --refCount);
    }

    static auto properties_data() noexcept -> void
    {
        QFETCH_GLOBAL(int, status_l);
        QFETCH_GLOBAL(int, status_b);

        QTest::addColumn<QString>("propName");
        QTest::addColumn<QMetaType::Type>("typeId");
        QTest::addColumn<QVariant>("defaultValue");
        QTest::addColumn<QVariant>("newValue");

        QTest::newRow("statusLProp")
                << u"status_l"_s << QMetaType::Int << QVariant{ -1 } << QVariant{ status_l };
        QTest::newRow("statusBProp")
                << u"status_b"_s << QMetaType::Int << QVariant{ -1 } << QVariant{ status_b };
    }

    static auto properties() noexcept -> void
    {
        QFETCH(QString, propName);
        QFETCH(QMetaType::Type, typeId);
        QFETCH(QVariant, defaultValue);
        QFETCH(QVariant, newValue);

        const QMetaObject *metaObj = &rm_file_t::staticMetaObject;

        // Exactly two properties available
        QCOMPARE(metaObj->propertyCount(), 2);

        const int propIndex = metaObj->indexOfProperty(qPrintable(propName));
        QCOMPARE_NE(propIndex, -1);

        const QMetaProperty prop = metaObj->property(propIndex);

        QCOMPARE(prop.typeId(), typeId);
        QCOMPARE(prop.isReadable(), true);
        QCOMPARE(prop.isWritable(), true);

        rm_file_t   gadget;
        const auto &c_gadget = gadget;

        QCOMPARE(prop.readOnGadget(&c_gadget), defaultValue);
        prop.writeOnGadget(&gadget, newValue);
        QCOMPARE(prop.readOnGadget(&c_gadget), newValue);
    }
};

QTEST_MAIN(tst_rm_file_t)
#include "tst_rm_file_t.moc"

// NOLINTEND(*unnecessary-copy*)
// NOLINTEND(*magic-numbers)