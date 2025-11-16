#include <iostream>
// #include "GameManagement.hpp"
// #include "ConsoleInputManager.hpp"

#include "GameManagement.hpp"
#include "ConsoleInputManager.hpp"
#include "CapacityResolver.hpp"
#include "../gestionCartes/CarteJeu.hpp"  // inclusion complète pour vecteurs
#include "Joueur.hpp"
#include "../exceptions/MontantInvalide.cpp"

GameManagement::GameManagement( std::vector<std::shared_ptr<CarteJeu>>& deckMarche, std::vector<std::shared_ptr<CarteJeu>>& zoneDeSacrifice, 
    std::vector<std::shared_ptr<CarteJeu>>& cartesVisibles,std::vector<std::shared_ptr<CarteJeu>>& fireGems)
:  deckMarche(deckMarche), zoneDeSacrifice(zoneDeSacrifice), cartesVisibles(cartesVisibles), fireGems(fireGems)
{

// console = new ConsoleInputManager(this);

// capacityResolver = new CapacityResolver(this, console);
};

/*Getters et Setters*/
std::vector<std::shared_ptr<CarteJeu>>& GameManagement::getMarche(){return deckMarche;}
std::vector<std::string>& GameManagement::getNoms(){return noms;}

void GameManagement::initialiser(ConsoleInputManager* c, CapacityResolver* cap) {
    console = c;
    capacityResolver = cap;
}

void GameManagement::setCartesVisibles(int nbCartes, std::vector<std::shared_ptr<CarteJeu>>& cartes)
{
    
    for(int i=0; i<nbCartes && i < static_cast<int>(cartes.size()); i++)
    {
        cartesVisibles.push_back(cartes[i]);
        std::cout << "Cette carte a été placée visible : " << cartes[i]->getNom()<<'\n' << std::endl;
    }

}

Joueur& GameManagement::getJoueurActif(){return *joueurActif;}

std::vector<std::shared_ptr<Joueur>>& GameManagement::getJoueurs(){return Joueurs;}

std::vector<std::shared_ptr<CarteJeu>>& GameManagement::getGemmesDeFeu() {return fireGems;}
void GameManagement::setJoueurActif(std::shared_ptr<Joueur> j)
{
    joueurActif=j;
        std::cout << "============Changement de joueur actif ============== \n";
    std::cout << "Nous changeons de joueur, c'est au tour de :  " << joueurActif->getNom()<<"\n";
}

std::vector<std::shared_ptr<Joueur>>& GameManagement::getJoueursAdverses() 
{
    adversaires.clear();
    for (auto& j : Joueurs)
    {
    if (*j != *joueurActif)
        {
            adversaires.push_back(j);
            std::cout<< j->getNom() << " est un adversaire de " << joueurActif->getNom()<<std::endl;
        }
    }    
    return adversaires; 
    
}

int GameManagement::nbGardesPossedes(Joueur& joueur)const
{
    return joueur.getGardes().size();
}

bool GameManagement::toutesCapacitesAllieesJouees(Joueur& joueurActif) const
{
    const auto& zoneJeu = joueurActif.getZoneJeu();

    for (const auto& carte : zoneJeu) {
        if (carte->getIsCapaciteAllieeActive()) {
            // Il reste au moins une carte dont la capacité alliée n'a pas été jouée
            return false;
        }

    }

    return true;
    // Toutes les cartes ont déjà leur capacité alliée jouée
    
}





/*Phases*/   
void GameManagement::miseEnPlace(std::vector<std::shared_ptr<CarteJeu>> deckPersonnel )
{       
  
    console->recupererNomsJoueurs();
    std::srand(static_cast<unsigned int>(std::time(nullptr))); 
    int premierJoueur = std::rand() % noms.size(); 

    
 
    melangerCartesJeu(deckMarche);

    for (size_t i=0; i<noms.size(); i++)
    {


        Joueurs.push_back(
            std::make_shared<Joueur>(noms[i],50,0 ,0, std::vector<std::shared_ptr<CarteJeu>>{},std::vector<std::shared_ptr<CarteJeu>>{},deckPersonnel,
                this,console)

        );
        Joueurs[i]->melanger(Joueurs[i]->getDeck());
    }

    setCartesVisibles(5, deckMarche);
    afficherCartesJeu(cartesVisibles);
    

    if(!Joueurs.empty() ) 
    {

        joueurActif = Joueurs[premierJoueur];
       
        joueurActif->piocher(3);
       
    }else
    {
        std::cerr << "Erreur : aucun joueur n'a été initialisé !\n";
        return;
    }

    if(Joueurs.size()>2)
    {
        int piocher=4;
        for (size_t j=0; j<noms.size(); j++)
        {
            if(*Joueurs[j]!=*joueurActif )
            {
                //initierla main de chaque joueur
                if(Joueurs[j]->getDeck().size()>=5)
                {
                    Joueurs[j]->piocher(piocher);
                    piocher++;
                }
                else 
                std::cout<<"pas assez de cartes dans le deck pour piocher"<<std::endl;
            }
            Joueurs[j]->afficherEtatJoueur();
        }
    }
    else if(Joueurs.size()==2)
    {
        for (size_t j=0; j<noms.size(); j++)
        {
            if(*Joueurs[j]!=*joueurActif )
            {
                //initierla main de chaque joueur
                if(Joueurs[j]->getDeck().size()>=5)
                {
                    Joueurs[j]->piocher(5);
                    
                }
                else 
                std::cout<<"pas assez de cartes dans le deck pour piocher"<<std::endl;
            }
            Joueurs[j]->afficherEtatJoueur();
        }
    }
    
}

