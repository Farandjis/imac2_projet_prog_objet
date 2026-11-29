//
// Created by Matthieu on 26/11/2026.
//


#include <iostream>
#include <cmath>
#include "Frame3D.h"
#include "Frame.h"
#include "fonctionsTests.h"

#include "MinimalFrame.h"
#include "PrimitiveFrame.h"

int test_p1f() {
    Frame3D f1;

    // 1. On remplit notre cadre avec deux vecteurs très simples
    std::vector<double> vec1 = {1.0, 0.0, 0.0}; // Axe X
    std::vector<double> vec2 = {0.0, 1.0, 0.0}; // Axe Y

    f1.add(vec1);
    f1.add(vec2);

    std::cout << "=== TESTS DE LA MESURE DE QUALITE ===" << std::endl;

    // --- TEST 1 : Un vecteur parfait ---
    // Ce vecteur est identique à vec1, l'alignement est total.
    std::vector<double> cible_parfaite = {1.0, 0.0, 0.0};
    double res1 = f1.quality_measure(cible_parfaite);

    std::cout << "\nTest 1 (Cible alignee sur X) : " << res1 << std::endl;
    std::cout << "-> Attendu : 1.0 (car l'angle est de 0 degre, cos(0) = 1)" << std::endl;


    // --- TEST 2 : Un vecteur intermédiaire ---
    // Ce vecteur pointe à 45 degrés (pile entre X et Y).
    std::vector<double> cible_diagonale = {1.0, 1.0, 0.0};
    double res2 = f1.quality_measure(cible_diagonale);

    std::cout << "\nTest 2 (Cible a 45 degres) : " << res2 << std::endl;
    std::cout << "-> Attendu : ~0.707 (ce qui correspond a 1/sqrt(2), le cosinus de 45 degres)" << std::endl;


    // --- TEST 3 : Le vecteur de ton énoncé (Question h) ---
    // Ton énoncé demande de tester avec [1/sqrt(3), 1/sqrt(3), 1/sqrt(3)]
    std::vector<double> cible_enonce = {1.0/sqrt(3.0), 1.0/sqrt(3.0), 1.0/sqrt(3.0)};
    double res3 = f1.quality_measure(cible_enonce);

    std::cout << "\nTest 3 (Vecteur de l'enonce) : " << res3 << std::endl;
    std::cout << "-> Attendu : ~0.577 (soit 1/sqrt(3))" << std::endl;

    return 0;
}


