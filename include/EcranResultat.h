#pragma once
#include "Ecran.h"
class EcranResultat : public Ecran
{
  public:
    EcranResultat(Jeu &jeu) : Ecran(jeu)
    {
    }
    void afficher() override;
    void traiterEvenements() override;
};
