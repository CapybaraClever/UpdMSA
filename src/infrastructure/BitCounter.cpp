#include "infrastructure/BitCounter.h"

BitCounts countBits(const QByteArray &data)
{
    BitCounts counts;

    for (const char byteValue : data) {
        const auto value = static_cast<unsigned char>(byteValue);
        for (int bitIndex = 0; bitIndex < 8; ++bitIndex) {
            if ((value >> bitIndex) & 1U) {
                ++counts.ones;
            } else {
                ++counts.zeros;
            }
        }
    }

    return counts;
}
