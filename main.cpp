#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <limits>

using namespace std;

// 任务结构体
typedef struct Task {
    int id;
    string description;
    bool isCompleted;
} Task;

// 待办事项管理类
class TodoListManager {
private:
    vector<Task> tasks;
    int nextId;
    const string filename = "todo_list.txt";

    // 从文件加载任务
    void loadTasks() {
        ifstream file(filename);
        if (!file.is_open()) {
            nextId = 1;
            return;
        }

        Task task;
        while (file >> task.id >> task.isCompleted) {
            file.ignore(); // 忽略空格
            getline(file, task.description);
            tasks.push_back(task);
        }

        if (tasks.empty()) {
            nextId = 1;
        } else {
            nextId = tasks.back().id + 1;
        }

        file.close();
    }

    // 保存任务到文件
    void saveTasks() {
        ofstream file(filename);
        if (!file.is_open()) {
            cout << "无法保存任务到文件！" << endl;
            return;
        }

        for (const Task& task : tasks) {
            file << task.id << " " << task.isCompleted << " " << task.description << endl;
        }

        file.close();
    }

public:
    // 构造函数
    TodoListManager() {
        loadTasks();
    }

    // 析构函数
    ~TodoListManager() {
        saveTasks();
    }

    // 添加任务
    void addTask(const string& description) {
        Task task;
        task.id = nextId++;
        task.description = description;
        task.isCompleted = false;
        tasks.push_back(task);
        cout << "任务添加成功！ID: " << task.id << endl;
    }

    // 查看任务列表
    void viewTasks() {
        if (tasks.empty()) {
            cout << "当前没有任务！" << endl;
            return;
        }

        cout << "\n待办事项列表：" << endl;
        cout << "ID | 状态 | 任务描述" << endl;
        cout << "---------------------" << endl;
        for (const Task& task : tasks) {
            cout << task.id << " | ";
            cout << (task.isCompleted ? "已完成" : "未完成") << " | ";
            cout << task.description << endl;
        }
    }

    // 修改任务
    void modifyTask(int id, const string& newDescription) {
        for (Task& task : tasks) {
            if (task.id == id) {
                task.description = newDescription;
                cout << "任务修改成功！" << endl;
                return;
            }
        }
        cout << "找不到ID为" << id << "的任务！" << endl;
    }

    // 标记任务完成
    void markTaskCompleted(int id) {
        for (Task& task : tasks) {
            if (task.id == id) {
                if (task.isCompleted) {
                    cout << "该任务已经是完成状态！" << endl;
                } else {
                    task.isCompleted = true;
                    cout << "任务标记为完成！" << endl;
                }
                return;
            }
        }
        cout << "找不到ID为" << id << "的任务！" << endl;
    }

    // 删除任务
    void deleteTask(int id) {
        for (auto it = tasks.begin(); it != tasks.end(); ++it) {
            if (it->id == id) {
                tasks.erase(it);
                cout << "任务删除成功！" << endl;
                return;
            }
        }
        cout << "找不到ID为" << id << "的任务！" << endl;
    }
};

// 显示主菜单
void showMenu() {
    cout << "\n===== 待办事项列表 =====" << endl;
    cout << "1. 添加任务" << endl;
    cout << "2. 查看任务列表" << endl;
    cout << "3. 修改任务" << endl;
    cout << "4. 标记任务完成" << endl;
    cout << "5. 删除任务" << endl;
    cout << "6. 退出程序" << endl;
    cout << "请输入您的选择 (1-6): ";
}

// 获取整数输入并进行验证
int getIntInput() {
    int input;
    while (true) {
        cin >> input;
        if (cin.fail()) {
            cin.clear(); // 清除错误状态
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // 忽略剩余输入
            cout << "输入无效，请输入一个整数: ";
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // 忽略剩余输入
            return input;
        }
    }
}

// 获取字符串输入
string getStringInput() {
    string input;
    getline(cin, input);
    return input;
}

int main() {
    TodoListManager manager;
    int choice;

    while (true) {
        showMenu();
        choice = getIntInput();

        switch (choice) {
            case 1: {
                cout << "请输入任务描述: ";
                string description = getStringInput();
                if (description.empty()) {
                    cout << "任务描述不能为空！" << endl;
                } else {
                    manager.addTask(description);
                }
                break;
            }
            case 2:
                manager.viewTasks();
                break;
            case 3: {
                cout << "请输入要修改的任务ID: ";
                int id = getIntInput();
                cout << "请输入新的任务描述: ";
                string newDescription = getStringInput();
                if (newDescription.empty()) {
                    cout << "任务描述不能为空！" << endl;
                } else {
                    manager.modifyTask(id, newDescription);
                }
                break;
            }
            case 4: {
                cout << "请输入要标记为完成的任务ID: ";
                int id = getIntInput();
                manager.markTaskCompleted(id);
                break;
            }
            case 5: {
                cout << "请输入要删除的任务ID: ";
                int id = getIntInput();
                manager.deleteTask(id);
                break;
            }
            case 6:
                cout << "程序退出，任务已保存！" << endl;
                return 0;
            default:
                cout << "输入无效，请输入1-6之间的数字！" << endl;
        }
    }

    return 0;
}