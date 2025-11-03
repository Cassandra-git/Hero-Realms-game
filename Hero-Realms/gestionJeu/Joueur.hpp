#include <string>
#include<iostream>
#include<vector> 
#include <cstdlib>
#include <algorithm>
#include <iostream>
#include <random>    
#include <ctime>  
#include <memory>


#ifndef JOUEUR_HPP
#define  JOUEUR_HPP



class Champion;
class CarteJeu;  // forward declaration
class GameManagement;
class ConsoleInputManager;

class Joueur
{
private:
    std::string nom;
    int id;
    int pointDeVie;
    int reserveOr;
    int reserveCombat;
    std::vector<std::shared_ptr<CarteJeu>> defausse;
    std::vector<std::shared_ptr<CarteJeu>> mainCartes; 
    std::vector<std::shared_ptr<CarteJeu>> deck;
    std::vector<std::shared_ptr<CarteJeu>> zoneJeu;

    // Champions présents en zone de jeu
    std::vector<std::shared_ptr<Champion>> gardes;
    std::vector<std::shared_ptr<Champion>> champions;
    GameManagement* game;
    ConsoleInputManager* console;
    bool premierTour;

public:
    // Constructeurs
    Joueur(std::string n, int pointDeVie, int rOr, int rCombat, 
           std::vector<std::shared_ptr<CarteJeu>> def, 
           std::vector<std::shared_ptr<CarteJeu>> mainJoueur,
             std::vector<std::shared_ptr<CarteJeu>>& d,
            GameManagement* g, ConsoleInputManager* c);

    Joueur(){};

    // Gestion des cartes
    void piocher(int nBcartes);
    void ajouterCarteDefausse(const std::shared_ptr<CarteJeu> c);
    void ajouterCarteMain(const std::shared_ptr<CarteJeu> c);
    void acheterCarte(const std::shared_ptr<CarteJeu> c);
    void acheterCarteGodMode(const std::shared_ptr<CarteJeu> c);
    void melanger(std::vector<std::shared_ptr<CarteJeu>>& defausse);
    bool possedeChampion() ;
    virtual void acheterCarteMarche(std::vector<std::shared_ptr<CarteJeu>>& fireGems);
    void JouerCarte(const std::shared_ptr<CarteJeu> c);
    

    // Gestion du tour
    bool finDeTour();

    // Gestion des ressources
    void augmenterOr(int montant);
    void augmenterPointsVie(int valeur);
    void augmenterCombat(int valeur);
    void diminuerPointsVie(int valeur);
    void diminuerCombat(int valeur);
    void diminuerOr(int valeur);

    // Getters non-constants pour permettre les modifications
    std::vector<std::shared_ptr<CarteJeu>>& getMain();
    std::vector<std::shared_ptr<CarteJeu>>& getDeck();
    std::vector<std::shared_ptr<CarteJeu>>& getZoneJeu();
    std::vector<std::shared_ptr<CarteJeu>>& getDefausse();
    std::vector<std::shared_ptr<Champion>>& getGardes();
    std::vector<std::shared_ptr<Champion>>& getChampions();
    const std::shared_ptr<Joueur>& getAdversaireAttaque(int indice) ;

    //Getters
    int getReserveOr() const;
    int getCombat() const;
    int getPointDeVie() const;
    std::string getNom() const;
    int getId() const;
    bool getPremierTour();

    // Setters
    void setMain(const std::vector<std::shared_ptr<CarteJeu>>& cartes);
    void setDeck(const std::vector<std::shared_ptr<CarteJeu>>& cartes);
    void setReserveOr(int montant);
    void setCombat(int valeur);
    void setPointDeVie(int valeur);
    void setPremierTour(bool valeur);

    // Affichage
    void afficherCartes(const std::vector<std::shared_ptr<CarteJeu>>& cartes) const;
    void afficherEtatJoueur() const;

    // Opérateur
    bool operator!=(const Joueur& other) const;
};

#endif