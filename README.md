# SSB Engine

SSB Engine regroupe un éditeur de scènes 3D et un runtime C++ intégrant les systèmes de scène, rendu, physique, animation, IA, audio, événements, tâches, ressources et plateforme.

## Compiler sous Windows

Prérequis : CMake 3.24 ou plus récent, Visual Studio avec la charge de travail C++, et Windows SDK.

```powershell
cmake -S . -B build
cmake --build build --config Debug
cmake --build build --config Release
```

L'exécutable de l'éditeur est généré dans `build/Debug` ou `build/Release`. CMake déploie les DLL nécessaires et les ressources de démarrage à côté de l'exécutable. L'application utilise le sous-système Windows, sans console attachée.

Pour produire l'archive Windows x64 distribuable après compilation :

```powershell
powershell -ExecutionPolicy Bypass -File Tools/package-windows.ps1 -Configuration Release
```

Le paquet se trouve dans `out/SSBEngine-Windows-x64.zip`. Il contient l'éditeur, les DLL déployées, les ressources et la documentation. Sur un autre PC, installez le Microsoft Visual C++ 2015–2022 Redistributable x64 si le runtime signale une DLL VCRUNTIME ou MSVCP absente.

## Démarrage et projet

Lancez `SSBEditor.exe` pour ouvrir le gestionnaire de projets. Créez un projet dans un nouveau dossier ou sélectionnez son fichier `.ssbproject`. Le titre de la fenêtre affiche alors le nom du projet. Les nouveaux projets contiennent les dossiers `Scenes`, `Source`, `Config` et `Assets`, avec une scène de départ comprenant un sol, un joueur, une caméra de jeu, un soleil directionnel et un modèle de caisse.

Utilisez **Content Browser > Import 3D Model** pour importer un modèle et **Export Selected Model** pour exporter une ressource en OBJ, FBX, glTF/GLB, DAE, STL ou PLY. Assimp 6.0.6 est fourni dans `Librairies/assimp`. Les formats d'import et d'export activés sont configurés par CMake.

Pour les images, suivez [la documentation des textures](Docs/TEXTURES.md). Pour les scripts C++ natifs, consultez [la documentation des scripts](Docs/CPP_SCRIPTS.md).

## Éditeur et dispositions

Les menus **File**, **Edit**, **View**, **Window** et **Help** proposent les commandes de scène, de sélection, d'affichage des panneaux, de disposition et d'aide. Le menu **Window** permet d'enregistrer, restaurer ou réinitialiser la disposition. Celle-ci est sauvegardée automatiquement dans les préférences de l'utilisateur Windows; chaque compte Windows conserve ainsi son propre espace de travail. Les panneaux se déplacent par glisser-déposer et peuvent être ancrés au centre ou sur les quatre côtés d'une zone.

Le panneau **Scripts** parcourt les fichiers C++ du projet, ouvre un fichier dans Visual Studio, crée un nouveau script et associe une classe native à l'objet sélectionné. Le panneau **Content Browser** gère les ressources du projet.

## Runtime

- Les événements SDL et l'input atteignent le runtime embarqué. Les événements tactiles SDL3 exposent les contacts multipoints, le tap, le double-tap, le panoramique, le pincement, le joystick virtuel et les boutons virtuels.
- Les paramètres de physique de scène définissent la gravité, le pas fixe et le budget de sous-étapes. Les composants règlent corps rigides, masse, gravité, amortissement, collisions, déclencheurs, friction et restitution.
- Le contrôleur de personnage utilise WASD et Espace, ainsi que les entrées tactiles de déplacement et de saut. Le runtime gère les contacts 3D boîte/sphère et les contacts 2D boîte/cercle.
- Le rendu prend en charge couleurs de base, matériaux, textures albédo et lumières directionnelles, ponctuelles et spots. Les marqueurs de caméra et de lumière sont visibles dans le viewport.
- L'animation prend en charge mouvements procéduraux et clips à clés, interpolation, boucle, vitesse de lecture, pause et fondus enchaînés.
- L'IA fournit déplacement dirigé (seek/arrive/flee), perception, tableau noir, patrouille, garde, errance et navigation sur grille avec A*.
- Les systèmes audio et de tâches respectent le cycle de vie du runtime. Les métriques de base comprennent temps de trame, FPS et temps maximal.
- La couche Core expose des services Runtime (engine, scène, input, événements, physique, IA, animation, audio, tâches, rendu, ressources et plateforme).

Les collisions capsule, cylindre et maillage emploient actuellement des approximations sphériques ou boîte. Le moteur de rendu OpenGL ne fournit pas de lancer de rayons matériel. Un paquet Android nécessite encore un toolchain SDL3 Android et la configuration de build spécifique.

## Documentation complémentaire

- [Textures et matériaux](Docs/TEXTURES.md)
- [Scripts C++ natifs](Docs/CPP_SCRIPTS.md)
- [Menus, panneaux et dispositions](Docs/EDITEUR.md)
