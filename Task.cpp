#include "Task.h"

// 构造函数实现
Task::Task(int id, const std::string& description)
    : id(id), description(description), isCompleted(false) {}

Task::Task(int id, const std::string& description, bool isCompleted)
    : id(id), description(description), isCompleted(isCompleted) {}

// 获取器实现
int Task::getId() const {
    return id;
}

std::string Task::getDescription() const {
    return description;
}

bool Task::getIsCompleted() const {
    return isCompleted;
}

// 设置器实现
void Task::setDescription(const std::string& description) {
    this->description = description;
}

void Task::setIsCompleted(bool isCompleted) {
    this->isCompleted = isCompleted;
}
