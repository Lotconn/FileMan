#pragma once

#include <QTest>

class tst_add_file_t : public QObject
{
    Q_OBJECT

private slots:
    static auto initTestCase_data() noexcept -> void;
    static auto typesMatch() noexcept -> void;
    static auto constructors() noexcept -> void;
    static auto operators() noexcept -> void;
    static auto implicitSharing() noexcept -> void;
    static auto accessMethods() noexcept -> void;
    static auto properties_data() noexcept -> void;
    static auto properties() noexcept -> void;
};