#include "Record_Manage.h"
#include <iostream>
#include <string>


void Problem_Tracker::Category_Search()
{
    std::cout<<"请输入要查找的问题分类: ";
    std::string category_to_search;
    std::cin.ignore();
    std::getline(std::cin,category_to_search);

    bool found = false;
    for (const auto& record : records)
    {
        if (record.category == category_to_search)
        {
            std::cout << "问题编号: " << record.id << std::endl;
            std::cout << "问题名称: " << record.name << std::endl;
            std::cout << "实现文件路径: " << record.implementation << std::endl;
            std::cout << "完成状态: " << record.status << std::endl;
            std::cout << "问题分类: " << record.category << std::endl;
            std::cout << "时间戳: " << Format_Time(record.timestamp) << std::endl;
            std::cout << "------------------------" << std::endl;
            found = true;
        }
    }

    if (found==false)
    {
        std::cout << "未找到该问题分类的记录！" << std::endl;
    }
}

void Problem_Tracker::Name_Search()
{
    std::cout << "请输入要查找的问题名称关键词: ";
    std::string keyword;
    std::cin.ignore();
    std::getline(std::cin, keyword);

    bool found = false;
    for (std::size_t i = 0; i < records.size(); ++i)
    {
        const Problem_Record& record = records[i];
        if (record.name.find(keyword) != std::string::npos)
        {
            std::cout << "问题编号: " << record.id << std::endl;
            std::cout << "问题名称: " << record.name << std::endl;
            std::cout << "实现文件路径: " << record.implementation << std::endl;
            std::cout << "完成状态: " << record.status << std::endl;
            std::cout << "问题分类: " << record.category << std::endl;
            std::cout << "时间戳: " << Format_Time(record.timestamp) << std::endl;
            std::cout << "------------------------" << std::endl;
            found = true;
        }
    }

    if (!found)
    {
        std::cout << "未找到包含该关键词的问题记录！" << std::endl;
    }
}