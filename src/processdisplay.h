#pragma once
#include <QLocale>
#include <QString>

inline QString formatProcessRam(double mib, const QLocale &locale)
{
    return locale.toString(mib, 'f', 1);
}
