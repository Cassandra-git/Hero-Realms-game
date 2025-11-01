#include "Action.hpp"

Action::Action(int ID, int quantite, std::string nom,
               std::string capacitePrimaire, std::string capaciteAlliee,
               TypeCarte type, Faction faction, int cout, DeckType role)
    : CarteJeu(ID, quantite, nom, capacitePrimaire, capaciteAlliee, type, faction, cout, role) {}

void Action::afficherCarte()  {
    CarteJeu::afficherCarte();
}


