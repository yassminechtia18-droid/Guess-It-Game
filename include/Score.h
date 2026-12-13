#pragma once
#include <string>
class Score
{
  private:
    std::string noms[100];
    int scores[100]{};
    int nombreScores = 0;

  public:
    static const int CAPACITE = 100;
    void enregistrerScore(const std::string &nom, int score);
    void trierScores();
    std::string afficherMeilleursScores() const;
    bool sauvegarderScores(const std::string &fichier) const;
    bool chargerScores(const std::string &fichier);
    int nombre() const;
    const std::string &nom(int i) const;
    int points(int i) const;
};
