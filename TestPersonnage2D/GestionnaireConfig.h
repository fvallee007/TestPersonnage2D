#pragma once
#include <string>
#include "GestionnaireAudio.h"
#include "GestionnaireManette.h"
#include "GestionnaireTrophees.h"
#include "Minion.h"

class GestionnaireConfig {
public:
    // Charge les réglages audio, l'égaliseur, le remappage manette, tous les trophées et le mode de minions
    static bool charger(const std::string& cheminFichier, GestionnaireAudio& audio, GestionnaireManette& manette, GestionnaireTrophees& trophees, ModeAttributionMinion& outModeMinion);

    // Sauvegarde l'ensemble des réglages actuels, la progression des trophées et le mode de minions
    static bool sauvegarder(const std::string& cheminFichier, const GestionnaireAudio& audio, const GestionnaireManette& manette, const GestionnaireTrophees& trophees, ModeAttributionMinion modeMinion);
};