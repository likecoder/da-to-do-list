#ifndef TASKMANAGER_H
#define TASKMANAGER_H

#include <vector>
#include <string>
#include "Task.h"

class TaskManager {
private:
    std::vector<Task> tasks;
    int nextTaskId;
    const std::string filename;

    // 从文件加载任务
    void loadTasksFromFile();
    // 保存任务到文件
    void saveTasksToFile() const;

public:
    // 构造函数
    TaskManager(const std::string& filename = "tasks.txt");
    // 析构函数
    ~TaskManager();

    // 添加任务
    void addTask(const std::string& description);
    // 查看所有任务
    void viewTasks() const;
    // 修改任务
    bool editTask(int id, const std::string& newDescription);
    // 标记任务完成
    bool markTaskComplete(int id);
    // 删除任务
    bool deleteTask(int id);
};

#endif // TASKMANAGER_H
