#ifndef ACION_HPP
#define ACION_HPP
#include "CarteJeu.hpp"
#include <iostream>
class Action : public CarteJeu {

public:
    
    //Constructeur
    Action(int ID, int quantite, std::string nom, std::string capacitePrimaire, std::string capaciteAlliee, TypeCarte type, Faction faction, int cout,DeckType role);

    //Destructeur
    virtual ~Action() = default;

    //Methodes
    void afficherCarte() override;
    
    
    
};

#endif