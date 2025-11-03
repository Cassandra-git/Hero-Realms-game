#include "../gestionJeu/GameManagement.hpp"
#include "Bot.hpp"



#include <random>

class BotZero:public Bot
{
    public : 
    int genmove(const GameManagement & game) override;

};