void test_p1h() {
    std::cout << "--- Initialisation des trames ---" << std::endl;

    Frame3D f1;
    std::vector<double> v1_1 = {1.0, 0.0, 0.0};   f1.add(v1_1);
    std::vector<double> v1_2 = {-1.0, 0.0, 0.0};  f1.add(v1_2);
    std::vector<double> v1_3 = {0.0, 1.0, 0.0};   f1.add(v1_3);
    std::vector<double> v1_4 = {0.0, -1.0, 0.0};  f1.add(v1_4);
    std::vector<double> v1_5 = {0.0, 0.0, 1.0};   f1.add(v1_5);
    std::vector<double> v1_6 = {0.0, 0.0, -1.0};  f1.add(v1_6);

    Frame3D f2;
    std::vector<double> v2_1 = {1.0, 0.0, 0.0}; f2.add(v2_1);
    std::vector<double> v2_2 = {0.0, 1.0, 0.0}; f2.add(v2_2);
    std::vector<double> v2_3 = {0.0, 0.0, 1.0}; f2.add(v2_3);
    std::vector<double> v2_4 = {-1.0/sqrt(3.0), -1.0/sqrt(3.0), -1.0/sqrt(3.0)}; f2.add(v2_4);

    Frame3D f3 = f1 + f2;

    std::vector<double> cible1 = {1.0/sqrt(3.0), 1.0/sqrt(3.0), 1.0/sqrt(3.0)};
    std::vector<double> cible2 = {1.0 - 1.0/sqrt(3.0), -1.0/sqrt(3.0), -1.0/sqrt(3.0)};

    std::cout << "\n=== EVALUATION SUR LA CIBLE 1 ===" << std::endl;
    std::cout << "F1 -> Qualite : " << f1.quality_measure(cible1)
              << " | Normalisee : " << f1.quality_measure(cible1) / f1.size() << std::endl;
    std::cout << "F2 -> Qualite : " << f2.quality_measure(cible1)
              << " | Normalisee : " << f2.quality_measure(cible1) / f2.size() << std::endl;
    std::cout << "F3 -> Qualite : " << f3.quality_measure(cible1)
              << " | Normalisee : " << f3.quality_measure(cible1) / f3.size() << std::endl;

    std::cout << "\n=== EVALUATION SUR LA CIBLE 2 ===" << std::endl;
    std::cout << "F1 -> Qualite : " << f1.quality_measure(cible2)
              << " | Normalisee : " << f1.quality_measure(cible2) / f1.size() << std::endl;
    std::cout << "F2 -> Qualite : " << f2.quality_measure(cible2)
              << " | Normalisee : " << f2.quality_measure(cible2) / f2.size() << std::endl;
    std::cout << "F3 -> Qualite : " << f3.quality_measure(cible2)
              << " | Normalisee : " << f3.quality_measure(cible2) / f3.size() << std::endl;

    /*
     * https://www.ultralytics.com/fr/glossary/normalization
     * "La normalisation consiste à remettre les valeurs numériques à une échelle commune afin qu’aucune caractéristique
     * ne domine un modèle en raison de son unité"
     *
     *Ici la caratéristique qui domine, c'est la taille de la frame (le nombre de vecteur).
     *
     * Nous remarquons que pour la cible 1, la qualité de F1 F2 sont égaux, sauf sur la version normalisé où c'est F2 qui domine.
     * Même constat pour la cible 2, où F3 normalisé est loins derrière alors que c'était pareil pour F1 quand c'était non normalisé
     *
     * La version normalisé, sur une échelle commune aux trois Frame, nous montre vraiment quel est Frame est la meilleur
     */
}

void test_p2_quality_measure() {
    std::cout << "\n=============================================" << std::endl;
    std::cout << "--- TESTS PARTIE 2 : TEMPLATE FRAME<T, n> ---" << std::endl;
    std::cout << "=============================================\n" << std::endl;

    // On recrée F1 de la partie 1, mais avec la classe générique
    Frame<double, 3> f1_gen;
    std::vector<double> v1_1 = {1.0, 0.0, 0.0};   f1_gen.add(v1_1);
    std::vector<double> v1_2 = {-1.0, 0.0, 0.0};  f1_gen.add(v1_2);
    std::vector<double> v1_3 = {0.0, 1.0, 0.0};   f1_gen.add(v1_3);
    std::vector<double> v1_4 = {0.0, -1.0, 0.0};  f1_gen.add(v1_4);
    std::vector<double> v1_5 = {0.0, 0.0, 1.0};   f1_gen.add(v1_5);
    std::vector<double> v1_6 = {0.0, 0.0, -1.0};  f1_gen.add(v1_6);

    // On recrée F2 de la partie 1, avec la classe générique
    Frame<double, 3> f2_gen;
    std::vector<double> v2_1 = {1.0, 0.0, 0.0}; f2_gen.add(v2_1);
    std::vector<double> v2_2 = {0.0, 1.0, 0.0}; f2_gen.add(v2_2);
    std::vector<double> v2_3 = {0.0, 0.0, 1.0}; f2_gen.add(v2_3);
    std::vector<double> v2_4 = {-1.0/sqrt(3.0), -1.0/sqrt(3.0), -1.0/sqrt(3.0)}; f2_gen.add(v2_4);

    // Les mêmes cibles que dans la partie 1
    std::vector<double> cible1 = {1.0/sqrt(3.0), 1.0/sqrt(3.0), 1.0/sqrt(3.0)};
    std::vector<double> cible2 = {1.0 - 1.0/sqrt(3.0), -1.0/sqrt(3.0), -1.0/sqrt(3.0)};

    std::cout << "--- Cible 1 : Comparaison des scores ---" << std::endl;
    std::cout << "Attendu (F1) : 0.57735  |  Obtenu : " << f1_gen.quality_measure(cible1) << std::endl;
    std::cout << "Attendu (F2) : 0.57735  |  Obtenu : " << f2_gen.quality_measure(cible1) << std::endl;

    std::cout << "\n--- Cible 2 : Comparaison des scores ---" << std::endl;
    std::cout << "Attendu (F1) : 0.627963 |  Obtenu : " << f1_gen.quality_measure(cible2) << std::endl;
    std::cout << "Attendu (F2) : 0.459701 |  Obtenu : " << f2_gen.quality_measure(cible2) << std::endl;

    std::cout << "\n(Si les resultats 'Attendu' et 'Obtenu' sont identiques, ta boucle for de dimension n est validee !)\n" << std::endl;
}

