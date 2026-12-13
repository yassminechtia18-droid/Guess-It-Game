#include "Niveau.h"
#include <stdexcept>
Niveau::Niveau(int d)
{
    choisirDifficulte(d);
}
void Niveau::choisirDifficulte(int d)
{
    if (d < 0 || d > 2)
        throw std::invalid_argument("Niveau invalide");
    difficulte = d;
    const int minima[] = {4, 7, 10}, maxima[] = {4, 7, 10}, essais[] = {7, 8, 10};
    longueurMin = minima[d];
    longueurMax = maxima[d];
    nombreEssais = essais[d];
}
int Niveau::getNombreEssais() const
{
    return nombreEssais;
}
int Niveau::getLongueurMin() const
{
    return longueurMin;
}
int Niveau::getLongueurMax() const
{
    return longueurMax;
}
int Niveau::getDifficulte() const
{
    return difficulte;
}
std::string Niveau::nom() const
{
    const char *noms[] = {"FACILE", "MOYEN", "DIFFICILE"};
    return noms[difficulte];
}

int Niveau::getNombreIndicesMax() const
{
    return difficulte + 1;
}
