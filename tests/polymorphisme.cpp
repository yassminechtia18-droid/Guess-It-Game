#include "Bouton.h"
#include "Jeu.h"
#include <iostream>
#include <type_traits>

// Contrats verifies a la compilation, sans ajouter de complexite au jeu.
static_assert(std::is_abstract<Ecran>::value, "Ecran doit rester abstrait");
static_assert(std::has_virtual_destructor<Ecran>::value, "Destruction virtuelle requise");
static_assert(std::has_virtual_destructor<Interactif>::value, "Destruction virtuelle requise");
static_assert(std::has_virtual_destructor<Dessinable>::value, "Destruction virtuelle requise");
static_assert(!std::is_copy_constructible<EcranMenu>::value, "Ecran non copiable");
static_assert(!std::is_copy_constructible<EcranPartie>::value, "Ecran non copiable");
static_assert(!std::is_copy_constructible<EcranScores>::value, "Ecran non copiable");
static_assert(!std::is_copy_constructible<EcranRegles>::value, "Ecran non copiable");
static_assert(!std::is_copy_constructible<EcranResultat>::value, "Ecran non copiable");
static_assert(!std::is_copy_constructible<EcranDifficulte>::value, "Ecran non copiable");
static_assert(!std::is_copy_assignable<EcranMenu>::value, "Affectation interdite");

static_assert(!std::is_copy_constructible<EcranCategories>::value, "Ecran non copiable");
static_assert(!std::is_copy_constructible<EcranReussite>::value, "Ecran non copiable");
// Double de test : compte les appels sans ouvrir de fenetre.
class EcranTemoin : public Ecran
{
    int &affichages;
    int &evenements;
    bool &detruit;

  public:
    EcranTemoin(Jeu &jeu, int &a, int &e, bool &d) : Ecran(jeu), affichages(a), evenements(e), detruit(d)
    {
    }
    void afficher() override
    {
        ++affichages;
    }
    void traiterEvenements() override
    {
        ++evenements;
    }
    ~EcranTemoin() override
    {
        detruit = true;
    }
};

int main()
{
    Jeu jeu("fichier_inexistant_pour_test.txt");
    int affichages = 0, evenements = 0;
    bool detruit = false;
    Ecran *ecran = new EcranTemoin(jeu, affichages, evenements, detruit);
    ecran->afficher();
    const bool premierAppel = affichages == 1;
    ecran->traiterEvenements();
    const bool secondAppel = evenements == 1;
    Ecran &reference = *ecran;
    reference.afficher();
    const bool troisiemeAppel = affichages == 2;
    reference.traiterEvenements();
    const bool quatriemeAppel = evenements == 2;
    // Cet objet de test est alloue dynamiquement, contrairement aux membres de Jeu.
    delete ecran;
    if (!premierAppel || !secondAppel || !troisiemeAppel || !quatriemeAppel || !detruit)
    {
        std::cerr << "Echec du contrat polymorphique\n";
        return 1;
    }
    std::cout << "5 controles de polymorphisme reussis et 13 contrats de compilation verifies\n";
}
