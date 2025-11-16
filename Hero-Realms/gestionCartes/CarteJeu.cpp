#include "CarteJeu.hpp"
#include "../gestionJeu/Joueur.hpp"

#include <iostream>

void CarteJeu::afficherCarte() {
    std::cout << "Nom : " << getNom() 
              << " \nType : " << TypeCarteToString(getType())
              << "\nCout : " << cout 
              << "\nFaction : " << factionToString(getFaction())
              << "\nDeck : " << getRole() <<std::endl;
     if (!capacitePrimaire.empty())
        std::cout << "Effet principal : " << capacitePrimaire << std::endl;
    if (!capaciteAlliee.empty())
        std::cout << "Effet allie : " <<getCapaciteAlliee()<< "\n" << std::endl;

}


void CarteJeu::activerCapaciteAlliee(Joueur& joueur, Joueur& adversaire) const {
    if (getCapaciteAlliee().empty()) return;

    Faction factionCapacite = FactionFromString(getCapaciteAlliee());

    std::cout << "Activation capacité alliée de " << getNom()
              << " [" << factionToString(factionCapacite) << "] : "
              << capaciteAlliee << std::endl;

    // Vérifie si le joueur a une autre carte de la même faction en jeu
    bool conditionActive = false;
    for (const auto& c : joueur.getZoneJeu()) {
        if (c->getFaction() == factionCapacite && c->getNom() != getNom()) {
            conditionActive = true;
            break;
        }
    }

    if (!conditionActive) {
        std::cout << "Aucun allié de la faction " 
                  << factionToString(factionCapacite)
                  << " en jeu. Capacité non activée." << std::endl;
        return;
    }

    // Parse la capacité en effets concrets
    std::vector<Effet> effetsAllies = EffetParser::analyser(capaciteAlliee);

    // Applique chaque effet
    for (const Effet& effet : effetsAllies) {
        switch (effet.getType()) {
            case TypeEffet::degats:
                adversaire.diminuerPointsVie(effet.getValeur());
                break;

            case TypeEffet::sante:
                joueur.augmenterPointsVie(effet.getValeur());
                break;

            case TypeEffet::or_:
                joueur.augmenterOr(effet.getValeur());
                break;

            case TypeEffet::pioche:
                joueur.piocher(effet.getValeur());
                break;

            default:
                std::cout << "Effet allié non reconnu : " << effet.getTexte() << std::endl;
                break;
    }
}

}


