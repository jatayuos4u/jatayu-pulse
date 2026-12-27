#include <QtTest>
#include "processdisplay.h"

class TestProcessDisplay : public QObject {
    Q_OBJECT
private slots:
    void precision() {
        QCOMPARE(formatProcessRam(350.176, QLocale::c()), QStringLiteral("350.2"));
        QCOMPARE(formatProcessRam(10.0, QLocale::c()), QStringLiteral("10.0"));
        QCOMPARE(formatProcessRam(0.0, QLocale::c()), QStringLiteral("0.0"));
    }
    void locale() {
        QCOMPARE(formatProcessRam(12.34, QLocale(QLocale::German)), QStringLiteral("12,3"));
    }
};
QTEST_GUILESS_MAIN(TestProcessDisplay)
#include "test_processdisplay.moc"
