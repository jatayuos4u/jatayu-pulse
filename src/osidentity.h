#pragma once
#include <QString>

struct OsIdentity {
    QString name;
    QString detail;
    QString platform() const;
    static OsIdentity fromSystemData(const QString &productName, const QString &release,
                                     const QString &kernelDetail);
    static OsIdentity current();
};