void test_comparaison_frame3d_vs_frame() {
    std::cout << "\n=== TEST COMPARATIF : Frame3D vs Frame<double, 3> ===" << std::endl;

    // 1. On instancie les deux versions
    Frame3D f_ancienne;
    Frame<double, 3> f_nouvelle;

    // 2. On crée quelques vecteurs de test
    std::vector<double> vec1 = {1.5, -2.0, 3.1};
    std::vector<double> vec2 = {4.0, 0.5, -1.0};
    std::vector<double> vec3 = {-0.5, 2.2, 5.0};

    // 3. On les ajoute aux DEUX cadres
    f_ancienne.add(vec1);
    f_ancienne.add(vec2);
    f_ancienne.add(vec3);

    f_nouvelle.add(vec1);
    f_nouvelle.add(vec2);
    f_nouvelle.add(vec3);

    // 4. On crée un vecteur cible pour tester la mesure de qualité
    std::vector<double> cible = {2.0, 2.0, 2.0};

    // 5. On calcule avec les deux méthodes
    double resultat_ancien = f_ancienne.quality_measure(cible);
    double resultat_nouveau = f_nouvelle.quality_measure(cible);

    // 6. On affiche le face-à-face
    std::cout << "Resultat avec Frame3D (ancienne methode) : " << resultat_ancien << std::endl;
    std::cout << "Resultat avec Frame (nouvelle methode)   : " << resultat_nouveau << std::endl;

    if (std::abs(resultat_ancien - resultat_nouveau) < 0.000001) {
        std::cout << "-> SUCCES : Les deux classes fonctionnent EXACTEMENT pareil !" << std::endl;
    } else {
        std::cout << "-> ERREUR : Il y a une difference de calcul." << std::endl;
    }
}

void test_p2_bool() {
    std::cout << "\n=======================================================" << std::endl;
    std::cout << "--- TESTS PARTIE 2.c : FRAME<bool, n> (6D et 8D) ---" << std::endl;
    std::cout << "=======================================================\n" << std::endl;

    // --- TEST 1 : En 6 dimensions (n = 6) ---
    Frame<bool, 6> f_bool_6d;

    std::vector<bool> d1 = {true, false, true, true, false, false};  // {0, 2, 3}
    std::vector<bool> d2 = {true, true, false, true, true, false};   // {0, 1, 3, 4}
    std::vector<bool> d3 = {false, false, false, false, false, true}; // {5}

    f_bool_6d.add(d1);
    f_bool_6d.add(d2);
    f_bool_6d.add(d3);

    std::vector<bool> cible_6d = {true, true, false, true, false, false}; // {0, 1, 3}
    // d1 vs cible : inter = {0, 3} (2), union = {0, 1, 2, 3} (4) -> 2/4 = 0.5
    // d2 vs cible : inter = {0, 1, 3} (3), union = {0, 1, 3, 4} (4) -> 3/4 = 0.75
    // d3 vs cible : inter = {} (0), union = {0, 1, 3, 5} (4) -> 0/4 = 0.0
    std::cout << "Test 1 (Dimension 6) -> Attendu : 0.75 | Obtenu : "
              << f_bool_6d.quality_measure_bool(cible_6d) << std::endl;


    // --- TEST 2 : En 8 dimensions (n = 8) ---
    Frame<bool, 8> f_bool_8d;

    std::vector<bool> v1 = {true, false, false, false, true, false, false, true};  // {0, 4, 7}
    std::vector<bool> v2 = {false, true, true, false, false, true, true, false};   // {1, 2, 5, 6}

    f_bool_8d.add(v1);
    f_bool_8d.add(v2);

    std::vector<bool> cible_8d = {true, false, false, false, false, false, false, true}; // {0, 7}
    // v1 vs cible : inter = {0, 7} (2), union = {0, 4, 7} (3) -> 2/3 = 0.666667
    // v2 vs cible : inter = {} (0), union = 6 -> 0.0
    std::cout << "Test 2 (Dimension 8) -> Attendu : ~0.666667 | Obtenu : "
              << f_bool_8d.quality_measure_bool(cible_8d) << std::endl;
}

