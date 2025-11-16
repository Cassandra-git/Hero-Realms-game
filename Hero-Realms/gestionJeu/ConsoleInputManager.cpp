// #include "ConsoleInputManager.hpp"


#include "ConsoleInputManager.hpp"
#include "GameManagement.hpp"
#include "Joueur.hpp"
#include "../gestionCartes/Champion.hpp"
#include "../exceptions/MontantInvalide.cpp"

void ConsoleInputManager::recupererNomsJoueurs()
{
    int valeur;
    std::cout << "\n=== Veuillez entrer le nombre de joueurs de la partie ===\n" << std::endl;
    std::cin >> valeur;

    while(std::cin.fail() || valeur < 1 || valeur > 5)
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "\n=== Veuillez saisir un nombre de joueur entre 1 et 5 ===\n" << std::endl;
        std::cin >> valeur;
    }

    for (int i = 0; i < valeur; i++)
    {
        std::string nom;
        while (true)  // boucle jusqu'à ce que le nom soit unique
        {
            std::cout << "Entrez le nom du joueur " << (i + 1) << " : ";
            std::cin >> nom;

            // Vérifie si le nom existe déjà
            bool nomExistant = false;
            for (const auto& n : game->getNoms())
            {
                if (n == nom)
                {
                    nomExistant = true;
                    break;
                }
            }

            if (nomExistant)
            {
                std::cout << "Ce nom est déjà utilisé. Veuillez en choisir un autre.\n";
            }
            else
            {
                break;  // nom unique
            }
        }

        game->getNoms().push_back(nom);
        std::cout << "Joueur " << game->getNoms()[i] << " initialisé" << std::endl;
    }

    // Vérifie si la saisie a échoué (reste de la sécurité)
    if (std::cin.fail())
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "\n Entrée invalide.\n";
    }


}


int ConsoleInputManager::choisirCartesADraw()
{
    int nbCartes = 0;

    std::cout <<  ", combien de cartes veux-tu piocher (0 à 2) ? ";
    std::cin >> nbCartes;

    while (std::cin.fail() || nbCartes < 0 || nbCartes > 2)
    {
        std::cin.clear(); // reset l'état d'erreur
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // vide le buffer
        std::cout << "Entrée invalide. Choisis un nombre entre 0 et 2 : ";
        std::cin >> nbCartes;
    }

    return nbCartes;
}




int ConsoleInputManager::recupererChampionAttaque(Joueur& j) 
{
    const auto& champions = j.getChampions();

    if (champions.empty()) {
        std::cout << "Ce joueur n'a aucun champion à attaquer !" << std::endl;
        return -1; // aucun champion
    }

    std::cout << "\n Choisissez le champion à attaquer \n";
    std::cout << "⚠️ Rappel : vous devez d'abord éliminer les gardes avant d'attaquer les autres champions.\n\n";

    
    for (size_t i = 0; i < champions.size(); ++i) {
        if (champions[i])
        std::cout << "Entrez " << i << " pour attaquer : "
                  << champions[i]->getNom()<< "à "<<champions[i]-> getCout() << " or";

        
        if (champions[i]->getType() == TypeCarte::Champion) {
            std::cout << " 🛡️ (Garde)";
        }

        std::cout << std::endl;
    }


    int valeur;
    std::cout << "\nVotre choix : ";
    std::cin >> valeur;


    while (std::cin.fail() || valeur < 0 || valeur >= static_cast<int>(champions.size())) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << " Entrée invalide. Veuillez saisir un nombre entre 0 et "
                  << (champions.size() - 1) << " : ";
        std::cin >> valeur;
    }

    std::cout << "Vous avez choisi d'attaquer : "
              << champions[valeur]->getNom() << std::endl;

    return valeur;
}


