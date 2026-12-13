#include "EcranRegles.h"
#include "Bouton.h"
#include "Jeu.h"
#include "Style.h"
void EcranRegles::afficher()
{
    Style::titre("COMMENT JOUER", "Les regles du jeu", "Votre parcours commence en FACILE avec 300 points.");
    Style::panneau(60, 185, 1080, 430);
    const char *lignes[] = {
        "PROGRESSION : 3 victoires de suite par niveau ; une defaite remet la serie a zero.",
        "FACILE > MOYEN > DIFFICILE : deblocage automatique, puis felicitations finales.",
        "NEXT lance la partie suivante. Promotion : NEXT ou demarrage automatique apres 3 secondes.",
        "SCORE : 300 au depart + gains de victoire. Une seule defaite ne retire aucun point.",
        "Chaque paire de defaites de suite retire 100 points (minimum zero). Victoire : serie effacee.",
        "Gain : 100 x niveau (1 a 3) + 20 x essais restants - 10 x indices utilises.",
        "INDICES : facile = 1 utilisation ; moyen = 2 ; difficile = 3, par partie.",
        "Chaque indice revele UNE case encore cachee et coute exactement 1 essai.",
        "Il faut au moins 2 essais restants. Les indices sont renouveles a chaque nouvelle partie.",
        "Facile : 4 lettres / 7 essais. Moyen : 7 / 8. Difficile : 10 / 10. Categories au choix.",
        "Cliquez une lettre : toutes ses occurrences apparaissent. Doublon : aucun cout.",
        "Mot complet : tapez puis Entree. Lettre ou mot incorrect : un essai perdu."
    };
    for (int i = 0; i < 12; ++i)
        Style::texteLigne(lignes[i], 85, 204 + i * 33, 19,
                          i == 0 || i == 3 || i == 6 ? Style::accent : Style::texte);
    Bouton({60, 640, 300, 52}, "Retour au menu").afficher();
}
void EcranRegles::traiterEvenements()
{
    if (Bouton({60, 640, 300, 52}, "").traiterEvenements())
        jeu.afficherMenu();
}
