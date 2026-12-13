#include "EcranResultat.h"
#include "Bouton.h"
#include "Jeu.h"
#include "Style.h"
void EcranResultat::afficher()
{
    const Partie &p = jeu.obtenirPartie();
    Style::titre("03 / RESULTAT", p.verifierVictoire() ? "Bien joue !" : "Le mot vous a echappe",
                 p.verifierVictoire() ? "Vous avez trouve toutes les lettres." : "Une nouvelle tentative vous attend.");
    Style::panneau(60, 220, 1080, 330);
    Style::texteLigne("LE MOT SECRET", 100, 255, 18, Style::accent);
    Style::texteLigne(p.obtenirMot().solution(), 100, 305, 46);
    Style::texteLigne(std::to_string(p.calculerScore()) + " POINTS GAGNES", 100, 400, 32);
    Style::texteLigne(jeu.obtenirJoueur().afficherInfos(), 100, 470, 20, Style::discret);
    if(!jeu.notification().empty()){
        DrawRectangleRounded({40,557,1100,43},.15f,8,{255,246,249,245});
        Style::texteLigne(jeu.notification(), 60, 570, 18, Style::accent);
    }
    Style::texteLigne(jeu.afficherProgression(), 100, 510, 20, Style::accent);
    Bouton({60, 620, 300, 58}, "NEXT").afficher();
    Bouton({390, 620, 300, 58}, "Retour au menu", !jeu.promotionEnCours()).afficher();
}
void EcranResultat::traiterEvenements()
{
    if (Bouton({60, 620, 300, 58}, "").traiterEvenements())
        jeu.nouvellePartie();
    else if (jeu.promotionEnCours())
        jeu.actualiserProgression(GetFrameTime());
    else if (Bouton({390, 620, 300, 58}, "").traiterEvenements())
        jeu.afficherMenu();
}
