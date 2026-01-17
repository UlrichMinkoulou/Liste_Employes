#ifndef DEF_DATA_BASE
#define DEF_DATA_BASE

#include <sqlite3.h>
#include <string>
#include "Employe.h"

void insertEmploye(sqlite3 *db, sqlite3_stmt *stmt);
void searchEmploye(sqlite3 *db, sqlite3_stmt *stmt);
void deleteEMploye(sqlite3 *db, sqlite3_stmt *stmt);
void mofifyEmploye(sqlite3 *db, sqlite3_stmt *stmt);
void dessinerLignes();
void showEmploye(sqlite3 *db, sqlite3_stmt *stmt);
void showLignesEmploye(sqlite3_stmt *stmt);

#endif