#include <iostream>
#include <string>
#include <vector>
#include <iomanip>

using namespace std;

// Fonction pour dessiner une ligne de bordure
void dessinerLigne(int largeur, char gauche, char milieu, char droite) {
    cout << gauche;
    for (int i = 0; i < largeur; ++i) cout << milieu;
    cout << droite << endl;
}

int main() {
    // Liste des options du menu
    vector<string> options = { "1. Profil", "2. Nutrition", "3. Training", "4. Sommeil", "5. Quitter" };
    
    int largeurCase = 15;
    int nombreOptions = options.size();
    int largeurTotale = (largeurCase * nombreOptions) + (nombreOptions - 1);

    cout << "\n\t   --- DASHBOARD MUSCULATION 2026 ---\n\n";

    // Haut du tableau
    cout << "  ";
    dessinerLigne(largeurTotale, '+', '-', '+');

    // Ligne des options
    cout << "  |";
    for (const auto& opt : options) {
        int padding = (largeurCase - opt.length()) / 2;
        cout << setw(padding + opt.length()) << opt << setw(largeurCase - padding - opt.length() + 1) << "|";
    }
    cout << endl;

    // Bas du tableau
    cout << "  ";
    dessinerLigne(largeurTotale, '+', '-', '+');

    // Interaction
    cout << "\n  > Selectionnez une option : ";
    int choix;
    cin >> choix;

    switch(choix) {
        case 2:
            cout << "\n  [CONSEIL] : N'oubliez pas vos graines de chia aujourd'hui !" << endl;
            break;
        case 4:
            cout << "\n  [INFO] : Objectif 6h de sommeil profond detecte." << endl;
            break;
        default:
            cout << "\n  Chargement des donnees..." << endl;
    }

    return 0;
}
