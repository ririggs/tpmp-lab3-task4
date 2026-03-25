#include <stdio.h>
#include <sqlite3.h>

void show_all_students(sqlite3 *db) {
    printf("\n--- Current students ---\n");
    sqlite3_exec(db, "SELECT id, last_name, first_name, avg_score FROM students",
                 [](void *data, int argc, char **argv, char **azColName) -> int {
                     printf("ID: %s, Name: %s %s, Score: %s\n", 
                            argv[0], argv[1], argv[2], argv[3]);
                     return 0;
                 }, 0, 0);
    printf("------------------------\n\n");
}

int main() {
    sqlite3 *db;
    char *err_msg = 0;
    
    int rc = sqlite3_open("students.db", &db);
    
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Cannot open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }
    
    printf("=== DEMO 1: AUTOCOMMIT MODE ===\n");
    printf("(Each statement is committed immediately)\n\n");
    
    show_all_students(db);
    
    printf("Inserting record 1...\n");
    sqlite3_exec(db, "INSERT INTO students (last_name, first_name, avg_score) VALUES ('Test1', 'Auto', 5.0)", 0, 0, &err_msg);
    
    show_all_students(db);
    
    printf("Inserting record 2...\n");
    sqlite3_exec(db, "INSERT INTO students (last_name, first_name, avg_score) VALUES ('Test2', 'Auto', 6.0)", 0, 0, &err_msg);
    
    show_all_students(db);
    
    
    printf("\n\n=== DEMO 2: TRANSACTION MODE ===\n");
    printf("(Changes are temporary until COMMIT)\n\n");
    
    rc = sqlite3_exec(db, "BEGIN TRANSACTION;", 0, 0, &err_msg);
    
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Failed to begin transaction: %s\n", err_msg);
        sqlite3_free(err_msg);
    } else {
        printf("Transaction started\n");
        
        printf("Inserting record 3 (inside transaction)...\n");
        sqlite3_exec(db, "INSERT INTO students (last_name, first_name, avg_score) VALUES ('Test3', 'Trans', 7.0)", 0, 0, &err_msg);
        
        show_all_students(db);
        
        printf("Inserting record 4 (inside transaction)...\n");
        sqlite3_exec(db, "INSERT INTO students (last_name, first_name, avg_score) VALUES ('Test4', 'Trans', 8.0)", 0, 0, &err_msg);
        
        show_all_students(db);
        
        printf("\nRolling back transaction...\n");
        sqlite3_exec(db, "ROLLBACK;", 0, 0, &err_msg);
        
        show_all_students(db);
        
        printf("\nStarting new transaction...\n");
        sqlite3_exec(db, "BEGIN TRANSACTION;", 0, 0, &err_msg);
        
        printf("Inserting record 5...\n");
        sqlite3_exec(db, "INSERT INTO students (last_name, first_name, avg_score) VALUES ('Test5', 'Commit', 9.0)", 0, 0, &err_msg);
        
        show_all_students(db);
        
        printf("Committing transaction...\n");
        sqlite3_exec(db, "COMMIT;", 0, 0, &err_msg);
        
        show_all_students(db);
    }
    
    sqlite3_close(db);
    return 0;
}