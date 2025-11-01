#ifndef EFFET_HPP
#define EFFET_HPP
#include "../gestionJeu/Joueur.hpp"
#include<iostream>
#include<string>
#include"../enumerations/TypeEffet.hpp"


class Effet {
private:
    TypeEffet type;
    int valeur;
    std::string texte;

public:

    //Constructeur
    Effet(TypeEffet t, int v, std::string txt = "")
        : type(t), valeur(v), texte(std::move(txt)) {}

    //Getteurs    
    TypeEffet getType() const { return type; }
    int getValeur() const { return valeur; }
    std::string getTexte() const {return texte;}

    void afficher() const {
        std::cout << "Effet : ";
        switch (type) {
            case TypeEffet::degats: std::cout << "+" << valeur << "degats"; break;
            case TypeEffet::or_: std::cout << "+" << valeur << "or"; break;
            case TypeEffet::sante: std::cout << "+" << valeur << "sante"; break;
            default: std::cout << "Autre"; break;
        }
        if (valeur != 0)
            std::cout << " : " << valeur;
        if (!texte.empty())
            std::cout << " [" << texte << "]";
        std::cout << std::endl;
    }

    void appliquer(Joueur& joueur, Joueur& adversaire) const;

 
};

#endif