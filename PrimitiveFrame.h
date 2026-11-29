//
// Created by Matthieu on 29/11/2026.
//

#ifndef PROJET_PRIMITIVEFRAME_H
#define PROJET_PRIMITIVEFRAME_H

#pragma once
#include <vector>
#include <numeric>
#include "MinimalFrame.h"

class AddPrimitiveFrameException : public std::exception {
private:
    std::string m_what;

public:
    AddPrimitiveFrameException(const std::string& message) noexcept : m_what(message) {

    }

    const char* what() const noexcept override {
        return m_what.c_str();
    }
};

// 1. Fonction utilitaire libre (Question 3.a)
inline void turn_primitive(std::vector<int> & v) {
    // calcul du PGCD + division

    if (v.size() > 1) {
        // si le vecteur contient plus que 1 valeur
        // sinon, on ne pourrait pas faire le pgcd vu qu'il nous faudrait deux valeurs...

        int pgcd = std::gcd(v[0], v[1]);
        bool estTransformable = true;
        int i = 1;
        while (i+1 < v.size() and estTransformable) {
            int res = std::gcd(v[i], v[i+1]);

            if (res != pgcd) {

                if (std::gcd(res, pgcd) != 1) {
                    // si notre pgcd gardé peut être plus petit sans poser problème.
                    pgcd = std::gcd(res, pgcd);
                }
                else {
                    // le pgcd calculé et celui gardé sont complètement différent,
                    // ce vecteur ne peut pas être un vecteur primitif
                    estTransformable = false;
                }
            }
            i++;
        }

        // si on peut le transformer en vecteur primitif, on le transforme
        if (estTransformable and pgcd != 0) {
            for (int i = 0; i < v.size(); i++) {
                v[i] = v[i] / pgcd;
            }
        }
    }
    if (v.size() == 1 && v[0] != 0) {
        v[0] = v[0] / std::abs(v[0]); // pgcd d'une seule valeur
    }
}

// 2. Classe qui l'utilise (Questions 3.b à 3.d)
template <int n>
class PrimitiveFrame : public Frame<int, n> {
    private:
        int val_max = 0;

    public :
        PrimitiveFrame(int parValMax) {
            val_max = parValMax; // plus grande valeur absolue possible des coordonnées des vecteurs
        }

    void add(std::vector<int>& v) {

        // on transforme juste notre vecteur en vecteur primitif

        if (v.size() != n) {
            throw AddFrameException(
                "Erreur : la taille du vecteur (" + std::to_string(v.size()) +
                ") ne correspond pas a la dimension du frame (" + std::to_string(n) + ")."
            );
        }

        turn_primitive(v);

        for (int x : v) {
            if (std::abs(x) > val_max) {
                throw AddPrimitiveFrameException(
                    "Erreur : l'une des valeurs du vecteur (" + std::to_string(x) +
                    ") dépasse la limite de [-" + std::to_string(val_max) + "; " + std::to_string(val_max) + "]."
                );
            }
        }

        for (std::vector<int> const& d : this->vecteurs ) {
            if (d == v) {
                return; // le vecteur existe déjà
            }
        }

        Frame<int, n>::add(v);
    }
};


#endif //PROJET_PRIMITIVEFRAME_H