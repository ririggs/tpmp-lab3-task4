#include <stdio.h>
#include <sqlite3.h>
#include <string.h>

int main() {
    sqlite3 *db;
    sqlite3_stmt *stmt;
    char name[100];
    double score;
    
    int rc = sqlite3_open("students.db", &db);
    
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Cannot open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }
    
    printf("Database opened successfully\n");
    
    char *sql = "INSERT INTO students (last_name, first_name, avg_score) VALUES (?, ?, ?)";
    
    rc = sqlite3_prepare_v2(db, sql, -1, &stmt, 0);
    
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Failed to prepare statement: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }
    
    printf("Enter student's last name: ");
    scanf("%s", name);
    
    sqlite3_bind_text(stmt, 1, name, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, "New", -1, SQLITE_STATIC);
    sqlite3_bind_double(stmt, 3, 7.5);
    
    rc = sqlite3_step(stmt);
    
    if (rc != SQLITE_DONE) {
        fprintf(stderr, "Execution failed: %s\n", sqlite3_errmsg(db));
    } else {
        printf("Record inserted successfully\n");
    }
    
    sqlite3_finalize(stmt);
    
    printf("\nAll students:\n");
    sqlite3_exec(db, "SELECT * FROM students", 
                 [](void *data, int argc, char **argv, char **azColName) -> int {
                     for(int i = 0; i < argc; i++)
                         printf("%s = %s\n", azColName[i], argv[i] ? argv[i] : "NULL");
                     printf("---\n");
                     return 0;
                 }, 0, 0);
    
    sqlite3_close(db);
    return 0;
}