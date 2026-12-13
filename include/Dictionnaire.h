#pragma once
#include "Niveau.h"
#include <string>
class Dictionnaire
{
  private:
    std::string listeMots[20][30];
    bool utilise[20][30]{};
    int dernier[20][3]{};
    int listerDisponibles(const Niveau &niveau, int categorie, int indices[]) const;
    void recommencerCycle(const Niveau &niveau, int categorie);
    int nombreMots[20]{};
    void chargerCategorie(int categorie, const std::string mots[], int nombre);
    static void verifierCategorie(int categorie);

  public:
    static const int NOMBRE_CATEGORIES = 20;
    Dictionnaire();
    static std::string nomCategorie(int categorie);
    bool ajouterMot(const std::string &mot, int categorie = 0);
    std::string choisirMotSelonNiveau(const Niveau &niveau, int categorie = 0);
    bool contient(const std::string &mot, int categorie) const;
    int compterMots(const Niveau &niveau, int categorie) const;
};
