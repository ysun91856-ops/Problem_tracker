#pragma once

#include "Record_Manage.h"

#include <iostream>
#include <limits>

inline void Run_Menu(Problem_Tracker& tracker)
{
    std::cout << "===== 刷题记录器 Problem Tracker =====" << std::endl;

    while (true)
    {
        std::cout << std::endl;
        std::cout << "1. 添加刷题记录" << std::endl;
        std::cout << "2. 删除刷题记录" << std::endl;
        std::cout << "3. 修改刷题记录" << std::endl;
        std::cout << "4. 查找刷题记录" << std::endl;
        std::cout << "5. 保存文件" << std::endl;
        std::cout << "6. 读取文件" << std::endl;
        std::cout << "7. 统计刷题记录" << std::endl;
        std::cout << "8. 显示刷题记录" << std::endl;
        std::cout << "9. 按分类查找刷题记录" << std::endl;
        std::cout << "10. 按名称关键词查找刷题记录" << std::endl;
        std::cout << "0. 退出程序" << std::endl;
        std::cout << "请输入选择: ";

        int choice = -1;
        if (!(std::cin >> choice))
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "无效的选择，请输入数字。" << std::endl;
            continue;
        }

        switch (choice)
        {
            case 1:
                std::cout << "添加刷题记录" << std::endl;
                tracker.Add_Record();
                break;

            case 2:
            {
                int id = 0;
                std::cout << "删除刷题记录" << std::endl;
                std::cout << "请输入要删除的问题编号: ";

                if (std::cin >> id)
                {
                    tracker.Delete_Record(id);
                }
                else
                {
                    std::cin.clear();
                    std::cin.ignore(
                        std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "问题编号必须是数字。" << std::endl;
                }
                break;
            }

            case 3:
            {
                int id = 0;
                std::cout << "请输入要修改的问题编号: ";

                if (std::cin >> id)
                {
                    std::cin.ignore(
                        std::numeric_limits<std::streamsize>::max(), '\n');
                    tracker.Modify_Record(id);
                }
                else
                {
                    std::cin.clear();
                    std::cin.ignore(
                        std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "问题编号必须是数字。" << std::endl;
                }
                break;
            }

            case 4:
            {
                int id = 0;
                std::cout << "查找刷题记录" << std::endl;
                std::cout << "请输入要查找的问题编号: ";

                if (std::cin >> id)
                {
                    tracker.Search_Record(id);
                }
                else
                {
                    std::cin.clear();
                    std::cin.ignore(
                        std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "问题编号必须是数字。" << std::endl;
                }
                break;
            }

            case 5:
                std::cout << "保存文件" << std::endl;
                tracker.Save_File();
                break;

            case 6:
                std::cout << "读取文件" << std::endl;
                tracker.Load_File();
                break;

            case 7:
                std::cout << "统计刷题记录" << std::endl;
                tracker.Statistics();
                break;

            case 8:
                std::cout << "显示刷题记录" << std::endl;
                tracker.Display();
                break;
            case 9:
                std::cout << "按分类查找刷题记录" << std::endl;
                tracker.Category_Search();
                break;
            case 10:
                std::cout << "按名称关键词查找刷题记录" << std::endl;
                tracker.Name_Search();
                break;
            case 0:
                std::cout << "退出程序" << std::endl;
                return;

            default:
                std::cout << "无效的选择，请重新输入。" << std::endl;
        }
    }
}
