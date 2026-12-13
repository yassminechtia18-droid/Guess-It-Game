#include "Mot.h"
#include <stdexcept>
Mot::Mot(const std::string &s) : motSecret(s), motCache(s.size(), '_')
{
    if (s.empty())
        throw std::invalid_argument("Mot vide");
    for (char c : s)
        if (c < 'A' || c > 'Z')
            throw std::invalid_argument("Mots ASCII majuscules uniquement");
}
const std::string &Mot::afficherMotCache() const
{
    return motCache;
}
bool Mot::verifierLettre(char c)
{
    bool trouve = false;
    for (unsigned i = 0; i < motSecret.size(); ++i)
        if (motSecret[i] == c)
        {
            motCache[i] = c;
            trouve = true;
        }
    return trouve;
}
bool Mot::verifierMotComplet(const std::string &s) const
{
    return s == motSecret;
}
char Mot::revelerLettre()
{
    for (unsigned i = 0; i < motCache.size(); ++i)
        if (motCache[i] == '_')
        {
            char c = motSecret[i];
            motCache[i] = c; // Une case seulement, pour respecter le quota exact.
            return c;
        }
    return 0;
}
bool Mot::estTrouve() const
{
    return motCache == motSecret;
}
const std::string &Mot::solution() const
{
    return motSecret;
}
bool Mot::operator==(const Mot &a) const
{
    return motSecret == a.motSecret;
}

bool Mot::resteOccurrenceCachee(char c) const
{
    for (unsigned i = 0; i < motSecret.size(); ++i)
        if (motSecret[i] == c && motCache[i] == '_')
            return true;
    return false;
}
