#include <private/fileman_p.hpp>

#include "tst_add_file_t.hpp"

auto tst_add_file_t::initTestCase_data() noexcept -> void
{
    QTest::addColumn<int>("status");
    QTest::addColumn<QUrl>("location");
    QTest::addColumn<QString>("id");

    // NOLINTBEGIN(*magic-numbers)
    QTest::newRow("default") << 0 << QUrl{ } << u""_s;
    QTest::newRow("control-1") << 10 << QUrl{ u"https://lotconn.org"_s } << u"7fd35baf"_s;
    QTest::newRow("control-2") << -32767 << QUrl{ u"https://qt.io"_s }
                               << u"8097679f00da48609eac331bdce7cc85"_s;
    // NOLINTEND(*magic-numbers)
}

auto tst_add_file_t::typesMatch() noexcept -> void
{
    bool typeMatched =
            std::is_same_v<decltype(add_file_t::d), QSharedDataPointer<FileManPrivateData>>;
    QVERIFY(typeMatched);
}

auto tst_add_file_t::constructors() noexcept -> void
{
    QFETCH_GLOBAL(int, status);
    QFETCH_GLOBAL(QUrl, location);
    QFETCH_GLOBAL(QString, id);

    if (qstrcmp(QTest::currentGlobalDataTag(), "default") == 0) {
        const add_file_t empty;

        QCOMPARE_NE(empty.d, nullptr);
        QCOMPARE(empty.d->m_status, 0);
        QCOMPARE(empty.d->m_location, QUrl{ });
        QCOMPARE(empty.d->m_id, u""_s);

        return;
    }

    add_file_t  var{ status, location, id };
    const auto &c_var = var;

    QCOMPARE_NE(c_var.d, nullptr);
    QCOMPARE(c_var.d->m_status, status);
    QCOMPARE(c_var.d->m_location, location);
    QCOMPARE(c_var.d->m_id, id);

    const auto var_cp{ var }; // NOLINT(*unnecessary-copy*)

    QCOMPARE_NE(var_cp.d, nullptr);
    QCOMPARE(var_cp.d->m_status, status);
    QCOMPARE(var_cp.d->m_location, location);
    QCOMPARE(var_cp.d->m_id, id);

    // Reference counts should be exactly 2 for var and var_cp
    QCOMPARE(var_cp.d->ref.loadRelaxed(), 2);

    // ~add_file_t() test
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

auto tst_add_file_t::operators() noexcept -> void
{
    QFETCH_GLOBAL(int, status);
    QFETCH_GLOBAL(QUrl, location);
    QFETCH_GLOBAL(QString, id);

    const add_file_t empty;
    add_file_t       m_empty;

    // default construction operator==() test
    if (qstrcmp(QTest::currentGlobalDataTag(), "default") == 0) {
        QVERIFY(empty == (add_file_t{ status, location, id }));
        QVERIFY((add_file_t{ status, location, id }) == empty);
        QVERIFY(!(empty != (add_file_t{ status, location, id })));
        QCOMPARE_EQ(empty, (add_file_t{ status, location, id }));
        QCOMPARE_EQ((add_file_t{ status, location, id }), empty);
        QCOMPARE(empty, (add_file_t{ status, location, id }));

        return;
    }

    // default construction operator!=() test
    QVERIFY(empty != (add_file_t{ status, location, id }));
    QVERIFY((add_file_t{ status, location, id }) != empty);
    QVERIFY(!(empty == (add_file_t{ status, location, id })));
    QCOMPARE_NE(empty, (add_file_t{ status, location, id }));
    QCOMPARE_NE((add_file_t{ status, location, id }), empty);

    // operator=() instantiation
    add_file_t  var      = { status, location, id };
    const auto &c_var    = var;
    // operator=(const add_file_t &other)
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

auto tst_add_file_t::implicitSharing() noexcept -> void
{
    QFETCH_GLOBAL(int, status);
    QFETCH_GLOBAL(QUrl, location);
    QFETCH_GLOBAL(QString, id);

    add_file_t  var        = { status, location, id };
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

    var_cp_1.d->m_status = 3;

    // Base should now detach, decrementing the refcount by 1
    QCOMPARE(c_var.d->ref.loadRelaxed(), --refCount);

    QCOMPARE(c_var.d, c_var_cp_2.d);
    QCOMPARE_NE(c_var.d, c_var_cp_1.d);

    QCOMPARE_NE(c_var.d->m_status, c_var_cp_1.d->m_status);
    QCOMPARE(c_var.d->m_location, c_var_cp_1.d->m_location);
    QCOMPARE(c_var.d->m_id, c_var_cp_1.d->m_id);

    if (qstrcmp(QTest::currentGlobalDataTag(), "default") == 0) {
        const std::unique_ptr<add_file_t> instance = std::make_unique<add_file_t>();

        QCOMPARE_NE(instance, nullptr);
        QCOMPARE_NE(instance->d, nullptr);
        QCOMPARE(instance->d->m_status, status);
        QCOMPARE(instance->d->m_location, location);
        QCOMPARE(instance->d->m_id, id);

        // Reference counts should be exactly 1 for `instance`, but previous one should remain
        // unchanged
        QCOMPARE(c_var.d->ref.loadRelaxed(), refCount);
        QCOMPARE(instance->d->ref.loadRelaxed(), 1);
    }
}

auto tst_add_file_t::accessMethods() noexcept -> void
{
    QFETCH_GLOBAL(int, status);
    QFETCH_GLOBAL(QUrl, location);
    QFETCH_GLOBAL(QString, id);

    add_file_t  var0;
    const auto &c_var0 = var0;
    QCOMPARE(c_var0.isNull(), false);

    var0.d.reset();
    QCOMPARE(c_var0.isNull(), true);

    add_file_t  var1;
    const auto &c_var1 = var1;

    QCOMPARE(c_var1.isNull(), false);

    // Assignment through read accessors
    var1.location() = location;
    QCOMPARE(c_var1.location(), { });

    var1.id() = id;
    QCOMPARE(c_var1.id(), u""_s);

    // Assignment through write accessors
    var1.setStatus(status);
    QCOMPARE(c_var1.status(), status);

    var1.setLocation(location);
    QCOMPARE(c_var1.location(), location);

    var1.setId(id);
    QCOMPARE(c_var1.id(), id);
}

auto tst_add_file_t::properties_data() noexcept -> void
{
    QFETCH_GLOBAL(int, status);
    QFETCH_GLOBAL(QUrl, location);
    QFETCH_GLOBAL(QString, id);

    QTest::addColumn<QString>("propName");
    QTest::addColumn<QMetaType::Type>("typeId");
    QTest::addColumn<QVariant>("defaultValue");
    QTest::addColumn<QVariant>("newValue");

    QTest::newRow("statusProp") << u"status"_s << QMetaType::Int << QVariant{ 0 }
                                << QVariant{ status };
    QTest::newRow("locationProp") << u"location"_s << QMetaType::QUrl << QVariant{ QUrl{ } }
                                  << QVariant{ location };
    QTest::newRow("idProp") << u"id"_s << QMetaType::QString << QVariant{ u""_s } << QVariant{ id };
}

auto tst_add_file_t::properties() noexcept -> void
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

    add_file_t  gadget;
    const auto &c_gadget = gadget;

    QCOMPARE(prop.readOnGadget(&c_gadget), defaultValue);
    prop.writeOnGadget(&gadget, newValue);
    QCOMPARE(prop.readOnGadget(&c_gadget), newValue);
}

QTEST_MAIN(tst_add_file_t)