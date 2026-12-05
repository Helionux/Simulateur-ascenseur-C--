
#include "core/Floor.hpp"

// Constructeur
Floor::Floor(int number) : levelNumber(number) {}

// Récupérer le numéro du niveau
int Floor::getLevelNumber() const {
    return levelNumber;
}

// Vérifier si c'est le rez-de-chaussée
bool Floor::isGroundFloor() const {
    return levelNumber == 0;
}

// Vérifier si c'est un sous-sol
bool Floor::isBasement() const {
    return levelNumber < 0;
}

// Vérifier si c'est un étage supérieur
bool Floor::isUpperFloor() const {
    return levelNumber > 0;
}
