#include "Joueur.hpp"
#include "../gestionCartes/CarteJeu.hpp"  // inclusion complète pour shared_ptr
#include "../exceptions/MontantInvalide.cpp"
#include "GameManagement.hpp"
#include "ConsoleInputManager.hpp"
#include "../gestionCartes/Champion.hpp"



/*Constructeur*/
Joueur::Joueur(std::string n,int ptnV,int rOr,int rCombat,std::vector<std::shared_ptr<CarteJeu>> def,std::vector<std::shared_ptr<CarteJeu>> mainCartes, 
    std::vector<std::shared_ptr<CarteJeu>>& d, GameManagement* g, ConsoleInputManager* c):
nom(n),pointDeVie(ptnV),reserveOr(rOr),reserveCombat(rCombat),defausse(def),mainCartes(mainCartes),deck(d), game(g),console(c), premierTour(true) 
{
    if (!console) {
    std::cerr << "[ERREUR] console est NULL dans Joueur::Joueur pour " << nom << "\n";
}
if (!game) {
    std::cerr << "[ERREUR] game est NULL dans Joueur::Joueur pour " << nom << "\n";
}

};





/*Getters*/
std::vector<std::shared_ptr<CarteJeu>>& Joueur::getMain()
{
    return mainCartes;
}
std::vector<std::shared_ptr<CarteJeu>>& Joueur::getDeck()
{
    return deck;
}

int Joueur::getPointDeVie()const
{
    return pointDeVie;
}

int Joueur::getCombat()const
{
    return reserveCombat;
}

std::string Joueur::getNom()const
{
    return nom;
}

int Joueur::getId()const
{
    return id;
}

int Joueur::getReserveOr()const
{
    return reserveOr;
}



std::vector<std::shared_ptr<CarteJeu>>& Joueur::getDefausse()
{
    return defausse;
}


std::vector<std::shared_ptr<CarteJeu>>& Joueur::getZoneJeu(){return zoneJeu;}
std::vector<std::shared_ptr<Champion>>& Joueur::getGardes(){return gardes;}
std::vector<std::shared_ptr<Champion>>& Joueur::getChampions(){return champions;}
bool Joueur::getPremierTour() 
{
    return premierTour;
}
bool Joueur::possedeChampion()
{
    
    bool boolean=false;

    for (std::shared_ptr<CarteJeu> c: zoneJeu)
    {
        if(c->getType()==TypeCarte::Champion)
        {
            boolean=true;
            if(std::dynamic_pointer_cast<Champion>(c)->getDefense()>=0)
            {
                gardes.push_back(std::dynamic_pointer_cast<Champion>(c));
            }
            else
            {
                champions.push_back(std::dynamic_pointer_cast<Champion>(c));
            }

        }

    }
    
    return boolean;
}


/*Affichages*/
void Joueur::afficherCartes(const std::vector<std::shared_ptr<CarteJeu>>& cartes) const
{
    for (std::shared_ptr<CarteJeu> c: cartes)
    {
        c->afficherCarte();
    }
}

 void Joueur::afficherEtatJoueur()const
 {
    std::cout << "Joueur " << nom << " avec " <<
    pointDeVie << " points de santé,  " << reserveOr << " or et " 
    << reserveCombat <<" points d'attaque" <<'\n'<< std::endl;
 }
/*Setters*/

void Joueur::setPointDeVie(int valeur)
{
    pointDeVie=valeur;
}

void Joueur::setReserveOr(int valeur)
{
    reserveOr=valeur;
}

void Joueur::setCombat(int valeur)
{
    reserveCombat=valeur;
}

void Joueur::setDeck(const std::vector<std::shared_ptr<CarteJeu>>& cartes)
{
    this->deck=cartes;
}

void Joueur::setPremierTour(bool valeur)
{
    premierTour=valeur;
}

/*Autres fonctions membres*/
void Joueur::piocher(int nbCartes)
{

    if (deck.empty()) {
        std::cout << "Le deck est vide, On va mélanger la défausse et piocher dedans.\n";
        melanger(getDefausse());
        getDefausse().clear();
        setDeck(getDefausse());
    }

    for (int i = 0; i < nbCartes && !deck.empty(); i++)
    {
        getMain().push_back(getDeck().front());
        getDeck().erase(getDeck().begin());
    }
    std::cout << nom << " a pioché " << nbCartes << " cartes dans son deck personnel" <<'\n'<< std::endl;
    
}
void  Joueur::ajouterCarteDefausse(const std::shared_ptr<CarteJeu> c)
{
    defausse.push_back(c);
    std::cout<< "+ : " << c->getNom()<<" à la défausse\n" << std::endl;
}

void  Joueur::ajouterCarteMain(const std::shared_ptr<CarteJeu> c)
{
    mainCartes.push_back(c);
    std::cout<< "+ : " << c->getNom() <<" dans la main\n"<< std::endl;
}

