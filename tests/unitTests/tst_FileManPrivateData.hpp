#ifndef TST_FILEMANPRIVATEDATA_HPP
#define TST_FILEMANPRIVATEDATA_HPP

#include <QTest>

class tst_FileManPrivateData : public QObject
{
    Q_OBJECT

private slots:
    static auto metaProperties() noexcept -> void;
    static auto constructors() noexcept -> void;
};

#endif /* TST_FILEMANPRIVATEDATA_HPP */