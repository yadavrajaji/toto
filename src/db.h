#pragma once
#include <string>
#include <vector>

struct Task {
    int id;
    std::string text;
    bool completed;
};

class DB {
public:
    DB(const std::string& db_path);
    ~DB();

    bool init();
    std::vector<Task> getAllTasks();
    int addTask(const std::string& text);
    bool deleteTask(int id);
    bool toggleTask(int id, bool completed);

private:
    struct sqlite3* db;
};
