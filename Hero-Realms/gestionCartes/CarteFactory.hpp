#ifndef CARTEFACTORY_HPP
#define CARTEFACTORY_HPP

//CarteFactory sert à analyser la ligne du CSV et instancier la bonne sous-classe de CarteJeu.

#include "CarteJeu.hpp"
#include "Champion.hpp"
#include "Action.hpp"
#include "Objet.hpp"
#include "../enumerations/Faction.hpp"
#include "../enumerations/TypeCarte.hpp"
#include "../enumerations/DeckType.hpp"

#include <memory>
#include <sstream>
#include <vector>

class CarteFactory {

static int toIntSafe(const std::string& s, int defaultValue = 0) {
    if (s.empty()) return defaultValue;
    try {
        size_t idx;
        int val = std::stoi(s, &idx);
        // vérifier qu’il n’y a pas de caractères invalides après le nombre
        if (idx != s.size()) return defaultValue;
        return val;
    } catch (...) {
        return defaultValue;
    }
}

public:
    static std::shared_ptr<CarteJeu> creerCarteDepuisCSV(const std::vector<std::string>& colonnes) {
        // Vérifie que le CSV contient au moins les champs essentiels
        if (colonnes.size() < 11) {
            std::cerr << "Erreur: ligne CSV incomplète (" << colonnes.size() << " champs seulement)" << std::endl;
            return nullptr;
        }

        //Extraction colonnes
        int id = toIntSafe(colonnes[0]);
        int quantite = toIntSafe(colonnes[1]);
        std::string nom = colonnes[2];
        std::string capacitePrimaire = colonnes[3];
        std::string capaciteAlliee = colonnes[4];
        std::string typeStr = colonnes[5];
        std::string factionStr = colonnes[6];
        int cout = toIntSafe(colonnes[7]);
        int defense = toIntSafe(colonnes[8]);         
        std::string roleStr = colonnes[9];            
        std::string gardeStr = colonnes[10]; 

        //Parsing des capacites 

        auto parsedPrimaire = EffetParser::analyserCapacitePrimaire(capacitePrimaire);
        auto parsedAlliee  = EffetParser::analyserCapaciteAlliee(capaciteAlliee);



        // Conversion en enums
        DeckType role = deckTypeFromString(roleStr);
        Faction faction = FactionFromString(factionStr);
        TypeCarte type = TypeCarteFromString(typeStr);
    
        std::shared_ptr<CarteJeu> carte;

        // Fabrique selon le type
        if (type == TypeCarte::Champion) {
            bool garde = (!gardeStr.empty())? true : false;
            carte = std::make_shared<Champion>(id, quantite, nom, capacitePrimaire, capaciteAlliee, type, faction, cout, defense, role,garde);
        }
        else if (type == TypeCarte::Action) {
            carte = std::make_shared<Action>(id, quantite, nom, capacitePrimaire, capaciteAlliee, type, faction, cout, role);
        }
        else if (type == TypeCarte::Objet) {
            carte = std::make_shared<Objet>(id, quantite, nom, capacitePrimaire, capaciteAlliee, type, faction, cout, role);
        }
        else {
            // Type inconnu → carte générique
            throw std::invalid_argument("Type de carte inconnu");
        }

        carte->setEffetsPrimaire(parsedPrimaire.effets);
        carte->setTextePrimaire(parsedPrimaire.texte);
        carte->setEffetsAlliee(parsedAlliee.effets);
        carte->setTexteAlliee(parsedAlliee.texte);
        if (parsedAlliee.contientSacrifice)
            carte->setPeutEtreSacrifiee(true);

    return carte;
    }
}

;
#endif