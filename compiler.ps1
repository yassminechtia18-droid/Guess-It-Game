param([string]$Compilateur='g++')
$ErrorActionPreference='Stop'
Push-Location $PSScriptRoot
try {
 New-Item -ItemType Directory -Force bin | Out-Null
 $options=@('-std=c++17','-Wall','-Wextra','-Wpedantic','-O2','-static','-Iinclude','-Ithird_party/raylib/include')
 $core=@('src/Joueur.cpp','src/Mot.cpp','src/Niveau.cpp','src/Dictionnaire.cpp','src/Partie.cpp','src/Score.cpp')
 $gui=@(Get-ChildItem src/Ecran*.cpp | ForEach-Object FullName)+@('src/Jeu.cpp','src/Interactif.cpp','src/Dessinable.cpp','src/Bouton.cpp','src/Style.cpp')
 $libs=@('-Lthird_party/raylib/lib','-lraylib','-lopengl32','-lgdi32','-lwinmm')
 & $Compilateur @options @core @gui src/main.cpp @libs -o bin/HangwomenIntelligent.exe
 if($LASTEXITCODE -ne 0){throw 'Compilation du jeu echouee'}
 & $Compilateur @options @core tests/logique.cpp -o bin/test_logique.exe
 if($LASTEXITCODE -ne 0){throw 'Compilation des tests echouee'}
 & $Compilateur @options @core @gui tests/interface.cpp @libs -o bin/test_interface.exe
 if($LASTEXITCODE -ne 0){throw 'Compilation du test graphique echouee'}
 & $Compilateur @options @core @gui tests/polymorphisme.cpp @libs -o bin/test_polymorphisme.exe
 if($LASTEXITCODE -ne 0){throw 'Compilation du test polymorphique echouee'}
 New-Item -ItemType Directory -Force bin/assets | Out-Null
 Copy-Item assets/* bin/assets -Recurse -Force
 & $Compilateur @options @core @gui tests/progression.cpp @libs -o bin/test_progression.exe
 if($LASTEXITCODE -ne 0){throw 'Compilation des tests progression echouee'}
 & ./bin/test_progression.exe
 if($LASTEXITCODE -ne 0){throw 'Tests progression echoues'}
 & ./bin/test_polymorphisme.exe
 if($LASTEXITCODE -ne 0){throw 'Test polymorphique echoue'}
 & ./bin/test_logique.exe
 if($LASTEXITCODE -ne 0){throw 'Tests logiques echoues'}
} finally { Pop-Location }
