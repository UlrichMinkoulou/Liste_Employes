#include <sqlite3.h>
#include <string>
#include "Employe.h"
#include "Data_Base.h"
#include <iomanip>
#include <iostream>

using namespace std;



void showLignesEmploye(sqlite3_stmt *stmt)
{
            cout << "| " << left << setw(4) << sqlite3_column_int(stmt, 0)
             << "| " << setw(14) << (const char*)sqlite3_column_text(stmt, 1)
             << "| " << setw(14) << (const char*)sqlite3_column_text(stmt, 2)
             << "| " << setw(6) << sqlite3_column_int(stmt, 3)
             << "| " << setw(11) << sqlite3_column_int(stmt, 4) << "|" << endl; 
}


void insertEmploye(sqlite3 *db, sqlite3_stmt *stmt)
{

    string nom, prenom;
    int age, salaire;
    cout << "Entrez le nom de l'employe :";     cin >> nom;    
    cout << "Entrez le prenom de l'employe :";  cin >> prenom;    
    cout << "Entrez l'age de l'employe :";      cin >> age;    
    cout << "Entrez le salaire de l'employe :"; cin >> salaire;
    Employe e(nom, prenom, age, salaire);

    string sqlInsert = "INSERT INTO EMPLOYE (NOM, PRENOM, AGE, SALAIRE) VALUES (?, ?, ?, ?);";
    
    if(sqlite3_prepare_v2(db, sqlInsert.c_str(), -1, &stmt, NULL) != SQLITE_OK)
    {
        cerr << "Erreur de preparation : " << sqlite3_errmsg(db) << endl;
        //return 1;
    }

    sqlite3_bind_text(stmt, 1, e.getNom().c_str(), -1,  SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, e.getPrenom().c_str(), -1,  SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 3, e.getAge());
    sqlite3_bind_int(stmt, 4, e.getSalaire());

    if(sqlite3_step(stmt) == SQLITE_DONE)
        cout << "\nEmploye ajoute avec succes !" << endl;
    else    
        cerr << "\nErreur lors de l'insertion : " << sqlite3_errmsg(db) << endl;
    
    sqlite3_finalize(stmt);

    showEmploye(db, stmt);
}

void showEmploye(sqlite3 *db, sqlite3_stmt *stmt)
{
  cout << "\n --- LISTES DES EMPLOYES --- " << endl;
    dessinerLignes();

    //En-tete
    cout << "| " << left << setw(4) << "Id"
         << "| " << setw(14) << "NOM"
         << "| " << setw(14) << "PRENOM"
         << "| " << setw(6) << "AGE"
         << "| " << setw(11) << "SALAIRE" << "|" << endl;

    dessinerLignes();


    string sqlSelect = "SELECT ID, NOM, PRENOM, AGE, SALAIRE FROM EMPLOYE;";
    sqlite3_prepare_v2(db, sqlSelect.c_str(), -1, &stmt, NULL);
    // sqlite3_exec(db, sqlSelect.c_str(), callback, 0, &messageErreur);

    while(sqlite3_step(stmt) == SQLITE_ROW) showLignesEmploye(stmt);

    dessinerLignes();  
}

void searchEmploye(sqlite3 *db, sqlite3_stmt *stmt)
{
    string recherche;
    cout << "Entrez le nom (ou une partie du nom) a rechercher : "; cin >> recherche;

    recherche = "%" + recherche + "%"; //format pour le LIKE SQL

    string sql = "SELECT ID, NOM, PRENOM, AGE, SALAIRE FROM EMPLOYE WHERE NOM LIKE ?;";
    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, NULL) == SQLITE_OK)
    {
        sqlite3_bind_text(stmt, 1, recherche.c_str(), -1, SQLITE_TRANSIENT);

        cout << "\n --- RESULTAT DE LA RECHERCHE ---" <<endl;
        dessinerLignes();
        bool trouve = false;

        while(sqlite3_step(stmt) == SQLITE_ROW)
            {
                showLignesEmploye(stmt);
                trouve = true;
            }
        
        if(!trouve) cout << "| Aucun Employe trouve pour ce nom. " << setw(15) << " " << "|" << endl;
        dessinerLignes();
    }

    sqlite3_finalize(stmt);
}

void deleteEMploye(sqlite3 *db, sqlite3_stmt *stmt)
{
    int id;
    showEmploye(db, stmt);

    cout << "> Entrez l'Id de l'employe a supprimer : "; cin >> id;
    string sql = "DELETE FROM EMPLOYE WHERE ID = ?;";
    sqlite3_prepare(db, sql.c_str(), -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, id);

    if(sqlite3_step(stmt) == SQLITE_DONE) cout << "Supprime avec Succes ! " <<  endl;
    sqlite3_finalize(stmt);

}

void mofifyEmploye(sqlite3 *db, sqlite3_stmt *stmt)
{
    showEmploye(db, stmt);

    int id_emp, nxSalaire, nxAge;
    string nxNom, nxPrenom;

    cout << "> Selectionner l'id de l'Employe a modifier: "; cin >> id_emp;
    cout << "Entrez le nouveau nom de l'employe :";          cin >> nxNom;    
    cout << "Entrez le nouveau prenom de l'employe :";       cin >> nxPrenom;    
    cout << "Entrez le nouveau age de l'employe :";          cin >> nxAge;    
    cout << "Entrez le nouveau salaire de l'employe :";      cin >> nxSalaire;

    string sql = "UPDATE EMPLOYE SET NOM = ? PRENOM = ? AGE = ? SALAIRE = ? WHERE ID = ?;";
    sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, NULL);
    sqlite3_bind_text(stmt, 1, nxNom.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, nxPrenom.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 3, nxAge);
    sqlite3_bind_int(stmt, 4, nxSalaire);
    sqlite3_bind_int(stmt, 5, id_emp);

    if(sqlite3_step(stmt) == SQLITE_DONE) cout << "Mise a jour reussie !" <<endl;
    sqlite3_finalize(stmt);

    showEmploye(db, stmt);

}

void dessinerLignes()
{
    cout << "+"
         << setfill('-')
         << setw(6)
         << "+" 
         << setw(16)
         << "+" 
         << setw(16)         
         << "+"
         << setw(8)         
         << "+"
         << setw(13)
         << "+"
         << setfill(' ')
         << endl;
}