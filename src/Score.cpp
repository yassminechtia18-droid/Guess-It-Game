#include "Score.h"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <utility>
void Score::enregistrerScore(const std::string &n, int p)
{
    if (p < 0)
        return;
    std::string propre = n.substr(0, 18);
    for (char &c : propre)
        if (c == '\t' || c == '\n' || c == '\r')
            c = ' ';
    for (int i = 0; i < nombreScores; ++i)
        if (noms[i] == propre)
        {
            if (p > scores[i])
                scores[i] = p;
            trierScores();
            return;
        }
    if (nombreScores == CAPACITE)
    {
        if (p <= scores[CAPACITE - 1])
            return;
        --nombreScores;
    }
    noms[nombreScores] = propre;
    scores[nombreScores++] = p;
    trierScores();
}
void Score::trierScores()
{
    for (int i = 1; i < nombreScores; ++i)
        for (int j = i; j > 0 && scores[j] > scores[j - 1]; --j)
        {
            std::swap(scores[j], scores[j - 1]);
            std::swap(noms[j], noms[j - 1]);
        }
}
std::string Score::afficherMeilleursScores() const
{
    std::string s;
    for (int i = 0; i < nombreScores && i < 5; ++i)
        s += std::to_string(i + 1) + ". " + noms[i] + " : " + std::to_string(scores[i]) + "\n";
    return s;
}
bool Score::sauvegarderScores(const std::string &f) const
{
    std::ofstream out(f);
    if (!out)
        return false;
    for (int i = 0; i < nombreScores; ++i)
        out << scores[i] << '\t' << noms[i] << '\n';
    out.flush();
    return static_cast<bool>(out);
}
bool Score::chargerScores(const std::string &f)
{
    std::ifstream in(f);
    if (!in)
        return false;
    nombreScores = 0;
    std::string ligne;
    while (std::getline(in, ligne))
    {
        std::istringstream flux(ligne);
        int p;
        char tab;
        std::string n;
        if (flux >> p && flux.get(tab) && tab == '\t' && std::getline(flux, n) && !n.empty())
            enregistrerScore(n, p);
    }
    return !in.bad();
}
int Score::nombre() const
{
    return nombreScores;
}
const std::string &Score::nom(int i) const
{
    if (i < 0 || i >= nombreScores)
        throw std::out_of_range("Score");
    return noms[i];
}
int Score::points(int i) const
{
    if (i < 0 || i >= nombreScores)
        throw std::out_of_range("Score");
    return scores[i];
}
