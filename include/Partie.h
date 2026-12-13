#pragma once
#include "Joueur.h"
#include "Mot.h"
#include "Niveau.h"
enum class EtatPartie
{
    EnCours,
    Gagnee,
    Perdue
};
class Partie
{
  private:
    Joueur &joueur;
    Mot mot;
    Niveau niveau;
    int tentativesRestantes;
    bool lettresUtilisees[26]{};
    EtatPartie etatPartie = EtatPartie::EnCours;
    bool comptabilisee = false;
    int indices = 0;
    void actualiserEtat();

  public:
    Partie(Joueur &joueur, const Niveau &niveau, const std::string &secret);
    Partie(const Partie &) = delete;
    Partie &operator=(const Partie &) = delete;
    void commencerPartie();
    bool jouer(char lettre);
    bool jouer(const std::string &proposition);
    bool demanderIndice();
    bool peutDemanderIndice() const;
    int indicesRestants() const;
    bool verifierVictoire() const;
    bool verifierDefaite() const;
    void terminerPartie();
    int calculerScore() const;
    bool lettreUtilisee(char lettre) const;
    int essaisRestants() const;
    const Mot &obtenirMot() const;
    const Niveau &obtenirNiveau() const;
    EtatPartie etat() const;
};
