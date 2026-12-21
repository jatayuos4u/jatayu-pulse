#include "osidentity.h"
#include <QtTest>

class TestOsIdentity : public QObject {
    Q_OBJECT
private slots:
    void suvarna() {
        const auto os = OsIdentity::fromSystemData(
            QStringLiteral("JatayuOS 2.0 (Suvarna)"),
            QStringLiteral("NAME=\"JatayuOS\"\nID=jatayuos\nVERSION_ID=\"2.0\"\nDEBIAN_CODENAME=trixie\n"),
            QStringLiteral("Kernel test"));
        QCOMPARE(os.name, QStringLiteral("JatayuOS 2.0 (Suvarna)"));
        QCOMPARE(os.detail, QStringLiteral("Debian 13 (Trixie)"));
        QCOMPARE(os.platform(), QStringLiteral("JatayuOS 2.0 (Suvarna) · Debian 13 (Trixie)"));
    }
    void udaan() {
        const auto os = OsIdentity::fromSystemData(
            QStringLiteral("JatayuOS Udaan 1.0"), QStringLiteral("DEBIAN_CODENAME=\"trixie\"\n"), {});
        QCOMPARE(os.name, QStringLiteral("JatayuOS Udaan 1.0"));
        QCOMPARE(os.detail, QStringLiteral("Debian 13 (Trixie)"));
    }
    void anotherDistribution() {
        const auto os = OsIdentity::fromSystemData(
            QStringLiteral("Example Linux"), QStringLiteral("ID=example\n"), QStringLiteral("Kernel 6.12"));
        QCOMPARE(os.name, QStringLiteral("Example Linux"));
        QCOMPARE(os.detail, QStringLiteral("Kernel 6.12"));
    }
    void futureDebianBase() {
        const auto os = OsIdentity::fromSystemData(
            QStringLiteral("JatayuOS Future"), QStringLiteral("DEBIAN_CODENAME='forky'\n"), {});
        QCOMPARE(os.detail, QStringLiteral("Debian base: forky"));
    }
    void fallback() {
        const auto os = OsIdentity::fromSystemData({}, QStringLiteral("DEBIAN_CODENAME=$(bad)\n"), QStringLiteral("Kernel test"));
        QCOMPARE(os.name, QStringLiteral("Unknown operating system"));
        QCOMPARE(os.detail, QStringLiteral("Kernel test"));
    }
    void runningSystem() {
        QVERIFY(!OsIdentity::current().name.isEmpty());
    }
};
QTEST_APPLESS_MAIN(TestOsIdentity)
#include "test_osidentity.moc"
