#pragma once
#include <string>
class Joueur
{
  private:
    std::string nom;
    int score = 300, nombreParties = 0;
    int victoiresConsecutives = 0, defaitesConsecutives = 0;

  public:
    Joueur(const std::string &nom = "Joueur");
    Joueur(const Joueur &autre);
    Joueur &operator=(const Joueur &autre) = default;
    void saisirNom(const std::string &valeur);
    std::string afficherInfos() const;
    void ajouterScore(int points);
    int obtenirScore() const;
    int enregistrerResultat(bool victoire);
    int obtenirVictoiresConsecutives() const;
    int obtenirDefaitesConsecutives() const;
    void reinitialiserVictoires();
    int obtenirNombreParties() const;
    const std::string &obtenirNom() const;
};
