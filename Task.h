#ifndef TASK_H
#define TASK_H

#include <string>

class Task {
private:
    int id;
    std::string description;
    bool isCompleted;

public:
    // 构造函数
    Task(int id, const std::string& description);
    Task(int id, const std::string& description, bool isCompleted);

    // 获取器
    int getId() const;
    std::string getDescription() const;
    bool getIsCompleted() const;

    // 设置器
    void setDescription(const std::string& description);
    void setIsCompleted(bool isCompleted);
};

#endif // TASK_H