void GameManagement::jouerTour()
{

    std:: cout << joueurActif->getNom() << " entame sa phase principale\n";
    phasePrincipale(*joueurActif);
    std:: cout << joueurActif->getNom() << " entame sa phase de défausse\n";
    phaseDefausse(*joueurActif);
}


void  GameManagement::melangerCartesJeu(std::vector<std::shared_ptr<CarteJeu>>& defausse)
{
    // Graine pour le générateur aléatoire (basée sur l'heure)
    std::default_random_engine engine(static_cast<unsigned>(std::time(nullptr)));
    std::shuffle(defausse.begin(), defausse.end(), engine);
    std::cout<< "Vous avez bien mélangé vos cartes " <<'\n' << std::endl;
}

void GameManagement::afficherCartesJeu(const std::vector<std::shared_ptr<CarteJeu>>& cartes)
{
    for (size_t i = 0; i < cartes.size(); ++i) {
        std::cout << "[" << i+1 << "] ";  // numérotation à partir de 1
        cartes[i]->afficherCarte();
        std::cout << "\n";
    }
}

bool GameManagement::verifierVictoire() {
    // Supprime tous les joueurs éliminés
    for (auto it = Joueurs.begin(); it != Joueurs.end(); ) {
        if ((*it)->getPointDeVie() <= 0) {
            std::cout << (*it)->getNom() << " est éliminé.\n";
            it = Joueurs.erase(it); // supprime le joueur et récupère le suivant
        } else {
            ++it;
        }
    }

    // Vérifie si un seul joueur reste : victoire
    if (Joueurs.size() == 1) {
        std::cout << "🏆 Joueur " << Joueurs[0]->getNom() << " a gagné la partie !" << std::endl;
        return true; // partie terminée
    }

    // Pas encore de victoire
    return false;
}





void GameManagement::traiterModeAttaque(Joueur& joueurActif)
{
  
    int cible = console->recupererJoueurAttaque();
    std::shared_ptr<Joueur>& adversaire = Joueurs[cible];
    std::vector<std::shared_ptr<Champion>>& gardes = adversaire->getGardes();
    std::vector<std::shared_ptr<Champion>>& champions = adversaire->getChampions();

    std::cout << "Ton adversaire possède "<< champions.size() << " champions\n";
    std::cout << "Ton adversaire possède "<< gardes.size() << " gardes\n";
    
    int mode=console->recupererModeAttaque();

    switch(mode){

        case 0: 
        {
            if (gardes.size()==0)
            {
                adversaire->diminuerPointsVie(joueurActif.getCombat());
                std::cout << joueurActif.getNom() << " a diminué  de " <<joueurActif.getCombat()<< " points de vie de  " << adversaire->getNom()<< std::endl;
            }
        break;
        }

        case 1:
        {
            size_t champ=console->recupererChampionAttaque(*adversaire);
            if (gardes.empty() && !champions.empty())
            {
                    if (joueurActif.getReserveOr()>=champions[champ]->getCout())
                    {
                        champions[champ]->setPosition(Position::assome);
                        std::cout << "Tu as assomé le champion adverse : " << champions[champ]->getNom()<< "\n" <<std::endl;
                        joueurActif.diminuerOr(champions[champ]->getCout());
                    }    
            }  
            else
            {
                std::cout << "Le joueur adverse n'a pas de champion à attaquer !\n";
            }
        
        break;
        }
        case 2:
        {
            size_t a = console->recupererGardeAttaque(*adversaire);

            if (!gardes.empty() && a < gardes.size()) {
                if (joueurActif.getReserveOr() >= gardes[a]->getCout()) {
                    gardes[a]->setPosition(Position::assome);
                    std::cout << "Tu as assomé le garde adverse : " << gardes[a]->getNom() << "\n" << std::endl;
                    joueurActif.diminuerCombat(gardes[a]->getDefense());
                } else {
                    std::cout << "Tu n’as pas assez d’or pour attaquer ce garde.\n";
                }
            } else {
                std::cout << "L’adversaire n’a aucun garde à attaquer !\n";
            }

        break;
        }

        case 3:
        {
            std::cout << "Aucune attaque réalisée\n";
            break;
        }
        default:
            //throw MontantInvalide("Valeur saisie impossible. Elle doit valoir 0 ou 1");
            std::cout << "Valeur saisie impossible. Elle doit valoir 0 et 1\n";
    }


}



