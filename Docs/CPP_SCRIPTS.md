# Scripts C++ natifs

Le panneau **Scripts** parcourt les fichiers C++ du dossier `Source` du projet. Il permet de créer un script natif, de l'ouvrir dans Visual Studio et d'associer une classe à l'objet sélectionné. Le navigateur de contenu propose aussi la création rapide d'un script.

## Cycle de vie dans le runtime

Une classe de script dérive de `SSB::Scripting::NativeScript` et implémente les rappels `OnCreate`, `OnUpdate` et `OnDestroy`. Le runtime crée une instance pour chaque entité active portant le nom d'une classe enregistrée.

1. Ajoutez le fichier `.cpp` créé au projet CMake de l'application de jeu qui héberge SSB Engine.
2. Incluez son fichier d'en-tête dans le code de démarrage.
3. Enregistrez la classe auprès de `Engine::GetScriptSystem()` avant les mises à jour du runtime. Le fichier généré contient le code d'enregistrement à adapter.
4. Dans l'inspecteur ou le panneau **Scripts**, associez la classe à l'objet. Le nom doit correspondre exactement au nom enregistré.
5. Compilez et lancez l'application hôte. `OnCreate` est appelé une fois, `OnUpdate` à chaque tick et `OnDestroy` quand l'entité ou le runtime est supprimé.

Les scènes sauvegardent le nom de classe associé. Elles ne compilent pas de code natif arbitraire quand on appuie sur Play : le script doit être compilé et enregistré dans l'application hôte. L'éditeur essaie d'ouvrir Visual Studio installé sur Windows et utilise l'association de fichiers du système en solution de repli.

Les rappels reçoivent l'engine, l'entité et le temps écoulé. Utilisez les API publiques de `SSB/Engine/Engine.h`. Ne conservez pas une référence `SceneEntity&` après le retour du rappel, car l'entité peut être détruite lors d'un changement de scène. Évitez les tâches longues dans `OnUpdate`; utilisez le système de tâches pour les travaux en arrière-plan.

## Fichiers et documentation

- Les scripts du jeu sont rangés dans `Source/Scripts`.
- L'API du runtime se trouve sous `Source/Runtime`.
- Le panneau **Scripts** affiche les `.cpp`, `.cc`, `.cxx`, `.h`, `.hpp` et `.hh` trouvés sous `Source`.
- L'association à un objet inscrit la classe dans la scène; elle ne remplace pas l'enregistrement C++ dans l'application hôte.
