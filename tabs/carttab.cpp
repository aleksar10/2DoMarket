#include <QLabel>
#include <QMessageBox>
#include "carttab.h"

CartTab::CartTab(Cart* cart, Shop* shop, QWidget* parent)
    : QWidget(parent), cart(cart), shop(shop) {
    setupUi();
}
void CartTab::setupUi() {
    layout = new QVBoxLayout(this);

    scrollArea = new QScrollArea(this);
    scrollContent = new QWidget(scrollArea);
    scrollLayout = new QVBoxLayout(scrollContent);
    scrollLayout->setAlignment(Qt::AlignTop);

    scrollContent->setLayout(scrollLayout);
    scrollArea->setWidget(scrollContent);
    scrollArea->setWidgetResizable(true);

    checkoutButton = new QPushButton("Checkout", this);
    connect(checkoutButton, &QPushButton::clicked, this, &CartTab::checkout);

    layout->addWidget(scrollArea);
    layout->addWidget(checkoutButton);

    connect(cart, &Cart::cartUpdated, this, &CartTab::refreshUi);
}

QWidget* CartTab::createCartTaskWidget(Task* task, int index) {
    QWidget* taskWidget = new QWidget(scrollContent);
    QHBoxLayout* layout = new QHBoxLayout(taskWidget);
    layout->setContentsMargins(5, 5, 5, 5);

    QString text = QString("%1 - %2 points").arg(task->getName()).arg(task->getPrice());
    QLabel* label = new QLabel(text, taskWidget);

    QPushButton* removeBtn = new QPushButton("Remove", taskWidget);
    connect(removeBtn, &QPushButton::clicked, this, [this, task]() {
        int idx = cart->getPurchased().indexOf(task);
        if (idx != -1) {
            cart->remove(idx);
            shop->returnFromCart(task);
        }
        refreshUi();
    });
    layout->addWidget(label);
    layout->addStretch();
    layout->addWidget(removeBtn);

    return taskWidget;
}

void CartTab::refreshUi() {
    QLayoutItem* child;
    while ((child = scrollLayout->takeAt(0)) != nullptr) {
        delete child->widget();
        delete child;
    }

    const QVector<Task*>& tasks = cart->getPurchased();
    for (int i = 0; i < tasks.size(); ++i) {
        QWidget* taskWidget = createCartTaskWidget(tasks[i], i);
        scrollLayout->addWidget(taskWidget);
    }
    scrollLayout->addStretch();
}

void CartTab::checkout() {
    if (cart->getPurchased().isEmpty()) {
        QMessageBox::information(this, "Checkout", "Empty cart :(");
        return;
    }

    int total = 0;
    for (Task* task : cart->getPurchased()) {
        total += task->getPrice();
        task->setCompleted(true);
    }
    QMessageBox::information(this, "Checkout", QString("You have completed %1 tasks and spent %2 time!")
                                                   .arg(cart->getPurchased().size()).arg(total));
    cart->clear();
    refreshUi();
}

void CartTab::themeChanged() {

}

bool CartTab::saveToJson(QString& path) {
    return false;
}
bool CartTab::loadFromJson(QString& path){
    return false;
}

