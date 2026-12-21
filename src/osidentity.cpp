#include "osidentity.h"
#include <QFile>
#include <QRegularExpression>
#include <QStringList>
#include <QSysInfo>

OsIdentity OsIdentity::fromSystemData(const QString &productName, const QString &release,
                                      const QString &kernelDetail)
{
    // Qt reads the OS product name from system metadata. The optional Debian
    // base field is parsed as data, never sourced or executed.
    QString name = productName.trimmed();
    if (name.isEmpty()) name = QStringLiteral("Unknown operating system");

    static const QRegularExpression basePattern(
        QStringLiteral("^DEBIAN_CODENAME=(?:\\x22([a-zA-Z0-9._-]+)\\x22|'([a-zA-Z0-9._-]+)'|([a-zA-Z0-9._-]+))$"));
    QString codename;
    for (const auto &line : release.split('\n')) {
        const auto match = basePattern.match(line.trimmed());
        if (!match.hasMatch()) continue;
        for (int i = 1; i <= 3; ++i) {
            if (!match.captured(i).isEmpty()) codename = match.captured(i);
        }
    }
    QString detail = kernelDetail;
    if (codename.compare(QStringLiteral("trixie"), Qt::CaseInsensitive) == 0)
        detail = QStringLiteral("Debian 13 (Trixie)");
    else if (!codename.isEmpty())
        detail = QStringLiteral("Debian base: %1").arg(codename);
    return {name, detail};
}

QString OsIdentity::platform() const
{
    return detail.isEmpty() ? name : name + QStringLiteral(" · ") + detail;
}

OsIdentity OsIdentity::current()
{
    QFile file(QStringLiteral("/etc/os-release"));
    if (!file.open(QIODevice::ReadOnly)) {
        file.setFileName(QStringLiteral("/usr/lib/os-release"));
        file.open(QIODevice::ReadOnly);
    }
    const QString release = file.isOpen() ? QString::fromUtf8(file.read(65536)) : QString();
    return fromSystemData(QSysInfo::prettyProductName(), release,
                          QStringLiteral("Kernel %1").arg(QSysInfo::kernelVersion()));
}
