#include "Objet.hpp"

Objet::Objet(int ID, int quantite, std::string nom,
             std::string capacitePrimaire, std::string capaciteAlliee,
             TypeCarte type, Faction faction, int cout, DeckType role)
    : CarteJeu(ID, quantite, nom, capacitePrimaire, capaciteAlliee, type, faction, cout, role) {}

void Objet::afficherCarte() {
    CarteJeu::afficherCarte();
}


