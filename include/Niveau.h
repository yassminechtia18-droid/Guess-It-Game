#pragma once
#include <string>
class Niveau
{
  private:
    int difficulte, longueurMin, longueurMax, nombreEssais;

  public:
    Niveau(int difficulte = 0);
    void choisirDifficulte(int valeur);
    int getNombreEssais() const;
    int getLongueurMin() const;
    int getLongueurMax() const;
    int getDifficulte() const;
    std::string nom() const;
    int getNombreIndicesMax() const;
};
