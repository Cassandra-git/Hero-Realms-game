#include "../gestionJeu/GameManagement.hpp"
#include "../gestionJeu/Joueur.hpp"

#include <random>

class Bot : Joueur
{
    private:


    public : 
    virtual int genmove(const GameManagement & game)=0;

    void choisirCarteAchetee();
    void choisirCarteModeAttaque();

    //void acheterCarteMarche(std::shared_ptr<CarteJeu>& c) override;
    void attaquer(Joueur& j);


};

