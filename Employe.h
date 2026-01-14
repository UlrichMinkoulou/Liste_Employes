#ifndef DEF_EMPLOYE
#define DEF_EMPLOYE
#include <string>
#include <list>

class Employe
{
    public :
        Employe(std::string nom, std::string prenom, int age, int salaire);
        void afficher(std:: ostream& flux)const;
        void afficher()const;
        std::string getPrenom() const;
        std::string getNom() const;
        int getSalaire() const;
        int getAge() const;

    
    private:
        std::string m_nom;
        std::string m_prenom;
                int m_salaire;
                int m_age;
};



std::ostream operator<<(std::ostream &flux, const Employe& employe);

#endif