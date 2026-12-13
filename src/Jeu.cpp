#include "Jeu.h"
#include "Style.h"
#include <algorithm>
Jeu::Jeu(const std::string &f)
    : categories(*this), menu(*this), difficulte(*this), ecranPartie(*this), scores(*this), regles(*this),
      resultat(*this), reussite(*this), fichierScores(f)
{
    score.chargerScores(f);
    changerEcran(Vue::Menu);
}
Jeu::~Jeu()
{
    delete partie;
}
void Jeu::changerEcran(Vue v)
{
    vue = v;
    transition = 0.18f;
    switch (v)
    {
    case Vue::Reussite:
        ecran = &reussite;
        break;
    case Vue::Categories:
        ecran = &categories;
        break;
    case Vue::Menu:
        ecran = &menu;
        break;
    case Vue::Difficulte:
        ecran = &difficulte;
        break;
    case Vue::Partie:
        ecran = &ecranPartie;
        break;
    case Vue::Scores:
        ecran = &scores;
        break;
    case Vue::Regles:
        ecran = &regles;
        break;
    case Vue::Resultat:
        ecran = &resultat;
        break;
    }
}
void Jeu::executer(int limite)
{
    int images = 0;
    while (!fermer && !WindowShouldClose())
    {
        ecran->traiterEvenements(); // Appel virtuel : le type reel choisit le comportement.
        BeginDrawing();
        Style::dessinerFond();
        ecran->afficher();
        if (transition > 0)
        {
            DrawRectangle(0, 0, 1200, 750, Fade(Style::fond, transition / .18f));
            transition = std::max(0.f, transition - GetFrameTime());
        }
        EndDrawing();
        if (limite > 0 && ++images >= limite)
        {
            TakeScreenshot("capture.png");
            break;
        }
    }
}
void Jeu::afficherMenu()
{
    changerEcran(Vue::Menu);
}
void Jeu::nouvellePartie()
{
    if (parcoursTermine)
        commencerSession();
    if (partie && partie->etat() == EtatPartie::EnCours)
        joueur.reinitialiserVictoires();
    resultatTraite = false;
    delaiPromotion = 0;
    joueur.saisirNom(nomSaisi);
    delete partie;
    partie = nullptr;
    partie = new Partie(joueur, niveau, dictionnaire.choisirMotSelonNiveau(niveau, categorie));
    proposition.clear();
    message.clear();
    changerEcran(Vue::Partie);
}
void Jeu::afficherMeilleursScores()
{
    changerEcran(Vue::Scores);
}
void Jeu::afficherRegles()
{
    changerEcran(Vue::Regles);
}
void Jeu::quitterJeu()
{
    fermer = true;
}
void Jeu::finirSiNecessaire()
{
    if (!partie || partie->etat() == EtatPartie::EnCours || resultatTraite)
        return;
    resultatTraite = true; // protege compteurs, penalites et classement contre les doubles appels.
    const bool victoire = partie->verifierVictoire();
    const int retrait = joueur.enregistrerResultat(victoire);
    message.clear();
    if (!victoire && joueur.obtenirDefaitesConsecutives() % 2 == 0)
        message = "Deux defaites : penalite de 100 points (retrait effectif : " + std::to_string(retrait) + ").";
    // Le classement conserve le meilleur total atteint apres un resultat termine.
    score.enregistrerScore(joueur.obtenirNom(), joueur.obtenirScore());
    if (!score.sauvegarderScores(fichierScores))
        message += " Sauvegarde impossible.";
    if (victoire && joueur.obtenirVictoiresConsecutives() == 3)
    {
        if (niveau.getDifficulte() == 2)
        {
            parcoursTermine = true;
            changerEcran(Vue::Reussite);
            return;
        }
        niveau.choisirDifficulte(niveau.getDifficulte() + 1);
        joueur.reinitialiserVictoires();
        message = "Felicitations ! Niveau " + niveau.nom() + " : prochaine partie automatique dans 3 secondes.";
        delaiPromotion = 3;
    }
    changerEcran(Vue::Resultat);
}
void Jeu::saisirTexte(std::string &s, int max, bool lettres)
{
    for (int c = GetCharPressed(); c; c = GetCharPressed())
    {
        if (lettres && c >= 'a' && c <= 'z')
            c -= 32;
        if (static_cast<int>(s.size()) < max &&
            ((lettres && c >= 'A' && c <= 'Z') || (!lettres && c >= 32 && c <= 126)))
            s += static_cast<char>(c);
    }
    if (IsKeyPressed(KEY_BACKSPACE) && !s.empty())
        s.pop_back();
}
Joueur &Jeu::obtenirJoueur()
{
    return joueur;
}
Partie &Jeu::obtenirPartie()
{
    return *partie;
}
const Score &Jeu::obtenirScores() const
{
    return score;
}
const Niveau &Jeu::obtenirNiveau() const
{
    return niveau;
}
std::string &Jeu::saisieNom()
{
    return nomSaisi;
}
std::string &Jeu::saisieMot()
{
    return proposition;
}
const std::string &Jeu::notification() const
{
    return message;
}

void Jeu::choisirCategorie(int c)
{
    Dictionnaire::nomCategorie(c);
    categorie = c;
}
int Jeu::obtenirCategorie() const
{
    return categorie;
}

void Jeu::commencerSession()
{
    delete partie;
    partie = nullptr;
    joueur = Joueur(nomSaisi);
    niveau.choisirDifficulte(0);
    parcoursTermine = false;
    resultatTraite = false;
    delaiPromotion = 0;
    message.clear();
}
void Jeu::preparerNouvellePartie()
{
    if (parcoursTermine || nomSaisi != joueur.obtenirNom())
        commencerSession();
    changerEcran(Vue::Categories);
}
void Jeu::actualiserProgression(float secondes)
{
    if (delaiPromotion <= 0)
        return;
    delaiPromotion = std::max(0.f, delaiPromotion - std::max(0.f, secondes));
    if (delaiPromotion == 0)
        nouvellePartie();
}
bool Jeu::promotionEnCours() const
{
    return delaiPromotion > 0;
}
std::string Jeu::afficherProgression() const
{
    return "Serie : " + std::to_string(joueur.obtenirVictoiresConsecutives()) + " / 3" +
           " / total : " + std::to_string(joueur.obtenirScore()) + " pts";
}
