#ifndef DECKTYPE_HPP
#define DECKTYPE_HPP

#include <string>
#include <algorithm>
#include <cctype>

enum class DeckType {
    MarketDeck,
    PersonalDeck,
    FireGems,
    Aucun
};

// 🔧 Fonction pour nettoyer la chaîne : minuscule + suppression des espaces inutiles + ponctuation
inline std::string normalizeDeckType(std::string s) {
    // Mise en minuscule
    std::transform(s.begin(), s.end(), s.begin(),
                   [](unsigned char c){ return std::tolower(c); });
    
    // Suppression des espaces, points-virgules et retours à la ligne
    s.erase(std::remove_if(s.begin(), s.end(),
        [](unsigned char c){ return std::isspace(c) || c == ';'; }), s.end());
    
    return s;
}

inline DeckType deckTypeFromString(const std::string& raw) {
    std::string s = normalizeDeckType(raw);
    if (s.empty()) return DeckType::Aucun;

    if (s.find("marketdeck") != std::string::npos ||
        s.find("market") != std::string::npos ||
        s.find("Market Deck") != std::string::npos)
        return DeckType::MarketDeck;

    if (s.find("personaldeck") != std::string::npos ||
        s.find("personal") != std::string::npos)
        return DeckType::PersonalDeck;

    if (s.find("firegem") != std::string::npos ||
        s.find("firegems") != std::string::npos)
        return DeckType::FireGems;

    return DeckType::Aucun;
}

inline std::string deckTypeToString(DeckType d) {
    switch (d) {
        case DeckType::MarketDeck:   return "Market Deck";
        case DeckType::PersonalDeck: return "Personal Deck";
        case DeckType::FireGems:     return "Fire Gems";
        default:                     return "Unknown";
    }
}

#endif
