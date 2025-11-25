#include "shoptab.h"

void ShopTab::addTask() {

}

void ShopTab::editTask(Task* task) {

}

void ShopTab::removeTask(Task* task) {

}

void ShopTab::sortTasks() {
    refreshUi();
}

void ShopTab::setSortStrategy(ISortStrategy* strategy) {
    sortStrategy = strategy;
}

ITaskIterator* ShopTab::createPriceRangeIterator(double min, double max) {
    return nullptr;
}
ITaskIterator* ShopTab::createPriorityIterator(bool onlyPriority) {
    return nullptr;
}
ITaskIterator* ShopTab::createSubstringIterator(QString& substring) {
    return nullptr;
}

bool ShopTab::loadFromJson(QString& path) {
    return true;
}

bool ShopTab::saveToJson(QString& path) {
    return true;
}

void ShopTab::themeChanged() {

}

void ShopTab::setupUi() {

}

void ShopTab::refreshUi() {

}

