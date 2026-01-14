#include "Menu.h"
#include "ListeEmploye.h"
#include "Employe.h"
#include <string>
#include <vector>
#include <iomanip>
#include <limits>

#include <iostream>

using namespace std;

void dessinerLigne(int largeur, char gauche, char milieu, char droite)
{
    cout << gauche;
    for(int i = 0; i < largeur; ++i) cout <<milieu;
    cout << droite << endl;
}

void effacerConsole(){      //effacer la console
        system("clear");
}

int  choix()
{
    vector<string> options = {" 1.Ajouter un Employe ", " 2.Afficher la liste ", " 3.Rechercher un Employe ", " 4. Quitter "};

    int largeurCase = 25;
    int nombreOptions = options.size();
    int largeurTotale = (largeurCase * nombreOptions) + (nombreOptions - 1);

    cout << "\n\t    ---- DASHBOARD GESTION EMPLOYES ----\n\n";

    cout << " ";
    dessinerLigne(largeurTotale, '+', '-', '+');  //le haut du tableau
    
    cout << " |"; //Lignes des options
    for(const auto& opt : options)
    {
        int padding = (largeurCase - opt.length()) / 2;
        cout << setw(padding + opt.length()) << opt << setw(largeurCase - padding - opt.length() + 1) << "|";
    }
    cout << endl;

    cout << " "; //bas du tableau
    dessinerLigne(largeurTotale, '+', '-', '+');

    
    int number;
    cout << "> Selectionne une Option : ";
    while(!(cin >> number) || (number < 1 || number > 4)) //On verifi si c'est un entier
        {
            cout << "> Selectionnez une Option : ";
            cin.clear(); //suppresion de l'erreur
            cin.ignore(std::numeric_limits<streamsize>::max(), '\n');
        }

        return number;
}

bool traiter_choix(Liste_Employe &ls, int chx)
{
    enum Numeros {MENU, UN, DEUX, TROIS, QUATRE};
    Numeros menu_;//= MENU;
    if(chx == 1) menu_ = UN;
    if(chx == 2) menu_ = DEUX;
    if(chx == 3) menu_ = TROIS;
    if(chx == 4) menu_ = QUATRE;
    bool fini = false;

switch (menu_)
    {
        //case   MENU: choix();     break;
        case     UN: ls.ajouter_employe();  effacerConsole();    break;
        case   DEUX: ls.afficher_employe();    break;
        case  TROIS: ls.rechercher_employe();  break;
        case QUATRE: fini = true;              break;
    }
  return fini;
}

void menu(Liste_Employe& ls)
{

bool fini;
int i;
do
{
    i = choix();
    fini = traiter_choix(ls, i);
    if( fini == true)
        {
            char quitter;
            
            while(true)
            {
                 cout << "Voulez vous vraiment quitter (y/n)? : ";
                 cin >> quitter;
                 quitter = tolower(static_cast<unsigned char>(quitter)); 
                 cin.ignore(std::numeric_limits<streamsize>::max(), '\n'); //vide le tampon

                 if(quitter == 'y' || quitter == 'n') break;
             }

             if(quitter == 'n')
             {
                fini = false;
             }
        }
}while(fini == false);

}

