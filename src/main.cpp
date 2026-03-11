#include "crow.h"
#include "db.h"
#include <iostream>

using namespace std;

int main() {
    crow::SimpleApp app;
    DB database("tasks.db");
    
    if (!database.init()) {
        cerr << "Failed to initialize database\n";
        return 1;
    }

    // Serve static files
    CROW_ROUTE(app, "/")
    ([](const crow::request&, crow::response& res) {
        res.set_static_file_info("public/index.html");
        res.end();
    });

    CROW_ROUTE(app, "/style.css")
    ([](const crow::request&, crow::response& res) {
        res.set_static_file_info("public/style.css");
        res.end();
    });

    CROW_ROUTE(app, "/app.js")
    ([](const crow::request&, crow::response& res) {
        res.set_static_file_info("public/app.js");
        res.end();
    });

    // API Routes
    CROW_ROUTE(app, "/api/tasks").methods(crow::HTTPMethod::GET)
    ([&database]() {
        auto tasks = database.getAllTasks();
        std::vector<crow::json::wvalue> json_tasks;
        for (const auto& t : tasks) {
            json_tasks.push_back({
                {"id", t.id},
                {"text", t.text},
                {"completed", t.completed}
            });
        }
        return crow::json::wvalue(json_tasks);
    });

    CROW_ROUTE(app, "/api/tasks").methods(crow::HTTPMethod::POST)
    ([&database](const crow::request& req) {
        auto body = crow::json::load(req.body);
        if (!body || !body.has("text")) {
            return crow::response(400, "Invalid body");
        }
        int id = database.addTask(body["text"].s());
        if (id != -1) {
            crow::json::wvalue res;
            res["id"] = id;
            return crow::response(res);
        }
        return crow::response(500, "Database error");
    });

    CROW_ROUTE(app, "/api/tasks/<int>").methods(crow::HTTPMethod::DELETE)
    ([&database](int id) {
        if (database.deleteTask(id)) {
            return crow::response(200);
        }
        return crow::response(500, "Database error");
    });

    CROW_ROUTE(app, "/api/tasks/<int>").methods(crow::HTTPMethod::PUT)
    ([&database](const crow::request& req, int id) {
        auto body = crow::json::load(req.body);
        if (!body || !body.has("completed")) {
            return crow::response(400, "Invalid body");
        }
        bool completed = body["completed"].b();
        if (database.toggleTask(id, completed)) {
            return crow::response(200);
        }
        return crow::response(500, "Database error");
    });

    cout << "Starting server on http://localhost:8080\n";
    app.port(8080).multithreaded().run();

    return 0;
}
