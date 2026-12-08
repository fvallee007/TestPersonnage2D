#pragma once
#include <string>
#include "GestionnaireAudio.h"
#include "GestionnaireManette.h"
#include "GestionnaireTrophees.h"
#include "Minion.h"
#include "Personnage.h"

enum class ModeJeu {
    Solo = 0,
    UnContreUnClavierManette = 1,
    UnContreUnDeuxManettes = 2,
    EnLigneJcJ = 3
};

enum class ChoixBoss1v1 {
    Aleatoire = 0,
    FireWorm = 1,
    EvilWizard = 2,
    Sorciere = 3,
    EvilWizard2 = 4
};

enum class ChoixArene {
    ProgressionManche = 0,
    Aleatoire = 1,
    RempartsCite = 2,
    CrypteDonjon = 3,
    CimesRocheuses = 4
};

struct ParametresGameplay {
    ModeAttributionMinion modeMinion = ModeAttributionMinion::Fixe;
    ModeJeu modeJeu = ModeJeu::Solo;
    bool iaEnnemiActive = true;
    int maxMinionsEcran = 2;
    int maxInvocationsManche = 4;
    ChoixBoss1v1 choixBoss1v1 = ChoixBoss1v1::Aleatoire;
    TypeHeros choixHeros = TypeHeros::HeroKnight;
    ChoixArene choixArene = ChoixArene::ProgressionManche;
};

class GestionnaireConfig {
public:
    // Charge les réglages audio, l'égaliseur, le remappage manette, tous les trophées et les options de gameplay
    static bool charger(
        const std::string& cheminFichier,
        GestionnaireAudio& audio,
        GestionnaireManette& manette,
        GestionnaireTrophees& trophees,
        ParametresGameplay& outGameplay
    );

    // Sauvegarde l'ensemble des réglages actuels, la progression des trophées et les options de gameplay
    static bool sauvegarder(
        const std::string& cheminFichier,
        const GestionnaireAudio& audio,
        const GestionnaireManette& manette,
        const GestionnaireTrophees& trophees,
        const ParametresGameplay& gameplay
    );
};