void  Joueur::acheterCarte(const std::shared_ptr<CarteJeu> c)
{

    if (reserveOr>=c->getCout())
    {
        ajouterCarteDefausse(c);
        std::cout<< "Achat : " << c->getNom() <<'\n'<< std::endl;
        reserveOr-=c->getCout();

        
    }
    else
    {
        //throw new MontantInvalide("La saisie est mauvaise, la carte est trop chère par rapport à ta possession en or");
        std::cout<<"Pas assez d'or pour cet achat !\n";
    }
}

void  Joueur::acheterCarteGodMode(const std::shared_ptr<CarteJeu> c)
{

    if (reserveOr>=c->getCout())
    {
        ajouterCarteMain(c);
        std::cout<< "Achat : " << c->getNom() << " et celle-ci va directement dans votre main"<<'\n'<< std::endl;
        reserveOr-=c->getCout();

            if(c->getType()==TypeCarte::Champion && std::dynamic_pointer_cast<Champion>(c)->getDefense()==0 )
            {
                champions.push_back(std::dynamic_pointer_cast<Champion>(c));
            
            }
            else if (c->getType()==TypeCarte::Champion && std::dynamic_pointer_cast<Champion>(c)->getDefense()>0)
            {
                gardes.push_back(std::dynamic_pointer_cast<Champion>(c));

            }
    }
    else
    {
        std::cout<<"La saisie est mauvaise, la carte est trop chère\n";
    }    
}

void Joueur::JouerCarte(const std::shared_ptr<CarteJeu> c)
{

    zoneJeu.push_back(c);
    for(size_t i=0; i< mainCartes.size(); i++)
    {
        if(mainCartes[i]!=c)
        {

        }
        else{
            mainCartes.erase(mainCartes.begin()+i);

        }

    }
}

bool  Joueur::finDeTour()
{
    return reserveOr==0;
}

void Joueur::acheterCarteMarche(std::vector<std::shared_ptr<CarteJeu>>& fireGems)
{
    std::cout << "C'est à " << nom << " de jouer\n";

    if (!console || !game) {
        std::cerr << "[ERREUR] console ou game est null\n";
        return;
    }

    std::cout << "==================Cartes visibles du marché====================\n";
    game->afficherCartesJeu(game->getCartesVisibles());
    std::cout << "======================================\n";

    std::cout << "Réserve en or : " << reserveOr << "\n";

    auto cartesDisponibles = game->getCartesVisibles();


    if (reserveOr > 0) {
        int choix = console->recupererCarteAchetee();

        if (choix == 0) {
            if (!fireGems.empty() && reserveOr>=2) {
                auto carteAchetee = fireGems.front();
                std:: cout << "Achat : Gemme de feu\n";
                game->ajouterCarteSacrifiee(carteAchetee);
            } else {
                std::cout << "Aucune gemme disponible.\n";
            }
        }
        else if (choix >= 1 && choix <= 5) {
            int index = choix - 1;
            auto& carteAchetee = cartesDisponibles[index]; // ✅ on utilise la copie locale
            acheterCarte(carteAchetee);
            game->remplacerCarte(carteAchetee);
        
            if(carteAchetee->getType()==TypeCarte::Champion && std::dynamic_pointer_cast<Champion>(carteAchetee)->getDefense()==0 )
            {
                champions.push_back(std::dynamic_pointer_cast<Champion>(carteAchetee));
            }
            else if (carteAchetee->getType()==TypeCarte::Champion && std::dynamic_pointer_cast<Champion>(carteAchetee)->getDefense()>0)
            {
                gardes.push_back(std::dynamic_pointer_cast<Champion>(carteAchetee));
            }
        }
        else if (choix == 6) {
            std::cout << "Vous n'avez rien acheté\n";
        }
        else {
            std::cout << "Montant invalide\n";
        }
    }
}


void  Joueur::melanger( std::vector<std::shared_ptr<CarteJeu>>& defausse)
{
    // Graine pour le générateur aléatoire (basée sur l'heure)
    std::default_random_engine engine(static_cast<unsigned>(std::time(nullptr)));
    std::shuffle(defausse.begin(), defausse.end(), engine);
    std::cout<<nom <<" a mélangé ses cartes "  <<'\n'<< std::endl;
}

void Joueur::augmenterOr(int montant)
{
    reserveOr+=montant;
    std::cout<< "+ " << montant << " 💰 en or" <<'\n'<< std::endl;
}

void Joueur::augmenterPointsVie(int valeur)
{
    pointDeVie+=valeur;
    std::cout<< "+ ❤️ " << valeur << " en santé" <<'\n'<< std::endl;
}

void Joueur::augmenterCombat(int valeur)
{
    reserveCombat+=valeur;
    std::cout<< "+  💥 " << valeur << " en dégâts" <<'\n'<< std::endl;
}

void Joueur::diminuerPointsVie(int valeur)
{
    this->pointDeVie=pointDeVie-valeur;
}

void Joueur::diminuerCombat(int valeur)
{
    this->reserveCombat=reserveCombat-valeur;
}

void Joueur::diminuerOr(int valeur)
{
    this-> reserveOr=reserveOr-valeur;
}






// Redéfinition de l'opérateur ==
bool Joueur:: operator!=(const Joueur& other) const 
{
    return this->getNom() != other.getNom();
}