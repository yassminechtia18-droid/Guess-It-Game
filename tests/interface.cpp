#include "Jeu.h"
#include "Style.h"
#include "raylib.h"
#include <cstdio>
#include <iostream>
#include <stdexcept>
#define verifier(ok) verifierLigne((ok), __LINE__)
#ifdef _WIN32
#include <cstdint>
// Declaration minimale de Win32 reservee aux tests de saisie, sans autre bibliotheque graphique.
extern "C" __declspec(dllimport) int __stdcall PostMessageW(void *, unsigned, uintptr_t, intptr_t);
#endif
class ControleTests
{
    static int controles;
    static void verifierLigne(bool ok, int ligne)
    {
        ++controles;
        if (!ok)
            throw std::runtime_error("Interface : echec " + std::to_string(controles) + " ligne " + std::to_string(ligne));
    }
    static void evenement(unsigned type, int a = 0, int b = 0)
    {
        AutomationEvent e{};
        e.type = type;
        e.params[0] = a;
        e.params[1] = b;
        PlayAutomationEvent(e);
    }
    static void dessiner(Jeu &j, const char *capture = nullptr)
    {
        BeginDrawing();
        Style::dessinerFond();
        j.ecran->afficher();
        EndDrawing();
        if (capture)
            TakeScreenshot(capture);
    }
    static void cliquer(Jeu &j, int x, int y)
    {
        // Types publics d'automation Raylib 5.5 : relacher, positionner, presser.
        evenement(5);
        PollInputEvents();
        evenement(7, x, y);
        evenement(6);
        j.ecran->traiterEvenements();
        evenement(5);
        dessiner(j);
    }
    static void lettre(Jeu &j, char c)
    {
        int i = c - 'A';
        cliquer(j, 80 + (i % 13) * 53, 480 + (i / 13) * 57);
    }

