# HANGWOMEN INTELLIGENT

## Vérifications sur Windows x64

La compilation Release C++17 avec CMake et MinGW GCC 16.2 a produit le jeu et les quatre exécutables de test. Raylib 5.5 est compilée et liée statiquement. Les avertissements de jar_mod.h proviennent de la bibliothèque tierce.

- Le test logique valide 22 450 contrôles. Il vérifie le dictionnaire, les longueurs 4/7/10, les tentatives 7/8/10, les indices 1/2/3, les lettres répétées, les propositions et la sauvegarde.
- Le test des cycles entrelace 90 tirages pour chacun des 60 couples thème/niveau, soit 5 400 tirages et 1 800 cycles. Chaque bloc de trois est distinct. Les transitions entre deux cycles excluent le dernier mot du premier tirage. Les 180 entrées du dictionnaire ont des orthographes distinctes.
- Le test de progression valide 185 contrôles, dont les mots des neuf manches gagnées, les deux promotions, l’écran final, les séries, les gains, le capital de 300, les pénalités et la borne zéro.
- Le test de polymorphisme valide 5 contrôles et 13 assertions à la compilation.
- Les trois tests CTest passent. Le test graphique indépendant valide 840 contrôles avec Times New Roman et 840 avec Tinos. Il simule des clics et des frappes, visite les huit écrans, les 20 thèmes et les trois niveaux, teste NEXT, les boutons bloqués et les indices après promotion. Les captures proviennent du banc graphique utilisant les écrans du jeu.
- L’exécutable du ZIP extrait a tourné pendant 60 images avec un PATH limité à Windows et un répertoire courant distinct. La capture du menu, les imports et les journaux figurent dans verification/. Les fichiers extraits sont comparés par empreinte SHA-256 aux originaux.
- La solution Visual Studio référence les fichiers locaux. La compilation avec MSVC et l’essai sur un second ordinateur vierge n’ont pas été réalisés. Un pilote OpenGL 3.3 est requis. Les cycles sont en mémoire et le classement est local.

Empreinte SHA-256 du jeu livré

f6235d7065917208692bd3b5a50d42c1b6c93677a7bf46d8fc4d0cacf8e276dd
