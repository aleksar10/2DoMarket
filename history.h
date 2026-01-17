#ifndef HISTORY_H
#define HISTORY_H

#include <QString>
#include <QDateTime>
#include <QVector>
#include "task.h"

struct HistoryRecord {
    QDateTime date;
    QVector<Task*> tasks;

    double totalPrice() {
        double sum = 0.0;
        for (Task* task : tasks)
            sum += task->getPrice();

        return sum;
    }
};

class History : public QObject {
    Q_OBJECT
private:
    QVector<HistoryRecord*> records;

public:
    void addPurchase(QVector<Task*> tasks);
    QVector<HistoryRecord*> getRecords();
    //bool saveToDatabase(QString* path);
    //bool loadFromDatabase(QString* path);

signals:
    void historyUpdated();
};

#endif // HISTORY_H
