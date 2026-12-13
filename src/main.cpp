#include "Jeu.h"
#include "Style.h"
#include "raylib.h"
#include <cstdlib>
#include <ctime>
#include <iostream>
int main(int argc, char **argv)
{
    std::srand(static_cast<unsigned>(std::time(nullptr)));
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(1200, 750, "HANGWOMEN INTELLIGENT");
    if (!IsWindowReady())
        return 1;
    Style::initialiser();
    SetTargetFPS(60);
    SetExitKey(KEY_NULL);
    try
    {
        std::string dossier = GetApplicationDirectory();
        Jeu jeu(dossier + "scores.txt");
        int limite = 0;
        if (argc > 1 && std::string(argv[1]) == "--smoke")
            limite = 60;
        jeu.executer(limite);
    }
    catch (const std::exception &e)
    {
        std::cerr << e.what() << '\n';
        Style::liberer();
        CloseWindow();
        return 1;
    }
    Style::liberer();
    CloseWindow();
    return 0;
}
