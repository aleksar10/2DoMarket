#include "history.h"

void History::addPurchase(QVector<Task*> tasks) {
    if (tasks.isEmpty())
        return;

    HistoryRecord* record = new HistoryRecord();
    record->date = QDateTime::currentDateTime();
    record->tasks = tasks;
    records.append(record);

    emit historyUpdated();
}

QVector<HistoryRecord*> History::getRecords() {
    return records;
}

bool History::saveToDatabase(QString* path){
    return true;
}
bool History::loadFromDatabase(QString* path){
    return false;
}
