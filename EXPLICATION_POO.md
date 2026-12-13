# Comprendre et présenter la version parcours

| Classe | Responsabilité | Déclaration |
|---|---|---|
| Joueur | profil, total, nombre de parties et séries consécutives | `include/Joueur.h` |
| Mot | secret, masque, occurrences et cases | `include/Mot.h` |
| Niveau | longueur, essais et quota d’indice | `include/Niveau.h` |
| Dictionnaire | vingt catégories et filtrage exact | `include/Dictionnaire.h` |
| Partie | logique d’une manche et gain unique | `include/Partie.h` |
| Score | meilleur total de session par nom et persistance | `include/Score.h` |
| Jeu | navigation, sessions et promotion différée | `include/Jeu.h` |
| Ecran | contrat abstrait non copiable | `include/Ecran.h` |
| EcranMenu | profil et nouvelle session | `include/EcranMenu.h` |
| EcranDifficulte | état des niveaux, sans sélection manuelle | `include/EcranDifficulte.h` |
| EcranCategories | vingt thèmes | `include/EcranCategories.h` |
| EcranPartie | clavier, mot, pendu et total | `include/EcranPartie.h` |
| EcranResultat | résultat, pénalité et annonce de promotion | `include/EcranResultat.h` |
| EcranReussite | fin du parcours et nouvelle session | `include/EcranReussite.h` |
| EcranScores | classement | `include/EcranScores.h` |
| EcranRegles | règles | `include/EcranRegles.h` |
| Bouton | interaction et dessin réutilisables | `include/Bouton.h` |

## Encapsulation

`include/Joueur.h`. Les compteurs et le score sont privés ; enregistrerResultat met à jour les séries et borne la pénalité.

## Constructeurs et recopie

`src/Joueur.cpp`. La copie comprend score, nombre de parties et séries. L’affectation par défaut conserve ces valeurs. Nouveau parcours affecte un nouveau Joueur, sans toucher au classement.

## Abstraction

`include/Ecran.h`. Ecran a deux méthodes virtuelles pures, un destructeur virtuel et copie/affectation interdites.

## Héritage

`include/EcranReussite.h`. EcranReussite est un Ecran : héritage simple. Les huit dérivées forment une hiérarchie.

## Polymorphisme

`src/Jeu.cpp`. Le pointeur de base emprunte un écran concret membre de Jeu. Les appels virtuels déclenchent ses méthodes override ; aucun transfert par valeur vers la base.

## Héritage multiple

`include/Bouton.h`. Bouton satisfait Interactif et Dessinable ; deux interfaces indépendantes avec destructeurs virtuels.

## Surcharge

`include/Partie.h`. Deux méthodes jouer, l’une pour char et l’autre pour string.

## Opérateurs

`src/Mot.cpp`. L’égalité compare les secrets ; l’affectation sert à réinitialiser le Mot. Pas d’arithmétique artificielle entre objets.

## Const et static

`include/Dictionnaire.h`. Constante de classe, méthodes de consultation const et nomCategorie statique.

## Durée de vie

`src/Jeu.cpp`. Jeu libère sa Partie. Les écrans membres vivent avec Jeu. Style libère une fois la texture du fond et la police avant CloseWindow.

## Progression

`src/Jeu.cpp`. Le verrou resultatTraite évite de traiter deux fois une fin de manche. Joueur compte les séries. Jeu possède le niveau courant unique : à trois victoires il avance, conserve total/statistiques et attend trois secondes sans bloquer la boucle ; NEXT peut démarrer immédiatement.

## Pénalité

`src/Joueur.cpp`. Défaites 2,4,6... : retrait min(100, score). Une victoire remet les défaites à zéro. Partie crédite le gain une seule fois ; le total après pénalité est proposé au classement, qui conserve le maximum historique.

## Graphisme et police

`src/Style.cpp`. Texture originale chargée une fois. Échelle max(largeurFenêtre/largeurImage, hauteurFenêtre/hauteurImage), identique sur les deux axes. Tous les textes utilisent la police chargée par le même service.

## Relations

Composition : Jeu possède ses huit écrans, Joueur, Dictionnaire, Niveau, Score et Partie ; Partie possède Mot et une copie de Niveau. Agrégation : Partie emprunte Joueur par référence. Association : Ecran référence Jeu et Jeu pointe vers l’écran actif. Dépendance : Dictionnaire reçoit Niveau ; les écrans utilisent Bouton et Style. Les séries ne sont pas dupliquées : elles sont dans Joueur. Niveau courant dans Jeu ; la copie de Niveau dans Partie décrit la manche passée pendant l’annonce du prochain niveau.

## Présentation à deux

Présenter les classes métier et les tests des trois victoires, puis les écrans polymorphiques et le décor. Expliquer pourquoi le classement ne diminue pas après une pénalité, pourquoi le résultat doit être traité une seule fois, et pourquoi le fondu/compte à rebours ne bloque pas la boucle de rendu.

## Tirage sans répétition

Dictionnaire vit aussi longtemps que Jeu. Chaque entrée a son drapeau utilise et chaque
couple thème/niveau son dernier indice. Le tirage filtre par longueur et disponibilité.
En fin de cycle, seul le groupe concerné est rouvert. Le dernier mot est écarté du
premier tirage sans être marqué comme utilisé. Il reste donc disponible ensuite.

## Indices limités par niveau

Niveau::getNombreIndicesMax donne 1, 2 ou 3. Partie possède le compteur indices
initialisé à zéro. indicesRestants est une consultation const. peutDemanderIndice
centralise les gardes (partie en cours, quota, au moins deux essais, case cachée).
demanderIndice révèle une seule case par Mot::revelerLettre, consomme un essai
et une utilisation, puis appelle la logique existante de fin de partie. L'interface
utilise la même garde : un bouton désactivé ne masque pas une autorisation métier.
Jeu construit une nouvelle Partie à chaque manche : le niveau copié apporte le bon
quota après une promotion, sans compteur dupliqué dans les écrans.

## Verrouillage et classement

Jeu n'expose plus de choix manuel de difficulté ni de mode libre. Son Niveau est
privé et consultable seulement par référence const ; seuls nouvelle session et
promotion le modifient. EcranDifficulte garde son rôle d'écran dérivé mais devient
une vue de progression. Le total initial de Joueur est 300. Partie ajoute toujours
le gain ; Jeu applique les séries et pénalités avant de proposer le total à Score.
