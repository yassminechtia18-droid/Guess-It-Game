# HANGWOMEN INTELLIGENT

Le schéma représente les 19 classes de l’application. Les signatures sont abrégées. Les préfixes ptr_ et ref_ indiquent respectivement un pointeur et une référence. Les opérations interdites sont omises. Le losange plein marque la composition, le losange vide un objet emprunté. Le triangle indique une classe de base. Style est un espace de noms. Vue et EtatPartie sont des énumérations.

```mermaid
classDiagram
class Bouton {
    -Rectangle rectangle
    -string texte
    -bool actif
    -Color normale
    -Color survol
    -Color clic
    +Bouton(Rectangle rectangle, string texte, bool actif)
    +traiterEvenements()
    +afficher()
}
class Dessinable {
    <<abstract>>
    +afficher()*
    +destructeur_Dessinable()
}
class Dictionnaire {
    -string listeMots[20][30]
    -bool utilise[20][30]
    -int dernier[20][3]
    -listerDisponibles(Niveau niveau, int categorie, int indices[])
    -recommencerCycle(Niveau niveau, int categorie)
    -int nombreMots[20]
    -chargerCategorie(int categorie, string mots[], int nombre)
    -verifierCategorie(int categorie)
    +int NOMBRE_CATEGORIES
    +Dictionnaire()
    +nomCategorie(int categorie)
    +ajouterMot(string mot, int categorie)
    +choisirMotSelonNiveau(Niveau niveau, int categorie)
    +contient(string mot, int categorie)
    +compterMots(Niveau niveau, int categorie)
}
class Ecran {
    <<abstract>>
    #Jeu ref_jeu
    +Ecran(Jeu jeu)
    +destructeur_Ecran()
    +afficher()*
    +traiterEvenements()*
}
class EcranCategories {
    +EcranCategories(Jeu jeu)
    +afficher()
    +traiterEvenements()
}
class EcranDifficulte {
    +EcranDifficulte(Jeu jeu)
    +afficher()
    +traiterEvenements()
}
class EcranMenu {
    +EcranMenu(Jeu jeu)
    +afficher()
    +traiterEvenements()
}
class EcranPartie {
    +EcranPartie(Jeu jeu)
    +afficher()
    +traiterEvenements()
}
class EcranRegles {
    +EcranRegles(Jeu jeu)
    +afficher()
    +traiterEvenements()
}
class EcranResultat {
    +EcranResultat(Jeu jeu)
    +afficher()
    +traiterEvenements()
}
class EcranReussite {
    +EcranReussite(Jeu jeu)
    +afficher()
    +traiterEvenements()
}
class EcranScores {
    +EcranScores(Jeu jeu)
    +afficher()
    +traiterEvenements()
}
class Interactif {
    <<abstract>>
    +traiterEvenements()*
    +destructeur_Interactif()
}
class Jeu {
    -Joueur joueur
    -Niveau niveau
    -Dictionnaire dictionnaire
    -Score score
    -Partie ptr_partie
    -EcranCategories categories
    -int categorie
    -EcranMenu menu
    -EcranDifficulte difficulte
    -EcranPartie ecranPartie
    -EcranScores scores
    -EcranRegles regles
    -EcranResultat resultat
    -EcranReussite reussite
    -bool resultatTraite
    -bool parcoursTermine
    -float delaiPromotion
    -Ecran ptr_ecran
    -Vue vue
    -bool fermer
    -float transition
    -string fichierScores
    -string nomSaisi
    -string proposition
    -string message
    +Jeu(string fichier)
    +destructeur_Jeu()
    +executer(int limiteImages)
    +changerEcran(Vue vue)
    +afficherMenu()
    +nouvellePartie()
    +commencerSession()
    +preparerNouvellePartie()
    +actualiserProgression(float secondes)
    +promotionEnCours()
    +afficherProgression()
    +choisirCategorie(int valeur)
    +obtenirCategorie()
    +afficherMeilleursScores()
    +afficherRegles()
    +quitterJeu()
    +finirSiNecessaire()
    +saisirTexte(string texte, int maximum, bool lettresSeulement)
    +obtenirJoueur()
    +obtenirPartie()
    +obtenirScores()
    +obtenirNiveau()
    +saisieNom()
    +saisieMot()
    +notification()
}
class Joueur {
    -string nom
    -int score
    -int nombreParties
    -int victoiresConsecutives
    -int defaitesConsecutives
    +Joueur(string nom)
    +Joueur(Joueur autre)
    +affectation(Joueur autre)
    +saisirNom(string valeur)
    +afficherInfos()
    +ajouterScore(int points)
    +obtenirScore()
    +enregistrerResultat(bool victoire)
    +obtenirVictoiresConsecutives()
    +obtenirDefaitesConsecutives()
    +reinitialiserVictoires()
    +obtenirNombreParties()
    +obtenirNom()
}
class Mot {
    -string motSecret
    -string motCache
    +Mot(string secret)
    +afficherMotCache()
    +verifierLettre(char lettre)
    +verifierMotComplet(string proposition)
    +revelerLettre()
    +resteOccurrenceCachee(char lettre)
    +estTrouve()
    +solution()
    +egal(Mot autre)
}
class Niveau {
    -int difficulte
    -int longueurMin
    -int longueurMax
    -int nombreEssais
    +Niveau(int difficulte)
    +choisirDifficulte(int valeur)
    +getNombreEssais()
    +getLongueurMin()
    +getLongueurMax()
    +getDifficulte()
    +nom()
    +getNombreIndicesMax()
}
class Partie {
    -Joueur ref_joueur
    -Mot mot
    -Niveau niveau
    -int tentativesRestantes
    -bool lettresUtilisees[26]
    -EtatPartie etatPartie
    -bool comptabilisee
    -int indices
    -actualiserEtat()
    +Partie(Joueur joueur, Niveau niveau, string secret)
    +commencerPartie()
    +jouer(char lettre)
    +jouer(string proposition)
    +demanderIndice()
    +peutDemanderIndice()
    +indicesRestants()
    +verifierVictoire()
    +verifierDefaite()
    +terminerPartie()
    +calculerScore()
    +lettreUtilisee(char lettre)
    +essaisRestants()
    +obtenirMot()
    +obtenirNiveau()
    +etat()
}
class Score {
    -string noms[100]
    -int scores[100]
    -int nombreScores
    +int CAPACITE
    +enregistrerScore(string nom, int score)
    +trierScores()
    +afficherMeilleursScores()
    +sauvegarderScores(string fichier)
    +chargerScores(string fichier)
    +nombre()
    +nom(int i)
    +points(int i)
}
Ecran <|-- EcranCategories
Jeu *-- EcranCategories
EcranCategories ..> Bouton
Ecran <|-- EcranDifficulte
Jeu *-- EcranDifficulte
EcranDifficulte ..> Bouton
Ecran <|-- EcranMenu
Jeu *-- EcranMenu
EcranMenu ..> Bouton
Ecran <|-- EcranPartie
Jeu *-- EcranPartie
EcranPartie ..> Bouton
Ecran <|-- EcranRegles
Jeu *-- EcranRegles
EcranRegles ..> Bouton
Ecran <|-- EcranResultat
Jeu *-- EcranResultat
EcranResultat ..> Bouton
Ecran <|-- EcranReussite
Jeu *-- EcranReussite
EcranReussite ..> Bouton
Ecran <|-- EcranScores
Jeu *-- EcranScores
EcranScores ..> Bouton
Jeu *-- Joueur
Jeu *-- Dictionnaire
Jeu *-- Niveau
Jeu *-- Score
Jeu "1" *-- "0..1" Partie
Jeu --> Ecran : actif
Ecran --> Jeu : reference
Partie o-- Joueur : reference
Partie *-- Mot
Partie *-- Niveau : copie
Dictionnaire ..> Niveau : filtre
Interactif <|-- Bouton
Dessinable <|-- Bouton
```
