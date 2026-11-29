# Projet de Prog. Objet. IMAC 2 - par Matthieu FARANDJIS

J'ai utilisé l'IA Gemini pour m'aider dans ce projet notamment pour mieux
comprendre ce qui était demandé, une relecture du code parfois, et m'aider sur la création de tests pour mes fonctions.<br>
J'ai veillé à respecter la consigne concernant l'usage de l'IA.<br>
<bR><br>

---

## 1. Architecture du projet

* `Vector.h` : Structure de vecteur 3D utilisée par `Frame3D`.
* `Frame3D.h` / `Frame3D.cpp` : Classe de base pour les trames de vecteurs de 3 `double` (Partie 1).
* `Frame.h` : Classe template générique `Frame<T, n>` avec mesure de qualité standard et booléenne, ainsi que l'exception `AddFrameException` (Partie 2).
* `MinimalFrame.h` : Classe template `MinimalFrame<T, n>` héritant de `Frame<T, n>` sans doublons (Partie 2.e).
* `PrimitiveFrame.h` : Fonction libre `turn_primitive`, classe template `PrimitiveFrame<n>` et exception `AddPrimitiveFrameException` (Partie 3).
* `fonctionsTests.h` / `fonctionsTests.cpp` : Fonctions de validation unitaire et d'application pour chaque question du sujet.
* `main.cpp` : Point d'entrée permettant d'exécuter les différents scénarios de test.

---

## 2. Compilation et exécution

# Ce projet a été développé à l'aide du logiciel CLion de Jetbrains en C++ 26.

Il est exécutable depuis le bouton Run 'project' de l'IDE.