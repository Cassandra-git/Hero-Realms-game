#include "Bot.hpp"

void Bot::choisirCarteAchetee()
{
    int valeur;
    
        // Vérifie que l'entrée est correcte
    if (std::cin.fail() || (!(valeur >= 0 && valeur <= 6))) 
    {
        std::cin.clear(); 
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); 
        std::cout << "\n Entrée invalide. Veuillez saisir un chiffre entre 0 et 6 compris.\n";
    } 
    else 
    {
        return; 
    }
    


}

void choisirCarteModeAttaque()
{


}

void acheterCarteMarche(std::shared_ptr<CarteJeu>& c)
{


}

void attaquer(Joueur& j)
{

}