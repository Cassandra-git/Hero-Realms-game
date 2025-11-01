#ifndef OBJET_HPP
#define OBJET_HPP
#include "CarteJeu.hpp"
#include <iostream>


class Objet : public CarteJeu {
  
public:
    // Constructeur
    Objet(int ID, int quantite, std::string nom, std::string capacitePrimaire, std::string capaciteAlliee, TypeCarte type, Faction faction, int cout,DeckType role);

    //Destructeur 
    virtual ~Objet() = default;

    //Methodes 
    void afficherCarte() override;
    
    
     
};



#endif