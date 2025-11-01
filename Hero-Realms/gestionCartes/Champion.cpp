#include "Champion.hpp"
#include <iostream>


Champion::Champion(int ID, int quantite, std::string nom,
                   std::string capacitePrimaire, std::string capaciteAlliee,
                   TypeCarte type, Faction faction, int cout,
                   int defense, DeckType role, bool estGarde)
    : CarteJeu(ID, quantite, nom, capacitePrimaire, capaciteAlliee, type, faction, cout, role),
      defense(defense), estGarde(estGarde) {}

      
void Champion::afficherCarte()   {
    CarteJeu::afficherCarte(); // 
    std::cout << "Defense : " << getDefense()
                << (getIsGarde()? " | Garde active" : "") << std::endl;
}



