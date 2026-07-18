# 数据模型文档

## 一条记录包含哪些字段？
```cpp
struct Problem_Record 
{
    int id;
    string name;
    string implementation;
    string status;
    string category;
    long timestamp;
};
```
```txt
| 字段名 | 含义 |
|---|---|
| `id` | 问题编号 |
| `name` | 问题名称 |
| `implementation` | 实现文件路径 |
| `status` | 完成状态 |
| `category` | 问题分类 |
| `timestamp` | 时间戳 |
```

## 每个字段是什么类型？
```cpp
| 字段名 | 类型 | 示例 |
|---|---|---|
| `id` | `int` | `10086` |
| `name` | `string` | `"问题示例"` |
| `implementation` | `string` | `"C:/homeweork/week1/_"` |
| `status` | `string` | `"完成/未完成"` |
| `category` | `string` | `"问题操作"` |
| `timestamp` | `long` | `1784365729` |
```

## 哪些字段有固定取值？
```txt
"status"有固定取值：
完成
待复习
未完成
```

## 为什么需要这些字段？
```txt
id 用来唯一标识一条记录。
name 用来保存题目名称。
implementation 用来保存代码实现的位置。
status 用来表示当前完成情况。
category 用来给题目分类。
timestamp 用来记录添加或修改时间。
```