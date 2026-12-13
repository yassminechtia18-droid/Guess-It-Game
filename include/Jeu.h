#pragma once
#include "Dictionnaire.h"
#include "EcranCategories.h"
#include "EcranDifficulte.h"
#include "EcranMenu.h"
#include "EcranPartie.h"
#include "EcranRegles.h"
#include "EcranResultat.h"
#include "EcranReussite.h"
#include "EcranScores.h"
#include "Joueur.h"
#include "Partie.h"
#include "Score.h"
enum class Vue
{
    Menu,
    Categories,
    Difficulte,
    Partie,
    Scores,
    Regles,
    Resultat,
    Reussite
};
class Jeu
{
    friend class ControleTests; // Banc de tests : verification des ecrans sans API de triche dans le jeu.
  private:
    Joueur joueur;
    Niveau niveau;
    Dictionnaire dictionnaire;
    Score score;
    Partie *partie = nullptr; // Propriete exclusive, liberee au remplacement et a la destruction.
    EcranCategories categories;
    int categorie = 0;
    EcranMenu menu;
    EcranDifficulte difficulte;
    EcranPartie ecranPartie;
    EcranScores scores;
    EcranRegles regles;
    EcranResultat resultat;
    EcranReussite reussite;
    bool resultatTraite = false, parcoursTermine = false;
    float delaiPromotion = 0;
    Ecran *ecran = nullptr;
    Vue vue = Vue::Menu;
    bool fermer = false;
    float transition = 0;
    std::string fichierScores, nomSaisi = "Joueur", proposition, message;

  public:
    Jeu(const std::string &fichier);
    ~Jeu();
    Jeu(const Jeu &) = delete;
    Jeu &operator=(const Jeu &) = delete;
    void executer(int limiteImages = 0);
    void changerEcran(Vue vue);
    void afficherMenu();
    void nouvellePartie();
    void commencerSession();
    void preparerNouvellePartie();
    void actualiserProgression(float secondes);
    bool promotionEnCours() const;
    std::string afficherProgression() const;
    void choisirCategorie(int valeur);
    int obtenirCategorie() const;
    void afficherMeilleursScores();
    void afficherRegles();
    void quitterJeu();
    void finirSiNecessaire();
    void saisirTexte(std::string &texte, int maximum, bool lettresSeulement = false);
    Joueur &obtenirJoueur();
    Partie &obtenirPartie();
    const Score &obtenirScores() const;
    const Niveau &obtenirNiveau() const;
    std::string &saisieNom();
    std::string &saisieMot();
    const std::string &notification() const;
};
