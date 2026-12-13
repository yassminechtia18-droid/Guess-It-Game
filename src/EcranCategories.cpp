#include "EcranCategories.h"
#include "Bouton.h"
#include "Jeu.h"
#include "Style.h"
namespace
{
Rectangle carte(int i)
{
    return {60.f + (i % 4) * 275, 195.f + (i / 4) * 84, 255, 68};
}
} // namespace
void EcranCategories::afficher()
{
    Style::titre("VOTRE UNIVERS", "Choisissez un theme",
                 "20 collections de mots. Cliquez sur une carte pour commencer.");
    for (int i = 0; i < Dictionnaire::NOMBRE_CATEGORIES; ++i)
        Bouton(carte(i), Dictionnaire::nomCategorie(i)).afficher();
    Style::texteLigne(jeu.obtenirNiveau().nom() + " / " + std::to_string(jeu.obtenirNiveau().getLongueurMin()) +
                          " lettres",
                      810, 640, 19, Style::accent);
    Bouton({60, 640, 300, 52}, "Retour au menu").afficher();
}
void EcranCategories::traiterEvenements()
{
    for (int i = 0; i < Dictionnaire::NOMBRE_CATEGORIES; ++i)
        if (Bouton(carte(i), "").traiterEvenements())
        {
            jeu.choisirCategorie(i);
            jeu.nouvellePartie();
            return;
        }
    if (Bouton({60, 640, 300, 52}, "").traiterEvenements())
        jeu.afficherMenu();
}
