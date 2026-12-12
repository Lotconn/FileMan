#include <private/fileman_p.hpp>

#include "tst_rm_file_t.hpp"

auto tst_rm_file_t::initTestCase_data() noexcept -> void
{
    QTest::addColumn<int>("status_l");
    QTest::addColumn<int>("status_b");

    // NOLINTBEGIN(*magic-numbers)
    QTest::newRow("default") << 0 << 0;
    QTest::newRow("control-1") << 192 << 192;
    QTest::newRow("control-2") << -192 << -192;
    QTest::newRow("control-3") << 49152 << 49152;
    QTest::newRow("control-4") << -49152 << -49152;
    // NOLINTEND(*magic-numbers)
}

auto tst_rm_file_t::typesMatch() noexcept -> void
{
    bool typeMatched =
            std::is_same_v<decltype(rm_file_t::d), QSharedDataPointer<FileManPrivateData>>;
    QVERIFY(typeMatched);
}

auto tst_rm_file_t::constructors() noexcept -> void
{
    QFETCH_GLOBAL(int, status_l);
    QFETCH_GLOBAL(int, status_b);

    if (qstrcmp(QTest::currentGlobalDataTag(), "default") == 0) {
        const rm_file_t empty;

        QCOMPARE_NE(empty.d, nullptr);
        QCOMPARE(empty.d->m_status_l, 0);
        QCOMPARE(empty.d->m_status_b, 0);

        return;
    }

    rm_file_t   var{ status_l, status_b };
    const auto &c_var = var;

    QCOMPARE_NE(c_var.d, nullptr);
    QCOMPARE(c_var.d->m_status_l, status_l);
    QCOMPARE(c_var.d->m_status_b, status_b);

    const auto var_cp{ var }; // NOLINT(*unnecessary-copy*)

    QCOMPARE_NE(var_cp.d, nullptr);
    QCOMPARE(var_cp.d->m_status_l, status_l);
    QCOMPARE(var_cp.d->m_status_b, status_b);

    // Reference counts should be exactly 2 for var and var_cp
    QCOMPARE(var_cp.d->ref.loadRelaxed(), 2);

    // ~rm_file_t() test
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

auto tst_rm_file_t::operators() noexcept -> void
{
    QFETCH_GLOBAL(int, status_l);
    QFETCH_GLOBAL(int, status_b);

    const rm_file_t empty;
    rm_file_t       m_empty;

    // default construction operator==() test
    if (qstrcmp(QTest::currentGlobalDataTag(), "default") == 0) {
        QVERIFY(empty == (rm_file_t{ status_l, status_b }));
        QVERIFY((rm_file_t{ status_l, status_b }) == empty);
        QVERIFY(!(empty != (rm_file_t{ status_l, status_b })));
        QCOMPARE_EQ(empty, (rm_file_t{ status_l, status_b }));
        QCOMPARE_EQ((rm_file_t{ status_l, status_b }), empty);
        QCOMPARE(empty, (rm_file_t{ status_l, status_b }));

        return;
    }

    // default construction operator!=() test
    QVERIFY(empty != (rm_file_t{ status_l, status_b }));
    QVERIFY((rm_file_t{ status_l, status_b }) != empty);
    QVERIFY(!(empty == (rm_file_t{ status_l, status_b })));
    QCOMPARE_NE(empty, (rm_file_t{ status_l, status_b }));
    QCOMPARE_NE((rm_file_t{ status_l, status_b }), empty);

    // operator=() instantiation
    rm_file_t   var      = { status_l, status_b };
    const auto &c_var    = var;
    // operator=(const rm_file_t &other)
    const auto  var_cp_1 = var; // NOLINT(*unnecessary-copy*)
    auto        var_cp_2 = var; // NOLINT(*unnecessary-copy*)

    // Ref count upto now should be exactly 3
    QCOMPARE(c_var.d->ref.loadRelaxed(), 3);

    // data objects operator==() test; shared-data must not detach

    // mutable vs const
    QVERIFY(var == var_cp_1);
    QVERIFY(var_cp_1 == var);
    QVERIFY(!(var != var_cp_1));
    QCOMPARE_EQ(var, var_cp_1);
    QCOMPARE_EQ(var_cp_1, var);
    QCOMPARE(var, var_cp_1);

    QCOMPARE(c_var.d->ref.loadRelaxed(), 3);

    // mutable vs mutable
    QVERIFY(var == var_cp_2);
    QVERIFY(var_cp_2 == var);
    QVERIFY(!(var != var_cp_2));
    QCOMPARE_EQ(var, var_cp_2);
    QCOMPARE_EQ(var_cp_2, var);
    QCOMPARE(var, var_cp_2);

    QCOMPARE(c_var.d->ref.loadRelaxed(), 3);

    // data objects operator!=() test; shared-data must not detach

    // mutable vs const
    QVERIFY(var != empty);
    QVERIFY(empty != var);
    QVERIFY(!(var == empty));
    QCOMPARE_NE(var, empty);
    QCOMPARE_NE(empty, var);

    QCOMPARE(c_var.d->ref.loadRelaxed(), 3);

    // mutable vs mutable
    QVERIFY(var != m_empty);
    QVERIFY(m_empty != var);
    QVERIFY(!(var == m_empty));
    QCOMPARE_NE(var, m_empty);
    QCOMPARE_NE(m_empty, var);

    QCOMPARE(c_var.d->ref.loadRelaxed(), 3);

    // operator=(add_file_t &&other) test
    const auto var_mv = std::move(var);
    QCOMPARE(c_var.d, nullptr);
    QCOMPARE(var_cp_1, var_mv);

    // empty-vs-null objects operator!=() test; shared-data must not detach

    // mutable vs const
    QVERIFY(var != empty);
    QVERIFY(empty != var);
    QVERIFY(!(var == empty));
    QCOMPARE_NE(var, empty);
    QCOMPARE_NE(empty, var);

    QCOMPARE(var_cp_1.d->ref.loadRelaxed(), 3);

    // mutable vs mutable

    QVERIFY(var != m_empty);
    QVERIFY(m_empty != var);
    QVERIFY(!(var == m_empty));
    QCOMPARE_NE(var, m_empty);
    QCOMPARE_NE(m_empty, var);

    QCOMPARE(var_cp_1.d->ref.loadRelaxed(), 3);

    // The following shouldn't be segfaulting; null objects operator==() test
    var_cp_2.d.reset();
    QVERIFY(var == var_cp_2);
    QVERIFY(var_cp_2 == var);
    QVERIFY(!(var != var_cp_2));
    QCOMPARE_EQ(var, var_cp_2);
    QCOMPARE_EQ(var_cp_2, var);
    QCOMPARE(var, var_cp_2);

    // Ref count upto now should still be exactly 2
    QCOMPARE(var_cp_1.d->ref.loadRelaxed(), 2);
}

auto tst_rm_file_t::implicitSharing() noexcept -> void
{
    QFETCH_GLOBAL(int, status_l);
    QFETCH_GLOBAL(int, status_b);

    rm_file_t   var        = { status_l, status_b };
    auto        var_cp_1   = var; // NOLINT(*unnecessary-copy*)
    auto        var_cp_2   = var; // NOLINT(*unnecessary-copy*)
    const auto &c_var      = var;
    const auto &c_var_cp_1 = var_cp_1;
    const auto &c_var_cp_2 = var_cp_2;

    // Base should be implicitly shared, having refcount of 3
    int refCount = c_var.d->ref.loadRelaxed();
    QCOMPARE(refCount, 3);

    QCOMPARE(c_var.d, c_var_cp_1.d);
    QCOMPARE(c_var.d, c_var_cp_2.d);

    var_cp_1.d->m_status_l = 3;

    // Base should now detach, decrementing the refcount by 1
    QCOMPARE(c_var.d->ref.loadRelaxed(), --refCount);

    QCOMPARE(c_var.d, c_var_cp_2.d);
    QCOMPARE_NE(c_var.d, c_var_cp_1.d);

    QCOMPARE_NE(c_var.d->m_status_l, c_var_cp_1.d->m_status_l);
    QCOMPARE(c_var.d->m_status_b, c_var_cp_1.d->m_status_b);

    if (qstrcmp(QTest::currentGlobalDataTag(), "default") == 0) {
        const std::unique_ptr<rm_file_t> instance = std::make_unique<rm_file_t>();

        QCOMPARE_NE(instance, nullptr);
        QCOMPARE_NE(instance->d, nullptr);
        QCOMPARE(instance->d->m_status_l, status_l);
        QCOMPARE(instance->d->m_status_b, status_b);

        // Reference counts should be exactly 1 for `instance`, but previous one should remain
        // unchanged
        QCOMPARE(c_var.d->ref.loadRelaxed(), refCount);
        QCOMPARE(instance->d->ref.loadRelaxed(), 1);
    }
}

auto tst_rm_file_t::accessMethods() noexcept -> void
{
    QFETCH_GLOBAL(int, status_l);
    QFETCH_GLOBAL(int, status_b);

    rm_file_t   var0;
    const auto &c_var0 = var0;
    QCOMPARE(c_var0.isNull(), false);

    var0.d.reset();
    QCOMPARE(c_var0.isNull(), true);

    rm_file_t   var1;
    const auto &c_var1 = var1;

    QCOMPARE(c_var1.isNull(), false);

    var1.setStatus_l(status_l);
    QCOMPARE(c_var1.status_l(), status_l);

    var1.setStatus_b(status_b);
    QCOMPARE(c_var1.status_b(), status_b);
}

auto tst_rm_file_t::properties_data() noexcept -> void
{
    QFETCH_GLOBAL(int, status_l);
    QFETCH_GLOBAL(int, status_b);

    QTest::addColumn<QString>("propName");
    QTest::addColumn<QMetaType::Type>("typeId");
    QTest::addColumn<QVariant>("defaultValue");
    QTest::addColumn<QVariant>("newValue");

    QTest::newRow("statusLProp") << u"status_l"_s << QMetaType::Int << QVariant{ 0 }
                                 << QVariant{ status_l };
    QTest::newRow("statusBProp") << u"status_b"_s << QMetaType::Int << QVariant{ 0 }
                                 << QVariant{ status_b };
}

auto tst_rm_file_t::properties() noexcept -> void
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
    QCOMPARE(prop.isConstant(), false);
    QCOMPARE(prop.isWritable(), true);
    QCOMPARE(prop.isResettable(), false);
    QCOMPARE(prop.hasNotifySignal(), false);
    QCOMPARE(prop.isDesignable(), true);
    QCOMPARE(prop.isScriptable(), true);
    QCOMPARE(prop.isStored(), true);
    QCOMPARE(prop.isUser(), false);
    QCOMPARE(prop.isBindable(), false);
    QCOMPARE(prop.isFinal(), false);
    QCOMPARE(prop.isVirtual(), false);
    QCOMPARE(prop.isOverride(), false);
    QCOMPARE(prop.isRequired(), false);

    rm_file_t   gadget;
    const auto &c_gadget = gadget;

    QCOMPARE(prop.readOnGadget(&c_gadget), defaultValue);
    prop.writeOnGadget(&gadget, newValue);
    QCOMPARE(prop.readOnGadget(&c_gadget), newValue);
}

QTEST_MAIN(tst_rm_file_t)