int ConsoleInputManager::recupererGardeAttaque(Joueur& j) 
{
    const auto& gardes = j.getGardes();


    if (gardes.empty()) {
        std::cout << "Ce joueur n'a aucun garde à attaquer !" << std::endl;
        return 0; // Aucun garde à cibler
    }

    std::cout << "\n 🛡️  Choisissez le garde à attaquer \n";
    std::cout << " Vous devez éliminer tous les gardes avant d'attaquer les autres champions.\n";


    for (size_t i = 0; i < gardes.size(); ++i) {
        std::cout << "Entrez " << i << " pour attaquer le garde : "
                  << gardes[i]->getNom()
                  << " (PV : " << gardes[i]->getDefense() << ")" 
                  << std::endl;
    }

    
    int valeur;
    std::cout << "\nVotre choix : ";
    std::cin >> valeur;

    while (std::cin.fail() || valeur < 0 || valeur >= static_cast<int>(gardes.size())) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Entrée invalide. Veuillez saisir un nombre entre 0 et "
                  << (gardes.size() - 1) << " : ";
        std::cin >> valeur;
    }

    std::cout << " Vous avez choisi d'attaquer le garde : "
              << gardes[valeur]->getNom() << std::endl;

    return valeur;
}



int ConsoleInputManager::recupererJoueurAttaque() 
{
    int valeur;
    const auto& joueurs = game->getJoueurs();
    const size_t nbJoueurs = joueurs.size();

    if (nbJoueurs < 2) {
        std::cerr << "Erreur : il faut au moins 2 joueurs pour attaquer.\n";
        return -1;
    }

    // Trouver l'indice du joueur actif
    size_t indiceActif = 0;
    for (size_t i = 0; i < nbJoueurs; ++i)
    {
        if (joueurs[i]->getNom() == game->getJoueurActif().getNom()) {
            indiceActif = i;
            break;
        }
    }

    while (true) {
        std::cout << "\n=== Choisissez le joueur que vous souhaitez attaquer ===\n";
        std::cout << "Le joueur actif est : " << game->getJoueurActif().getNom() << "\n";

        // Afficher les joueurs disponibles (rotation circulaire)
        for (size_t k = 1; k < nbJoueurs; ++k) {
            size_t i = (indiceActif + k) % nbJoueurs;
            std::cout << "Entrez " << i 
                      << " pour attaquer " << joueurs[i]->getNom() << "\n";
        }

        std::cout << "Votre choix : ";
        std::cin >> valeur;

        // Vérification de l'entrée
        if (std::cin.fail() || valeur < 0 || valeur >= static_cast<int>(nbJoueurs)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "❌ Entrée invalide. Réessayez.\n";
            continue;
        }

        // Empêche d’attaquer soi-même
        if (static_cast<size_t>(valeur) == indiceActif) {
            std::cout << "⚠️ Vous ne pouvez pas vous attaquer vous-même !\n";
            continue;
        }

        break; // saisie valide
    }

    return valeur;
}

int ConsoleInputManager::recupererCarteJouee(Joueur& j)
{
    size_t valeur;


    std::cout << "\n=== Choisissez la carte de votre main que vous souhaitez jouer ===\n";

    while(true)
    {
        for (size_t i =0; i<j.getMain().size(); i++)
        {

            std::cout << "Entrez " << i << " pour la carte " << i+1 <<"\n";


        }

            std::cout << "Votre choix : ";
            
            std::cin >> valeur;

            // Vérifie que l'entrée est correcte
            if (std::cin.fail() || (!(static_cast<int>(valeur)>= 0 &&  valeur  <= j.getMain().size()))) {
                std::cin.clear(); 
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); 
                std::cout << "\n Entrée invalide. Veuillez saisir un chiffre entre 1 et 5 compris.\n";
            } else {
                break ;
            }
    
    }
    return valeur;
}



int ConsoleInputManager::recupererCarteJoueeZJouM() 
{
    const std::vector<std::shared_ptr<CarteJeu>>& mainJoueur= game->getJoueurActif().getMain();
    if (mainJoueur.empty()) {
        std::cout << "\n⚠️ Vous n'avez aucune carte en main.\n";
        return -1;
    }

    int valeur;

    while (true) {
        std::cout << "\n=== Vous voulez jouer une carte de la zone de jeu ou de votre main ? ===\n";

        // Affiche dynamiquement les cartes disponibles
        std::cout << "Entrez 0 pour une carte de la main (activer capacité primaire avec ou non capacité alliée -> choix futur) \n";
        std::cout << "Entrez 1 pour une carte de la zone de jeu (activer capacité alliée) \n";

        std::cout << "Votre choix : ";
        std::cin >> valeur;

        // Vérifie la validité de l'entrée
        if (std::cin.fail() || (valeur != 0 && valeur != 1)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "\n Entrée invalide. Veuillez saisir un chiffre entre 0 et " 
                      << (mainJoueur.size() - 1) << ".\n";
        } else {
            break;
        }
    }

    return valeur;
}


