#pragma once
#include "Ecran.h"
class EcranPartie : public Ecran
{
  public:
    EcranPartie(Jeu &jeu) : Ecran(jeu)
    {
    }
    void afficher() override;
    void traiterEvenements() override;
};
