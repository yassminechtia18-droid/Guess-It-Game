#pragma once
#include "raylib.h"
#include <string>
namespace Style
{
const Color fond{255, 244, 248, 255}, texte{70, 40, 59, 255}, discret{125, 82, 104, 255}, accent{173, 45, 100, 255};
void initialiser(bool autoriserPoliceSysteme = true);
std::string nomPolice();
void liberer();
bool policeChargee();
void dessinerFond();
bool fondCharge();
void dessinerTexte(const char *texte, int x, int y, int taille, Color couleur);
int mesurerTexte(const char *texte, int taille);
void titre(const char *etiquette, const char *titre, const char *sousTitre);
void panneau(float x, float y, float w, float h);
void texteLigne(const std::string &texte, int x, int y, int taille = 22, Color couleur = Style::texte);
void pendu(int erreurs, int maximum, int x, int y);
} // namespace Style
