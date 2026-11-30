#include "Jeu.h"
#include <iostream>

int main() {
    Jeu jeu;

    if (!jeu.initialiser()) {
        std::cerr << "Echec de l'initialisation du jeu. Verifiez les chemins des sprites dans assets/." << std::endl;
        return -1;
    }

    jeu.executer();
    return 0;
}