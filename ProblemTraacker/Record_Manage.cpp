#include "Record_Manage.h"

#include <ctime>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>

std::string Format_Time(long timestamp)
{
    const std::time_t time_value = static_cast<std::time_t>(timestamp);
    const std::tm* local_time = std::localtime(&time_value);
    if (local_time == nullptr)
    {
        return "无效时间";
    }

    std::ostringstream output;
    output << std::put_time(local_time, "%Y-%m-%d %H:%M");
    return output.str();
}

void Problem_Tracker::Add_Record()
{
    Problem_Record new_record;
    new_record.id = next_id++;

    std::cout << "自动问题编号: " << new_record.id << std::endl;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::cout << "请输入问题名称: ";
    std::getline(std::cin, new_record.name);

    std::cout << "请输入实现文件路径: ";
    std::getline(std::cin, new_record.implementation);

    new_record.status = Choose_Status();
    new_record.category = Choose_Category();
    new_record.timestamp = static_cast<long>(std::time(nullptr));

    records.push_back(new_record);
    Save_File();
    std::cout << "添加成功！" << std::endl;
}

void Problem_Tracker::Delete_Record(int id)
{
    for (auto record = records.begin(); record != records.end(); ++record)
    {
        if (record->id == id)
        {
            records.erase(record);
            std::cout << "删除成功！" << std::endl;
            Save_File();
            return;
        }
    }

    std::cout << "未找到该问题记录！" << std::endl;
}

void Problem_Tracker::Modify_Record(int id)
{
    for (auto& record : records)
    {
        if (record.id == id)
        {
            std::cout << "请输入新的问题名称: ";
            std::getline(std::cin, record.name);

            std::cout << "请输入新的实现文件路径: ";
            std::getline(std::cin, record.implementation);

            record.status = Choose_Status();
            record.category = Choose_Category();
            record.timestamp = static_cast<long>(std::time(nullptr));

            std::cout << "修改成功！" << std::endl;
            Save_File();
            return;
        }
    }

    std::cout << "未找到该问题记录！" << std::endl;
}

void Problem_Tracker::Search_Record(int id)
{
    for (const auto& record : records)
    {
        if (record.id == id)
        {
            std::cout << "问题编号: " << record.id << std::endl;
            std::cout << "问题名称: " << record.name << std::endl;
            std::cout << "实现文件路径: " << record.implementation << std::endl;
            std::cout << "完成状态: " << record.status << std::endl;
            std::cout << "问题分类: " << record.category << std::endl;
            std::cout << "时间戳: " << Format_Time(record.timestamp) << std::endl;
            return;
        }
    }

    std::cout << "未找到该问题记录！" << std::endl;
}

void Problem_Tracker::Statistics()
{
    int completed_count = 0;
    int unfinished_count = 0;
    int review_count = 0;
    int error_count = 0;

    for (const auto& record : records)
    {
        if (record.status == "完成")
        {
            ++completed_count;
        }
        else if (record.status == "未完成")
        {
            ++unfinished_count;
        }
        else if (record.status == "待复习")
        {
            ++review_count;
        }
        else if (record.status == "错误")
        {
            ++error_count;
        }
    }

    std::cout << "===== 刷题记录统计 =====" << std::endl;
    std::cout << "总记录数: " << records.size() << std::endl;
    std::cout << "已完成记录数: " << completed_count << std::endl;
    std::cout << "未完成记录数: " << unfinished_count << std::endl;
    std::cout << "待复习记录数: " << review_count << std::endl;
    std::cout << "错误记录数: " << error_count << std::endl;
}

void Problem_Tracker::Display()
{
    std::cout << "===== 刷题记录列表 =====" << std::endl;

    for (const auto& record : records)
    {
        std::cout << "问题编号: " << record.id << std::endl;
        std::cout << "问题名称: " << record.name << std::endl;
        std::cout << "实现文件路径: " << record.implementation << std::endl;
        std::cout << "完成状态: " << record.status << std::endl;
        std::cout << "问题分类: " << record.category << std::endl;
        std::cout << "时间戳: " << Format_Time(record.timestamp) << std::endl;
        std::cout << "------------------------" << std::endl;
    }
}
