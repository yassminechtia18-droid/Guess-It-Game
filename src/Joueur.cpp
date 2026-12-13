#include "Joueur.h"
#include <algorithm>
Joueur::Joueur(const std::string &n)
{
    saisirNom(n);
}
// Copie independante des trois valeurs, sans allocation manuelle.
Joueur::Joueur(const Joueur &a)
    : nom(a.nom), score(a.score), nombreParties(a.nombreParties), victoiresConsecutives(a.victoiresConsecutives),
      defaitesConsecutives(a.defaitesConsecutives)
{
}
void Joueur::saisirNom(const std::string &n)
{
    nom = n.empty() ? "Joueur" : n.substr(0, 18);
    for (char &c : nom)
        if (c == '\n' || c == '\r' || c == '\t')
            c = ' ';
}
std::string Joueur::afficherInfos() const
{
    return nom + " | " + std::to_string(score) + " points | " + std::to_string(nombreParties) + " parties";
}
void Joueur::ajouterScore(int p)
{
    score += std::max(0, p);
    ++nombreParties;
}
int Joueur::obtenirScore() const
{
    return score;
}
int Joueur::obtenirNombreParties() const
{
    return nombreParties;
}
const std::string &Joueur::obtenirNom() const
{
    return nom;
}

// Le gain de la partie reste gere par Partie. Ici : series et penalite seulement.
int Joueur::enregistrerResultat(bool victoire)
{
    if (victoire)
    {
        ++victoiresConsecutives;
        defaitesConsecutives = 0;
        return 0;
    }
    victoiresConsecutives = 0;
    ++defaitesConsecutives;
    if (defaitesConsecutives % 2 != 0)
        return 0;
    const int retrait = std::min(100, score);
    score -= retrait;
    return retrait;
}
int Joueur::obtenirVictoiresConsecutives() const
{
    return victoiresConsecutives;
}
int Joueur::obtenirDefaitesConsecutives() const
{
    return defaitesConsecutives;
}
void Joueur::reinitialiserVictoires()
{
    victoiresConsecutives = 0;
}
