#include <iostream>
#include <iomanip>
#include <regex>
#include "gestionCartes/CarteJeu.hpp"
#include "gestionCartes/CarteLoader.hpp"
#include "gestionCartes/Champion.hpp"
#include "gestionCartes/Action.hpp"
#include "gestionCartes/Objet.hpp"
#include "gestionJeu/Joueur.hpp"
#include "gestionJeu/GameManagement.hpp"
#include "gestionJeu/ConsoleInputManager.hpp"
#include "gestionJeu/CapacityResolver.hpp"
// ─────────────────────────────────────────────
// 🔸 Fonction principale
// ─────────────────────────────────────────────
int main() {
    std::cout << "=== Chargement des cartes depuis le CSV... ===\n";

    Decks cartes = chargerCartesDepuisCSV("Cartes.csv");

    // std::cout << "\n=== RESUME DU CHARGEMENT ===\n";
    // std::cout << " Marche : " << cartes.marche.size() << " cartes\n";
    // std::cout << " Deck personnel : " << cartes.deckPersonnel.size() << " cartes\n";
    // std::cout << " Gemmes de feu : " << cartes.fireGems.size() << " cartes\n";

    // // Vérification de base
    // if (cartes.marche.empty() && cartes.deckPersonnel.empty()) {
    //     std::cerr << " Aucune carte n’a pu être chargee.\n";
    //     return 1;
    // }

    // // ─────────── Marché ───────────
    // std::cout << "\n === CARTES DU MARCHE ===\n";
    // for (const auto& c : cartes.marche) {
    //     c->afficherCarte();
    //     std::cout << "--------------------------------\n" << std::endl;

    // }

    // // ─────────── Deck personnel ───────────
    // std::cout << "\n === DECK PERSONNEL ===\n";
    // for (const auto& c : cartes.deckPersonnel) {
    //     c->afficherCarte();
    //     std::cout << "--------------------------------\n" << std::endl;

    // }

    // // ─────────── Gemmes de feu ───────────
    // std::cout << "\n === GEMMES DE FEU ===\n";
    // for (const auto& c : cartes.fireGems) {
    //     c->afficherCarte();
    //     std::cout << "--------------------------------\n" << std::endl;

    // }


    // std::cout << "\n Chargement et test des effets termines.\n";


    // std::vector<std::shared_ptr<CarteJeu>> cartesVisibles;
    // std::vector<std::shared_ptr<CarteJeu>> zoneDeSacrifice;
    // GameManagement game(cartes.marche, zoneDeSacrifice, cartesVisibles, cartes.fireGems  );

   
    // game.miseEnPlace(cartes.deckPersonnel);
    // game.gererReserves(*game.getJoueurs()[0]);
    // game.gererReserves(*game.getJoueurs()[1]);
    //game.getJoueursAdverses();
    //game.possedeChampion(game.getJoueurActif());
    //game.nbGardesPossedes(game.getJoueurActif());
    //game.recupererModeAttaque();
    //game.recupererCarteJouee();
    //game.recupererJoueurAttaque();
    // game.recupererCarteAcheteeGodMode();
    //game.traiterModeAttaque(game.getJoueurActif());
    //game.ajouterCarteSacrifiee(game.getJoueurActif().getMain()[0]);
    // game.acheterCarteMarche(game.getJoueurActif(), cartes.fireGems);
    //game.jouerCapacitePrimaire(game.getJoueurActif(), 0);
    //game.GodMode();
    //game.phasePrincipale(game.getJoueurActif());

    
        
std::vector<std::shared_ptr<CarteJeu>> cartesVisibles;
std::vector<std::shared_ptr<CarteJeu>> zoneDeSacrifice;
GameManagement game(cartes.marche, zoneDeSacrifice, cartesVisibles, cartes.fireGems);
ConsoleInputManager console(&game);
CapacityResolver capacityHandler(&game, &console);

game.initialiser(&console, &capacityHandler);

std::cout << "=============== Mise en place ===============" << std::endl;
game.miseEnPlace(cartes.deckPersonnel);

std::cout << "Saisissez 'G' pour activer le God Mode (tous les tours, à tout moment)\n";
size_t indiceJoueurActif = 0;

// ⚔️ Boucle principale du jeu
while (!game.verifierVictoire()) {

    std::cout << "=============== Gestion des réserves ===============" << std::endl;

    // ⚙️ On traite les réserves de tous les joueurs encore en vie
    for (auto &joueurPtr : game.getJoueurs()) {
        capacityHandler.gererReserves(*joueurPtr);
    }

    // Vérifie que le joueur actif existe encore après une éventuelle élimination
    bool joueurActifExiste = false;
    for (size_t i = 0; i < game.getJoueurs().size(); i++) {
        if (game.getJoueurs()[i]->getNom() == game.getJoueurActif().getNom()) {
            indiceJoueurActif = i;
            joueurActifExiste = true;
            break;
        }
    }

    // Si le joueur actif a été éliminé, on passe au suivant
    if (!joueurActifExiste) {
        indiceJoueurActif %= game.getJoueurs().size();
        game.setJoueurActif(game.getJoueurs()[indiceJoueurActif]);
    }

    std::cout << "=============== Fin de gestion des réserves ===============" << std::endl;

    if (!game.getJoueurActif().getPremierTour()) {
        game.getJoueurActif().piocher(5);
    }

    // 🧙 Vérifie si le joueur veut activer le God Mode
    console.verifierGodMode();

    std::cout << "=============== Début phase principale ===============" << std::endl;

    game.jouerTour();
    game.getJoueurActif().setPremierTour(false);

    // ⚠️ Vérifie à nouveau si la partie est finie après ce tour
    if (game.verifierVictoire()) break;

    // 🌀 Passer au joueur suivant de façon circulaire, en sécurité
    if (!game.getJoueurs().empty()) {
        indiceJoueurActif = (indiceJoueurActif + 1) % game.getJoueurs().size();
        game.setJoueurActif(game.getJoueurs()[indiceJoueurActif]);
    }
}

std::cout << "🎉 La partie est terminée !" << std::endl;

    return 0;

}
