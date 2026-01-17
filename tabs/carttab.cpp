#include <QLabel>
#include <QMessageBox>
#include "carttab.h"
#include "thememanager.h"

CartTab::CartTab(Cart* cart, Shop* shop, History* history, QWidget* parent)
    : QWidget(parent), cart(cart), shop(shop), history(history) {
    currentTheme = "dark";
    setupUi();
    refreshUi();
}
void CartTab::setupUi() {
    setAutoFillBackground(true);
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
            shop->addTask(task);
        }
        refreshUi();
    });
    layout->addWidget(label);
    layout->addStretch();
    layout->addWidget(removeBtn);

    ThemeManager& tm = ThemeManager::instance();
    tm.applyTheme(taskWidget, "Root", currentTheme);
    tm.applyTheme(label, "Label", currentTheme);
    tm.applyTheme(removeBtn, "Button", currentTheme);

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

    ThemeManager& tm = ThemeManager::instance();
    tm.applyTheme(this, "Root", currentTheme);
    tm.applyTheme(checkoutButton, "Button", currentTheme);
}

void CartTab::checkout() {
    if (cart->getPurchased().isEmpty()) {
        QMessageBox::information(this, "Checkout", "Empty cart :(");
        return;
    }

    QMessageBox::information(this,
                             ":)",
                             "Your purchase was successful!");

    history->addPurchase(cart->getPurchased());
    cart->clear();
    refreshUi();
}

void CartTab::themeChanged(QString& theme) {
    currentTheme = theme;
    refreshUi();
}

bool CartTab::saveToJson(QString& path) {
    return false;
}
bool CartTab::loadFromJson(QString& path){
    return false;
}

