#include "db.h"
#include <sqlite3.h>
#include <iostream>

DB::DB(const std::string& db_path) : db(nullptr) {
    if (sqlite3_open(db_path.c_str(), &db) != SQLITE_OK) {
        std::cerr << "Cannot open db: " << sqlite3_errmsg(db) << "\n";
    }
}

DB::~DB() {
    if (db) {
        sqlite3_close(db);
    }
}

bool DB::init() {
    const char* sql = "CREATE TABLE IF NOT EXISTS TASKS("
                      "ID INTEGER PRIMARY KEY AUTOINCREMENT,"
                      "TEXT TEXT NOT NULL,"
                      "COMPLETED INTEGER DEFAULT 0);";
    char* errMsg = 0;
    int rc = sqlite3_exec(db, sql, 0, 0, &errMsg);
    if (rc != SQLITE_OK) {
        std::cerr << "SQL error: " << errMsg << "\n";
        sqlite3_free(errMsg);
        return false;
    }
    return true;
}

std::vector<Task> DB::getAllTasks() {
    std::vector<Task> tasks;
    const char* sql = "SELECT ID, TEXT, COMPLETED FROM TASKS;";
    sqlite3_stmt* stmt;
    
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, 0) == SQLITE_OK) {
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            Task t;
            t.id = sqlite3_column_int(stmt, 0);
            t.text = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
            t.completed = sqlite3_column_int(stmt, 2) != 0;
            tasks.push_back(t);
        }
    }
    sqlite3_finalize(stmt);
    return tasks;
}

int DB::addTask(const std::string& text) {
    const char* sql = "INSERT INTO TASKS (TEXT) VALUES (?);";
    sqlite3_stmt* stmt;
    int id = -1;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, 0) == SQLITE_OK) {
        sqlite3_bind_text(stmt, 1, text.c_str(), -1, SQLITE_TRANSIENT);
        if (sqlite3_step(stmt) == SQLITE_DONE) {
            id = sqlite3_last_insert_rowid(db);
        }
    }
    sqlite3_finalize(stmt);
    return id;
}

bool DB::deleteTask(int id) {
    const char* sql = "DELETE FROM TASKS WHERE ID = ?;";
    sqlite3_stmt* stmt;
    bool success = false;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, 0) == SQLITE_OK) {
        sqlite3_bind_int(stmt, 1, id);
        if (sqlite3_step(stmt) == SQLITE_DONE) {
            success = true;
        }
    }
    sqlite3_finalize(stmt);
    return success;
}

bool DB::toggleTask(int id, bool completed) {
    const char* sql = "UPDATE TASKS SET COMPLETED = ? WHERE ID = ?;";
    sqlite3_stmt* stmt;
    bool success = false;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, 0) == SQLITE_OK) {
        sqlite3_bind_int(stmt, 1, completed ? 1 : 0);
        sqlite3_bind_int(stmt, 2, id);
        if (sqlite3_step(stmt) == SQLITE_DONE) {
            success = true;
        }
    }
    sqlite3_finalize(stmt);
    return success;
}