void test_p2d() {
    std::cout << "\n=== TEST PARTIE 2.d : AddFrameException ===" << std::endl;
    Frame<double, 3> f;
    std::vector<double> mauvais_vecteur = {1.0, 2.0}; // Taille 2 au lieu de 3

    try {
        f.add(mauvais_vecteur);
    } catch (const AddFrameException& e) {
        std::cerr << e.what() << std::endl;
        std::exit(EXIT_FAILURE);
    }

    // test réussit, ça dit bien : Erreur : la taille du vecteur (2) ne correspond pas a la dimension du frame (3).
}

void test_p2e() {
    std::cout << "\n=======================================================" << std::endl;
    std::cout << "--- TESTS PARTIE 2.e : MINIMALFRAME (SANS DOUBLONS) ---" << std::endl;
    std::cout << "=======================================================\n" << std::endl;

    // --- TEST 1 : Ajout manuel avec doublons ---
    MinimalFrame<double, 3> mf1;
    std::vector<double> v1 = {1.0, 0.0, 0.0};
    std::vector<double> v2 = {0.0, 1.0, 0.0};
    std::vector<double> v1_bis = {1.0, 0.0, 0.0}; // Doublon exact de v1

    mf1.add(v1);
    mf1.add(v2);
    mf1.add(v1_bis); // Doit être ignoré !

    std::cout << "Test 1 (Ajout avec doublon) -> Taille attendue : 2 | Obtenue : "
              << mf1.size() << std::endl;


    // --- TEST 2 : Conversion depuis un Frame classique contenant des doublons ---
    Frame<double, 3> f_avec_doublons;
    std::vector<double> v3 = {0.0, 0.0, 1.0};

    f_avec_doublons.add(v1);
    f_avec_doublons.add(v2);
    f_avec_doublons.add(v1); // Doublon
    f_avec_doublons.add(v3);
    f_avec_doublons.add(v2); // Doublon

    std::cout << "\nTaille du Frame classique (avec doublons) : " << f_avec_doublons.size() << " (attendu : 5)" << std::endl;

    // Appel de ton constructeur de conversion
    MinimalFrame<double, 3> mf2(f_avec_doublons);

    std::cout << "Test 2 (Apres conversion en MinimalFrame) -> Taille attendue : 3 | Obtenue : "
              << mf2.size() << std::endl;


    // --- TEST 3 : Vérification des méthodes héritées ---
    std::vector<double> cible = {1.0, 0.0, 0.0};
    std::cout << "\nTest 3 (Mesure de qualite heritee) -> Attendu : 1.0 | Obtenu : "
              << mf2.quality_measure(cible) << std::endl;

}

