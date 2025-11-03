
#include <iostream>
#include <algorithm>
#include <memory>
#include <utility>

#ifndef CAPACITY_RESOLVER_HPP
#define CAPACITY_RESOLVER_HPP

#include <memory> // pour std::shared_ptr

// === Déclarations anticipées ===
class GameManagement;
class ConsoleInputManager;
class Joueur;
class CarteJeu;
class CapacityResolver {

private:
    
public:


    GameManagement* game;
    ConsoleInputManager* console;

    CapacityResolver(GameManagement* g,ConsoleInputManager* c) : game(g), console(c) {}
    //==Méthodes de gestion des capacités primaires et alliées==
    void gererReserves(Joueur& joueur);
    void capacitePrimaireTextuelle(Joueur& joueurActif, std::shared_ptr<CarteJeu>& c);
    void capaciteAllieeTextuelle(Joueur& joueurActif, std::shared_ptr<CarteJeu>& c);
    void jouerCapacitePrimaire(Joueur& joueurActif, int indiceCarteJouee );
    void jouerCapaciteAlliee(Joueur& joueurActif, int indiceCarteJouee );

    
    
     
};



#endif