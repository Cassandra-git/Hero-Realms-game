#include "../gestionJeu/GameManagement.hpp"


#include <random>

class Bot
{
    public : 
    virtual int genmove(const GameManagement & game)=0;

};

