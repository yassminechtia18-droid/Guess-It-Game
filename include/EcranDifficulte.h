#pragma once
#include "Ecran.h"
class EcranDifficulte : public Ecran
{
  public:
    EcranDifficulte(Jeu &jeu) : Ecran(jeu)
    {
    }
    void afficher() override;
    void traiterEvenements() override;
};
