#pragma once

class Joueur;    // Déclaration anticipée
class Champion;  // Évite inclusion circulaire
#include "../enumerations/TypeCarte.hpp"
#include "../enumerations/Faction.hpp"
#include "../enumerations/DeckType.hpp"
#include "../enumerations/Position.hpp"
#include "EffetParseur.hpp"
#include <iostream>


class CarteJeu {
protected:
    int ID;
    int quantite;
    std::string nom;
    std::string capacitePrimaire;
    std::string capaciteAlliee;
    TypeCarte type;
    Faction faction;
    int cout;
    DeckType role;
    std::vector<Effet> effets;
    Position position;
   
    bool isCapaciteAllieeActive;

public:
    //Constructeur
    CarteJeu(int ID,int quantite, std::string nom, std::string capacitePrimaire, std::string capaciteAlliee, TypeCarte type, Faction faction, int cout,DeckType role): ID(ID),quantite(quantite) , nom(nom) ,capacitePrimaire(capacitePrimaire), capaciteAlliee(capaciteAlliee),
    type(type),faction(faction),cout(cout),role(role),isCapaciteAllieeActive(false) {
        effets = EffetParser::analyser(capacitePrimaire);
    }

    //Destructeur
    virtual ~CarteJeu() = default;

    
    // --- Getters ---
    int getQuantite() const { return quantite; }
    std::string getCapaciteAlliee() const { return capaciteAlliee; }
    std::string getCapacitePrimaire() const { return capacitePrimaire; }
    TypeCarte getType() const { return type; }
    int getCout() const { return cout; }
    std::string getRole() const { return deckTypeToString(role); }
    Position getPosition() const { return position; }
    Faction getFaction() const {return faction;}
    bool getIsCapaciteAllieeActive() const{return isCapaciteAllieeActive;}
    std::string getNom() const { return nom; }
    
   

    //Setteurs
    void setPosition(Position p) { position = p; }
    void setQuantite(int q) { quantite = q; }
    void setIsCapaciteAlliee(bool capA) {isCapaciteAllieeActive = capA ;}



     void ajouterEffet(const Effet& e) {
        effets.push_back(e);
    }

    const std::vector<Effet>& getEffets() const {return effets;}

    void activerCapaciteAlliee(Joueur& joueur, Joueur& adversaire) const ;

    // --- Méthodes virtuelles ---
    virtual void afficherCarte();
    

};

