#ifndef CONSOLE_INPUT_MANAGER
#define CONSOLE_INPUT_MANAGER
// #include "Joueur.hpp"
// #include "GameManagement.hpp"
// #include "../gestionCartes/Champion.hpp"
#include<memory>

class Joueur;
class GameManagement;

#include "../gestionCartes/Champion.hpp"

class ConsoleInputManager
{

    private:
         
    

    public:
    //==Methodes de récupération des choix des joueurs==
        GameManagement* game;
        bool godModeActive = false;
       


        ConsoleInputManager(GameManagement* g) : game(g) {}

        void recupererNomsJoueurs();
        int recupererChampionAttaque(Joueur& j);
        int recupererGardeAttaque(Joueur& j) ;
        int recupererJoueurAttaque();
        int recupererCarteJouee(Joueur& j);
        int recupererModeAttaque();
        int recupererCarteAchetee();
        int recupererEffetJoue();
        int recupererCarteJoueeZJouM() ;
        std::tuple<int, size_t> recupererJouerCapAllie() ;
        bool ArreterPhasePrincipale() ;
        int choisirZoneSacrifice();
        int choisirCartesADraw();
        void verifierGodMode();
        const std::shared_ptr<CarteJeu> recupererCarteAcheteeGodMode();
};





#endif