void GameManagement::GodMode()
{
    
    for (std::shared_ptr<Joueur> j : Joueurs)
    {
        j->augmenterPointsVie(1);
    }

    

    int saisie;
    std::cout<< "Saisie 1 pour acheter une carte de la pioche du deck marché"<<std::endl;
    std::cout<< "Saisie 2 pour une carte du marché visible"<<std::endl;

    std::cin>>saisie;

    switch(saisie)
    {
        case 1: 
        {

            
            
            const std::shared_ptr<CarteJeu> carteAchetee=console->recupererCarteAcheteeGodMode();
            std::cout << "Réserve en 💰 : " << joueurActif->getReserveOr()<<'\n';

            if (carteAchetee == nullptr) 
            {
                std::cout << "Achat annulé, aucune carte trouvée.\n";
                return; // ou continue;
            }

            joueurActif->acheterCarteGodMode(carteAchetee);
            remplacerCarte(carteAchetee);

            break;
        }
        case 2:
        {

            int choix= console->recupererCarteAchetee();
            std::cout << "Ta réserve en or est de : " << joueurActif->getReserveOr()<<'\n';
            std::shared_ptr<CarteJeu> carteAchetee=cartesVisibles[choix];
            if (carteAchetee == nullptr) 
            {
                std::cout << "Achat annulé, aucune carte trouvée.\n";
                return; // ou continue;
            }

            joueurActif->acheterCarteGodMode(carteAchetee);
            remplacerCarte(carteAchetee);

            break;
        }
        default: //throw MontantInvalide("Erreur de saisie, les choix sont seulement 1 et 2");
            std::cout<<"Erreur de saisie les choix sont seulement 1 et 2\n";
    }
    
}






void GameManagement::ajouterCarteSacrifiee(const std::shared_ptr<CarteJeu> carte)
{
    zoneDeSacrifice.push_back(carte);
    std::cout << " La carte " << carte->getNom() << " rentre en zone de sacrifice \n" << std::endl;
} 


std::vector<std::shared_ptr<CarteJeu>>& GameManagement::getCartesVisibles()
{
    return cartesVisibles;
}
void GameManagement::remplacerCarte(const std::shared_ptr<CarteJeu> carte)
{
    auto pos=-1;
    for (size_t i=0; i<deckMarche.size(); i++)
    {
        if(cartesVisibles[i]!=carte)
        {

        }else{
            pos=i;
        }
        
    }
    if (pos >= 0) 
    {
        getCartesVisibles().erase(getCartesVisibles().begin() + pos);
    }

    getCartesVisibles().push_back(getMarche().front());
    getMarche().erase(getMarche().begin());
}

    

