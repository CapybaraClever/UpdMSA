#pragma once

#include <QByteArray>
#include <QtGlobal>

//результат подсчёта битов в .msa
struct BitCounts
{
    quint64 zeros = 0;
    quint64 ones = 0;
};

//количество нулевых и единичных битов
BitCounts countBits(const QByteArray &data);
