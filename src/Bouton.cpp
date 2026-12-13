#include "Bouton.h"
#include "Style.h"
Bouton::Bouton(Rectangle r, const std::string &t, bool a) : rectangle(r), texte(t), actif(a)
{
}
bool Bouton::traiterEvenements()
{
    return actif && CheckCollisionPointRec(GetMousePosition(), rectangle) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}
void Bouton::afficher() const
{
    bool dessus = actif && CheckCollisionPointRec(GetMousePosition(), rectangle);
    Color c = dessus ? (IsMouseButtonDown(MOUSE_BUTTON_LEFT) ? clic : survol) : normale;
    if (!actif)
        c = {239, 215, 225, 255};
    DrawRectangleRounded(rectangle, .22f, 8, c);
    int taille = 20;
    while (taille > 12 && Style::mesurerTexte(texte.c_str(), taille) > rectangle.width - 20)
        --taille;
    Style::dessinerTexte(
        texte.c_str(),
        static_cast<int>(rectangle.x + (rectangle.width - Style::mesurerTexte(texte.c_str(), taille)) / 2),
        static_cast<int>(rectangle.y + (rectangle.height - taille) / 2), taille,
        actif ? RAYWHITE : Color{135, 106, 120, 255});
}