void test_p2f() {
    std::cout << "\n=============================================" << std::endl;
    std::cout << "--- TESTS PARTIE 2 : TEMPLATE FRAME<T, n> ---" << std::endl;
    std::cout << "=============================================\n" << std::endl;

    // On recrée F1 de la partie 1, mais avec la classe générique
    Frame<double, 3> f1_gen;
    std::vector<double> v1_1 = {1.0, 0.0, 0.0};   f1_gen.add(v1_1);
    std::vector<double> v1_2 = {-1.0, 0.0, 0.0};  f1_gen.add(v1_2);
    std::vector<double> v1_3 = {0.0, 1.0, 0.0};   f1_gen.add(v1_3);
    std::vector<double> v1_4 = {0.0, -1.0, 0.0};  f1_gen.add(v1_4);
    std::vector<double> v1_5 = {0.0, 0.0, 1.0};   f1_gen.add(v1_5);
    std::vector<double> v1_6 = {0.0, 0.0, -1.0};  f1_gen.add(v1_6);

    // On recrée F2 de la partie 1, avec la classe générique
    Frame<double, 3> f2_gen;
    std::vector<double> v2_1 = {1.0, 0.0, 0.0}; f2_gen.add(v2_1);
    std::vector<double> v2_2 = {0.0, 1.0, 0.0}; f2_gen.add(v2_2);
    std::vector<double> v2_3 = {0.0, 0.0, 1.0}; f2_gen.add(v2_3);
    std::vector<double> v2_4 = {-1.0/sqrt(3.0), -1.0/sqrt(3.0), -1.0/sqrt(3.0)}; f2_gen.add(v2_4);

    Frame<double, 3> f3_gen = f1_gen + f2_gen;

    // Les mêmes cibles que dans la partie 1
    std::vector<double> cible1 = {1.0/sqrt(3.0), 1.0/sqrt(3.0), 1.0/sqrt(3.0)};
    std::vector<double> cible2 = {1.0 - 1.0/sqrt(3.0), -1.0/sqrt(3.0), -1.0/sqrt(3.0)};

    std::cout << "--- Cible 1 : Comparaison des scores ---" << std::endl;
    std::cout << "Attendu (F1) : 0.57735  |  Obtenu : " << f1_gen.quality_measure(cible1) << std::endl;
    std::cout << "Attendu (F2) : 0.57735  |  Obtenu : " << f2_gen.quality_measure(cible1) << std::endl;
    std::cout << "f3 Obtenu : " << f3_gen.quality_measure(cible1) << std::endl;

    std::cout << "\n--- Cible 2 : Comparaison des scores ---" << std::endl;
    std::cout << "Attendu (F1) : 0.627963 |  Obtenu : " << f1_gen.quality_measure(cible2) << std::endl;
    std::cout << "Attendu (F2) : 0.459701 |  Obtenu : " << f2_gen.quality_measure(cible2) << std::endl;
    std::cout << "f3 Obtenu : " << f3_gen.quality_measure(cible2) << std::endl;

    std::cout << "\n(Si les resultats 'Attendu' et 'Obtenu' sont identiques, ta boucle for de dimension n est validee !)\n" << std::endl;

    std::cout << "\n\n testons maintenant avec minimal frame\n\n" << std::endl;


    MinimalFrame<double, 3> minf1_gen = MinimalFrame(f1_gen);
    MinimalFrame<double, 3> minf2_gen = MinimalFrame(f2_gen);
    MinimalFrame<double, 3> minf3_gen = MinimalFrame(f3_gen);

    std::cout << "--- Cible 1 : Comparaison des scores ---" << std::endl;
    std::cout << "Attendu (F1) : 0.57735  |  Obtenu : " << minf1_gen.quality_measure(cible1) / minf1_gen.size()<< std::endl;
    std::cout << "Attendu (F2) : 0.57735  |  Obtenu : " << minf2_gen.quality_measure(cible1)  / minf2_gen.size() << std::endl;
    std::cout << "(F3) Obtenu : " << minf3_gen.quality_measure(cible1)  / minf3_gen.size() << std::endl;

    std::cout << "\n--- Cible 2 : Comparaison des scores ---" << std::endl;
    std::cout << "Attendu (F1) : 0.627963 |  Obtenu : " << minf1_gen.quality_measure(cible2)  / minf1_gen.size() << std::endl;
    std::cout << "Attendu (F2) : 0.459701 |  Obtenu : " << minf2_gen.quality_measure(cible2)  / minf2_gen.size() << std::endl;
    std::cout << "(F3)Obtenu : " << minf3_gen.quality_measure(cible2)  / minf3_gen.size() << std::endl;

    std::cout << "\n(Si les resultats 'Attendu' et 'Obtenu' sont identiques, ta boucle for de dimension n est validee !)\n" << std::endl;

Frame<float, 3> f1_f;
    std::vector<float> fl1_1 = {1.0f, 0.0f, 0.0f};   f1_f.add(fl1_1);
    std::vector<float> fl1_2 = {-1.0f, 0.0f, 0.0f};  f1_f.add(fl1_2);
    std::vector<float> fl1_3 = {0.0f, 1.0f, 0.0f};   f1_f.add(fl1_3);
    std::vector<float> fl1_4 = {0.0f, -1.0f, 0.0f};  f1_f.add(fl1_4);
    std::vector<float> fl1_5 = {0.0f, 0.0f, 1.0f};   f1_f.add(fl1_5);
    std::vector<float> fl1_6 = {0.0f, 0.0f, -1.0f};  f1_f.add(fl1_6);

    Frame<float, 3> f2_f;
    std::vector<float> fl2_1 = {1.0f, 0.0f, 0.0f}; f2_f.add(fl2_1);
    std::vector<float> fl2_2 = {0.0f, 1.0f, 0.0f}; f2_f.add(fl2_2);
    std::vector<float> fl2_3 = {0.0f, 0.0f, 1.0f}; f2_f.add(fl2_3);
    std::vector<float> fl2_4 = {-1.0f/std::sqrt(3.0f), -1.0f/std::sqrt(3.0f), -1.0f/std::sqrt(3.0f)}; f2_f.add(fl2_4);

    Frame<float, 3> f3_f = f1_f + f2_f;

    MinimalFrame<float, 3> mf1_f(f1_f);
    MinimalFrame<float, 3> mf2_f(f2_f);
    MinimalFrame<float, 3> mf3_f(f3_f);

    std::vector<float> cible1_f = {1.0f/std::sqrt(3.0f), 1.0f/std::sqrt(3.0f), 1.0f/std::sqrt(3.0f)};
    std::vector<float> cible2_f = {1.0f - 1.0f/std::sqrt(3.0f), -1.0f/std::sqrt(3.0f), -1.0f/std::sqrt(3.0f)};

    std::cout << "\n--- [FLOAT] CIBLE 1 ---" << std::endl;
    std::cout << "MF1 -> Brute : " << mf1_f.quality_measure(cible1_f) << " | Norm : " << mf1_f.quality_measure(cible1_f) / mf1_f.size() << std::endl;
    std::cout << "MF2 -> Brute : " << mf2_f.quality_measure(cible1_f) << " | Norm : " << mf2_f.quality_measure(cible1_f) / mf2_f.size() << std::endl;
    std::cout << "MF3 -> Brute : " << mf3_f.quality_measure(cible1_f) << " | Norm : " << mf3_f.quality_measure(cible1_f) / mf3_f.size() << std::endl;

    std::cout << "\n--- [FLOAT] CIBLE 2 ---" << std::endl;
    std::cout << "MF1 -> Brute : " << mf1_f.quality_measure(cible2_f) << " | Norm : " << mf1_f.quality_measure(cible2_f) / mf1_f.size() << std::endl;
    std::cout << "MF2 -> Brute : " << mf2_f.quality_measure(cible2_f) << " | Norm : " << mf2_f.quality_measure(cible2_f) / mf2_f.size() << std::endl;
    std::cout << "MF3 -> Brute : " << mf3_f.quality_measure(cible2_f) << " | Norm : " << mf3_f.quality_measure(cible2_f) / mf3_f.size() << std::endl;

    /*
     *Ca ne change pas les scores non normalisé (vu qu'on prend le max qui reste le même, même sans les doublons,
     *par contre, les scores normalisés sont plus fiable
     */

}