const std::shared_ptr<CarteJeu> ConsoleInputManager::recupererCarteAcheteeGodMode()  {
    std::string saisie;

    while (true) {
        std::cout << "==================Cartes de la pioche du marché====================\n";
        game->afficherCartesJeu(game->getMarche());

        
        std::cout << "==================Cartes visibles du marché====================\n";
        game->afficherCartesJeu(game->getCartesVisibles());
        std::cout<< "=================================================\n";

        std::cout << "🧙 Quelle carte veux-tu acheter ? La pioche du deck marché t'est autorisée.\n" << std::endl;
        std::cout << "Entrez une partie du nom de la carte : ";
        std::cin >> saisie;

        std::vector<int> indicesTrouves;
        for (size_t i = 0; i < game->getMarche().size(); i++) {
            if (game->getMarche()[i]->getNom().find(saisie) != std::string::npos) {
                indicesTrouves.push_back(i);
                std::cout << indicesTrouves.size() << ". "
                          << game->getMarche()[i]->getNom()
                          << " (" << game->getMarche()[i]->getCout() << " or)" << std::endl;
            }
        }

        if (indicesTrouves.empty()) {
            std::cout << "Aucune carte trouvée.\n" << std::endl;
            return nullptr; 
        }

        int choix;
        std::cout << "Choisis le numéro : ";
        std::cin >> choix;

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "\nEntrée invalide. Veuillez saisir un numéro valide.\n";
            continue; 
        }

        if (choix > 0 && choix <= static_cast<int>(indicesTrouves.size())) {
            std::shared_ptr<CarteJeu> carteChoisie = game->getMarche()[indicesTrouves[choix - 1]];
            std::cout << "Tu as acheté " << carteChoisie->getNom() << " !\n" << std::endl;
            return carteChoisie; 
        } else {
            std::cout << "\nNuméro invalide. Veuillez réessayer.\n";
        }
    }
}

bool ConsoleInputManager::ArreterPhasePrincipale() 
{
    int saisie;

    while (true) {
        std::cout << "\nVoulez-vous arrêter votre phase principale ?\n";
        std::cout << "1 : Oui, je termine ma phase principale\n";
        std::cout << "0 : Non, je continue à jouer\n";
        std::cout << "Votre choix : ";
        std::cin >> saisie;

        if (std::cin.fail() || (saisie != 0 && saisie != 1)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Entrée invalide, veuillez saisir 0 ou 1.\n";
        } else {
            break;
        }
    }

    return saisie == 1;
}

int ConsoleInputManager::choisirZoneSacrifice() {
    int choix = 0;

    while (true) {
        std::cout << "Souhaitez-vous sacrifier une carte de :\n";
        std::cout << "1. Votre main\n";
        std::cout << "2. Votre defausse\n";
        std::cout << ">> Entrez votre choix (1 ou 2) : ";

        std::cin >> choix;

        // Vérification d’entrée valide
        if (std::cin.fail() || (choix != 1 && choix != 2)) {
            std::cin.clear(); // réinitialiser cin
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // ignorer les mauvaises entrées
            std::cout << "\nEntrée invalide. Veuillez entrer 1 ou 2.\n\n";
        } else {
            break; // sortie de la boucle si la valeur est valide
        }
    }

    return choix;
}


int ConsoleInputManager::recupererCarteAchetee()
{   
    int valeur;

    while (true) {
        
        
        std::cout << "\n=== Choisissez la carte du Marché que vous souhaitez acheter ===\n";
        std::cout << "➡️  0 pour acheter un gemme de feu \n";
        std::cout << "➡️  1 pour la 1ère carte \n";
        std::cout << "➡️  2 pour la 2ème carte\n";
        std::cout << "➡️  3 pour la 3ème carte\n";
        std::cout << "➡️  4 pour la 4ème carte\n";
        std::cout << "➡️  5 pour la 5ème carte\n";
        std::cout << "➡️  6 pour ne rien acheter\n";
        std::cout << "Votre choix : ";
        
        std::cin >> valeur;

        // Vérifie que l'entrée est correcte
        if (std::cin.fail() || (!(valeur >= 0 && valeur <= 6))) {
            std::cin.clear(); 
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); 
            std::cout << "\n Entrée invalide. Veuillez saisir un chiffre entre 0 et 6 compris.\n";
        } else {
            break; 
        }
    }

    return valeur;
}

