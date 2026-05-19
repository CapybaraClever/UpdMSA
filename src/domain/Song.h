#pragma once

#include <QString>

//абстрактная моделька, я изолировала ее от всего остального
struct Song
{
    QString title;
    QString author;
    int year = 0;

    bool operator==(const Song &other) const
    {
        return title == other.title
            && author == other.author
            && year == other.year;
    }
};
