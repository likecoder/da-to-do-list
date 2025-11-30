#include "TaskManager.h"
#include <fstream>
#include <iostream>
#include <sstream>

// 构造函数
TaskManager::TaskManager(const std::string& filename)
    : filename(filename), nextTaskId(1) {
    loadTasksFromFile();
}

// 析构函数
TaskManager::~TaskManager() {
    saveTasksToFile();
}

// 从文件加载任务
void TaskManager::loadTasksFromFile() {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cout << "未找到任务文件，将创建新文件。\n";
        return;
    }

    tasks.clear();
    std::string line;
    while (std::getline(file, line)) {
        std::istringstream iss(line);
        int id;
        bool isCompleted;
        std::string description;

        // 读取ID
        if (!(iss >> id)) break;
        // 读取完成状态
        if (!(iss >> isCompleted)) break;
        // 忽略分隔符
        iss.ignore();
        // 读取剩余的所有内容作为描述（包括空格）
        std::getline(iss, description);

        tasks.emplace_back(id, description, isCompleted);
        if (id >= nextTaskId) {
            nextTaskId = id + 1;
        }
    }

    file.close();
    std::cout << "成功加载了 " << tasks.size() << " 个任务。\n";
}

// 保存任务到文件
void TaskManager::saveTasksToFile() const {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cout << "无法打开文件保存任务！\n";
        return;
    }

    for (const auto& task : tasks) {
        file << task.getId() << " " 
             << task.getIsCompleted() << " " 
             << task.getDescription() << "\n";
    }

    file.close();
    std::cout << "任务已保存到文件。\n";
}

// 添加任务
void TaskManager::addTask(const std::string& description) {
    tasks.emplace_back(nextTaskId++, description);
    std::cout << "任务添加成功！\n";
}

// 查看所有任务
void TaskManager::viewTasks() const {
    if (tasks.empty()) {
        std::cout << "当前没有任何任务！\n";
        return;
    }

    std::cout << "\n===== 待办事项列表 =====\n";
    for (const auto& task : tasks) {
        std::cout << "ID: " << task.getId() 
                  << " | 状态: " << (task.getIsCompleted() ? "已完成" : "未完成")
                  << " | 描述: " << task.getDescription() 
                  << "\n";
    }
    std::cout << "=========================\n\n";
}

// 修改任务
bool TaskManager::editTask(int id, const std::string& newDescription) {
    for (auto& task : tasks) {
        if (task.getId() == id) {
            task.setDescription(newDescription);
            std::cout << "任务修改成功！\n";
            return true;
        }
    }
    std::cout << "错误：未找到ID为 " << id << " 的任务！\n";
    return false;
}

// 标记任务完成
bool TaskManager::markTaskComplete(int id) {
    for (auto& task : tasks) {
        if (task.getId() == id) {
            if (task.getIsCompleted()) {
                std::cout << "该任务已经是完成状态了！\n";
            } else {
                task.setIsCompleted(true);
                std::cout << "任务标记为完成！\n";
            }
            return true;
        }
    }
    std::cout << "错误：未找到ID为 " << id << " 的任务！\n";
    return false;
}

// 删除任务
bool TaskManager::deleteTask(int id) {
    for (auto it = tasks.begin(); it != tasks.end(); ++it) {
        if (it->getId() == id) {
            tasks.erase(it);
            std::cout << "任务删除成功！\n";
            return true;
        }
    }
    std::cout << "错误：未找到ID为 " << id << " 的任务！\n";
    return false;
}