int ConsoleInputManager::recupererModeAttaque()
{
    int valeur;

    while (true) {
        std::cout << "\n=== Choisissez votre mode d'attaque ===\n";
        std::cout << "⚠️  Attention, si tu attaques un champion ou le joueur, s'il possède des gardes ces attaques ne seront pas effectives\n";
        std::cout << "➡️  0 pour attaquer le joueur en face\n";
        std::cout << "➡️  1 pour attaquer le champion du joueur en face\n";
        std::cout << "➡️  2 pour attaquer le garde en face (s'il y en a un)\n";
        std::cout << "➡️  3 pour ne pas attaquer\n";
        std::cout << "Votre choix : ";
        
        std::cin >> valeur;

        // Vérifie que l'entrée est correcte
        if (std::cin.fail() || (valeur != 0 && valeur != 1 && valeur !=2 && valeur !=3)) {
            std::cin.clear(); 
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); 
            std::cout << "\n Entrée invalide. Veuillez saisir 0 ou 1.\n";
        } else {
            break; 
        }
    }

    return valeur;
}


std::tuple<int, size_t> ConsoleInputManager::recupererJouerCapAllie() 
{
    int joue = -1;       // 0 = non, 1 = oui
    int indexCarte = -1; // index temporaire saisi par le joueur

    //  demander s’il veut jouer une capacité alliée
    while (true) {
        std::cout << "\n=== Voulez-vous jouer la capacité alliée d'une carte ? ===\n";
        std::cout << "➡️  0 pour NON\n";
        std::cout << "➡️  1 pour OUI\n";
        std::cout << "Votre choix : ";
        std::cin >> joue;

        if (std::cin.fail() || (joue != 0 && joue != 1)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "\nEntrée invalide. Veuillez saisir 0 ou 1.\n";
        } else {
            break;
        }
    }

    // Si le joueur ne veut pas jouer de capacité alliée
    if (joue == 0) {
        std::cout << "\nVous avez choisi de ne pas jouer de capacité alliée.\n";
        return {0, static_cast<size_t>(-1)};
    }

    // choix de la carte dans la zone de jeu 
    size_t maxCartes = game->getJoueurActif().getZoneJeu().size();
    if (maxCartes == 0) {
        std::cout << "\n⚠️ Vous n'avez aucune carte dans la zone de jeu.\n";
        // throw MontantInvalide("Impossible ! Pas de carte dans la zone de jeu ");
        return {1, static_cast<size_t>(-1)};
    }

    while (true) {
        std::cout << "\nChoisissez la carte dans votre zone de jeu (1 à " << maxCartes << ") : ";
        std::cin >> indexCarte;

        if (std::cin.fail() || indexCarte < 1 || static_cast<size_t>(indexCarte) > maxCartes) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "\nEntrée invalide. Veuillez entrer un nombre entre 1 et "
                      << maxCartes << ".\n";
        } else {
            break;
        }
    }

    // Retourne (capacité jouée, index de carte choisi [base 0])
    return {1, static_cast<size_t>(indexCarte - 1)};
}


void ConsoleInputManager::verifierGodMode()
{


    std::cout << game->getJoueurActif().getNom()<< " Tu ne veux pas activer le god mode : ➡️  entrez autre chose que g ou G\n";
    std::cout << game->getJoueurActif().getNom()<< " ➡️  activez le god mode avec g OU G\n";
    char touche;
    std::cin >> touche;
    if(touche == 'G' || touche == 'g')
    {
        std::cout << game->getJoueurActif().getNom()<< " a activé le God Mode";
        godModeActive = true;
        game->GodMode();
    }
    else 
    {
        //std::cout << " aucun god mode activé\n"; 
        return; 
    }
}