  public:
    static void lancer()
    {
        verifier(Style::policeChargee());
        verifier(Style::fondCharge());
        Jeu j("scores_interface.txt");
#ifdef _WIN32
        j.nomSaisi.clear();
        for (char c : std::string("Adax"))
            PostMessageW(GetWindowHandle(), 0x0102, c, 0); // WM_CHAR
        PollInputEvents();
        j.ecran->traiterEvenements();
        verifier(j.nomSaisi == "Adax");
        evenement(2, KEY_BACKSPACE);
        j.ecran->traiterEvenements();
        evenement(1, KEY_BACKSPACE);
        verifier(j.nomSaisi == "Ada");
#endif
        dessiner(j);
        dessiner(j, "menu.png");
        cliquer(j, 100, 500);
        verifier(j.vue == Vue::Regles);
        dessiner(j, "regles.png");
        cliquer(j, 100, 640);
        verifier(j.vue == Vue::Menu);
        cliquer(j, 100, 420);
        verifier(j.vue == Vue::Scores);
        cliquer(j, 100, 640);
        verifier(j.vue == Vue::Menu);
        cliquer(j, 100, 345);
        verifier(j.vue == Vue::Difficulte);
        dessiner(j, "difficulte.png");
        cliquer(j, 100, 640);
        verifier(j.vue == Vue::Menu);
        // Les trois cartes sont informatives : meme un clic sur difficile ne choisit rien.
        cliquer(j, 100, 345);
        for (int i = 0; i < 3; ++i) {
            cliquer(j, 120 + i * 370, 470);
            verifier(j.niveau.getDifficulte() == 0);
            verifier(j.vue == Vue::Difficulte);
        }
        cliquer(j, 100, 640);
        for (int n = 0; n < 3; ++n)
        {
            // Fixture privee pour couvrir chaque niveau ; aucune API de choix dans le jeu.
            j.commencerSession();
            j.niveau.choisirDifficulte(n);
            verifier(j.niveau.getDifficulte() == n);
            cliquer(j, 100, 265);
            verifier(j.vue == Vue::Categories);
            cliquer(j, 100, 220);
            verifier(j.vue == Vue::Partie);
            const int longueur = int(j.partie->obtenirMot().solution().size());
            verifier(longueur >= j.niveau.getLongueurMin() && longueur <= j.niveau.getLongueurMax());
            // Mot deterministe reserve au banc de tests, pas accessible dans le jeu livre.
            delete j.partie;
            const std::string mots[] = {"CHAT", "CHATEAU", "CROCODILES"};
            j.partie = new Partie(j.joueur, j.niveau, mots[n]);
            lettre(j, 'C');
            int essais = j.partie->essaisRestants();
            lettre(j, 'C');
            verifier(j.partie->essaisRestants() == essais);
            lettre(j, 'Z');
            verifier(j.partie->essaisRestants() == essais - 1);
            if (n == 2)
            {
                lettre(j, 'O');
                lettre(j, 'R');
                lettre(j, 'V');
                lettre(j, 'Y');
                lettre(j, 'B');
                lettre(j, 'F');
                lettre(j, 'K');
                lettre(j, 'P');
            }
            dessiner(j, "partie.png");
            for (char c : mots[n])
                if (j.vue == Vue::Partie)
                    lettre(j, c);
            verifier(j.vue == Vue::Resultat && j.partie->verifierVictoire());
            dessiner(j, "victoire.png");
            cliquer(j, 100, 640);
            verifier(j.vue == Vue::Partie);
            delete j.partie;
            j.partie = new Partie(j.joueur, j.niveau, mots[n]);
            for (char c = 'A'; c <= 'Z'; ++c)
            {
                if (mots[n].find(c) != std::string::npos)
                    continue;
                lettre(j, c);
                if (j.vue == Vue::Resultat)
                    break;
            }
            verifier(j.partie->verifierDefaite());
            dessiner(j, "defaite.png");
            cliquer(j, 450, 640);
            verifier(j.vue == Vue::Menu);
        }
        cliquer(j, 100, 265);
        verifier(j.vue == Vue::Categories);
        cliquer(j, 100, 220);
        cliquer(j, 500, 630);
        verifier(j.partie->essaisRestants() == 9);
        cliquer(j, 900, 640);
        verifier(j.vue == Vue::Menu);

        // Toutes les cartes, dans chacun des trois niveaux : navigation et indices.
        for (int n = 0; n < 3; ++n)
        {
            j.commencerSession();
            j.niveau.choisirDifficulte(n);
            for (int c = 0; c < Dictionnaire::NOMBRE_CATEGORIES; ++c)
            {
                j.changerEcran(Vue::Categories);
                dessiner(j);
                if (n == 0 && c == 0)
                    dessiner(j, "categories.png");
                cliquer(j, 85 + (c % 4) * 275, 220 + (c / 4) * 84);
                verifier(j.vue == Vue::Partie);
                verifier(j.categorie == c);
                verifier(j.dictionnaire.contient(j.partie->obtenirMot().solution(), c));
                verifier(int(j.partie->obtenirMot().solution().size()) == j.niveau.getLongueurMin());
                const int avant = j.partie->essaisRestants();
                cliquer(j, 500, 630);
                verifier(j.partie->essaisRestants() == avant - 1);
                int cases = 0;
                for (char lettre : j.partie->obtenirMot().afficherMotCache())
                    if (lettre != '_')
                        ++cases;
                verifier(cases == 1);
                verifier(j.partie->indicesRestants() == n);
                for(int k = 0; k < n; ++k) cliquer(j, 500, 630);
                verifier(j.partie->indicesRestants() == 0);
                verifier(j.partie->essaisRestants() == avant - n - 1);
                const auto masque = j.partie->obtenirMot().afficherMotCache();
                cliquer(j, 500, 630); // bouton desactive au quota
                verifier(j.partie->essaisRestants() == avant - n - 1);
                verifier(j.partie->obtenirMot().afficherMotCache() == masque);
                if (c == 18 && n == 2)
                    dessiner(j, "personnalites.png");
                cliquer(j, 900, 640);
                verifier(j.vue == Vue::Menu);
            }
        }
        j.changerEcran(Vue::Categories);
        cliquer(j, 100, 660);
        verifier(j.vue == Vue::Menu);
        // Chaque touche virtuelle A-Z est actionnee sur une partie neuve.
        for (char c = 'A'; c <= 'Z'; ++c)
        {
            j.nouvellePartie();
            lettre(j, c);
            verifier(j.partie->lettreUtilisee(c));
        }
        j.afficherMenu();
        cliquer(j, 100, 265);
        verifier(j.vue == Vue::Categories);
        cliquer(j, 100, 220);
#ifdef _WIN32
        for (char c : j.partie->obtenirMot().solution())
            PostMessageW(GetWindowHandle(), 0x0102, c, 0);
        PollInputEvents();
        j.ecran->traiterEvenements();
        verifier(j.proposition == j.partie->obtenirMot().solution());
#else
        j.proposition = j.partie->obtenirMot().solution();
#endif
        evenement(2, KEY_ENTER);
        j.ecran->traiterEvenements();
        evenement(1, KEY_ENTER);
        verifier(j.vue == Vue::Resultat);
        dessiner(j);
        j.afficherMenu();
        cliquer(j, 100, 420);
        dessiner(j, "scores.png");
        verifier(j.score.nombre() > 0);
        Score recharge;
        verifier(recharge.chargerScores("scores_interface.txt"));
        verifier(recharge.points(0) == j.score.points(0));
        cliquer(j, 100, 640);

        // Un parcours complet reel, avec transition automatique et ecran final.
        j.commencerSession();
        j.choisirCategorie(0);
        j.nouvellePartie();
        for (int n = 0; n < 3; ++n)
        {
            std::string cycle[3];
            for (int v = 0; v < 3; ++v)
            {
                cycle[v] = j.partie->obtenirMot().solution();
                j.proposition = cycle[v];
                evenement(2, KEY_ENTER);
                j.ecran->traiterEvenements();
                evenement(1, KEY_ENTER);
                dessiner(j);
                verifier(j.resultatTraite);
                if (v < 2)
                {
                    verifier(j.vue == Vue::Resultat);
                    cliquer(j, 100, 640);
                }
                else if (n < 2)
                {
                    verifier(j.promotionEnCours());
                    dessiner(j, "promotion.png");
                    if (n == 0) {
                        const double debut=GetTime();
                        while(j.promotionEnCours() && GetTime()-debut<6){
                            j.ecran->traiterEvenements();
                            dessiner(j);
                        }
                        verifier(!j.promotionEnCours() && GetTime()-debut>=2.5);
                    } else {
                        cliquer(j, 100, 640); // NEXT pendant l'annonce : passage immediat.
                        verifier(!j.promotionEnCours());
                    }
                    verifier(j.partie->indicesRestants() == n + 2);
                    const int essais = j.partie->essaisRestants();
                    cliquer(j, 500, 630);
                    verifier(j.partie->indicesRestants() == n + 1);
                    verifier(j.partie->essaisRestants() == essais - 1);
                    dessiner(j);
                    verifier(j.vue == Vue::Partie);
                    verifier(j.niveau.getDifficulte() == n + 1);
                }
                else
                {
                    verifier(j.vue == Vue::Reussite);
                    dessiner(j, "reussite.png");
                }
            }
        }
        cliquer(j, 100, 640);
        verifier(j.vue == Vue::Categories);
        verifier(j.joueur.obtenirScore() == 300);
        verifier(j.niveau.getDifficulte() == 0);
        cliquer(j, 100, 220);
        for (int i = 0; i < 2; ++i)
        {
            for (char c = 'A'; c <= 'Z' && j.vue == Vue::Partie; ++c)
                if (j.partie->obtenirMot().solution().find(c) == std::string::npos)
                    lettre(j, c);
            if (i == 0)
                cliquer(j, 100, 640);
        }
        verifier(j.message.find("penalite") != std::string::npos);
        verifier(j.joueur.obtenirScore() == 200);
        dessiner(j, "penalite.png");
        j.afficherMenu();
        cliquer(j, 700, 605);
        verifier(j.vue == Vue::Categories);
        verifier(j.joueur.obtenirDefaitesConsecutives() == 0);
        j.afficherMenu();
        cliquer(j, 100, 580);
        verifier(j.fermer);
        std::remove("scores_interface.txt");
        std::cout << controles << " controles interface reussis\n";
    }
};
int ControleTests::controles = 0;
int main(int argc, char **argv)
{
    InitWindow(1200, 750, "HANGWOMEN INTELLIGENT - tests interface");
    Style::initialiser(!(argc > 1 && std::string(argv[1]) == "--sans-police-systeme"));
    SetTraceLogLevel(LOG_WARNING);
    SetTargetFPS(60);
    try
    {
        ControleTests::lancer();
        Style::liberer();
        CloseWindow();
        return 0;
    }
    catch (const std::exception &e)
    {
        std::cerr << e.what() << '\n';
        Style::liberer();
        CloseWindow();
        return 1;
    }
}
