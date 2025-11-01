#include <iostream>
#include <stdarg.h>
#include <random>
#include <limits>
#include <utility> 
#include<memory>


class CarteJeu;   // forward declaration
class Joueur;
class ConsoleInputManager;
class CapacityResolver;
#include "../enumerations/PhaseTour.hpp"


#ifndef GAME_MANAGEMENT_HPP
#define GAME_MANAGEMENT_HPP
class ConsoleInputManager;

class Champion;


class GameManagement
{
    private:
        std::vector<std::shared_ptr<CarteJeu>> deckMarche;
        std::vector<std::shared_ptr<Joueur>> Joueurs;
        std::vector<std::shared_ptr<CarteJeu>> zoneDeSacrifice;
        
        //cartes visibles du marché que l'on peut acheter
        std::vector<std::shared_ptr<CarteJeu>> cartesVisibles;
        std::vector<std::shared_ptr<CarteJeu>> fireGems;
        std::vector<std::string> noms;
        std::vector<std::shared_ptr<Joueur>> adversaires;

        std::shared_ptr<Joueur> joueurActif = nullptr;
        
        //bool godModeActive = false;

        
  
    public:
        ConsoleInputManager* console;
        CapacityResolver* capacityResolver;
        //Constructeur
        GameManagement( std::vector<std::shared_ptr<CarteJeu>>& deckMarche, std::vector<std::shared_ptr<CarteJeu>>& zoneDeSacrifice, std::vector<std::shared_ptr<CarteJeu>>& cartesVisibles, std::vector<std::shared_ptr<CarteJeu>>& fireGems);
        GameManagement(){};
        void initialiser(ConsoleInputManager* c, CapacityResolver* cap);
        
        //== Etapes de jeu ==
        void miseEnPlace(std::vector<std::shared_ptr<CarteJeu>> deckPerso );
        void phasePrincipale(Joueur& joueurActif);
        void phaseDefausse(Joueur& joueurActif);
        bool verifierVictoire();
        void jouerTour();


        //==Setters et getters==
        void setCartesVisibles(int nbCartes,std::vector<std::shared_ptr<CarteJeu>>& cartes);

        int nbGardesPossedes( Joueur& joueur)const;
        std::vector<std::shared_ptr<CarteJeu>>& getCartesVisibles();
        std::vector<std::shared_ptr<CarteJeu>>& getGemmesDeFeu();
        std::vector<std::shared_ptr<Joueur>>& getJoueursAdverses();
        std::vector<std::shared_ptr<CarteJeu>>& getMarche();
        Joueur& getJoueurActif();
        void setJoueurActif(std::shared_ptr<Joueur> j);
        std::vector<std::shared_ptr<Joueur>>& getJoueurs();
        std::vector<std::string>& getNoms();
        bool toutesCapacitesAllieesJouees( Joueur& joueurActif) const;
        const std::shared_ptr<Joueur>& getAdversaireAttaque(int indice) ;

    
        //==Méthodes qui s'appliquent aux cartes
        void ajouterCarteSacrifiee(const std::shared_ptr<CarteJeu> carte);
        void remplacerCarte(const std::shared_ptr<CarteJeu> c);
        void  melangerCartesJeu(std::vector<std::shared_ptr<CarteJeu>>& defausse);
        void afficherCartesJeu(const std::vector<std::shared_ptr<CarteJeu>>& cartes);
        void traiterModeAttaque(Joueur& joueur);


        //==God Mode==
        void GodMode();
};
#endif