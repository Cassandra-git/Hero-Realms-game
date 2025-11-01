#ifndef CARTELOADER_HPP
#define CARTELOADER_HPP

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <memory>
#include "CarteJeu.hpp"
#include "Champion.hpp"
#include "Action.hpp"
#include "Objet.hpp"

struct Decks {
    std::vector<std::shared_ptr<CarteJeu>> marche;
    std::vector<std::shared_ptr<CarteJeu>> deckPersonnel;
    std::vector<std::shared_ptr<CarteJeu>> fireGems;
};
Decks chargerCartesDepuisCSV(const std::string& chemin);

     
#endif