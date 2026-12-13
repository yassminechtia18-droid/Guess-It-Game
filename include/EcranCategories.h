#pragma once
#include "Ecran.h"
class EcranCategories : public Ecran
{
  public:
    EcranCategories(Jeu &jeu) : Ecran(jeu)
    {
    }
    void afficher() override;
    void traiterEvenements() override;
};
