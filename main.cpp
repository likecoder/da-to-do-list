#include <iostream>
#include <string>
#include <limits>
#include "TaskManager.h"

// 显示主菜单
void showMainMenu() {
    std::cout << "\n===== 待办事项列表 =====\n";
    std::cout << "1. 添加新任务\n";
    std::cout << "2. 查看所有任务\n";
    std::cout << "3. 修改任务内容\n";
    std::cout << "4. 标记任务完成\n";
    std::cout << "5. 删除任务\n";
    std::cout << "6. 退出程序\n";
    std::cout << "=========================\n";
    std::cout << "请输入您的选择 (1-6): ";
}

// 获取整数输入，并进行有效性检查
int getIntInput(const std::string& prompt) {
    int input;
    while (true) {
        std::cout << prompt;
        if (std::cin >> input) {
            // 清除输入缓冲区
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return input;
        } else {
            std::cout << "错误：请输入一个有效的整数！\n";
            // 清除错误状态
            std::cin.clear();
            // 清除输入缓冲区
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }
}

// 获取字符串输入（可以包含空格）
std::string getStringInput(const std::string& prompt) {
    std::string input;
    std::cout << prompt;
    // 读取整行输入，包括空格
    std::getline(std::cin, input);
    return input;
}

int main() {
    TaskManager taskManager;
    int choice;

    while (true) {
        showMainMenu();
        choice = getIntInput("");

        switch (choice) {
            case 1: {
                std::string description = getStringInput("请输入任务描述: ");
                if (description.empty()) {
                    std::cout << "错误：任务描述不能为空！\n";
                } else {
                    taskManager.addTask(description);
                }
                break;
            }
            case 2:
                taskManager.viewTasks();
                break;
            case 3: {
                int id = getIntInput("请输入要修改的任务ID: ");
                std::string newDescription = getStringInput("请输入新的任务描述: ");
                if (newDescription.empty()) {
                    std::cout << "错误：任务描述不能为空！\n";
                } else {
                    taskManager.editTask(id, newDescription);
                }
                break;
            }
            case 4: {
                int id = getIntInput("请输入要标记为完成的任务ID: ");
                taskManager.markTaskComplete(id);
                break;
            }
            case 5: {
                int id = getIntInput("请输入要删除的任务ID: ");
                taskManager.deleteTask(id);
                break;
            }
            case 6:
                std::cout << "感谢使用待办事项列表程序！\n";
                return 0;
            default:
                std::cout << "错误：请输入1-6之间的数字！\n";
                break;
        }
    }

    return 0;
}
