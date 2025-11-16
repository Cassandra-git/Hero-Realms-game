#include "CapacityResolver.hpp"
#include "GameManagement.hpp"          // pour accéder à ses méthodes
#include "ConsoleInputManager.hpp"     // idem
#include "Joueur.hpp"                  // pour manipuler le joueur
#include "../gestionCartes/CarteJeu.hpp"  // pour manipuler les cartes

void CapacityResolver::gererReserves(Joueur& joueur)
{
    
    //Champions et gardes en zone de jeu déjà
    
        for (auto c : joueur.getChampions())
        {
            const std::vector<Effet> effets=c->getEffetsPrimaire();
            for (Effet e: effets)
            {

                switch(e.getType())
                {
                    
                    case TypeEffet::degats:
                        joueur.augmenterCombat(e.getValeur());

                    break;
                    case TypeEffet::or_:
                        
                        joueur.augmenterOr(e.getValeur());

                    break;
                    case TypeEffet::sante:
                        joueur.augmenterPointsVie(e.getValeur());
                    
                    break;
                    case TypeEffet::pioche:
                        joueur.piocher(1);
                    
                    break;
                    case TypeEffet::Autre:
                        
                    
                    break;


                }
            }
        }


        for (auto c : joueur.getGardes())
        {
            const std::vector<Effet> effets=c->getEffetsPrimaire();
            for (Effet e: effets)
            {

                switch(e.getType())
                {
                    
                    case TypeEffet::degats:
                        joueur.augmenterCombat(e.getValeur());

                    break;
                    case TypeEffet::or_:
                        
                        joueur.augmenterOr(e.getValeur());

                    break;
                    case TypeEffet::sante:
                        joueur.augmenterPointsVie(e.getValeur());
                    
                    break;
                    case TypeEffet::pioche:
                        joueur.piocher(1);
                    
                    break;
                    case TypeEffet::Autre:
                        
                    
                    break;


                }
            }
        }

    const std::vector<std::shared_ptr<CarteJeu>> mainJoueur=joueur.getMain();

    for (size_t i=0; i<mainJoueur.size(); i++)
    {
        mainJoueur[i]->setIsCapaciteAlliee(false);
        if(mainJoueur[i]->getNom()=="Fire Gem")
            {
                joueur.augmenterOr(2);
                joueur.augmenterCombat(3);
            }

    
        
        if (mainJoueur[i]->getType() == TypeCarte::Champion)
        {
            if (std::dynamic_pointer_cast<Champion>(mainJoueur[i])->getIsGarde())
            {
                game->getJoueurActif().getGardes().push_back(std::dynamic_pointer_cast<Champion>(mainJoueur[i]));
            }
            else 
            {
                game->getJoueurActif().getChampions().push_back(std::dynamic_pointer_cast<Champion>(mainJoueur[i]));
            }
        }

        const std::vector<Effet> effets=mainJoueur[i]->getEffetsPrimaire();
        for (Effet e: effets)
        {

        switch(e.getType())
        {
            
            case TypeEffet::degats:
                joueur.augmenterCombat(e.getValeur());

            break;
            case TypeEffet::or_:
                
                joueur.augmenterOr(e.getValeur());

            break;
            case TypeEffet::sante:
                joueur.augmenterPointsVie(e.getValeur());
            
            break;
            case TypeEffet::pioche:
                joueur.piocher(1);
            
            break;
            case TypeEffet::Autre:
                
            
            break;


        }
    }
    
    }

    
    joueur.afficherEtatJoueur();
}