void test_p2g() {
    std::cout << "\n=======================================================" << std::endl;
    std::cout << "--- TESTS PARTIE 2.g  ---" << std::endl;
    std::cout << "=======================================================\n" << std::endl;

    Frame<bool, 4> f4;
    std::vector<bool> v4_1 = {true, false, false, false};  f4.add(v4_1);
    std::vector<bool> v4_2 = {false, true, false, false};  f4.add(v4_2);
    std::vector<bool> v4_3 = {false, false, true, false};  f4.add(v4_3);
    std::vector<bool> v4_4 = {false, false, false, true};  f4.add(v4_4);

    Frame<bool, 4> f5;
    std::vector<bool> v5_1 = {true, false, true, false};   f5.add(v5_1);
    std::vector<bool> v5_2 = {false, true, false, true};   f5.add(v5_2);

    std::vector<bool> cible = {true, true, false, false};


    std::cout << "F4 -> Brute : " << f4.quality_measure_bool(cible)
                  << " | Normalisee : " << f4.quality_measure_bool(cible) / f4.size() << std::endl;

    std::cout << "F5 -> Brute : " << f5.quality_measure_bool(cible)
              << " | Normalisee : " << f5.quality_measure_bool(cible) / f5.size() << std::endl;


    /*F4 -> Brute : 0.5 | Normalisee : 0.125
    F5 -> Brute : 0.333333 | Normalisee : 0.166667

    oui, la mesure qualité normalisée est différente
    */
}

