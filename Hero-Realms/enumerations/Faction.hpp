#ifndef FACTION_HPP
#define FACTION_HPP

#include <algorithm>
#include <string>
#include<iostream>

enum class Faction {
   Imperiale, Necros, Guilde, Sauvage, Neutre
};

inline Faction FactionFromString(std::string str) {
    // Mise en minuscules
    std::transform(str.begin(), str.end(), str.begin(), ::tolower);

    // Supprimer espaces superflus
    auto trim = [](std::string& s) {
        s.erase(0, s.find_first_not_of(" \t\r\n"));
        s.erase(s.find_last_not_of(" \t\r\n") + 1);
    };
    trim(str);

    // Tests partiels (pour tolérer "Champion - Dragon" etc.)
    if (str.find("imperial") != std::string::npos)
    return Faction::Imperiale;
    if (str.find("guild") != std::string::npos)
        return Faction::Guilde;
    if (str.find("necros") != std::string::npos)
        return Faction::Necros;
    if (str.find("wild") != std::string::npos)
    return Faction::Sauvage;
    return Faction::Neutre;
}

inline std::string factionToString(Faction type) {
    switch (type) {
        case Faction::Imperiale: return "Imperiale";
        case Faction::Guilde: return "Guilde";
        case Faction::Necros: return "Necros";
        case Faction::Sauvage: return "Sauvage";
        default: return "Neutre";
    }
}


#endif