#include <fstream>
#include <sstream>
#include <iostream>
#include <unordered_set>
#include "CarteLoader.hpp"
#include "CarteFactory.hpp"



 static void nettoyerChamp(std::string& champ) {
        if (champ.empty()) return;

        // Supprimer les guillemets autour
        if (champ.front() == '"' && champ.back() == '"') {
            champ = champ.substr(1, champ.size() - 2);
        }

        // Remplacer les retours à la ligne et \r par des espaces
        std::replace(champ.begin(), champ.end(), '\n', ' ');
        std::replace(champ.begin(), champ.end(), '\r', ' ');

        // Supprimer les tabulations
        champ.erase(std::remove(champ.begin(), champ.end(), '\t'), champ.end());

        // Supprimer les espaces multiples
        while (champ.find("  ") != std::string::npos)
            champ.replace(champ.find("  "), 2, " ");

        // Remplacer les * par des virgules ou espaces (utile pour les capacités)
        size_t pos = 0;
        while ((pos = champ.find('*', pos)) != std::string::npos) {
            champ.replace(pos, 1, ", ");
            pos += 2;
        }

        // Supprimer les espaces inutiles au début et à la fin
        champ.erase(champ.begin(), std::find_if(champ.begin(), champ.end(), [](unsigned char ch) { return !std::isspace(ch); }));
        champ.erase(std::find_if(champ.rbegin(), champ.rend(), [](unsigned char ch) { return !std::isspace(ch); }).base(), champ.end());
    }



Decks chargerCartesDepuisCSV(const std::string& chemin)
{
    Decks cartes;
    std::ifstream fichier(chemin);
    if (!fichier.is_open()) {
        std::cerr << "Erreur : impossible d'ouvrir le fichier " << chemin << std::endl;
        return cartes;
    }

    
    std::string ligne, buffer;
    // bool insideQuote = false;

    std::getline(fichier, ligne); // Ignorer l’en-tête
    

    while (std::getline(fichier, ligne)) {
        // Ajouter la ligne courante
        buffer += ligne;

        // Compter le nombre de guillemets pour savoir si la cellule est terminée
        int countQuotes = std::count(buffer.begin(), buffer.end(), '"');
        if (countQuotes % 2 != 0) {
            // On est encore à l’intérieur d’un champ entre guillemets
            buffer += " ";
            continue;
        }

        // On a une ligne complète, on peut la parser
        if (buffer.empty()) {
            buffer.clear();
            continue;
        }

        std::stringstream ss(buffer);
        std::vector<std::string> colonnes;
        std::string champ;
        while (std::getline(ss, champ, ';')) {
            nettoyerChamp(champ);
            colonnes.push_back(champ);
        }


        try {
            auto carte = CarteFactory::creerCarteDepuisCSV(colonnes);
        for (int i = 0; i < std::stoi(colonnes[1]); ++i) {    
            switch (deckTypeFromString(colonnes[9])) {
                case DeckType::PersonalDeck: 
                    if (colonnes[2] == "Gold") {
                        static int goldCount = 0;
                        if (goldCount < 7) {
                            cartes.deckPersonnel.push_back(carte);
                            goldCount++;
                        }
                    }
                    else if (colonnes[2] == "Shortsword" || colonnes[2] == "Dagger" || colonnes[2] == "Ruby") {
                    // Pour les autres cartes, on n'ajoute qu'un exemplaire de chaque
                    static std::unordered_set<std::string> addedCards;
                    if (addedCards.find(colonnes[2]) == addedCards.end()) {
                        cartes.deckPersonnel.push_back(carte);
                        addedCards.insert(colonnes[2]);
                    }
                }break;
                case DeckType::MarketDeck: cartes.marche.push_back(carte); break;
                case DeckType::FireGems: cartes.fireGems.push_back(carte); break;
                default: 
                    std::cerr << "Deck inconnu pour la carte : " << colonnes[2] << std::endl;
                    break;
            }
        }
        } catch (const std::exception& e) {
            std::cerr << "Erreur de creation de carte : " << e.what() << std::endl;
        }

        buffer.clear(); // Réinitialiser pour la prochaine
    }

    fichier.close();
    return cartes;
}