void CapacityResolver:: capacitePrimaireTextuelle(Joueur& joueurActif, std::shared_ptr<CarteJeu>& c)
{
   std::string text=c->getTextePrimaire();
        if(text=="Draw a card.")
        {
            joueurActif.piocher(1);
            std::cout << "La capacité primaire de ta carte " << c->getNom()<< " a été jouéé\n";
        }
        else if(text=="+2 Degats for each champion you have in play.")
        {
            joueurActif.augmenterCombat(2);
            std::cout << "La capacité primaire de ta carte " << c->getNom()<< " a été jouéé\n";
        }
        else if(text=="+1 Degat for each other guard you have in play."
        ||text=="+1 Degat for each other champion you have in play.")
        {
            joueurActif.augmenterCombat(2);
            std::cout << "La capacité primaire de ta carte " << c->getNom()<< " a été jouéé\n";
        }
        else if(text=="+1 Sante for each champion you have in play.")
        {
            joueurActif.augmenterCombat(2);
            std::cout << "La capacité primaire de ta carte " << c->getNom()<< " a été jouéé\n";
        }
        else if(text=="Draw two cards.")
        {
            joueurActif.piocher(2);
            std::cout << "La capacité primaire de ta carte " << c->getNom()<< " a été jouéé\n";
        }
        else if(text=="Prepare a champion.")
        {
            c->setPosition(Position::activee);
            std::cout << "La capacité primaire de ta carte " << c->getNom()<< " a été jouéé\n";
        }
        else if(text=="Put the next action you acquire this turn on top of your deck.")
        {
            joueurActif.getDeck().insert(joueurActif.getDeck().begin(), c);
            std::cout << "La capacité primaire de ta carte " << c->getNom()<< " a été jouéé\n";
        }
        else if(text=="Stun target champion.")
        {
            if(c->getType()==TypeCarte::Champion)
            {
                c->setPosition(Position::assome);
                joueurActif.ajouterCarteDefausse(c);
            }
            else 
            {
                std::cout <<c->getNom() << " Impossible ! Ce n'est pas un champion \n";
            }
            std::cout << "La capacité primaire de ta carte " << c->getNom()<< " a été jouéé\n";
        }
        else if(text=="Put the next card you acquire this turn into your hand.")
        {
            
        }
        else if(text=="You may sacrifice a card in your hand or discard pile.")
        {

    
            int indice=console->choisirZoneSacrifice();
            if(indice==0)
            {
                int a= console->recupererCarteJouee(game->getJoueurActif());
                game->ajouterCarteSacrifiee(joueurActif.getMain()[a]);
                auto it = std::find(joueurActif.getMain().begin(),joueurActif.getMain().end(), joueurActif.getMain()[a]);
                if (it != joueurActif.getMain().end()) {
                    joueurActif.getMain().erase(it);
                } 
                std::cout << "La capacité primaire de ta carte " << c->getNom()<< " a été jouéé\n";
            }
            else if(indice==1)
            {
                int a= console->recupererCarteJouee(game->getJoueurActif());
                joueurActif.ajouterCarteDefausse(joueurActif.getMain()[a]);
                auto it = std::find(joueurActif.getMain().begin(),joueurActif.getMain().end(), joueurActif.getMain()[a]);
                if (it != joueurActif.getMain().end()) {
                    joueurActif.getMain().erase(it);
                } 
            }
            std::cout << "La capacité primaire de ta carte " << c->getNom()<< " a été jouéé\n";

        }
        else if(text=="Take a champion from your discard pile and put it on top of your deck.")
        {

                std::cout << "Choisis le champion de ta défausse.\n On te proposera une attaque mais ne le prends pas en compte";
                size_t indice=console->recupererChampionAttaque(joueurActif);
                
                joueurActif.getDeck().insert(joueurActif.getDeck().begin(),joueurActif.getDefausse()[indice]); 
                auto it = std::find(joueurActif.getDefausse().begin(), joueurActif.getDefausse().end(), joueurActif.getDefausse()[indice]);
                if (it != joueurActif.getDefausse().end()) 
                {
                    joueurActif.getDefausse().erase(it);
                }
                std::cout << "La capacité primaire de ta carte " << c->getNom()<< " a été jouéé\n";

            }
        else if(text=="Target opponent discards a card.")
        {
            size_t choix=console->recupererJoueurAttaque();
            std::cout << game->getJoueursAdverses()[choix] ;

            game->getJoueursAdverses()[choix]->ajouterCarteDefausse(game->getJoueursAdverses()[choix]->getMain()[0]);
            std::cout << "Désolé, " <<  game->getJoueursAdverses()[choix]->getNom() << "\n Tu as défaussé : " << game->getJoueursAdverses()[choix]->getMain()[0]->getNom() << std::endl;
            game->getJoueursAdverses()[choix]->getMain().erase( game->getJoueursAdverses()[choix]->getMain().begin());
            std::cout << "La capacité primaire de ta carte " << c->getNom()<< " a été jouéé\n";
        }
        else if(text=="You may draw a new card.")
        {
            joueurActif.piocher(1);
            std::cout << "La capacité primaire de ta carte " << c->getNom()<< " a été jouéé\n";
        }
        else if(text=="Draw a new card then discard a card.")
        {
            joueurActif.piocher(1);
            size_t indice=console->recupererCarteJouee(game->getJoueurActif());
            joueurActif.ajouterCarteDefausse(joueurActif.getMain()[indice]);
            std::cout << "La capacité primaire de ta carte " << c->getNom()<< " a été jouéé\n";
        }
        else if(text=="you may draw up to two cards, then discard that many cards.")
        {
            int choix=console->choisirCartesADraw();

            if (choix>0 && choix<3)
            for (int i=0; i<choix; i++)
            {
                joueurActif.piocher(choix);
                size_t indice=console->recupererCarteJouee(game->getJoueurActif());
                joueurActif.ajouterCarteDefausse(joueurActif.getMain()[indice]);
            } 
            std::cout << "La capacité primaire de ta carte " << c->getNom()<< " a été jouéé\n";
        }
        else if(text=="+1 Degat for each other {Wild} card you have in play.")
        {
            for (auto carte : joueurActif.getZoneJeu())
            {
                if(carte->getFaction()==Faction::Sauvage)
                {
                    joueurActif.augmenterCombat(1);
                }
            }
            std::cout << "La capacité primaire de ta carte " << c->getNom()<< " a été jouéé\n";
        }

    
    
    
}



