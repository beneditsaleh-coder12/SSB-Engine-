# Textures et matériaux

1. Dans le **Content Browser**, choisissez **Import Texture** puis sélectionnez un fichier PNG, JPG/JPEG, BMP, TGA ou WebP.
2. L'image est copiée dans `Assets/Textures` du projet actif.
3. Faites glisser l'image depuis la liste des ressources jusqu'au champ **Drop Albedo Texture Here** de l'inspecteur de l'objet sélectionné.

La texture albédo est utilisée avec la couleur de base et l'éclairage dans le viewport de scène et dans le runtime de jeu. Les UV du premier canal des modèles importés sont conservés. Les primitives cube, plan, sphère, cylindre, cône et capsule possèdent aussi des coordonnées UV.

Les scènes enregistrent les chemins de texture relativement à la racine du projet lorsque c'est possible, afin que les ressources suivent le projet lorsqu'il est déplacé. Le cache détecte les modifications de date des fichiers et libère les textures OpenGL avant la fermeture du contexte graphique.

Le matériau expose actuellement la carte albédo. Les cartes séparées de normale, métal, rugosité, occlusion et émission, ainsi que la compression et le streaming des mipmaps, ne sont pas encore disponibles dans l'éditeur.
