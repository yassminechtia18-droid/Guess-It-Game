#include "EcranReussite.h"
#include "Bouton.h"
#include "Jeu.h"
#include "Style.h"
void EcranReussite::afficher()
{
    Style::titre("PARCOURS TERMINE", "Felicitations !", "Trois victoires consecutives dans chacun des trois niveaux.");
    Style::panneau(60, 220, 1080, 330);
    Style::texteLigne("FACILE   /   MOYEN   /   DIFFICILE", 100, 260, 30, Style::accent);
    Style::texteLigne("Les trois etapes sont validees.", 100, 325, 28);
    Style::texteLigne(jeu.obtenirJoueur().afficherInfos(), 100, 400, 26);
    Style::texteLigne("Dernier mot : " + jeu.obtenirPartie().obtenirMot().solution(), 100, 465, 22);
    Style::texteLigne(jeu.notification(), 60, 570, 18, Style::accent);
    Bouton({60, 620, 300, 58}, "Nouveau parcours").afficher();
    Bouton({390, 620, 300, 58}, "Retour au menu").afficher();
}
void EcranReussite::traiterEvenements()
{
    if (Bouton({60, 620, 300, 58}, "").traiterEvenements())
    {
        jeu.commencerSession();
        jeu.changerEcran(Vue::Categories);
    }
    else if (Bouton({390, 620, 300, 58}, "").traiterEvenements())
        jeu.afficherMenu();
}
