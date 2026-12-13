#pragma once
#include "Ecran.h"
class EcranScores : public Ecran
{
  public:
    EcranScores(Jeu &jeu) : Ecran(jeu)
    {
    }
    void afficher() override;
    void traiterEvenements() override;
};
