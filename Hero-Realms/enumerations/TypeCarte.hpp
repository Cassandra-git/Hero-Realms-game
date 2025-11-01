#ifndef TYPECARTE_HPP
#define TYPECARTE_HPP

#include <algorithm>
#include <string>

enum class TypeCarte {
   Action, Champion, Objet,Blue,Green,Red,Yellow, Autre
};

inline TypeCarte TypeCarteFromString(std::string str) {
    // Mise en minuscules
    std::transform(str.begin(), str.end(), str.begin(), ::tolower);

    // Supprimer espaces superflus
    auto trim = [](std::string& s) {
        s.erase(0, s.find_first_not_of(" \t\r\n"));
        s.erase(s.find_last_not_of(" \t\r\n") + 1);
    };
    trim(str);

    // Tests partiels (pour tolérer "Champion - Dragon" etc.)
    if (str.find("champion") != std::string::npos)
        return TypeCarte::Champion;
    if (str.find("action") != std::string::npos)
        return TypeCarte::Action;
    if (str.find("objet") != std::string::npos || str.find("item") != std::string::npos)
        return TypeCarte::Objet;
    return TypeCarte::Autre;
}

inline std::string TypeCarteToString(TypeCarte type) {
    switch (type) {
        case TypeCarte::Action: return "Action";
        case TypeCarte::Champion: return "Champion";
        case TypeCarte::Objet: return "Objet";
        default: return "Inconnu";
    }
}


#endif