void CapacityResolver:: capaciteAllieeTextuelle(Joueur& joueurActif, std::shared_ptr<CarteJeu>& c)
{
    

        std::string text=c->getTexteAlliee();
        //auto text=e.analyserCapaciteAlliee(e.getTexte());
    if(text=="Draw a card.")
    {
        joueurActif.piocher(1);
        std::cout << "La capacité alliée de ta carte " << c->getNom()<< " a été jouéé\n";
    }
    else if(text=="+2 degats for each champion you have in play.")
    {
        joueurActif.augmenterCombat(2);
        std::cout << "La capacité alliée de ta carte " << c->getNom()<< " a été jouéé\n";
    }
    else if(text=="+1 Degat for each other guard you have in play."
    ||text=="+1 Degat for each other champion you have in play.")
    {
        joueurActif.augmenterCombat(2);
        std::cout << "La capacité alliée de ta carte " << c->getNom()<< " a été jouéé\n";
    }
    else if(text=="+1 Sante for each champion you have in play.")
    {
        joueurActif.augmenterCombat(2);
        std::cout << "La capacité alliée de ta carte " << c->getNom()<< " a été jouéé\n"; 
    }
    else if(text=="Draw two cards.")
    {
        joueurActif.piocher(2);
        std::cout << "La capacité alliée de ta carte " << c->getNom()<< " a été jouéé\n"; 
    }
    else if(text=="Prepare a champion.")
    {
        c->setPosition(Position::activee);
        std::cout << "La capacité alliée de ta carte " << c->getNom()<< " a été jouéé\n"; 
    }
    else if(text=="Put the next action you acquire this turn on top of your deck.")
    {
        joueurActif.getDeck().insert(joueurActif.getDeck().begin(), c);
        std::cout << "La capacité alliée de ta carte " << c->getNom()<< " a été jouéé\n"; 

    }
    else if(text=="Stun target champion.")
    {
        if(c->getType()==TypeCarte::Champion)
        {
            c->setPosition(Position::assome);
            joueurActif.ajouterCarteDefausse(c);
        }
        else 
        {
            std::cout <<c->getNom() << " Impossible ! Ce n'est pas un champion \n";
        }
        std::cout << "La capacité alliée de ta carte " << c->getNom()<< " a été jouéé\n"; 
    }
    else if(text=="Put the next card you acquire this turn into your hand.")
    {
        
    }
    else if(text=="You may sacrifice a card in your hand or discard pile.")
    {

  
        int indice=console->choisirZoneSacrifice();
        if(indice==0)
        {
            int a= console->recupererCarteJouee(game->getJoueurActif());
            game->ajouterCarteSacrifiee(joueurActif.getMain()[a]);
            auto it = std::find(joueurActif.getMain().begin(),joueurActif.getMain().end(), joueurActif.getMain()[a]);
            if (it != joueurActif.getMain().end()) {
                joueurActif.getMain().erase(it);
            } 

        }
        else if(indice==1)
        {
            int a= console->recupererCarteJouee(game->getJoueurActif());
            joueurActif.ajouterCarteDefausse(joueurActif.getMain()[a]);
            auto it = std::find(joueurActif.getMain().begin(),joueurActif.getMain().end(), joueurActif.getMain()[a]);
            if (it != joueurActif.getMain().end()) {
                joueurActif.getMain().erase(it);
            } 
        }
        std::cout << "La capacité alliée de ta carte " << c->getNom()<< " a été jouéé\n"; 

    }
    else if(text=="Take a champion from your discard pile and put it on top of your deck.")
    {

            std::cout << "Choisis le champion de ta défausse.\n On te proposera une attaque mais ne le prends pas en compte";
            size_t indice=console->recupererChampionAttaque(joueurActif);
            
            joueurActif.getDeck().insert(joueurActif.getDeck().begin(),joueurActif.getDefausse()[indice]); 
            auto it = std::find(joueurActif.getDefausse().begin(), joueurActif.getDefausse().end(), joueurActif.getDefausse()[indice]);
            if (it != joueurActif.getDefausse().end()) 
            {
                joueurActif.getDefausse().erase(it);
            }
            std::cout << "La capacité alliée de ta carte " << c->getNom()<< " a été jouéé\n"; 

        }
    else if(text=="Target opponent discards a card.")
    {
        size_t choix=console->recupererJoueurAttaque();
        std::cout << game->getJoueursAdverses()[choix] ;

        game->getJoueursAdverses()[choix]->ajouterCarteDefausse(game->getJoueursAdverses()[choix]->getMain()[0]);
        std::cout << "Désolé, " <<  game->getJoueursAdverses()[choix]->getNom() << "\n Tu as défaussé : " << game->getJoueursAdverses()[choix]->getMain()[0]->getNom() << std::endl;
        game->getJoueursAdverses()[choix]->getMain().erase(game-> getJoueursAdverses()[choix]->getMain().begin());
        std::cout << "La capacité alliée de ta carte " << c->getNom()<< " a été jouéé\n"; 
    }
    else if(text=="You may draw a new card.")
    {
        joueurActif.piocher(1);
        std::cout << "La capacité alliée de ta carte " << c->getNom()<< " a été jouéé\n"; 

    }
    else if(text=="Draw a new card then discard a card.")
    {
        joueurActif.piocher(1);
        size_t indice=console->recupererCarteJouee(game->getJoueurActif());
        joueurActif.ajouterCarteDefausse(joueurActif.getMain()[indice]);
        std::cout << "La capacité alliée de ta carte " << c->getNom()<< " a été jouéé\n"; 
    }
    else if(text=="you may draw up to two cards, then discard that many cards.")
    {
        int choix=console->choisirCartesADraw();

        if (choix>0 && choix<3)
        for (int i=0; i<choix; i++)
        {
            joueurActif.piocher(choix);
            size_t indice=console->recupererCarteJouee(game->getJoueurActif());
            joueurActif.ajouterCarteDefausse(joueurActif.getMain()[indice]);
        } 
        std::cout << "La capacité alliée de ta carte " << c->getNom()<< " a été jouéé\n"; 
    }
    else if(text=="+1 Degat for each other {Wild} card you have in play.")
    {
        for (auto carte : joueurActif.getZoneJeu())
        {
            if(carte->getFaction()==Faction::Sauvage)
            {
                joueurActif.augmenterCombat(1);
            }
        }
        std::cout << "La capacité alliée de ta carte " << c->getNom()<< " a été jouéé\n"; 
    }


    
    
}


void CapacityResolver::jouerCapacitePrimaire(Joueur& joueurActif, int indiceCarteJouee)
{
     /*Application des capacités primaires*/


    std::shared_ptr<CarteJeu> carteJouee=joueurActif.getMain()[indiceCarteJouee];
    //on place la carte dans la zone de jeu
    joueurActif.JouerCarte(carteJouee);

    //Récupérer les effets de la carte en capacités primaires
    //points de vie non traités car ajoutés à la réserve dans gérer réserve
    std::vector<Effet> effetsCarte = carteJouee->getEffetsPrimaire();


            //mode d'attaque du joueur déjà récupéré dans la fonction
            game->traiterModeAttaque(joueurActif);
            capacitePrimaireTextuelle(joueurActif, carteJouee);


            //int indiceCarteAchetee=console->recupererCarteAchetee();
            //on achète et la fonction retire la carte des cartes visibles et en place une nouvelle
            //De même le défaussage est fait dans ces fonctions
            
          
                joueurActif.acheterCarteMarche(game->getGemmesDeFeu());
                
                //joueurActif.getMain().erase(joueurActif.getMain().begin()+indiceCarteAchetee);
                capacitePrimaireTextuelle(joueurActif, carteJouee);
            
            
                
            
            
            


}

    




