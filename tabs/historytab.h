#ifndef HISTORYTAB_H
#define HISTORYTAB_H

#include <QWidget>
#include <QVBoxLayout>
#include <QTableWidget>
#include <QScrollArea>
#include "../history.h"
#include "isettingsobserver.h"

class HistoryTab : public QWidget, public ISettingsObserver {
    Q_OBJECT

public:
    HistoryTab(QWidget* parent = nullptr);
    void themeChanged() override;

private:
    QVBoxLayout* layout;
    QScrollArea* scrollArea;
    QTableWidget* historyTable;
    History* history;

    void setupUi();
    void refreshUi();
    void loadFromDatabase();
    void saveToDatabase();

};
#endif // HISTORYTAB_H
