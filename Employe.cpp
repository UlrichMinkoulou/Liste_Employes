#include "Employe.h"
#include <iostream>
#include <string>
#include <list>

using namespace std;

Employe:: Employe(std::string nom, std::string prenom, int age, int salaire): m_nom(nom), m_prenom(prenom), m_age(age), m_salaire(salaire){}

void Employe::afficher()const
{
    cout << " Nom : " <<m_nom << ", Prenom : " <<m_prenom << ", Age : "<<m_age <<", Salaire($) : " <<m_salaire <<endl;
}

void Employe::afficher(ostream& flux)const
{
    flux << " Nom : " <<m_nom << ", Prenom : " <<m_prenom << ", Age : "<<m_age <<", Salaire($) : " <<m_salaire <<endl;
}

string Employe::getNom()const
{
    return m_nom;
}

string Employe::getPrenom()const
{
    return m_prenom;
}

int Employe::getSalaire()const
{
    return m_salaire;
}

int Employe::getAge()const
{
    return m_age;
}
// ostream& operator<<(ostream& out, const Employe& e)
// {
//     e.afficher(out);
//     return out;
// }


