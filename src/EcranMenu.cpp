#include "EcranMenu.h"
#include "Bouton.h"
#include "Jeu.h"
#include "Style.h"
namespace
{
const char *labels[] = {"Nouvelle partie", "Progression des niveaux", "Meilleurs scores", "Regles du jeu", "Quitter"};
Rectangle zone(int i)
{
    return {60.f, 240.f + i * 78, 410, 58};
}
} // namespace
void EcranMenu::afficher()
{
    Style::titre("LE JEU DES LETTRES", "HANGWOMEN INTELLIGENT", "Un mot secret. Vos lettres. A vous de jouer.");
    for (int i = 0; i < 5; ++i)
    {
        Bouton(zone(i), labels[i]).afficher();
    }
    Style::panneau(520, 200, 620, 460);
    Style::texteLigne("VOTRE PROFIL", 560, 240, 18, Style::accent);
    Style::texteLigne("Tapez votre prenom (18 caracteres max.)", 560, 280, 20, Style::discret);
    DrawRectangleRounded({560, 320, 540, 64}, .15f, 8, {255, 255, 255, 255});
    Style::texteLigne(jeu.saisieNom() + ((static_cast<int>(GetTime() * 2) % 2) ? "|" : ""), 580, 340, 26);
    Style::texteLigne("NIVEAU  /  " + jeu.obtenirNiveau().nom(), 560, 440, 22, Style::accent);
    Style::texteLigne(std::to_string(jeu.obtenirNiveau().getNombreEssais()) + " erreurs autorisees", 560, 480, 24);
    Style::texteLigne(jeu.afficherProgression(), 560, 525, 20, Style::discret);
    Bouton({560, 580, 540, 54}, "Nouveau parcours (300 points)").afficher();
}
void EcranMenu::traiterEvenements()
{
    jeu.saisirTexte(jeu.saisieNom(), 18);
    if (Bouton({560, 580, 540, 54}, "").traiterEvenements())
    {
        jeu.commencerSession();
        jeu.changerEcran(Vue::Categories);
        return;
    }
    for (int i = 0; i < 5; ++i)
        if (Bouton(zone(i), labels[i]).traiterEvenements())
        {
            switch (i)
            {
            case 0:
                jeu.preparerNouvellePartie();
                break;
            case 1:
                jeu.changerEcran(Vue::Difficulte);
                break;
            case 2:
                jeu.afficherMeilleursScores();
                break;
            case 3:
                jeu.afficherRegles();
                break;
            case 4:
                jeu.quitterJeu();
                break;
            }
            return;
        }
}
