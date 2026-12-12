#include <QtQuickTest/quicktest.h>

#ifdef FM_STATICPLUGIN
#  include <QtQml/QQmlExtensionPlugin>
Q_IMPORT_QML_PLUGIN(Lotconn_FileManPlugin)
#endif

QUICK_TEST_MAIN(FileManQmlModuleTests)
