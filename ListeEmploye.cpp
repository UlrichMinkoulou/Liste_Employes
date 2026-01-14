#include "Employe.h"
#include <iostream>
#include <string>
#include <list>
#include <algorithm>
#include <iomanip>
#include <cstdlib>
#include <vector>
#include <limits>
#include "ListeEmploye.h"
#include "Menu.h"

using namespace std;

namespace{
    class Convertir{
        public:
            char operator()(char c)const
            {
                return toupper(c);
            }
    };
}

Liste_Employe::Liste_Employe() : m_listEmploye()
{

}



void dessinerSeparateur(const vector<int>& largeur)
{
    cout << " +";
    for(int l : largeur)
    {
        for(int i = 0; i < l + 2; ++i) cout <<"-";

        cout <<"+";
    }
    cout << endl;
}

void Liste_Employe::ajouter_employe()
{   bool f = false;
    char l = ' ';

    cout << endl << endl;
    cout << "\n\t    ---- 1. AJOUTER EMPLOYE ----\n\n";
    do
    {
        string nom;
        string prenom;
        int salaire, age;
        
        cout << "Entrez le Nom (max 9 caracteres) : ";
         cin >> nom;
        transform(nom.begin(), nom.end(), nom.begin(), Convertir());
       
        cout << "Entrez le Prenom (max 9 caracteres) : ";
         cin >> prenom;
        transform(prenom.begin(), prenom.end(), prenom.begin(), Convertir());
        
        bool etat = false;
        while(etat == false)
        {
            cout << "Entrez votre Age (18 - 85) : ";
             cin >> age;
            
             if(cin.fail())
            {
                cout << "Erreur : ce n'est pas un entier !" <<endl;
                cin.clear(); //suppresion l'etat de l'erreur
                cin.ignore(std::numeric_limits<streamsize>::max(), '\n');
                continue;
            }

            if(age <= 18 || age >= 70) 
            {
                cout << "Erreur: Le choix daoit etre entre 18 - 70"<<endl;
                continue;
            }


            etat = true;
          }

          while(etat == true)
            {
            cout << "Entrez le Salaire($) (1000 - 15000) : ";
             cin >> salaire;

            if(cin.fail())
            {
                cout<< "Erreur: Le choix doit etre entre ($) 1000 - 15000" <<endl;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }

            if(salaire  <= 1000 || salaire >= 15000)
            {
                cout << "Erreur: le choix doit etre entre 1000 - 15000"<<endl;
                continue;
            }

            etat = false;

        }  

        Employe e(nom, prenom, age, salaire);
        m_listEmploye.push_back(e);
        cout << "Souhaitez-vous ajouter un Employe(y/n)? : ";
         cin >>l;

        if(l == 'y') f = false;
        if(l == 'n') f = true;

    }while(f == false);

    cout << endl << endl;
}



void Liste_Employe::afficher_employe()const
{
    cout << endl << endl;
    cout << "\n\t    ---- 2. LISTE EMPLOYES ----\n\n";
    vector<int> largeurs = {25, 25, 10, 25};
    vector<string> entetes = {"Nom", "Prenom", "AGE", "SALAIRE ($)"};

    dessinerSeparateur(largeurs); //Afficher l'en-tete
    cout << " |";
    for(int i = 0; i < entetes.size(); ++i)
    {
        cout << " " << left << setw(largeurs[i]) <<entetes[i] << " |";
    }
    cout << endl;
    dessinerSeparateur(largeurs);


    for(auto it = m_listEmploye.begin(); it != m_listEmploye.end(); ++it)
        {
        cout << " | " << left << setw(largeurs[0]) << it->getNom()
             << " | " << left << setw(largeurs[1]) << it->getPrenom()
             << " | " << left << setw(largeurs[2]) << it->getAge()
             << " | " << left << setw(largeurs[3]) << fixed << setprecision(2) << it->getSalaire()
             << " |" << endl;
        }
    dessinerSeparateur(largeurs);
    cout << endl << endl;
}

void Liste_Employe::rechercher_employe()
{
    cout << endl << endl;
    cout << "\n\t    ---- 3.RECHERCHE D'UN EMPLOYE ----\n\n";
    string nom;
    bool verifier = false;
    cout << "Entrez le nom de l'employe recherche : ";
     cin >> nom;
    transform(nom.begin(), nom.end(), nom.begin(), Convertir());

    for(auto it = m_listEmploye.begin(); it != m_listEmploye.end(); ++it)
        {
            if(it->getNom() == nom) 
            {
                it->afficher();
                verifier = true;
            }
        }

    if(verifier != true)  cout << nom << " n'existe pas dans la BD." << endl;
    

    cout << endl << endl;
}

list<Employe> Liste_Employe::get_list()
{
    return m_listEmploye;
}




