#include <stdio.h>
#include <sqlite3.h>

int main() {
    sqlite3 *db;
    char *err_msg = 0;
    
    int rc = sqlite3_open("students.db", &db);
    
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Cannot open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }
    
    printf("Database opened successfully\n");
    
    char *sql = "INSERT INTO students (last_name, first_name, avg_score) VALUES "
                "('Иванов', 'Иван', 8.5), "
                "('Петрова', 'Анна', 6.8), "
                "('Сидоров', 'Петр', 7.2);";
    
    rc = sqlite3_exec(db, sql, 0, 0, &err_msg);
    
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", err_msg);
        sqlite3_free(err_msg);
        sqlite3_close(db);
        return 1;
    }
    
    printf("Records inserted successfully\n");
    
    sqlite3_close(db);
    return 0;
}