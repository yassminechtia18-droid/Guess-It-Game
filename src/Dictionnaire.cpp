#include "Dictionnaire.h"
#include <cstdlib>
#include <stdexcept>
Dictionnaire::Dictionnaire()
{
    // Une ligne par theme, trois mots par niveau.
    const std::string mots[NOMBRE_CATEGORIES][9] = {
        {"CHAT", "LION", "OURS", "GIRAFON", "DAUPHIN", "GAZELLE", "CROCODILES", "PERROQUETS", "CHIMPANZES"}, // Animaux
        {"SOIN", "LIME", "GELS", "MASCARA", "PARFUMS", "POUDRES", "MAQUILLAGE", "VERNISROSE", "DEODORANTS"}, // Beaute
        {"FOUR", "SELS", "MIEL", "SPATULE", "COUTEAU", "CUISSON", "CASSEROLES", "FOURCHETTE", "CUISINIERE"}, // Cuisine
        {"NOTE", "PAGE", "TEST", "CAHIERS", "CLASSES", "DEVOIRS", "GEOGRAPHIE", "RECREATION", "PROFESSEUR"}, // Ecole
        {"ARTS", "LIRE", "ODES", "MUSEUMS", "THEATRE", "POESIES", "TRADITIONS", "SCULPTURES", "CERAMIQUES"}, // Culture
        {"PAIN", "TOFU", "OEUF", "BURGERS", "MUFFINS", "NOUILLE", "CROISSANTS", "MADELEINES", "BRIOCHETTE"}, // Food
        {"IRIS", "ROSE", "IXIA", "FREESIA", "GERBERA", "ANEMONE", "EGLANTINES", "CAMOMILLES", "HORTENSIAS"}, // Fleurs
        {"ROBE", "JUPE", "POLO", "CHEMISE", "BLOUSON", "CRAVATE", "CASQUETTES", "CHAUSSURES", "CHAUSSETTE"}, // Vetements
        {"KIWI", "NOIX", "MURE", "ABRICOT", "BANANES", "CERISES", "GROSEILLES", "FRAMBOISES", "BERGAMOTES"}, // Fruits
        {"CHOU", "FEVE", "SOJA", "HARICOT", "EPINARD", "CAROTTE", "AUBERGINES", "ARTICHAUTS", "COURGETTES"}, // Legumes
        {"LYRE", "SOLO", "DUOS", "GUITARE", "TAMBOUR", "CONCERT", "ACCORDEONS", "SAXOPHONES", "ORCHESTRES"}, // Musique
        {"JUDO", "GOLF", "SURF", "FOOTING", "ESCRIME", "MAILLOT", "BASKETBALL", "VOLLEYBALL", "ATHLETISME"}, // Sport
        {"PUCE", "LEDS", "WIFI", "CAPTEUR", "ANTENNE", "CIRCUIT", "ORDINATEUR", "SATELLITES", "TELEPHONES"}, // Technologie
        {"LUNE", "VENT", "CIEL", "RIVIERE", "CASCADE", "GLACIER", "AVALANCHES", "MARGUERITE", "TOURNESOLS"}, // Nature
        {"VISA", "TOUR", "QUAI", "BAGAGES", "VOYAGES", "SEJOURS", "PASSEPORTS", "EXCURSIONS", "CROISIERES"}, // Voyage
        {"CHEF", "JUGE", "CURE", "POMPIER", "AVOCATE", "NOTAIRE", "BOULANGERS", "MENUISIERS", "INFIRMIERS"}, // Metiers
        {"TAXI", "TRAM", "MOTO", "AUTOBUS", "VOITURE", "SCOOTER", "AMBULANCES", "LOCOMOTIVE", "BICYCLETTE"}, // Transport
        {"FILM", "ROLE", "STAR", "CAMERAS", "ACTRICE", "MONTAGE", "ANIMATIONS", "PERSONNAGE", "SCENARISTE"}, // Cinema
        {"PINK", "PELE", "CHER", "RIHANNA", "BEYONCE", "RONALDO", "CELINEDION", "JOHNNYDEPP", "JACKIECHAN"}, // Celebrites et personnalites
        {"JAVA", "CODE", "DATA", "CLAVIER", "FICHIER", "RESEAUX", "INTERFACES", "ALGORITHME", "PROGRAMMES"}, // Informatique
    };
    for (int c = 0; c < NOMBRE_CATEGORIES; ++c)
        chargerCategorie(c, mots[c], 9);
}
void Dictionnaire::verifierCategorie(int c)
{
    if (c < 0 || c >= NOMBRE_CATEGORIES)
        throw std::out_of_range("Categorie invalide");
}
void Dictionnaire::chargerCategorie(int c, const std::string mots[], int nombre)
{
    for (int i = 0; i < nombre; ++i)
        if (!ajouterMot(mots[i], c))
            throw std::invalid_argument("Dictionnaire invalide");
}
std::string Dictionnaire::nomCategorie(int c)
{
    verifierCategorie(c);
    const std::string noms[] = {"Animaux",
                                "Beaute",
                                "Cuisine",
                                "Ecole",
                                "Culture",
                                "Food",
                                "Fleurs",
                                "Vetements",
                                "Fruits",
                                "Legumes",
                                "Musique",
                                "Sport",
                                "Technologie",
                                "Nature",
                                "Voyage",
                                "Metiers",
                                "Transport",
                                "Cinema",
                                "Celebrites et personnalites",
                                "Informatique"};
    return noms[c];
}
bool Dictionnaire::ajouterMot(const std::string &m, int c)
{
    verifierCategorie(c);
    if (nombreMots[c] >= 30 || (m.size() != 4 && m.size() != 7 && m.size() != 10))
        return false;
    for (char lettre : m)
        if (lettre < 'A' || lettre > 'Z')
            return false;
    if (contient(m, c))
        return false;
    listeMots[c][nombreMots[c]++] = m;
    return true;
}
bool Dictionnaire::contient(const std::string &m, int c) const
{
    verifierCategorie(c);
    for (int i = 0; i < nombreMots[c]; ++i)
        if (listeMots[c][i] == m)
            return true;
    return false;
}
int Dictionnaire::compterMots(const Niveau &n, int c) const
{
    verifierCategorie(c);
    int total = 0;
    for (int i = 0; i < nombreMots[c]; ++i)
        if (int(listeMots[c][i].size()) == n.getLongueurMin())
            ++total;
    return total;
}
int Dictionnaire::listerDisponibles(const Niveau &niveau, int c, int indices[]) const
{
    int total = 0;
    for (int i = 0; i < nombreMots[c]; ++i)
    {
        if (int(listeMots[c][i].size()) == niveau.getLongueurMin() && !utilise[c][i])
        {
            indices[total] = i;
            ++total;
        }
    }
    return total;
}

void Dictionnaire::recommencerCycle(const Niveau &niveau, int c)
{
    // La longueur identifie le niveau. Les autres cycles restent intacts.
    for (int i = 0; i < nombreMots[c]; ++i)
        if (int(listeMots[c][i].size()) == niveau.getLongueurMin())
            utilise[c][i] = false;
}

std::string Dictionnaire::choisirMotSelonNiveau(const Niveau &niveau, int c)
{
    verifierCategorie(c);
    int indices[30];
    int total = listerDisponibles(niveau, c, indices);
    int d = niveau.getDifficulte();
    if (total == 0)
    {
        recommencerCycle(niveau, c);
        total = listerDisponibles(niveau, c, indices);
        if (total == 0)
            throw std::runtime_error("Aucun mot pour ce niveau et ce theme");
        // Le dernier mot peut revenir plus tard, mais pas au premier tirage.
        if (total > 1)
        {
            for (int i = 0; i < total; ++i)
                if (indices[i] == dernier[c][d])
                {
                    indices[i] = indices[total - 1];
                    --total;
                    break;
                }
        }
    }
    int choix = indices[std::rand() % total];
    utilise[c][choix] = true;
    dernier[c][d] = choix;
    return listeMots[c][choix];
}
