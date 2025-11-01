#ifndef CHAMPION_HPP
#define CHAMPION_HPP


#include "CarteJeu.hpp"
#include "../enumerations/TypeCarte.hpp"
#include "../enumerations/Faction.hpp"
#include "../enumerations/DeckType.hpp"
#include "../enumerations/Position.hpp"


class Joueur;

class Champion : public CarteJeu {
private:
    int defense;
    bool estGarde;
    bool isActive = false;

public:
    // Constructeur
   Champion(int ID, int quantite, std::string nom, std::string capacitePrimaire, std::string capaciteAlliee, TypeCarte type, Faction faction, int cout,int defense,DeckType role, bool estGarde);

    // Destructeur
    virtual ~Champion() = default;

    // Getters
    int getDefense() const { return defense; }
    bool getIsActive() const { return isActive; }
    bool getIsGarde() const { return estGarde; }

    // Méthodes
    void afficherCarte() ;
};

#endif
