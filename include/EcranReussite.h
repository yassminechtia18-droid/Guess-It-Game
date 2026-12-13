#pragma once
#include "Ecran.h"
class EcranReussite : public Ecran
{
  public:
    EcranReussite(Jeu &jeu) : Ecran(jeu)
    {
    }
    void afficher() override;
    void traiterEvenements() override;
};
