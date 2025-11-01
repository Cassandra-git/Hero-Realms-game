#ifndef EFFETPARSEUR_HPP
#define EFFETPARSEUR_HPP
#include "../enumerations/TypeEffet.hpp"
#include "../enumerations/Faction.hpp"
#include"Effet.hpp"
#include <vector>
#include <sstream>
#include <regex> //expression reguliere

class EffetParser {
public:

struct CapaciteAllieeParsee {
Faction faction;
std::vector<Effet> effets;
};

static std::vector<Effet> analyser(const std::string& texte) {
std::vector<Effet> effets;
std::stringstream ss(texte);
std::string token;

// Chaque effet est séparé par '*'
while (std::getline(ss, token, '*')) {
token = nettoyer(token);
if (token.empty()) continue;

auto e = analyserUnEffet(token);
effets.push_back(e);
}
return effets;
}
// methode capcite alliee
static CapaciteAllieeParsee analyserCapaciteAlliee(const std::string& texte) {
CapaciteAllieeParsee result;

if (texte.empty()) {
std::cerr << "[EffetParser] Capacité alliée vide." << std::endl;
return result;
}

// Trouver la première étoile uniquement
size_t firstStar = texte.find('*');
if (firstStar == std::string::npos) {
std::cerr << "[EffetParser] Capacité alliée mal formée : " << texte << std::endl;
return result;
}

// Extraire la faction et le reste du texte
std::string factionStr = texte.substr(0, firstStar);
std::string effetsStr = texte.substr(firstStar + 1);

// Convertir la faction
try {
result.faction = FactionFromString(factionStr);
} catch (...) {
std::cerr << "[EffetParser] Faction inconnue : " << factionStr << std::endl;
return result;
}

// Réutiliser ton parseur standard pour les effets (il gère * et |)
result.effets = EffetParser::analyser(effetsStr);
return result;
}

private:
static std::string nettoyer(std::string s) {
s = std::regex_replace(s, std::regex("^ +| +$"), ""); // trim regex permet de dectecter un motif dans une chaine de caractere
return s;
}


//Parseur
static Effet analyserUnEffet(const std::string& txt) {
std::smatch m;

// Format : "Degats:5"
if (std::regex_search(txt, m, std::regex(R"(degats\s*:\s*(\d+))", std::regex_constants::icase))) {
return Effet(TypeEffet::degats, std::stoi(m[1].str()), txt);
}

// Format : "Or:2"
if (std::regex_search(txt, m, std::regex(R"(or\s*:\s*(\d+))", std::regex_constants::icase))) {
return Effet(TypeEffet::or_, std::stoi(m[1].str()), txt);
}

// Format : "Gain:6 Sante"
if (std::regex_search(txt, m, std::regex(R"(gain\s*:\s*(\d+)\s*sante?)", std::regex_constants::icase))) {
return Effet(TypeEffet::sante, std::stoi(m[1].str()), txt);
}

// Si on ne trouve rien de connu
return Effet(TypeEffet::Autre, 0, txt);
}
};



#endif