#include "history.h"
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>

History::History(QObject* parent) : QObject(parent) {}

void History::addPurchase(QVector<Task*> tasks) {
    if (tasks.isEmpty())
        return;

    HistoryRecord* record = new HistoryRecord();
    record->date = QDateTime::currentDateTime();
    record->tasks = tasks;
    records.append(record);

    savePurchase(record, "history.db");

    emit historyUpdated();
}

QVector<HistoryRecord*> History::getRecords() {
    return records;
}

bool History::savePurchase(HistoryRecord* record, const QString& path) {
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName(path);

    if (!db.open())
        return false;

    QSqlQuery query;

    query.exec(
        "CREATE TABLE IF NOT EXISTS purchases ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "purchase_id INTEGER,"
        "date TEXT,"
        "task_name TEXT,"
        "task_price REAL)"
        );

    int purchaseId = 1;
    QSqlQuery qmax("SELECT MAX(purchase_id) FROM purchases");
    if (qmax.next() && !qmax.value(0).isNull())
        purchaseId = qmax.value(0).toInt() + 1;

    for (Task* task : record->tasks) {
        query.prepare(
            "INSERT INTO purchases "
            "(purchase_id, date, task_name, task_price) "
            "VALUES (?, ?, ?, ?)"
            );

        query.addBindValue(purchaseId);
        query.addBindValue(record->date.toString(Qt::ISODate));
        query.addBindValue(task->getName());
        query.addBindValue(task->getPrice());

        if (!query.exec())
            qDebug() << "Insert error:" << query.lastError();
    }

    db.close();
    return true;
}

bool History::loadFromDatabase(const QString& path)
{
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName(path);

    if (!db.open())
        return false;

    for (HistoryRecord* r : records) {
        qDeleteAll(r->tasks);
        delete r;
    }
    records.clear();

    QSqlQuery query(
        "SELECT purchase_id, date, task_name, task_price "
        "FROM purchases ORDER BY purchase_id"
    );

    int currentPurchaseId = -1;
    HistoryRecord* currentRecord = nullptr;

    while (query.next()) {
        int pid = query.value(0).toInt();

        if (pid != currentPurchaseId) {
            currentRecord = new HistoryRecord();
            currentRecord->date =
                QDateTime::fromString(query.value(1).toString(), Qt::ISODate);
            records.append(currentRecord);
            currentPurchaseId = pid;
        }

        Task* task = new Task(
            query.value(2).toString(),
            query.value(3).toDouble()
            );

        currentRecord->tasks.append(task);
    }

    emit historyUpdated();
    db.close();
    return true;
}
