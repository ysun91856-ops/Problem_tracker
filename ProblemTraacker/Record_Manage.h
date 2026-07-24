#pragma once

#include <string>
#include <vector>
std::string Format_Time(long timestamp);
struct Problem_Record
{
    int id = 0;
    std::string name;
    std::string implementation;
    std::string status;
    std::string category;
    long timestamp = 0;
};

class Problem_Tracker
{
public:
    void Add_Record();
    void Delete_Record(int id);
    void Modify_Record(int id);
    void Search_Record(int id);

    void Save_File();
    void Load_File();
    void Load_Categories();

    void Statistics();
    void Display();

    void Category_Search();
    void Name_Search();//用关键词查找
private:
    std::vector<Problem_Record> records;
    std::vector<std::string> categories;
    int next_id = 1;

    const std::string file_name = "problem_records.csv";
    const std::string category_file_name = "categories.csv";

    std::string Choose_Category();
    std::string Choose_Status();
    void Save_Categories();
};
