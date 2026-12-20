#ifndef TST_ADD_FILE_T_HPP
#define TST_ADD_FILE_T_HPP

#include <QTest>

class tst_add_file_t : public QObject
{
    Q_OBJECT

private slots:
    static auto initTestCase_data() noexcept -> void;
    static auto metaProperties() noexcept -> void;
    static auto constructors() noexcept -> void;
    static auto operators() noexcept -> void;
    static auto accessMethods_data() noexcept -> void;
    static auto accessMethods() noexcept -> void;
    static auto properties_data() noexcept -> void;
    static auto properties() noexcept -> void;
};

#endif /* TST_ADD_FILE_T_HPP */