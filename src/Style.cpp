#include "Style.h"
#include <algorithm>
#include <cstdlib>
void Style::texteLigne(const std::string &s, int x, int y, int taille, Color c)
{
    Style::dessinerTexte(s.c_str(), x, y, taille, c);
}
void Style::titre(const char *e, const char *t, const char *s)
{
    DrawRectangleRounded({40, 22, 930, 145}, .12f, 8, {255, 246, 249, 230});
    Style::dessinerTexte(e, 60, 38, 18, accent);
    Style::dessinerTexte(t, 60, 76, 40, texte);
    Style::dessinerTexte(s, 60, 132, 20, discret);
}
void Style::panneau(float x, float y, float w, float h)
{
    DrawRectangleRounded({x, y, w, h}, .05f, 8, {255, 225, 236, 255});
}
void Style::pendu(int e, int max, int x, int y)
{
    // 10 segments repartis sur le budget d'erreurs du niveau.
    int n = e * 10 / max;
    Color c = accent;
    if (n >= 1)
        DrawLineEx({float(x - 50), float(y + 240)}, {float(x + 150), float(y + 240)}, 5, c);
    if (n >= 2)
        DrawLineEx({float(x), float(y + 240)}, {float(x), float(y)}, 5, c);
    if (n >= 3)
        DrawLineEx({float(x), float(y)}, {float(x + 110), float(y)}, 5, c);
    if (n >= 4)
        DrawLineEx({float(x + 110), float(y)}, {float(x + 110), float(y + 35)}, 4, c);
    if (n >= 5)
        DrawCircleLines(x + 110, y + 60, 25, c);
    if (n >= 6)
        DrawLineEx({float(x + 110), float(y + 85)}, {float(x + 110), float(y + 155)}, 4, c);
    if (n >= 7)
        DrawLineEx({float(x + 110), float(y + 100)}, {float(x + 70), float(y + 130)}, 4, c);
    if (n >= 8)
        DrawLineEx({float(x + 110), float(y + 100)}, {float(x + 150), float(y + 130)}, 4, c);
    if (n >= 9)
        DrawLineEx({float(x + 110), float(y + 155)}, {float(x + 75), float(y + 205)}, 4, c);
    if (n >= 10)
        DrawLineEx({float(x + 110), float(y + 155)}, {float(x + 145), float(y + 205)}, 4, c);
}

namespace
{
Font police{};
Texture2D decor{};
bool chargee = false;
std::string nomPoliceActive = "Police integree";
} // namespace
void Style::initialiser(bool systeme)
{
    Style::liberer();
    const std::string base = GetApplicationDirectory();
    const std::string image = base + "assets/images/fond-jardin-des-lettres.png";
    if (FileExists(image.c_str()))
    {
        decor = LoadTexture(image.c_str());
        if (IsTextureValid(decor))
            SetTextureFilter(decor, TEXTURE_FILTER_BILINEAR);
    }
    const char *windows = std::getenv("WINDIR");
    const std::string chemins[] = {base + "assets/fonts/TimesNewRoman.ttf",
                                   systeme && windows ? std::string(windows) + "/Fonts/times.ttf" : "",
                                   base + "assets/fonts/Tinos-Regular.ttf"};
    const char *noms[] = {"Times New Roman", "Times New Roman", "Tinos (secours)"};
    for (int i = 0; i < 3; ++i)
    {
        if (chemins[i].empty() || !FileExists(chemins[i].c_str()))
            continue;
        police = LoadFontEx(chemins[i].c_str(), 64, nullptr, 0);
        chargee = IsFontValid(police) && police.texture.id != GetFontDefault().texture.id;
        if (chargee)
        {
            nomPoliceActive = noms[i];
            SetTextureFilter(police.texture, TEXTURE_FILTER_BILINEAR);
            TraceLog(LOG_INFO, "POLICE ACTIVE: %s", nomPoliceActive.c_str());
            return;
        }
    }
    nomPoliceActive = "Police integree";
}
std::string Style::nomPolice()
{
    return nomPoliceActive;
}
void Style::liberer()
{
    if (IsTextureValid(decor))
        UnloadTexture(decor);
    decor = {};
    if (chargee)
        UnloadFont(police);
    chargee = false;
}
bool Style::policeChargee()
{
    return chargee;
}
void Style::dessinerTexte(const char *s, int x, int y, int taille, Color c)
{
    if (chargee)
        DrawTextEx(police, s, {float(x), float(y)}, float(taille), 1, c);
    else
        DrawText(s, x, y, taille, c);
}
int Style::mesurerTexte(const char *s, int taille)
{
    return chargee ? int(MeasureTextEx(police, s, float(taille), 1).x) : MeasureText(s, taille);
}

bool Style::fondCharge()
{
    return IsTextureValid(decor);
}
void Style::dessinerFond()
{
    ClearBackground(fond);
    if (!fondCharge())
        return;
    // Meme facteur sur les deux axes : remplissage avec recadrage centre, sans deformation.
    const float echelle = std::max(float(GetScreenWidth()) / decor.width, float(GetScreenHeight()) / decor.height);
    const float largeur = decor.width * echelle, hauteur = decor.height * echelle;
    DrawTexturePro(decor, {0, 0, float(decor.width), float(decor.height)},
                   {(GetScreenWidth() - largeur) / 2, (GetScreenHeight() - hauteur) / 2, largeur, hauteur}, {0, 0}, 0,
                   WHITE);
}
