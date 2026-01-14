#ifndef DEF_LISTEEMPLOYE
#define DEF_LISTEEMPLOYE
#include "Employe.h"
#include <list>
#include <vector>



class Liste_Employe
{
    public:
        Liste_Employe();
        void ajouter_employe();
        void rechercher_employe();
        void afficher_employe()const;
        std::list<Employe> get_list();
        
    private:
    std::list<Employe> m_listEmploye;

};
#endif

void dessinerSeparateur(const std::vector<int>& largeurs);