# HANGWOMEN INTELLIGENT — progression et indices

Version finale-1.0. Sources de l'EXE livré dans HangwomenIntelligent_PRET_A_JOUER.
Les éditions précédentes sont conservées séparément.

## Jouer

Extraire tout HangwomenIntelligent_PRET_A_JOUER.zip puis lancer HangwomenIntelligent.exe.
Garder assets/ à côté du programme. Aucune installation Raylib, CMake ou Visual Studio
n'est nécessaire pour jouer. Windows x64, pilote OpenGL 3.3, fenêtre 1200 × 750.

## Tirage sans répétition

Les mots disponibles sont ceux du thème choisi et du niveau courant. Dans chaque groupe,
les trois mots passent une fois avant un nouveau cycle. Le dernier mot ne peut pas ouvrir
le cycle suivant. Changer de thème, abandonner une manche ou recommencer un parcours
ne vide pas les autres tirages. Fermer le programme efface cet historique en mémoire.
Le dictionnaire contient 180 orthographes distinctes. Les mots difficiles ont dix lettres.

## Progression

Chaque nouvelle session commence en FACILE avec 300 points. Les niveaux MOYEN et
DIFFICILE sont verrouillés. Le menu Progression des niveaux affiche leur état ;
aucune carte ne permet de changer de difficulté, même après déblocage.
La catégorie de mots reste libre : vingt thèmes, 180 entrées, trois par couple
thème/niveau (liste dans DICTIONNAIRE.md).

Trois victoires consécutives en facile débloquent moyen ; trois nouvelles victoires
en moyen débloquent difficile ; trois en difficile ouvrent les félicitations finales.
Une promotion remet la série de victoires à zéro et conserve total, thème et statistiques.
Une défaite remet la série de victoires à zéro ; une victoire remet les défaites à zéro.

NEXT lance une nouvelle partie au niveau courant. Lors d'une promotion, le niveau
suivant est déterminé automatiquement : NEXT le lance immédiatement ; sans clic,
la partie démarre après trois secondes, sans retour au menu.
Après la dernière étape, Nouveau parcours relance la session en facile.

## Score

Le capital initial est de 300 points. Les gains de victoire sont conservés, conformément
à la précision donnée pour cette révision :
gain = 100 × niveau (1 à 3) + 20 × essais restants − 10 × indices utilisés, minimum zéro.
Une défaite ne rapporte aucun point. Aux défaites 2, 4, 6… d'une série, retirer
100 points, sans passer sous zéro. Aux défaites 1, 3, 5… ne rien retirer.
Le message indique le retrait effectif si moins de 100 points restent.
Le résultat ne peut être compté qu'une fois.

Exemple sans victoire : 300 → défaite 300 → défaite 200 → défaite 200 → défaite 100.
Une victoire ajoute son gain et remet le compteur de défaites à zéro.
Le classement sauvegarde le meilleur total de session atteint après une partie
terminée, par nom. Un total inférieur ne remplace pas ce record.
Le fichier scores.txt de la livraison est vide. Un ancien fichier utilisateur n'est
jamais effacé automatiquement ; ses anciens records restent lisibles.

## Indices et essais

| Niveau | Longueur du mot | Essais | Utilisations d'indice par partie | Cases révélées par clic |
|---|---:|---:|---:|---:|
| Facile | 4 | 7 | 1 | 1 |
| Moyen | 7 | 8 | 2 | 1 |
| Difficile | 10 | 10 | 3 | 1 |

Chaque utilisation révèle exactement une case encore cachée et coûte exactement
un essai. Une lettre répétée n'entraîne pas de révélation supplémentaire : les indices
révèlent des positions, tandis qu'un clic sur le clavier révèle toutes les occurrences.
Les cases déjà découvertes sont toujours ignorées.
Au quota, après la fin de partie ou avec moins de deux essais, le bouton est désactivé.
La règle existante exigeant deux essais est conservée : on ne dépense pas le dernier.
Le compteur visible indique les indices restants sur le maximum autorisé.
Chaque nouvelle partie réinitialise ce compteur, y compris après une promotion.
Un indice peut révéler la dernière case et provoquer la victoire.

Une mauvaise lettre ou un mot incorrect coûte un essai ; un doublon ne coûte rien.
Pour proposer le mot complet : taper puis Entrée. Les mots utilisent A–Z sans accents.

## Sessions

Nouvelle partie au menu permet de choisir un autre thème en conservant le niveau et
le total. Remplacer une partie inachevée interrompt la série de victoires sans effacer
les défaites. Nouveau parcours ou changement de nom démarre une session en facile,
avec 300 points et les compteurs à zéro. La session reste en mémoire ; seul le classement
persiste après fermeture. Utiliser un dossier accessible en écriture et une seule instance.

## Police : comportement réel

Tous les textes et boutons passent par Style et utilisent la même police.
Le programme cherche d'abord assets/fonts/TimesNewRoman.ttf si un fichier
distribuable sous licence a été fourni, puis %WINDIR%/Fonts/times.ttf.
Il utilise donc la vraie Times New Roman sur un PC Windows où elle est installée.
Si elle manque, Tinos, police serif fournie sous licence OFL, est chargée sans
configuration. Tinos est une police distincte : ce n'est pas Times New Roman.
Si même cet asset a été supprimé, la police intégrée Raylib évite un blocage.

Times New Roman a été réellement testée sur ce PC. Son fichier Windows n'est
pas redistribué dans l'archive : un téléchargement public ne donne pas ce droit.
Microsoft : https://learn.microsoft.com/en-us/typography/fonts/font-faq
Tinos : https://github.com/googlefonts/tinos — licence fournie dans assets/fonts/.

## Compilation et étude

Visual Studio 2022 : File > Open > Folder pour consulter les sources ; ouvrir
HangwomenIntelligent.sln pour compiler avec Desktop development with C++, MSVC v143
et le SDK Windows. Release | x64, Build Solution, puis Ctrl+F5. Raylib locale,
runtime /MT et copie de assets/ sont configurés. La compilation MSVC n'est pas
testée ici ; le binaire livré est compilé avec MinGW.

Méthode effectivement testée avec w64devkit x64 (GCC 16.2.0) :

    cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
    cmake --build build -j 4
    ctest --test-dir build --output-on-failure
    .\build\HangwomenIntelligent.exe

Raylib est reconstruite depuis third_party/raylib-source ; aucun téléchargement.
Le script compiler.ps1 est l'alternative MinGW avec bibliothèque locale :

    .\compiler.ps1 -Compilateur C:\outils\w64devkit\bin\g++.exe

Il compile le jeu et les quatre bancs de tests, copie les assets dans bin/ et
exécute logique, polymorphisme et progression. Le test graphique s'exécute
séparément depuis un dossier vide : test_interface.exe. Option de test
--sans-police-systeme : vérifie le secours Tinos sans modifier Windows.

## Architecture

include/ et src/ : huit écrans, classes métier et composants ; tests/ : tests.
EXPLICATION_POO.md et UML.md : architecture, notions et relations.
RAPPORT_TESTS.md et verification/ : preuves de cette version.
VERSION.txt et CONTENU_SHA256.txt : version et intégrité des fichiers livrés.
