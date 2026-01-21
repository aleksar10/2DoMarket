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
    History(QObject* parent = nullptr);

    void addPurchase(QVector<Task*> tasks);
    QVector<HistoryRecord*> getRecords();

    bool savePurchase(HistoryRecord* record, const QString& path);
    bool loadFromDatabase(const QString& path);

signals:
    void historyUpdated();
};

#endif // HISTORY_H
