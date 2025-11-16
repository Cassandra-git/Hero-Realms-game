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
    
    Position position;
    bool isCapaciteAllieeActive;

    std::vector<Effet> effetsPrimaire;
    std::vector<Effet> effetsAlliee;
    std::string textePrimaire;
    std::string texteAlliee;
    bool peutEtreSacrifiee = false; 




public:
    //Constructeur
    CarteJeu(int ID,int quantite, std::string nom, std::string capacitePrimaire, std::string capaciteAlliee, TypeCarte type, Faction faction, int cout,DeckType role): ID(ID),quantite(quantite) , nom(nom) ,capacitePrimaire(capacitePrimaire), capaciteAlliee(capaciteAlliee),
    type(type),faction(faction),cout(cout),role(role),isCapaciteAllieeActive(false) {}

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
    
    void setPeutEtreSacrifiee(bool b) { peutEtreSacrifiee = b; }
    bool estSacrifiable() const { return peutEtreSacrifiee; }
   

    //Setteurs
    void setPosition(Position p) { position = p; }
    void setQuantite(int q) { quantite = q; }
    void setIsCapaciteAlliee(bool capA) {isCapaciteAllieeActive = capA ;}

     void ajouterEffet(const Effet& e) {
        effetsAlliee.push_back(e);
    }


    // --- Getters ---
    const std::vector<Effet>& getEffetsPrimaire() const { return effetsPrimaire; }
    const std::vector<Effet>& getEffetsAlliee() const { return effetsAlliee; }
    const std::string& getTextePrimaire() const { return textePrimaire; }
    const std::string& getTexteAlliee() const { return texteAlliee; }


    // --- Setters (appelés par CarteFactory) ---
    void setEffetsPrimaire(const std::vector<Effet>& effets) { effetsPrimaire = effets; }
    void setEffetsAlliee(const std::vector<Effet>& effets) { effetsAlliee = effets; }
    void setTextePrimaire(const std::string& t) { textePrimaire = t; }
    void setTexteAlliee(const std::string& t) { texteAlliee = t; }

    void activerCapaciteAlliee(Joueur& joueur, Joueur& adversaire) const ;

    // --- Méthodes virtuelles ---
    virtual void afficherCarte();
    void afficherCartesEnGrilleEncadree(const std::vector<std::shared_ptr<CarteJeu>>& cartes, int cartesParLigne);
    std::vector<std::string> construireBlocCarte(const std::shared_ptr<CarteJeu>& c, int largeur, int numero);

};