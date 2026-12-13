#include "Jeu.h"
#include <cstdio>
#include <iostream>
#include <stdexcept>
class ControleTests
{
    static int controles;
    static void verifier(bool b)
    {
        ++controles;
        if (!b)
            throw std::runtime_error("Progression : echec " + std::to_string(controles));
    }
    static void gagner(Jeu &j)
    {
        j.partie->jouer(j.partie->obtenirMot().solution());
        j.finirSiNecessaire();
    }
    static void perdre(Jeu &j)
    {
        for (char c = 'A'; c <= 'Z' && j.partie->etat() == EtatPartie::EnCours; ++c)
            if (j.partie->obtenirMot().solution().find(c) == std::string::npos)
                j.partie->jouer(c);
        j.finirSiNecessaire();
    }

  public:
    static void lancer()
    {
        std::remove("scores_progression.txt");
        Jeu j("scores_progression.txt");
        verifier(j.joueur.obtenirScore() == 300);
        verifier(j.niveau.getDifficulte() == 0);
        j.choisirCategorie(18);
        j.nouvellePartie();
        int total = 300, parties = 0;
        for (int n = 0; n < 3; ++n)
        {
            std::string cycle[3];
            for (int v = 1; v <= 3; ++v)
            {
                verifier(j.partie->obtenirNiveau().getDifficulte() == n);
                verifier(j.dictionnaire.contient(j.partie->obtenirMot().solution(), 18));
                verifier(j.partie->indicesRestants() == n + 1);
                verifier(j.partie->demanderIndice());
                verifier(j.partie->indicesRestants() == n);
                cycle[v - 1] = j.partie->obtenirMot().solution();
                for (int k = 0; k < v - 1; ++k)
                    verifier(cycle[k] != cycle[v - 1]);
                gagner(j);
                total += j.partie->calculerScore();
                ++parties;
                verifier(j.joueur.obtenirScore() == total);
                verifier(j.joueur.obtenirNombreParties() == parties);
                const int serie = j.joueur.obtenirVictoiresConsecutives();
                j.finirSiNecessaire();
                verifier(j.joueur.obtenirVictoiresConsecutives() == serie);
                verifier(j.joueur.obtenirScore() == total);
                if (v < 3)
                {
                    verifier(!j.promotionEnCours());
                    verifier(j.niveau.getDifficulte() == n);
                    verifier(serie == v);
                    j.nouvellePartie();
                }
                else if (n < 2)
                {
                    verifier(j.promotionEnCours());
                    verifier(j.niveau.getDifficulte() == n + 1);
                    verifier(serie == 0);
                    j.actualiserProgression(1);
                    verifier(j.vue == Vue::Resultat);
                    j.actualiserProgression(2.1f);
                    verifier(j.vue == Vue::Partie);
                    verifier(!j.promotionEnCours());
                    verifier(j.joueur.obtenirScore() == total);
                }
                else
                {
                    verifier(j.vue == Vue::Reussite);
                    verifier(j.parcoursTermine);
                    j.actualiserProgression(10);
                    verifier(j.vue == Vue::Reussite);
                }
            }
        }
        verifier(parties == 9);
        int record = j.score.points(0);
        j.commencerSession();
        verifier(j.joueur.obtenirScore() == 300);
        verifier(j.joueur.obtenirNombreParties() == 0);
        verifier(j.niveau.getDifficulte() == 0);
        verifier(j.joueur.obtenirDefaitesConsecutives() == 0);
        verifier(j.joueur.obtenirVictoiresConsecutives() == 0);
        verifier(j.score.points(0) == record);
        j.nouvellePartie();
        gagner(j);
        total = j.joueur.obtenirScore();
        verifier(j.joueur.obtenirVictoiresConsecutives() == 1);
        for (int i = 1; i <= 4; ++i)
        {
            j.nouvellePartie();
            perdre(j);
            verifier(j.joueur.obtenirDefaitesConsecutives() == i);
            verifier(j.joueur.obtenirVictoiresConsecutives() == 0);
            verifier(j.joueur.obtenirScore() == total - 100 * (i / 2));
            const int score = j.joueur.obtenirScore();
            j.finirSiNecessaire();
            verifier(j.joueur.obtenirScore() == score);
            verifier(j.joueur.obtenirDefaitesConsecutives() == i);
            if (i % 2 == 0)
                verifier(j.message.find("penalite") != std::string::npos);
            verifier(j.score.points(0) == record);
        }
        j.nouvellePartie();
        gagner(j);
        verifier(j.joueur.obtenirDefaitesConsecutives() == 0);
        verifier(j.joueur.obtenirVictoiresConsecutives() == 1);
        j.nouvellePartie();
        j.nouvellePartie();
        verifier(j.joueur.obtenirVictoiresConsecutives() == 0); // abandon d'une partie active
        Joueur faible("Peu");
        for (int i = 0; i < 6; ++i) faible.enregistrerResultat(false);
        verifier(faible.obtenirScore() == 0);
        faible.enregistrerResultat(true);
        faible.ajouterScore(5);
        verifier(faible.enregistrerResultat(false) == 0);
        verifier(faible.enregistrerResultat(false) == 5);
        verifier(faible.obtenirScore() == 0);
        faible.enregistrerResultat(false);
        verifier(faible.enregistrerResultat(false) == 0);
        verifier(faible.obtenirScore() == 0);
        Joueur copie(faible);
        verifier(copie.obtenirDefaitesConsecutives() == 4);
        // Victoire entre deux paires : la penalite repart d'une serie vide.
        j.commencerSession();
        j.nouvellePartie();
        perdre(j);
        verifier(j.joueur.obtenirScore() == 300);
        j.nouvellePartie(); perdre(j);
        verifier(j.joueur.obtenirScore() == 200);
        j.nouvellePartie(); gagner(j);
        verifier(j.joueur.obtenirDefaitesConsecutives() == 0);
        const int apresVictoire = j.joueur.obtenirScore();
        verifier(apresVictoire > 200); // Gains conserves sur demande du joueur.
        j.nouvellePartie(); perdre(j);
        verifier(j.joueur.obtenirScore() == apresVictoire);
        j.nouvellePartie(); perdre(j);
        verifier(j.joueur.obtenirScore() == apresVictoire - 100);
        verifier(j.niveau.getDifficulte() == 0);
        // Deux victoires puis une defaite ne debloquent pas le niveau suivant.
        j.nouvellePartie(); gagner(j);
        j.nouvellePartie(); gagner(j);
        verifier(j.niveau.getDifficulte() == 0);
        j.nouvellePartie(); perdre(j);
        verifier(j.joueur.obtenirVictoiresConsecutives() == 0);
        verifier(!j.promotionEnCours());
        // Le classement utilise le total de session, jamais le seul gain de partie.
        Jeu neuf("scores_progression_neuf.txt");
        neuf.nouvellePartie(); gagner(neuf);
        verifier(neuf.score.points(0) == neuf.joueur.obtenirScore());
        verifier(neuf.score.points(0) == 300 + neuf.partie->calculerScore());
        std::remove("scores_progression_neuf.txt");
        Score relecture;
        verifier(relecture.chargerScores("scores_progression.txt"));
        verifier(relecture.points(0) == j.score.points(0));
        std::remove("scores_progression.txt");
        std::cout << controles << " controles de progression reussis\n";
    }
};
int ControleTests::controles = 0;
int main()
{
    try
    {
        ControleTests::lancer();
        return 0;
    }
    catch (const std::exception &e)
    {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