void test_p3a() {
    std::cout << "\n=======================================================" << std::endl;
    std::cout << "--- TESTS PARTIE 3.a : FONCTION turn_primitive() ---" << std::endl;
    std::cout << "=======================================================\n" << std::endl;

    auto afficher = [](const std::string& label, const std::vector<int>& v) {
        std::cout << label << " -> Obtenu : { ";
        for (size_t i = 0; i < v.size(); ++i) {
            std::cout << v[i] << (i + 1 < v.size() ? ", " : " ");
        }
        std::cout << "}" << std::endl;
    };

    // Test 1 : Vecteur réductible avec positifs et négatifs (PGCD = 2)
    std::vector<int> v1 = {4, -6, 2};
    turn_primitive(v1);
    afficher("Test 1 ({4, -6, 2})    | Attendu : { 2, -3, 1 }", v1);

    // Test 2 : Vecteur déjà primitif (PGCD = 1)
    std::vector<int> v2 = {4, -6, 2, 3};
    turn_primitive(v2);
    afficher("Test 2 ({4, -6, 2, 3}) | Attendu : { 4, -6, 2, 3 }", v2);

    // Test 3 : Vecteur contenant un zéro (PGCD = 5)
    std::vector<int> v3 = {0, -15, 10};
    turn_primitive(v3);
    afficher("Test 3 ({0, -15, 10})  | Attendu : { 0, -3, 2 }", v3);

    // Test 4 : Vecteur nul (vérifie qu'il n'y a pas de division par zéro si PGCD = 0)
    std::vector<int> v4 = {0, 0, 0};
    turn_primitive(v4);
    afficher("Test 4 ({0, 0, 0})     | Attendu : { 0, 0, 0 }", v4);
}

