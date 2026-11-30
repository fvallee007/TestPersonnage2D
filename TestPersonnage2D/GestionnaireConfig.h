#pragma once
#include <string>
#include "GestionnaireAudio.h"
#include "GestionnaireManette.h"

class GestionnaireConfig {
public:
    // Charge les réglages audio, l'égaliseur, le remappage manette et le compteur de trophées depuis le disque
    static bool charger(const std::string& cheminFichier, GestionnaireAudio& audio, GestionnaireManette& manette, int& outChauvesSourisAbattues);

    // Sauvegarde l'ensemble des réglages actuels et la progression des trophées sur le disque
    static bool sauvegarder(const std::string& cheminFichier, const GestionnaireAudio& audio, const GestionnaireManette& manette, int chauvesSourisAbattues);
};