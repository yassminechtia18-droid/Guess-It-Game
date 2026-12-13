#include "EcranPartie.h"
#include "Bouton.h"
#include "Jeu.h"
#include "Style.h"
namespace
{
Rectangle touche(int i)
{
    return {60.f + (i % 13) * 53, 460.f + (i / 13) * 57, 46, 46};
}
} // namespace
void EcranPartie::afficher()
{
    const Partie &p = jeu.obtenirPartie();
    Style::titre("02 / A VOUS DE JOUER", "Chaque lettre compte", jeu.obtenirJoueur().obtenirNom().c_str());
    Style::texteLigne(p.obtenirNiveau().nom() + "   /   " + std::to_string(p.essaisRestants()) + " erreurs restantes",
                      60, 195, 22, Style::accent);
    Style::texteLigne(Dictionnaire::nomCategorie(jeu.obtenirCategorie()), 60, 235, 19, Style::discret);
    Style::texteLigne(jeu.afficherProgression(), 60, 340, 18, Style::discret);
    std::string masque;
    for (char c : p.obtenirMot().afficherMotCache())
    {
        masque += c;
        masque += ' ';
    }
    Style::texteLigne(masque, 60, 280, 36);
    std::string utilisees = "Lettres utilisees : ";
    for (char c = 'A'; c <= 'Z'; ++c)
        if (p.lettreUtilisee(c))
        {
            utilisees += c;
            utilisees += ' ';
        }
    Style::texteLigne(utilisees, 60, 380, 18, Style::discret);
    for (int i = 0; i < 26; ++i)
        Bouton(touche(i), std::string(1, char('A' + i)), !p.lettreUtilisee(char('A' + i))).afficher();
    Style::panneau(810, 190, 330, 380);
    Style::pendu(p.obtenirNiveau().getNombreEssais() - p.essaisRestants(), p.obtenirNiveau().getNombreEssais(), 890,
                 240);
    DrawRectangleRounded({45,572,710,92},.12f,8,{255,246,249,240});
    Style::texteLigne("Mot complet : tapez puis Entree", 60, 580, 18, Style::discret);
    DrawRectangleRounded({60, 610, 390, 45}, .15f, 8, {255, 255, 255, 255});
    Style::texteLigne(jeu.saisieMot() + "|", 75, 620, 22);
    Bouton({470, 610, 260, 45}, "Indice (-1 essai)",
           p.peutDemanderIndice())
        .afficher();
    Style::texteLigne("Indices restants : " + std::to_string(p.indicesRestants()) + " / " +
                      std::to_string(p.obtenirNiveau().getNombreIndicesMax()), 470, 675, 20, Style::accent);
    Bouton({850, 620, 290, 52}, "Abandonner / menu").afficher();
}
void EcranPartie::traiterEvenements()
{
    Partie &p = jeu.obtenirPartie();
    jeu.saisirTexte(jeu.saisieMot(), 12, true);
    for (int i = 0; i < 26; ++i)
        if (Bouton(touche(i), "", !p.lettreUtilisee(char('A' + i))).traiterEvenements())
        {
            p.jouer(char('A' + i));
            jeu.finirSiNecessaire();
            return;
        }
    if (IsKeyPressed(KEY_ENTER))
    {
        p.jouer(jeu.saisieMot());
        jeu.saisieMot().clear();
        jeu.finirSiNecessaire();
        return;
    }
    if (Bouton({470, 610, 260, 45}, "", p.peutDemanderIndice()).traiterEvenements())
    {
        p.demanderIndice();
        jeu.finirSiNecessaire();
        return;
    }
    if (Bouton({850, 620, 290, 52}, "").traiterEvenements())
        jeu.afficherMenu();
}