void test_p3bc() {
    std::cout << "\n============================================================" << std::endl;
    std::cout << "--- TESTS PARTIE 3.b & 3.c : CLASSE PrimitiveFrame<n> ---" << std::endl;
    std::cout << "============================================================\n" << std::endl;

    // Création d'une trame primitive en 3D avec val_max = 3
    PrimitiveFrame<3> pf(3);

    // --- TEST 1 : Simplification automatique (turn_primitive) et filtrage des doublons ---
    std::vector<int> v1 = {4, -6, 2};   // Réduit en {2, -3, 1} -> max = 3 <= 3 (Accepté)
    std::vector<int> v2 = {6, -9, 3};   // Réduit en {2, -3, 1} -> doublon déguisé de v1 (Ignoré par MinimalFrame)
    std::vector<int> v3 = {0, 5, -10};  // Réduit en {0, 1, -2} -> max = 2 <= 3 (Accepté)

    pf.add(v1);
    pf.add(v2);
    pf.add(v3);

    std::cout << "Test 1 (Simplification + doublons) -> Taille attendue : 2 | Obtenue : "
              << pf.size() << std::endl;

    // --- TEST 2 : Rejet d'un vecteur dépassant val_max ---
    // {4, 1, 0} est déjà primitif, mais 4 > val_max (3) : doit être bloqué
    std::vector<int> v_trop_grand = {4, 1, 0};
    try {
        pf.add(v_trop_grand);
        std::cout << "Test 2 (Depassement val_max) -> Vecteur ignore." << std::endl;
    } catch (const std::exception& e) {
        std::cout << "Test 2 (Depassement val_max) -> Exception attrapee : " << e.what() << std::endl;
    }
    std::cout << "   -> Taille apres rejet (attendue : 2) : " << pf.size() << std::endl;

    // --- TEST 3 : Vérification de la dimension (AddFrameException) ---
    std::vector<int> v_mauvaise_dim = {1, 2}; // Taille 2 au lieu de 3
    try {
        pf.add(v_mauvaise_dim);
        std::cout << "Test 3 (Dimension) -> ERREUR : aucune exception levee !" << std::endl;
    } catch (const AddFrameException& e) {
        std::cout << "Test 3 (Dimension) -> AddFrameException bien levee : " << e.what() << std::endl;
    }

    // --- TEST 4 : Mesure de qualité héritée ---
    std::vector<int> cible = {0, 1, -2}; // Alignée exactement sur v3 réduit
    std::cout << "Test 4 (Qualite heritee) -> Attendu : 1.0 | Obtenu : "
              << pf.quality_measure(cible) << std::endl;
}


void test_p3de() {
    std::cout << "\n============================================================" << std::endl;
    std::cout << "--- TESTS PARTIE 3.d & 3.e : EXCEPTION & APPLICATION 2D ---" << std::endl;
    std::cout << "============================================================\n" << std::endl;

    // --- TEST 3.d : AddPrimitiveFrameException ---
    PrimitiveFrame<2> pf_test(3);
    std::vector<int> v_grand = {4, 1}; // Primitif, mais 4 > val_max (3)
    try {
        pf_test.add(v_grand);
        std::cout << "Test 3.d -> ERREUR : exception non levee !" << std::endl;
    } catch (const AddPrimitiveFrameException& e) {
        std::cout << "Test 3.d -> Exception bien attrapee : " << e.what() << std::endl;
    }

    // --- TEST 3.e : Plus grande PrimitiveFrame<2> avec val_max = 3 vs F6 ---

    PrimitiveFrame<2> primiFrame(3);

    for (int i = -3; i <= 3; ++i ) {
        for (int j = -3; j <= 3; ++j ) {
            if (!(i == 0 and j == 0)) {
                std::vector<int> victor = {i, j}; // il s'appel Victor notre vecteur car je l'ai décidé
                primiFrame.add(victor);
            }
        }
    }


    PrimitiveFrame<2> f6(3);
    std::vector<int> f6_1 = {1, 0};  f6.add(f6_1);
    std::vector<int> f6_2 = {-1, 0}; f6.add(f6_2);
    std::vector<int> f6_3 = {0, 1};  f6.add(f6_3);
    std::vector<int> f6_4 = {0, -1}; f6.add(f6_4);

    std::vector<int> cible = {-2, 2};

    std::cout << "\nTaille de pf_max (attendue : 32) : " << primiFrame.size() << std::endl;
    std::cout << "pf_max -> Qualite brute : " << primiFrame.quality_measure(cible)
              << " | Normalisee : " << primiFrame.quality_measure(cible) / primiFrame.size() << std::endl;

    std::cout << "F6     -> Qualite brute : " << f6.quality_measure(cible)
              << " | Normalisee : " << f6.quality_measure(cible) / f6.size() << std::endl;


}