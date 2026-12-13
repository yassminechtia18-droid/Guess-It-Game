#include "Partie.h"
#include <algorithm>
Partie::Partie(Joueur &j, const Niveau &n, const std::string &s)
    : joueur(j), mot(s), niveau(n), tentativesRestantes(n.getNombreEssais())
{
}
void Partie::commencerPartie()
{
    mot = Mot(mot.solution());
    tentativesRestantes = niveau.getNombreEssais();
    for (bool &b : lettresUtilisees)
        b = false;
    etatPartie = EtatPartie::EnCours;
    comptabilisee = false;
    indices = 0;
}
bool Partie::lettreUtilisee(char c) const
{
    return c >= 'A' && c <= 'Z' && lettresUtilisees[c - 'A'];
}
bool Partie::jouer(char c)
{
    if (etatPartie != EtatPartie::EnCours || c < 'A' || c > 'Z' || lettreUtilisee(c))
        return false;
    lettresUtilisees[c - 'A'] = true;
    if (!mot.verifierLettre(c))
        --tentativesRestantes;
    actualiserEtat();
    return true;
}
bool Partie::jouer(const std::string &s)
{
    if (etatPartie != EtatPartie::EnCours || s.empty())
        return false;
    for (char c : s)
        if (c < 'A' || c > 'Z')
            return false;
    if (mot.verifierMotComplet(s))
    {
        for (char c : s)
        {
            mot.verifierLettre(c);
            lettresUtilisees[c - 'A'] = true;
        }
    }
    else
        --tentativesRestantes;
    actualiserEtat();
    return true;
}
bool Partie::peutDemanderIndice() const
{
    return etatPartie == EtatPartie::EnCours && tentativesRestantes > 1 && indicesRestants() > 0 &&
           !mot.estTrouve();
}
int Partie::indicesRestants() const
{
    return niveau.getNombreIndicesMax() - indices;
}
bool Partie::demanderIndice()
{
    if (!peutDemanderIndice())
        return false;
    // Une seule case encore cachee, meme si la lettre existe plusieurs fois.
    const char c = mot.revelerLettre();
    if (!c)
        return false;
    if (!mot.resteOccurrenceCachee(c))
        lettresUtilisees[c - 'A'] = true;
    --tentativesRestantes;
    ++indices;
    actualiserEtat();
    return true;
}
void Partie::actualiserEtat()
{
    if (mot.estTrouve())
        etatPartie = EtatPartie::Gagnee;
    else if (tentativesRestantes == 0)
        etatPartie = EtatPartie::Perdue;
    if (etatPartie != EtatPartie::EnCours)
        terminerPartie();
}
bool Partie::verifierVictoire() const
{
    return etatPartie == EtatPartie::Gagnee;
}
bool Partie::verifierDefaite() const
{
    return etatPartie == EtatPartie::Perdue;
}
void Partie::terminerPartie()
{
    if (etatPartie != EtatPartie::EnCours && !comptabilisee)
    {
        joueur.ajouterScore(calculerScore());
        comptabilisee = true;
    }
}
int Partie::calculerScore() const
{
    return verifierVictoire()
               ? std::max(0, (niveau.getDifficulte() + 1) * 100 + tentativesRestantes * 20 - indices * 10)
               : 0;
}
int Partie::essaisRestants() const
{
    return tentativesRestantes;
}
const Mot &Partie::obtenirMot() const
{
    return mot;
}
const Niveau &Partie::obtenirNiveau() const
{
    return niveau;
}
EtatPartie Partie::etat() const
{
    return etatPartie;
}
