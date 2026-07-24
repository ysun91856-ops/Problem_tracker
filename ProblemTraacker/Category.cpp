#include "Record_Manage.h"

#include <iostream>
#include <limits>

std::string Problem_Tracker::Choose_Category()
{
    std::cout << "===== 选择问题分类 =====" << std::endl;
    std::cout << "0. 新建分类" << std::endl;

    for (std::size_t i = 0; i < categories.size(); ++i)
    {
        std::cout << i + 1 << ". " << categories[i] << std::endl;
    }

    int choice = -1;
    std::cout << "请输入选择: ";
    if (!(std::cin >> choice))
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "选择无效，默认归类为 未分类" << std::endl;
        return "未分类";
    }

    if (choice == 0)
    {
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        std::string new_category;
        std::cout << "请输入新分类名称: ";
        std::getline(std::cin, new_category);

        if (new_category.empty())
        {
            std::cout << "分类名称不能为空，默认归类为 未分类" << std::endl;
            return "未分类";
        }

        categories.push_back(new_category);
        std::cout << "新分类已添加: " << new_category << std::endl;
        return new_category;
    }

    if (choice >= 1 &&
        static_cast<std::size_t>(choice) <= categories.size())
    {
        return categories[static_cast<std::size_t>(choice - 1)];
    }

    std::cout << "选择无效，默认归类为 未分类" << std::endl;
    return "未分类";
}

std::string Problem_Tracker::Choose_Status()
{
    std::cout << "===== 选择完成状态 =====" << std::endl;
    std::cout << "1. 未完成" << std::endl;
    std::cout << "2. 完成" << std::endl;
    std::cout << "3. 待复习" << std::endl;
    std::cout << "4. 错误" << std::endl;

    int choice = 0;
    std::cout << "请输入选择: ";
    if (!(std::cin >> choice))
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return "完成";
    }

    switch (choice)
    {
        case 1:
            return "未完成";
        case 2:
            return "完成";
        case 3:
            return "待复习";
        case 4:
            return "错误";
        default:
            return "完成";
    }
}
