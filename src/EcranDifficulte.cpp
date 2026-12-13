#include "EcranDifficulte.h"
#include "Bouton.h"
#include "Jeu.h"
#include "Style.h"
void EcranDifficulte::afficher()
{
    Style::titre("VOTRE PARCOURS", "Progression des niveaux",
                 "Trois victoires consecutives debloquent la prochaine etape. Aucun choix manuel.");
    for (int i = 0; i < 3; ++i)
    {
        const Niveau n(i);
        const float x = 60.f + i * 370;
        Style::panneau(x, 230, 340, 300);
        Style::texteLigne(n.nom(), int(x + 25), 260, 30, Style::accent);
        Style::texteLigne(std::to_string(n.getLongueurMin()) + " lettres / " +
                          std::to_string(n.getNombreEssais()) + " essais", int(x + 25), 330, 24);
        Style::texteLigne(std::to_string(n.getNombreIndicesMax()) + " indice(s) maximum", int(x + 25), 380, 22);
        const int courant = jeu.obtenirNiveau().getDifficulte();
        const char *etat = i > courant ? "VERROUILLE" : i == courant ? "NIVEAU ACTUEL" : "VALIDE";
        Style::texteLigne(etat, int(x + 25), 460, 22, i > courant ? Style::discret : Style::accent);
    }
    Bouton({60, 620, 240, 52}, "Retour au menu").afficher();
}
void EcranDifficulte::traiterEvenements()
{
    if (Bouton({60, 620, 240, 52}, "").traiterEvenements())
        jeu.afficherMenu();
}
