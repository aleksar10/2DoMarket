#include "historytab.h"

#include <QLabel>
#include <QPushButton>

HistoryTab::HistoryTab(History* history, QWidget* parent)
    : QWidget(parent), history(history) {
    setupUi();

    connect(history, &History::historyUpdated, this, &HistoryTab::refreshUi);
}

void HistoryTab::setupUi() {
    mainLayout = new QVBoxLayout(this);

    scrollArea = new QScrollArea(this);
    scrollContent = new QWidget(scrollArea);
    scrollLayout = new QVBoxLayout(scrollContent);

    scrollContent->setLayout(scrollLayout);
    scrollArea->setWidgetResizable(true);
    scrollArea->setWidget(scrollContent);

    mainLayout->addWidget(scrollArea);
}

void HistoryTab::refreshUi() {
    QLayoutItem* child;
    while ((child = scrollLayout->takeAt(0)) != nullptr) {
        delete child->widget();
        delete child;
    }

    for (auto* record : history->getRecords()) {
        scrollLayout->addWidget(createHistoryWidget(record));
    }

    scrollLayout->addStretch();
}

QWidget* HistoryTab::createHistoryWidget(HistoryRecord* record) {
    QFrame* frame = new QFrame();
    frame->setFrameShape(QFrame::StyledPanel);

    QVBoxLayout* layout = new QVBoxLayout(frame);

    QLabel* dateLabel =
        new QLabel("Date: " + record->date.toString("yyyy-MM-dd HH:mm"));
    QLabel* priceLabel =
        new QLabel("Price: " + QString::number(record->totalPrice(), 'f', 2));

    QPushButton* detailsBtn = new QPushButton("Details");
    QWidget* detailsWidget = new QWidget();
    QVBoxLayout* detailsLayout = new QVBoxLayout(detailsWidget);

    detailsWidget->setVisible(false);

    for (auto* task : record->tasks) {
        QLabel* taskLabel =
            new QLabel("- " + task->getName() +
                       " (" + QString::number(task->getPrice(), 'f', 2) + ")");
        detailsLayout->addWidget(taskLabel);
    }

    connect(detailsBtn, &QPushButton::clicked, [detailsWidget]() {
        detailsWidget->setVisible(!detailsWidget->isVisible());
    });

    layout->addWidget(dateLabel);
    layout->addWidget(priceLabel);
    layout->addWidget(detailsBtn);
    layout->addWidget(detailsWidget);

    return frame;
}

void HistoryTab::themeChanged() {
    refreshUi();
}

void HistoryTab::loadFromDatabase() {

}

void HistoryTab::saveToDatabase() {

}
