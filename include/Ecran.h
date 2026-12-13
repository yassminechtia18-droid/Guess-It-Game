#pragma once
class Jeu;
class Ecran
{
  protected:
    Jeu &jeu; // Association non proprietaire : Jeu vit plus longtemps que ses ecrans.
  public:
    Ecran(Jeu &jeu);
    virtual ~Ecran() = default;
    virtual void afficher() = 0;
    virtual void traiterEvenements() = 0;
    // Les ecrans sont manipules par pointeur ou reference, jamais recopies.
    Ecran(const Ecran &) = delete;
    Ecran &operator=(const Ecran &) = delete;
};
