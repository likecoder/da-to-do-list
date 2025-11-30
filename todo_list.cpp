#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <limits>

// 任务类定义
class Task {
private:
    int id;
    std::string description;
    bool isCompleted;

public:
    // 构造函数
    Task(int id, const std::string& desc, bool completed = false)
        : id(id), description(desc), isCompleted(completed) {}

    // 获取任务ID
    int getId() const {
        return id;
    }

    // 获取任务描述
    const std::string& getDescription() const {
        return description;
    }

    // 设置任务描述
    void setDescription(const std::string& desc) {
        description = desc;
    }

    // 检查任务是否完成
    bool getIsCompleted() const {
        return isCompleted;
    }

    // 设置任务完成状态
    void setIsCompleted(bool completed) {
        isCompleted = completed;
    }

    // 打印任务信息
    void printTask() const {
        std::cout << "[ID: " << id << "] "
                  << (isCompleted ? "[已完成] " : "[未完成] ")
                  << description << std::endl;
    }

    // 获取任务的字符串表示（用于文件存储）
    std::string toString() const {
        return std::to_string(id) + ";" + 
               (isCompleted ? "1" : "0") + ";" + 
               description;
    }

    // 从字符串创建任务
    static Task fromString(const std::string& line) {
        size_t firstDelim = line.find(';');
        size_t secondDelim = line.find(';', firstDelim + 1);
        
        int id = std::stoi(line.substr(0, firstDelim));
        bool completed = (line.substr(firstDelim + 1, secondDelim - firstDelim - 1) == "1");
        std::string desc = line.substr(secondDelim + 1);
        
        return Task(id, desc, completed);
    }
};

// 待办事项管理类
class TodoListManager {
private:
    std::vector<Task> tasks;
    int nextId;
    const std::string filename = "todo_list.txt";

public:
    // 构造函数
    TodoListManager() : nextId(1) {
        loadFromFile();
    }

    // 析构函数
    ~TodoListManager() {
        saveToFile();
    }

    // 添加任务
    void addTask(const std::string& description) {
        tasks.emplace_back(nextId++, description);
        std::cout << "任务添加成功！ID: " << (nextId - 1) << std::endl;
    }

    // 查看所有任务
    void viewTasks() const {
        if (tasks.empty()) {
            std::cout << "当前没有待办任务。" << std::endl;
            return;
        }

        std::cout << "=== 待办事项列表 ===" << std::endl;
        for (const auto& task : tasks) {
            task.printTask();
        }
        std::cout << "===================" << std::endl;
    }

    // 修改任务
    bool modifyTask(int id, const std::string& newDescription) {
        for (auto& task : tasks) {
            if (task.getId() == id) {
                task.setDescription(newDescription);
                return true;
            }
        }
        return false;
    }

    // 标记任务完成
    bool markTaskCompleted(int id) {
        for (auto& task : tasks) {
            if (task.getId() == id) {
                task.setIsCompleted(true);
                return true;
            }
        }
        return false;
    }

    // 删除任务
    bool deleteTask(int id) {
        for (auto it = tasks.begin(); it != tasks.end(); ++it) {
            if (it->getId() == id) {
                tasks.erase(it);
                return true;
            }
        }
        return false;
    }

    // 从文件加载任务
    void loadFromFile() {
        std::ifstream file(filename);
        if (!file.is_open()) {
            // 文件不存在，不进行操作
            return;
        }

        tasks.clear();
        std::string line;
        int maxId = 0;

        while (std::getline(file, line)) {
            Task task = Task::fromString(line);
            tasks.push_back(task);
            if (task.getId() > maxId) {
                maxId = task.getId();
            }
        }

        nextId = maxId + 1;
        file.close();
    }

    // 保存任务到文件
    void saveToFile() {
        std::ofstream file(filename);
        if (!file.is_open()) {
            std::cerr << "无法打开文件进行保存操作。" << std::endl;
            return;
        }

        for (const auto& task : tasks) {
            file << task.toString() << std::endl;
        }

        file.close();
    }
};

// 获取整数输入（带验证）
int getIntegerInput(const std::string& prompt) {
    int value;
    bool valid = false;
    
    while (!valid) {
        std::cout << prompt;
        std::cin >> value;
        
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "无效输入！请输入一个整数。" << std::endl;
        } else {
            valid = true;
        }
    }
    
    // 清理输入缓冲区中的换行符
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    
    return value;
}

// 获取字符串输入（允许包含空格）
std::string getStringInput(const std::string& prompt) {
    std::string input;
    std::cout << prompt;
    std::getline(std::cin, input);
    return input;
}

// 显示菜单
void displayMenu() {
    std::cout << "\n===== 待办事项管理器 =====" << std::endl;
    std::cout << "1. 添加任务" << std::endl;
    std::cout << "2. 查看任务列表" << std::endl;
    std::cout << "3. 修改任务" << std::endl;
    std::cout << "4. 标记任务完成" << std::endl;
    std::cout << "5. 删除任务" << std::endl;
    std::cout << "0. 退出程序" << std::endl;
    std::cout << "==========================" << std::endl;
}

// 主函数
int main() {
    TodoListManager manager;
    int choice;
    
    do {
        displayMenu();
        choice = getIntegerInput("请选择操作 (0-5): ");
        
        switch (choice) {
            case 1: {
                std::string description = getStringInput("请输入任务描述: ");
                if (!description.empty()) {
                    manager.addTask(description);
                } else {
                    std::cout << "任务描述不能为空！" << std::endl;
                }
                break;
            }
            case 2:
                manager.viewTasks();
                break;
            case 3: {
                int id = getIntegerInput("请输入要修改的任务ID: ");
                std::string newDescription = getStringInput("请输入新的任务描述: ");
                if (!newDescription.empty()) {
                    if (manager.modifyTask(id, newDescription)) {
                        std::cout << "任务修改成功！" << std::endl;
                    } else {
                        std::cout << "找不到指定ID的任务！" << std::endl;
                    }
                } else {
                    std::cout << "任务描述不能为空！" << std::endl;
                }
                break;
            }
            case 4: {
                int id = getIntegerInput("请输入要标记完成的任务ID: ");
                if (manager.markTaskCompleted(id)) {
                    std::cout << "任务已标记为完成！" << std::endl;
                } else {
                    std::cout << "找不到指定ID的任务！" << std::endl;
                }
                break;
            }
            case 5: {
                int id = getIntegerInput("请输入要删除的任务ID: ");
                if (manager.deleteTask(id)) {
                    std::cout << "任务删除成功！" << std::endl;
                } else {
                    std::cout << "找不到指定ID的任务！" << std::endl;
                }
                break;
            }
            case 0:
                std::cout << "感谢使用待办事项管理器，再见！" << std::endl;
                break;
            default:
                std::cout << "无效的选择，请重新输入！" << std::endl;
                break;
        }
        
    } while (choice != 0);
    
    return 0;
}