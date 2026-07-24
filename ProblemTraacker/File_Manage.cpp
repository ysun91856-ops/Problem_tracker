#include "Record_Manage.h"

#include <fstream>
#include <iostream>
#include <sstream>

void Problem_Tracker::Save_File()
{
    std::ofstream file(file_name);
    if (!file)
    {
        std::cout << "无法打开记录文件进行保存！" << std::endl;
        return;
    }

    for (const auto& record : records)
    {
        file << record.id << ","
             << record.name << ","
             << record.implementation << ","
             << record.status << ","
             << record.category << ","
             << record.timestamp << '\n';
    }

    file.close();
    Save_Categories();
    std::cout << "保存成功！" << std::endl;
}

void Problem_Tracker::Load_File()
{
    std::ifstream file(file_name);
    if (!file)
    {
        std::cout << "无法打开记录文件进行读取！" << std::endl;
        return;
    }

    records.clear();
    next_id = 1;

    std::string line;
    while (std::getline(file, line))
    {
        if (line.empty())
        {
            continue;
        }

        std::istringstream input(line);
        Problem_Record record;
        std::string id_text;
        std::string timestamp_text;

        if (!std::getline(input, id_text, ',') ||
            !std::getline(input, record.name, ',') ||
            !std::getline(input, record.implementation, ',') ||
            !std::getline(input, record.status, ',') ||
            !std::getline(input, record.category, ',') ||
            !std::getline(input, timestamp_text))
        {
            std::cout << "跳过一条格式错误的记录。" << std::endl;
            continue;
        }

        try
        {
            record.id = std::stoi(id_text);
            record.timestamp = std::stol(timestamp_text);
        }
        catch (const std::exception&)
        {
            std::cout << "跳过一条数字格式错误的记录。" << std::endl;
            continue;
        }

        records.push_back(record);
        if (record.id >= next_id)
        {
            next_id = record.id + 1;
        }
    }

    std::cout << "读取成功！" << std::endl;
}

void Problem_Tracker::Save_Categories()
{
    std::ofstream file(category_file_name);
    if (!file)
    {
        std::cout << "无法打开分类文件进行保存！" << std::endl;
        return;
    }

    for (const auto& category : categories)
    {
        file << category << '\n';
    }

    std::cout << "分类保存成功！" << std::endl;
}

void Problem_Tracker::Load_Categories()
{
    std::ifstream file(category_file_name);
    if (!file)
    {
        std::cout << "无法打开分类文件进行读取！" << std::endl;
        return;
    }

    categories.clear();

    std::string line;
    while (std::getline(file, line))
    {
        if (!line.empty())
        {
            categories.push_back(line);
        }
    }

    std::cout << "分类读取成功！" << std::endl;
}
