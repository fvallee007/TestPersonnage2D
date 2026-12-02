#pragma once
#include <string>
#include "GestionnaireAudio.h"
#include "GestionnaireManette.h"
#include "GestionnaireTrophees.h"

class GestionnaireConfig {
public:
    // Charge les réglages audio, l'égaliseur, le remappage manette et tous les trophées depuis le disque
    static bool charger(const std::string& cheminFichier, GestionnaireAudio& audio, GestionnaireManette& manette, GestionnaireTrophees& trophees);

    // Sauvegarde l'ensemble des réglages actuels et la progression des trophées sur le disque
    static bool sauvegarder(const std::string& cheminFichier, const GestionnaireAudio& audio, const GestionnaireManette& manette, const GestionnaireTrophees& trophees);
};