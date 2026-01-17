


#include "ListeEmploye.h"
#include "Employe.h"
#include "Menu.h"
#include "Data_Base.h"
#include <iostream>
#include <string>
#include <sqlite3.h>
#include <iomanip>

using namespace std;
sqlite3 *db;
int exit_ = sqlite3_open("Data_Base_Employe.db", &db);
char* messageErreur = 0;
sqlite3_stmt  *stmt;

static int callback(void* data, int argc, char ** argv, char** azColBane)
{
    for(int i(0); i < argc; i++)
    {
        // cout << azColBane[i] << ": " << (argv[i] ? argv[i] : "NULL") << " ";
        cout << (argv[i] ? argv[i] : "NULL") << " ";
    }

    cout << endl;

    return 0;
}



int main(void)
{

    if(exit_)
    {
        cerr << "ERREUR d'ouverture : " << sqlite3_errmsg << endl;
        return (1);
    }else{
        cout << "base de donnees ouverte avec succes ! " <<endl;
    }

    string sqlCreate = 
                "CREATE TABLE IF NOT EXISTS EMPLOYE ("
                 "ID INTEGER PRIMARY KEY AUTOINCREMENT,"
                 "NOM TEXT NOT NULL,"
                 "PRENOM TEXT NOT NULL,"
                 "AGE INTEGER,"
                 "SALAIRE INTEGER);";

    sqlite3_exec(db, sqlCreate.c_str(), NULL, 0,  &messageErreur);
    
    // string nom, prenom;
    // int age, salaire;
    // cout << "Entrez le nom de l'employe :";     cin >> nom;    
    // cout << "Entrez le prenom de l'employe :";  cin >> prenom;    
    // cout << "Entrez l'age de l'employe :";      cin >> age;    
    // cout << "Entrez le salaire de l'employe :"; cin >> salaire;
    
    // Employe e(nom, prenom, age, salaire);
    
    // string sqlInsert = "INSERT INTO EMPLOYE (NOM, PRENOM, AGE, SALAIRE) VALUES (?, ?, ?, ?);";
    // if(sqlite3_prepare_v2(db, sqlInsert.c_str(), -1, &stmt, NULL) != SQLITE_OK)
    // {
    //     cerr << "Erreur de preparation : " << sqlite3_errmsg(db) << endl;
    //     return 1;
    // }

    // sqlite3_bind_text(stmt, 1, e.getNom().c_str(), -1,  SQLITE_TRANSIENT);
    // sqlite3_bind_text(stmt, 2, e.getPrenom().c_str(), -1,  SQLITE_TRANSIENT);
    // sqlite3_bind_int(stmt, 3, e.getAge());
    // sqlite3_bind_int(stmt, 4, e.getSalaire());

    // if(sqlite3_step(stmt) == SQLITE_DONE)
    //     cout << "\nEmploye ajoute avec succes !" << endl;
    // else    
    //     cerr << "\nErreur lors de l'insertion : " << sqlite3_errmsg(db) << endl;
    
    // sqlite3_finalize(stmt);

    // cout << "\nListe des Employes " << endl;
    // dessinerLignes();

    // //En-tete
    // cout << "| " << left << setw(3) << "Id"
    //      << "| " << setw(13) << "NOM"
    //      << "| " << setw(13) << "PRENOM"
    //      << "| " << setw(5) << "AGE"
    //      << "| " << setw(10) << "SALAIRE" << "|" << endl;

    // dessinerLignes();


    // string sqlSelect = "SELECT ID, NOM, PRENOM, AGE, SALAIRE FROM EMPLOYE;";
    // sqlite3_prepare_v2(db, sqlSelect.c_str(), -1, &stmt, NULL);
    // // sqlite3_exec(db, sqlSelect.c_str(), callback, 0, &messageErreur);

    // while(sqlite3_step(stmt) == SQLITE_ROW)
    // {
    //     cout << "| " << left << setw(3) << sqlite3_column_int(stmt, 0)
    //          << "| " << setw(13) << (const char*)sqlite3_column_text(stmt, 1)
    //          << "| " << setw(13) << (const char*)sqlite3_column_text(stmt, 2)
    //          << "| " << setw(5) << sqlite3_column_int(stmt, 3)
    //          << "| " << setw(10) << sqlite3_column_int(stmt, 4) << "|" << endl; 
    // }

    // dessinerLignes();
    
    // // if(messageErreur)
    // //     sqlite3_free(messageErreur);

    // sqlite3_finalize(stmt);


    showEmploye(db, stmt);
    //insertEmploye(db, stmt);
    //deleteEMploye(db, stmt);
    //searchEmploye(db, stmt);
    sqlite3_close(db);

    // Liste_Employe ls;
    // menu(ls);

}