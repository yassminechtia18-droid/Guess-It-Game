#pragma once
#include "Ecran.h"
class EcranMenu : public Ecran
{
  public:
    EcranMenu(Jeu &jeu) : Ecran(jeu)
    {
    }
    void afficher() override;
    void traiterEvenements() override;
};
