#ifndef DEF_MENU
#define DEF_MENU
#include "ListeEmploye.h"
#include "Employe.h"
int choix();
bool traiter_choix(Liste_Employe& liste_E, int nm);
void menu(Liste_Employe& liste);
void dessinerLigne(int largeur, char gauche, char milieu, char droite);
void effacerConsole();
#endif