#ifndef HISTORY_H
#define HISTORY_H

#include <QString>
#include <QDateTime>
#include <QVector>

struct HistoryRecord {
    QString taskName;
    long purchaseId;
    QDateTime date;
};

class History {
public:
    History();
    QVector<HistoryRecord*> records;

    void addRecord(QString* taskName, long purchaseId);
    bool saveToDatabase(QString* path);
    bool loadFromDatabase(QString* path);
};

#endif // HISTORY_H
