#include "EcranScores.h"
#include "Bouton.h"
#include "Jeu.h"
#include "Style.h"
void EcranScores::afficher()
{
    Style::titre("LE CLASSEMENT", "Les meilleurs joueurs",
                 "Le meilleur total de session atteint par chaque nom est conserve.");
    const Score &s = jeu.obtenirScores();
    if (!s.nombre())
        Style::texteLigne("Le classement est vide. Jouez votre premiere partie !", 60, 260);
    for (int i = 0; i < s.nombre() && i < 5; ++i)
    {
        Style::panneau(60, 210.f + i * 75, 1080, 60);
        Style::texteLigne("0" + std::to_string(i + 1), 90, 230 + i * 75, 24, Style::accent);
        Style::texteLigne(s.nom(i), 180, 230 + i * 75, 24);
        Style::texteLigne(std::to_string(s.points(i)) + " pts", 940, 230 + i * 75, 24);
    }
    Bouton({60, 620, 300, 58}, "Retour au menu").afficher();
}
void EcranScores::traiterEvenements()
{
    if (Bouton({60, 620, 300, 58}, "").traiterEvenements())
        jeu.afficherMenu();
}
