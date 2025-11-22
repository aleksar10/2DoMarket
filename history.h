#ifndef HISTORY_H
#define HISTORY_H

#include <QString>
#include <QDateTime>
#include <QVector>

struct HistoryRecord {
    QString taskName;
    QDateTime date;
};

class History {
public:
    History();
    QVector<HistoryRecord*> records;
    //Qstring /w string path??

    void addRecord(QString* taskName);
    bool saveToDatabase(QString* path);
    bool loadFromDatabase(QString* path);
};

#endif // HISTORY_H
