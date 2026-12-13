#include "Dictionnaire.h"
#include "Partie.h"
#include "Score.h"
#include <cstdio>
#include <fstream>
#include <iostream>
#include <stdexcept>
static int controles = 0;
void verifier(bool b)
{
    ++controles;
    if (!b)
        throw std::runtime_error("Echec controle " + std::to_string(controles));
}
int main()
{
    try
    {
        Dictionnaire d;
        for (int n = 0; n < 3; ++n)
        {
            Niveau niveau(n);
            verifier(niveau.getNombreEssais() == (n == 0 ? 7 : n == 1 ? 8 : 10));
            for (int i = 0; i < 100; ++i)
            {
                std::string m = d.choisirMotSelonNiveau(niveau);
                verifier(int(m.size()) >= niveau.getLongueurMin() && int(m.size()) <= niveau.getLongueurMax());
            }
            Joueur j("Test");
            Partie p(j, niveau, "CHAT");
            int essais = p.essaisRestants();
            verifier(p.jouer('C'));
            verifier(p.essaisRestants() == essais);
            verifier(!p.jouer('C'));
            verifier(p.essaisRestants() == essais);
            verifier(p.jouer('Z'));
            verifier(p.essaisRestants() == essais - 1);
            verifier(!p.jouer('Z'));
            verifier(!p.jouer('!'));
            p.jouer("CHAT");
            verifier(p.verifierVictoire());
            verifier(p.calculerScore() == 100 * (n + 1) + 20 * (essais - 1));
            p.terminerPartie();
            verifier(j.obtenirNombreParties() == 1);
            verifier(!p.jouer('A'));
            Partie perdue(j, niveau, "CHAT");
            for (char c : std::string("BDEFGIJKLM"))
            {
                perdue.jouer(c);
                if (perdue.verifierDefaite())
                    break;
            }
            verifier(perdue.verifierDefaite());
            verifier(perdue.essaisRestants() == 0);
            verifier(perdue.calculerScore() == 0);
        }

        // Tous les 60 couples theme/niveau : longueur, appartenance et diversite.
        for (int categorie = 0; categorie < Dictionnaire::NOMBRE_CATEGORIES; ++categorie)
        {
            for (int n = 0; n < 3; ++n)
            {
                Niveau niveau(n);
                const int longueurs[] = {4, 7, 10};
                verifier(niveau.getLongueurMin() == longueurs[n]);
                verifier(niveau.getLongueurMax() == longueurs[n]);
                verifier(niveau.getNombreIndicesMax() == n + 1);
                verifier(d.compterMots(niveau, categorie) == 3);
                std::string vus[3];
                int nombreVus = 0;
                for (int tirage = 0; tirage < 120; ++tirage)
                {
                    const auto m = d.choisirMotSelonNiveau(niveau, categorie);
                    verifier(int(m.size()) == longueurs[n]);
                    verifier(d.contient(m, categorie));
                    bool existe = false;
                    for (int i = 0; i < nombreVus; ++i)
                        if (vus[i] == m)
                            existe = true;
                    if (!existe && nombreVus < 3)
                        vus[nombreVus++] = m;
                }
                verifier(nombreVus == 3);
            }
        }
        // Entrelacer les 60 cycles : aucun tirage ne doit effacer les autres.
        Dictionnaire cycles;
        std::string historique[20][3][3];
        for (int tour = 0; tour < 90; ++tour)
            for (int c = 0; c < 20; ++c)
                for (int n = 0; n < 3; ++n)
                {
                    const std::string mot = cycles.choisirMotSelonNiveau(Niveau(n), c);
                    const int place = tour % 3;
                    if (place == 0 && tour > 0)
                        verifier(mot != historique[c][n][2]);
                    for (int k = 0; k < place; ++k)
                        verifier(mot != historique[c][n][k]);
                    historique[c][n][place] = mot;
                }
        verifier(!d.ajouterMot("CROCODILE", 0));
        verifier(!d.contient("JAVA", 0));
        verifier(d.contient("JAVA", 19));
        verifier(d.contient("ATHLETISME", 11));
        verifier(d.contient("CELINEDION", 18));
        bool rejete = false;
        try
        {
            d.choisirMotSelonNiveau(Niveau(), 20);
        }
        catch (const std::out_of_range &)
        {
            rejete = true;
        }
        verifier(rejete);
        Joueur temoin("Indice");
        Partie facile(temoin, Niveau(0), "CHAT");
        verifier(facile.demanderIndice());
        verifier(facile.essaisRestants() == 6);
        verifier(!facile.demanderIndice());
        Partie moyen(temoin, Niveau(1), "ANEMONE");
        verifier(moyen.demanderIndice());
        verifier(moyen.obtenirMot().afficherMotCache() == "A______");
        verifier(moyen.demanderIndice());
        verifier(moyen.obtenirMot().afficherMotCache() == "AN_____");
        verifier(!moyen.lettreUtilisee('N'));
        verifier(moyen.jouer('N'));
        verifier(moyen.obtenirMot().afficherMotCache() == "AN___N_");
        verifier(moyen.essaisRestants() == 6);
        Partie difficile(temoin, Niveau(2), "CROCODILES");
        verifier(difficile.demanderIndice());
        verifier(difficile.obtenirMot().afficherMotCache() == "C_________");
        verifier(difficile.essaisRestants() == 9);
        verifier(!difficile.lettreUtilisee('C'));
        verifier(!difficile.lettreUtilisee('R'));
        verifier(difficile.demanderIndice());
        verifier(difficile.obtenirMot().afficherMotCache() == "CR________");
        verifier(!difficile.lettreUtilisee('C'));
        verifier(difficile.essaisRestants() == 8);
        Partie derniere(temoin, Niveau(2), "CROCODILES");
        for (char c : std::string("CROCDILS"))
            derniere.jouer(c);
        verifier(derniere.demanderIndice());
        verifier(derniere.verifierVictoire());
        verifier(derniere.essaisRestants() == 9);
        verifier(!derniere.demanderIndice());
        for (int n = 0; n <= 2; ++n)
        {
            Partie courte(temoin, Niveau(n), n == 1 ? "ANEMONE" : "CROCODILES");
            for (char c = 'A'; c <= 'Z' && courte.essaisRestants() > 1; ++c)
                if (courte.obtenirMot().solution().find(c) == std::string::npos)
                    courte.jouer(c);
            verifier(!courte.demanderIndice());
            verifier(courte.essaisRestants() == 1);
            for (char c = 'A'; c <= 'Z'; ++c)
                if (!courte.lettreUtilisee(c) && courte.obtenirMot().solution().find(c) == std::string::npos)
                {
                    courte.jouer(c);
                    break;
                }
            verifier(courte.verifierDefaite());
            verifier(!courte.demanderIndice());
        }
        // Quotas, cout exact, cases deja visibles, repetitions et remise a zero.
        for (int n = 0; n < 3; ++n)
        {
            Partie quota(temoin, Niveau(n), "ABACADABA");
            quota.jouer('B'); // Deux cases deja visibles : les indices doivent les ignorer.
            verifier(quota.indicesRestants() == n + 1);
            for (int utilisation = 0; utilisation <= n; ++utilisation)
            {
                const std::string avant = quota.obtenirMot().afficherMotCache();
                const int essais = quota.essaisRestants();
                verifier(quota.demanderIndice());
                const std::string apres = quota.obtenirMot().afficherMotCache();
                int nouvelles = 0;
                for (unsigned k = 0; k < avant.size(); ++k)
                {
                    if (avant[k] != '_') verifier(apres[k] == avant[k]);
                    else if (apres[k] != '_') ++nouvelles;
                }
                verifier(nouvelles == 1);
                verifier(quota.essaisRestants() == essais - 1);
                verifier(quota.indicesRestants() == n - utilisation);
            }
            const auto masque = quota.obtenirMot().afficherMotCache();
            const int essais = quota.essaisRestants();
            verifier(!quota.peutDemanderIndice());
            for (int i = 0; i < 5; ++i) verifier(!quota.demanderIndice());
            verifier(quota.essaisRestants() == essais);
            verifier(quota.obtenirMot().afficherMotCache() == masque);
            quota.commencerPartie();
            verifier(quota.indicesRestants() == n + 1);
            verifier(quota.essaisRestants() == Niveau(n).getNombreEssais());
            verifier(quota.obtenirMot().afficherMotCache() == "_________");
            verifier(quota.demanderIndice());
            Partie neuve(temoin, Niveau(n), "CHAT");
            verifier(neuve.indicesRestants() == n + 1);
            // A deux essais, l'indice coutant un essai peut encore gagner.
            for(char c : std::string("CHA")) neuve.jouer(c);
            while(neuve.essaisRestants() > 2) neuve.jouer("FAUX");
            verifier(neuve.demanderIndice());
            verifier(neuve.essaisRestants() == 1);
            verifier(neuve.verifierVictoire());
            verifier(!neuve.demanderIndice());
        }
        Mot mot("BANANE");
        verifier(mot.verifierLettre('A'));
        verifier(mot.afficherMotCache() == "_A_A__");
        verifier(mot == Mot("BANANE"));
        Joueur j("Ada");
        Partie aide(j, Niveau(1), "CHATEAU");
        verifier(aide.demanderIndice());
        verifier(aide.lettreUtilisee('C'));
        verifier(aide.essaisRestants() == 7);
        aide.jouer("CHATEAU");
        verifier(aide.calculerScore() == 330);
        Partie limite(j, Niveau(), "CHAT");
        for (char c : std::string("BDEFGI"))
            limite.jouer(c);
        verifier(limite.essaisRestants() == 1);
        verifier(!limite.demanderIndice());
        verifier(!limite.jouer(""));
        verifier(!limite.jouer("123"));
        limite.jouer("MOT");
        verifier(limite.verifierDefaite());
        Joueur copie(j);
        copie.saisirNom("Autre");
        verifier(j.obtenirNom() == "Ada");
        Joueur affecte;
        affecte = copie;
        verifier(affecte.obtenirNom() == "Autre");
        verifier(!d.ajouterMot("école"));
        verifier(!d.ajouterMot("CHAT"));
        Score s;
        s.enregistrerScore("Ada", 100);
        s.enregistrerScore("Lin", 300);
        s.enregistrerScore("Ada", 200);
        s.enregistrerScore("Ada", 50);
        verifier(s.nombre() == 2);
        verifier(s.nom(0) == "Lin");
        verifier(s.points(1) == 200);
        verifier(s.sauvegarderScores("scores_test.txt"));
        Score charge;
        verifier(charge.chargerScores("scores_test.txt"));
        verifier(charge.afficherMeilleursScores() == s.afficherMeilleursScores());
        {
            std::ofstream f("scores_test.txt", std::ios::app);
            f << "invalide\n-5\tNon\n";
        }
        verifier(charge.chargerScores("scores_test.txt"));
        verifier(charge.nombre() == 2);
        std::remove("scores_test.txt");
        verifier(!charge.chargerScores("absent/score.txt"));
        verifier(!charge.sauvegarderScores("absent/score.txt"));
        for (int i = 0; i < 150; ++i)
            s.enregistrerScore("J" + std::to_string(i), i);
        verifier(s.nombre() == 100);
        for (int i = 1; i < s.nombre(); ++i)
            verifier(s.points(i - 1) >= s.points(i));
        std::cout << controles << " controles de logique reussis\n";
        return 0;
    }
    catch (const std::exception &e)
    {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
