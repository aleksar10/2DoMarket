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

private:
    QVBoxLayout* mainLayout;
    QScrollArea* scrollArea;
    QWidget* scrollContent;
    QVBoxLayout* scrollLayout;

    History* history;
    QString currentTheme;

    void setupUi();
    void refreshUi();
    QWidget* createHistoryWidget(HistoryRecord* record);
    void loadFromDatabase();
    void saveToDatabase();

public:
    HistoryTab(History* history, QWidget* parent = nullptr);
    void themeChanged(QString& theme) override;
};
#endif // HISTORYTAB_H