void GameManagement::phasePrincipale(Joueur& joueurActif)
{
    
    while(true)
    {
        
        //Si toutes les capacités alliées ont été jouées, on termine la phase
        if (!toutesCapacitesAllieesJouees(joueurActif))
        {
            std::cout << "Toutes les capacités alliées ont déjà été jouées. Fin de la phase principale.\n";
            break;
        }

        // Sinon, demande au joueur s'il veut arrêter
        if (console->ArreterPhasePrincipale())
        {
            std::cout << "Vous avez choisi d'arrêter votre phase principale.\n";
            break;
        }
        //On récupère le choix du joueur de jouer une carte de la main ou de la zone de jeu
        int ZJouM= console->recupererCarteJoueeZJouM();

        //0 : jouer une carte de la main
        if (ZJouM==0)
        {
            //affichage cartes main 
            afficherCartesJeu(joueurActif.getMain());
            std::cout<< "taille main : " << joueurActif.getMain().size();
            //recuperer carte jouee
            int indiceCarteJouee=console->recupererCarteJouee(joueurActif);
            std::shared_ptr<CarteJeu> carte=joueurActif.getMain()[indiceCarteJouee];

            //mettre en zone de jeu géré par jouer capacité primaire
            //activer capacité primaire
            capacityResolver->jouerCapacitePrimaire(joueurActif, indiceCarteJouee);
        
            //choix de jeu de capacité alliée
            auto [joue, zone] = console->recupererJouerCapAllie();
            
            //Si il veut jouer la capacité allié de la carte en plus
            //1: oui
            if(joue==1 )
            {
                //affichage cartes zone de jeu
                afficherCartesJeu(joueurActif.getZoneJeu());

                //capacite alliée pas déjà jouée
                bool jouable=false;

                //méthode d'activation de la capacité allié de la carte
                for (std::shared_ptr<CarteJeu> c: joueurActif.getZoneJeu())
                {
                    if(c->getFaction()==carte->getFaction())
                    {
                        jouable=true;
                    }

                }

                if(jouable)
                {
                    //méthode d'activation de capacité alliée
                    int indice=console->recupererJoueurAttaque();
                    carte->activerCapaciteAlliee(joueurActif, *getJoueursAdverses()[indice]);
                    capacityResolver-> capaciteAllieeTextuelle(joueurActif, carte);

                    if(carte->estSacrifiable())
                    {
                        ajouterCarteSacrifiee(carte);
                    
                    }
                }
            }
            else if(joue==0)
            {
                carte->setIsCapaciteAlliee(false);
            }
        }

        //1 : jouer capacité alliée d'une carte en zone de jeu
        else if (ZJouM==1 && !joueurActif.getZoneJeu().empty())
        {
            //affichage zone de jeu
            std::cout << "=================Zone de jeu===============\n";
            afficherCartesJeu(joueurActif.getZoneJeu());

            //choix de jeu de capacité alliée
            auto [joue, zone] = console->recupererJouerCapAllie();
            if (zone == static_cast<size_t>(-1) || joueurActif.getZoneJeu().empty()) {
                std::cout << "Aucune carte disponible pour jouer la capacité alliée.\n";
                continue;
            } 
            
            std::shared_ptr <CarteJeu> carte=joueurActif.getZoneJeu()[zone];
            
            //Si il veut jouer la capacité allié de la carte en plus
            if(joue==1 && !carte->getIsCapaciteAllieeActive())
            {

                std::shared_ptr<CarteJeu> carte=joueurActif.getZoneJeu()[zone];
                bool jouable=false;
                
                for (std::shared_ptr<CarteJeu> c: joueurActif.getZoneJeu())
                {
                    if(c->getFaction()==carte->getFaction())
                    {
                        jouable=true;
                    }

                }

                if(jouable)
                {
                    //méthode d'activation de capacité alliée
                    int indice=console->recupererJoueurAttaque();
                    carte->activerCapaciteAlliee(joueurActif, *getJoueursAdverses()[indice]);
                    capacityResolver-> capaciteAllieeTextuelle(joueurActif, carte);

                    if(carte->estSacrifiable() )
                    {
                        ajouterCarteSacrifiee(carte);
                    
                    }
                }
                else
                {
                    std::cout << "Tu ne peux pas jouer la capacité alliée de " << carte->getNom() << " car tu l'as déjà joué\n";
                }
            
                
            }
            else if(joue==0)
            {
                carte->setIsCapaciteAlliee(false);
            }
        }
        if (joueurActif.getMain().empty()) {
            auto [joue, zone] = console->recupererJouerCapAllie();

            if (joue == 0 || zone == static_cast<size_t>(-1)) {
                std::cout << "Aucune capacité alliée jouée.\n";
                continue;
            }

            std::shared_ptr<CarteJeu> carte = joueurActif.getZoneJeu()[zone];
            if (joue == 1 && !carte->getIsCapaciteAllieeActive()) {
                for (std::shared_ptr<CarteJeu> c : joueurActif.getZoneJeu()) {
                    if (c != carte && c->getFaction() == carte->getFaction() && !carte->getIsCapaciteAllieeActive()) {
                        c->setIsCapaciteAlliee(true);
                        int indice = console->recupererJoueurAttaque();
                        c->activerCapaciteAlliee(joueurActif, *getJoueursAdverses()[indice]);
                        capacityResolver->capaciteAllieeTextuelle(joueurActif, c);

                        if(carte->estSacrifiable() )
                        {
                            ajouterCarteSacrifiee(carte);
                    
                        }
                    }
                }
            }
        }


        else
        {
            std::cout<<"Vous n'avez pas de carte dans votre zone de jeu, donc rien à jouer ici\n";
        }

    }

    
}


   

void GameManagement::phaseDefausse(Joueur& j)
{
    j.setReserveOr(0);
    j.setCombat(0);

    for (std::shared_ptr<CarteJeu> c: j.getZoneJeu())
    {
        if(c->getType()!=TypeCarte::Champion && c->getPosition()==Position::assome)
        {
            c->setPosition(Position:: defaussee);
            j.getChampions().erase(std::remove(j.getChampions().begin(), j.getChampions().end(), c), j.getChampions().end()); 
            j.getZoneJeu().erase(std::remove(j.getZoneJeu().begin(), j.getZoneJeu().end(), c), j.getZoneJeu().end()); 
        }else{
            c->setPosition(Position::mobilisee);
        }

    }


    for (std::shared_ptr<CarteJeu> c: j.getMain())
    {
        c->setPosition(Position:: defaussee);
    }

    j.getMain().clear();
    

}




