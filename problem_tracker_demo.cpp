    #include <ctime>
    #include <fstream>
    #include <iomanip>
    #include <iostream>
    #include <limits>
    #include <sstream>
    #include <string>
    #include <vector>

    using namespace std;

    string Format_Time(long timestamp)
    {
        time_t t = timestamp;
        tm* localTime = localtime(&t);

        stringstream ss;
        ss << put_time(localTime, "%Y-%m-%d %H:%M");

        return ss.str();
    }

    struct Problem_Record 
    {
        int id;
        string name;
        string implementation;
        string status;
        string category;
        long timestamp;
    };
    
    class Problem_Tracker 
    {
    private:
        vector<Problem_Record> records;
        vector<string> categories;
        const string file_name = "problem_records.csv";
        int next_id = 1;
        const string category_file_name = "categories.csv";
    public:
        void Add_Record() 
        {
            Problem_Record newrecord ;
            newrecord.id = next_id++;
            cout << "自动问题编号: " << newrecord.id << endl;
            cin.ignore();
            cout << "请输入问题名称: ";
            getline(cin,newrecord.name);

            cout << "请输入实现文件路径: ";
            getline(cin, newrecord.implementation);

            newrecord.status = Choose_Status();

            newrecord.category = Choose_Category();

            newrecord.timestamp = time(nullptr);

            records.push_back(newrecord);
            
            Save_File(); // 保存新记录到文件

            cout << "添加成功！" << endl;

        }

        void Delete_Record(int id)
        {
            for(int i=0;i<records.size();i++)
            {
                if (records[i].id==id)
                {
                    records.erase(records.begin()+i);
                    cout <<"删除成功！" << endl;
                    Save_File(); // 保存修改后的记录到文件
                    return;
                }
            }   
            cout << "未找到该问题记录！" << endl;
        }

        void Modify_Record(int id)
        {
            for (int i=0;i<records.size();i++)
            {
                if (records[i].id==id)
                {
                    cout << "请输入新的问题名称: ";
                    getline(cin, records[i].name);

                    cout << "请输入新的实现文件路径: ";
                    getline(cin, records[i].implementation);

                    records[i].status = Choose_Status();

                    records[i].category = Choose_Category();

                    records[i].timestamp = time(nullptr);

                    cout << "修改成功！" << endl;

                    Save_File(); // 保存修改后的记录到文件
                    return;
                }
            }
        }

        void Search_Record(int id)
        {
            for (const auto& record : records) 
            {
                if (record.id == id) 
                {
                    cout << "问题编号: " << record.id << endl;
                    cout << "问题名称: " << record.name << endl;
                    cout << "实现文件路径: " << record.implementation << endl;
                    cout << "完成状态: " << record.status << endl;
                    cout << "问题分类: " << record.category << endl;
                    cout << "时间戳: " << Format_Time(record.timestamp) << endl;
                    return;
                }
            }
            cout << "未找到该问题记录！" << endl;
        }

        void Save_File() 
        {
            ofstream file(file_name);
            if (!file) 
            {
                cout << "无法打开文件进行保存！" << endl;
                return;
            }

            for (const auto& record : records) 
            {
                file << record.id << ","
                    << record.name << ","
                    << record.implementation << ","
                    << record.status << ","
                    << record.category << ","
                    << record.timestamp << endl;
            }

            file.close();
            Save_Categories();
            cout << "保存成功！" << endl;
        }

        void Load_File() 
        {
            ifstream file(file_name);
            if (!file) 
            {
                cout << "无法打开文件进行读取！" << endl;
                return;
            }

            records.clear();
            next_id = 1;
            string line;
            while (getline(file, line)) 
            {

                stringstream ss(line);
                Problem_Record record;
                string timestamp_str;

                getline(ss, timestamp_str, ',');
                record.id = stoi(timestamp_str);

                getline(ss, record.name, ',');
                getline(ss, record.implementation, ',');
                getline(ss, record.status, ',');
                getline(ss, record.category, ',');
                getline(ss, timestamp_str);
                record.timestamp = stol(timestamp_str);

                records.push_back(record);
                if (record.id >= next_id)
                     next_id = record.id + 1;
            }

            file.close();
            cout << "读取成功！" << endl;
        }

        void Statistics() 

        {
            cout << "===== 刷题记录统计 =====" << endl;
            cout << "总记录数: " << records.size() << endl;

            int completedCount = 0;
            int unfinishedCount = 0;
            int reviewCount = 0;
            int errorCount = 0;

            for (int i = 0; i < records.size(); i++)
            {
                if (records[i].status == "完成")
                {
                    completedCount++;
                }
                else if (records[i].status == "未完成")
                {
                    unfinishedCount++;
                }
                else if (records[i].status == "待复习")
                {
                    reviewCount++;
                }
                else if (records[i].status == "错误")
                {
                    errorCount++;
                }
            }
            cout << "已完成记录数: " << completedCount << endl;
            cout << "未完成记录数: " << unfinishedCount << endl;
            cout << "待复习记录数: " << reviewCount << endl;
            cout << "错误记录数: " << errorCount << endl;
        }
        
        void Display() 
        {
            cout << "===== 刷题记录列表 =====" << endl;
            for (int i = 0; i < records.size(); i++) 
            {
                cout << "问题编号: " << records[i].id << endl;
                cout << "问题名称: " << records[i].name << endl;
                cout << "实现文件路径: " << records[i].implementation << endl;
                cout << "完成状态: " << records[i].status << endl;
                cout << "问题分类: " << records[i].category << endl;
                cout << "时间戳: " << Format_Time(records[i].timestamp) << endl;
                cout << "------------------------" << endl;
            }
        }

        string Choose_Category()
        {
        
            cout<<"===== 选择问题分类 =====" << endl;
            cout<<"0。新建分类"<<endl;
        
            for (int i = 0; i < categories.size(); i++)
            cout << i + 1 << ". " << categories[i] << endl;
        
            int choice;       
            cout << "请输入选择: ";
            cin >> choice;
        
            if (choice == 0)
            {
            cin.ignore();
            string newCategory;
            cout << "请输入新分类名称: ";
            getline(cin, newCategory);

            categories.push_back(newCategory);

            cout << "新分类已添加: " << newCategory << endl;

            return newCategory;
        }

        if (choice >= 1 && choice <= categories.size())
            return categories[choice - 1];

        cout << "选择无效，默认归类为 未分类" << endl;
        return "未分类";
    };
    
        void Save_Categories()
        {
            ofstream file(category_file_name);
            if (!file) 
            {
                cout << "无法打开文件进行保存！" << endl;
                return;
            }

            for (const auto& category : categories) 
            {
                file << category << endl;
            }

            file.close();
            cout << "分类保存成功！" << endl;
        }

        void Load_Categories()
        {
            ifstream file(category_file_name);
            if (!file) 
            {
                cout << "无法打开文件进行读取！" << endl;
                return;
            }

            categories.clear();
            string line;
            while (getline(file, line)) 
            {
                categories.push_back(line);
            }

            file.close();
            cout << "分类读取成功！" << endl;
        }
        
        string Choose_Status()
        {
            cout << "===== 选择完成状态 =====" << endl;
            cout << "1. 未完成" << endl;
            cout << "2. 完成" << endl;
            cout << "3. 待复习"<<endl;
            cout << "4. 错误" << endl;
            int choice;
            cout << "请输入选择: ";
            cin >> choice;
            if (choice == 1)
                return "未完成";
            else if (choice == 2)
                return "完成";
            else if (choice == 3)
                return "待复习";
            else if (choice == 4)
                return "错误";    
            else
                return "完成"; 
        }
        
};



    int main()
    {
        Problem_Tracker tracker;
        tracker.Load_File();
        tracker.Load_Categories();
        cout << "===== 刷题记录器 Problem Tracker =====" <<endl;
        while (1){

            cout << endl;
            cout << "1. 添加刷题记录" << endl;
            cout << "2. 删除刷题记录" << endl;
            cout << "3. 修改刷题记录" << endl;
            cout << "4. 查找刷题记录" << endl;
            cout << "5. 保存文件" << endl;
            cout << "6. 读取文件" << endl;
            cout << "7. 统计刷题记录" << endl;
            cout << "8. 显示刷题记录" << endl;
            cout << "0. 退出程序" << endl;
            cout << "请输入选择: ";
            int choice;
            cin >> choice;
            switch (choice) 
            {
                case 1:
                    cout << "添加刷题记录" << endl;
                    tracker.Add_Record();
                    break;
                case 2:
                    cout << "删除刷题记录" << endl;
                    int id;
                    cout << "请输入要删除的问题编号: ";
                    cin >> id;
                    tracker.Delete_Record(id);
                    break;
                case 3:
                    cout << "请输入要修改的问题编号: ";
                    cin >> id;
                    cin.ignore();

                    tracker.Modify_Record(id);
                    break;
                case 4:
                    cout << "查找刷题记录" << endl;
                    cin.ignore();
                    cout << "请输入要查找的问题编号: ";
                    cin >> id;
                    tracker.Search_Record(id);
                    break;
                case 5:
                    cout << "保存文件" << endl;
                    tracker.Save_File();
                    break;
                case 6:
                    cout << "读取文件" << endl; 
                    tracker.Load_File();
                    break;
                case 7:
                    cout << "统计刷题记录" << endl;
                    tracker.Statistics();
                    break;
                case 8:
                    cout << "显示刷题记录" << endl;
                    tracker.Display();
                    break;
                case 0:
                    cout << "退出程序" << endl;
                    return 0;
                default:
                    cout << "无效的选择，请重新输入" << endl;
            }
        }

    }