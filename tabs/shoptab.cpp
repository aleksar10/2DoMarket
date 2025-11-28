#include "shoptab.h"
#include "iterators/pricerangeiterator.h"
#include "iterators/priorityiterator.h"
#include "iterators/substringiterator.h"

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
    return new PriceRangeIterator(shop->getTasks(), min, max);
}

ITaskIterator* ShopTab::createPriorityIterator() {
    return new PriorityIterator(shop->getTasks());
}

ITaskIterator* ShopTab::createSubstringIterator(QString& substring) {
    return new SubstringIterator(shop->getTasks(), substring);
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

