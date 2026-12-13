#pragma once
#include "Ecran.h"
class EcranRegles : public Ecran
{
  public:
    EcranRegles(Jeu &jeu) : Ecran(jeu)
    {
    }
    void afficher() override;
    void traiterEvenements() override;
};
