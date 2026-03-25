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
    
    char *sql = "CREATE TABLE IF NOT EXISTS students("
                "id INTEGER PRIMARY KEY AUTOINCREMENT, "
                "last_name TEXT NOT NULL, "
                "first_name TEXT NOT NULL, "
                "avg_score REAL);";
    
    rc = sqlite3_exec(db, sql, 0, 0, &err_msg);
    
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", err_msg);
        sqlite3_free(err_msg);
        sqlite3_close(db);
        return 1;
    }
    
    printf("Table 'students' created successfully\n");
    
    sqlite3_close(db);
    return 0;
}