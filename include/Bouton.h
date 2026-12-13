#pragma once
#include "raylib.h"
#include <string>
#include "Interactif.h"
#include "Dessinable.h"
// Un bouton EST interactif ET dessinable : deux contrats independants.
class Bouton : public Interactif, public Dessinable
{
  private:
    Rectangle rectangle;
    std::string texte;
    bool actif;
    Color normale{171, 54, 104, 255}, survol{194, 71, 126, 255}, clic{137, 38, 82, 255};

  public:
    Bouton(Rectangle rectangle, const std::string &texte, bool actif = true);
    bool traiterEvenements() override;
    void afficher() const override;
};
