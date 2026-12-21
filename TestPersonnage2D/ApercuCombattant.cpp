#include "ApercuCombattant.h"
#include "AppConstants.h"
#include <algorithm>
#include <cmath>

ApercuCombattant::ApercuCombattant()
    : m_horlogeAnimation(0.0f)
{
}

int ApercuCombattant::getIndexModeleMinion(TypeMinionAssignation type) {
    switch (type) {
    case TypeMinionAssignation::ChauveSouris: return 0;
    case TypeMinionAssignation::Slime:        return 1;
    case TypeMinionAssignation::Rat:          return 2;
    case TypeMinionAssignation::Mimic:        return 3;
    case TypeMinionAssignation::Squelette:    return 4;
    case TypeMinionAssignation::Undead:       return 5;
    case TypeMinionAssignation::FireDemon:    return 6;
    case TypeMinionAssignation::LittleWorm:   return 7;
    case TypeMinionAssignation::Minotaure:    return 8;
    default:                                  return -1;
    }
}

void ApercuCombattant::calculerPivotsPieds(
    const std::string& cheminFichier,
    int nbPlans,
    std::vector<float>& outPivotsX,
    std::vector<float>& outBasPiedsY)
{
    outPivotsX.clear();
    outBasPiedsY.clear();

    sf::Image img;
    if (!img.loadFromFile(cheminFichier) || nbPlans <= 0) {
        return;
    }

    unsigned int largeurTotale = img.getSize().x;
    unsigned int hauteurTotale = img.getSize().y;
    unsigned int largeurCase = largeurTotale / static_cast<unsigned int>(nbPlans);

    for (int i = 0; i < nbPlans; ++i) {
        unsigned int debutX = static_cast<unsigned int>(i) * largeurCase;
        unsigned int finX = debutX + largeurCase;

        unsigned int minY = hauteurTotale;
        unsigned int maxY = 0;
        bool pixelTrouve = false;

        for (unsigned int y = 0; y < hauteurTotale; ++y) {
            for (unsigned int x = debutX; x < finX; ++x) {
                if (img.getPixel(x, y).a > 15) {
                    if (y < minY) minY = y;
                    if (y > maxY) maxY = y;
                    pixelTrouve = true;
                }
            }
        }

        if (!pixelTrouve) {
            outPivotsX.push_back(static_cast<float>(largeurCase) * 0.5f);
            outBasPiedsY.push_back(static_cast<float>(hauteurTotale));
            continue;
        }

        float basLocalY = static_cast<float>(maxY + 1);
        unsigned int hauteurVisible = (maxY >= minY) ? (maxY - minY + 1) : 1;
        unsigned int debutBandeBasseY = (maxY > static_cast<unsigned int>(hauteurVisible * 0.38f))
            ? (maxY - static_cast<unsigned int>(hauteurVisible * 0.38f))
            : minY;

        unsigned int minBandeX = finX;
        unsigned int maxBandeX = debutX;
        bool pixelBandeTrouve = false;

        for (unsigned int y = debutBandeBasseY; y <= maxY; ++y) {
            for (unsigned int x = debutX; x < finX; ++x) {
                if (img.getPixel(x, y).a > 15) {
                    if (x < minBandeX) minBandeX = x;
                    if (x > maxBandeX) maxBandeX = x;
                    pixelBandeTrouve = true;
                }
            }
        }

        if (!pixelBandeTrouve) {
            outPivotsX.push_back(static_cast<float>(largeurCase) * 0.5f);
        }
        else {
            float minLocalX = static_cast<float>(minBandeX - debutX);
            float maxLocalX = static_cast<float>(maxBandeX - debutX);
            outPivotsX.push_back((minLocalX + maxLocalX) * 0.5f);
        }

        outBasPiedsY.push_back(basLocalY);
    }
}

void ApercuCombattant::calculerPivotsGrille(
    const std::string& cheminFichier,
    int colonnes,
    int lignes,
    int ligneCible,
    int nbPlansLigne,
    std::vector<float>& outPivotsX,
    std::vector<float>& outBasPiedsY)
{
    outPivotsX.clear();
    outBasPiedsY.clear();

    sf::Image img;
    if (!img.loadFromFile(cheminFichier) || colonnes <= 0 || lignes <= 0 || nbPlansLigne <= 0) {
        return;
    }

    unsigned int largeurCase = img.getSize().x / static_cast<unsigned int>(colonnes);
    unsigned int hauteurCase = img.getSize().y / static_cast<unsigned int>(lignes);
    unsigned int debutY = static_cast<unsigned int>(ligneCible) * hauteurCase;
    unsigned int finY = debutY + hauteurCase;

    std::vector<float> pivotsMesuresX;
    std::vector<float> basMesuresY;
    pivotsMesuresX.reserve(nbPlansLigne);
    basMesuresY.reserve(nbPlansLigne);

    for (int col = 0; col < nbPlansLigne; ++col) {
        unsigned int debutX = static_cast<unsigned int>(col) * largeurCase;
        unsigned int finX = debutX + largeurCase;

        unsigned int minY = finY;
        unsigned int maxY = debutY;
        bool pixelTrouve = false;

        for (unsigned int y = debutY; y < finY; ++y) {
            for (unsigned int x = debutX; x < finX; ++x) {
                if (img.getPixel(x, y).a > 15) {
                    if (y < minY) minY = y;
                    if (y > maxY) maxY = y;
                    pixelTrouve = true;
                }
            }
        }

        if (!pixelTrouve) {
            continue;
        }

        float basLocalY = static_cast<float>((maxY - debutY) + 1);
        unsigned int hauteurVisible = (maxY >= minY) ? (maxY - minY + 1) : 1;
        unsigned int debutBandeBasseY = (maxY > debutY + static_cast<unsigned int>(hauteurVisible * 0.40f))
            ? (maxY - static_cast<unsigned int>(hauteurVisible * 0.40f))
            : minY;

        unsigned int minBandeX = finX;
        unsigned int maxBandeX = debutX;
        bool pixelBandeTrouve = false;

        for (unsigned int y = debutBandeBasseY; y <= maxY; ++y) {
            for (unsigned int x = debutX; x < finX; ++x) {
                if (img.getPixel(x, y).a > 15) {
                    if (x < minBandeX) minBandeX = x;
                    if (x > maxBandeX) maxBandeX = x;
                    pixelBandeTrouve = true;
                }
            }
        }

        if (pixelBandeTrouve) {
            float minLocalX = static_cast<float>(minBandeX - debutX);
            float maxLocalX = static_cast<float>(maxBandeX - debutX);
            pivotsMesuresX.push_back((minLocalX + maxLocalX) * 0.5f);
        }
        basMesuresY.push_back(basLocalY);
    }

    float pivotFixeX = static_cast<float>(largeurCase) * 0.5f;
    if (!pivotsMesuresX.empty()) {
        std::sort(pivotsMesuresX.begin(), pivotsMesuresX.end());
        pivotFixeX = pivotsMesuresX[pivotsMesuresX.size() / 2];
    }

    float basFixeY = static_cast<float>(hauteurCase) * 0.78f;
    if (!basMesuresY.empty()) {
        basFixeY = *std::max_element(basMesuresY.begin(), basMesuresY.end());
    }

    outPivotsX.assign(static_cast<std::size_t>(nbPlansLigne), pivotFixeX);
    outBasPiedsY.assign(static_cast<std::size_t>(nbPlansLigne), basFixeY);
}

bool ApercuCombattant::initialiser() {
    using TC = ProtocoleReseau::TypeCombattantReseau;

    // 1. HeroKnight
    {
        auto& m = m_modeles[static_cast<std::size_t>(TC::HeroKnight)];
        m.charge = m.animIdle.charger(AppConstants::CHEMIN_IDLE, AppConstants::NB_PLANS_IDLE, AppConstants::DUREE_PLAN_IDLE, true);
        m.echelle = AppConstants::ECHELLE_SPRITE;
    }

    // 2. Guerrier
    {
        auto& m = m_modeles[static_cast<std::size_t>(TC::Guerrier)];
        m.charge = m.animIdle.chargerPlanche(AppConstants::CHEMIN_GUERRIER_IDLE, AppConstants::NB_PLANS_GUERRIER_IDLE, AppConstants::DUREE_PLAN_GUERRIER_IDLE, true);
        calculerPivotsPieds(AppConstants::CHEMIN_GUERRIER_IDLE, AppConstants::NB_PLANS_GUERRIER_IDLE, m.pivotsX, m.basPiedsY);
        m.echelle = AppConstants::ECHELLE_GUERRIER;
    }

    // 3. Duelliste
    {
        auto& m = m_modeles[static_cast<std::size_t>(TC::Duelliste)];
        m.charge = m.animIdle.chargerPlanche(AppConstants::CHEMIN_DUELLISTE_IDLE, AppConstants::NB_PLANS_DUELLISTE_IDLE, AppConstants::DUREE_PLAN_DUELLISTE_IDLE, true);
        calculerPivotsPieds(AppConstants::CHEMIN_DUELLISTE_IDLE, AppConstants::NB_PLANS_DUELLISTE_IDLE, m.pivotsX, m.basPiedsY);
        m.echelle = AppConstants::ECHELLE_DUELLISTE;
    }

    // 4. LeafRanger
    {
        auto& m = m_modeles[static_cast<std::size_t>(TC::LeafRanger)];
        m.charge = m.animIdle.chargerLigneGrille(
            AppConstants::CHEMIN_LEAF_RANGER_SHEET, AppConstants::COLONNES_LEAF_RANGER_SHEET, AppConstants::LIGNES_LEAF_RANGER_SHEET,
            AppConstants::LIGNE_LEAF_RANGER_IDLE, AppConstants::NB_PLANS_LEAF_RANGER_IDLE, AppConstants::DUREE_PLAN_LEAF_RANGER_IDLE, true
        );
        calculerPivotsGrille(
            AppConstants::CHEMIN_LEAF_RANGER_SHEET, AppConstants::COLONNES_LEAF_RANGER_SHEET, AppConstants::LIGNES_LEAF_RANGER_SHEET,
            AppConstants::LIGNE_LEAF_RANGER_IDLE, AppConstants::NB_PLANS_LEAF_RANGER_IDLE, m.pivotsX, m.basPiedsY
        );
        m.echelle = AppConstants::ECHELLE_LEAF_RANGER;
    }

    // 5. WaterPriestess
    {
        auto& m = m_modeles[static_cast<std::size_t>(TC::WaterPriestess)];
        m.charge = m.animIdle.chargerLigneGrille(
            AppConstants::CHEMIN_WATER_PRIESTESS_SHEET, AppConstants::COLONNES_WATER_PRIESTESS_SHEET, AppConstants::LIGNES_WATER_PRIESTESS_SHEET,
            AppConstants::LIGNE_WATER_PRIESTESS_IDLE, AppConstants::NB_PLANS_WATER_PRIESTESS_IDLE, AppConstants::DUREE_PLAN_WATER_PRIESTESS_IDLE, true
        );
        calculerPivotsGrille(
            AppConstants::CHEMIN_WATER_PRIESTESS_SHEET, AppConstants::COLONNES_WATER_PRIESTESS_SHEET, AppConstants::LIGNES_WATER_PRIESTESS_SHEET,
            AppConstants::LIGNE_WATER_PRIESTESS_IDLE, AppConstants::NB_PLANS_WATER_PRIESTESS_IDLE, m.pivotsX, m.basPiedsY
        );
        m.echelle = AppConstants::ECHELLE_WATER_PRIESTESS;
    }

    // 6. FireWorm
    {
        auto& m = m_modeles[static_cast<std::size_t>(TC::FireWorm)];
        m.charge = m.animIdle.chargerPlanche(AppConstants::CHEMIN_WORM_IDLE, AppConstants::NB_PLANS_WORM_IDLE, AppConstants::DUREE_PLAN_WORM_IDLE, true);
        calculerPivotsPieds(AppConstants::CHEMIN_WORM_IDLE, AppConstants::NB_PLANS_WORM_IDLE, m.pivotsX, m.basPiedsY);
        m.echelle = AppConstants::ECHELLE_WORM;
        m.decalageY = 0.0f;
    }

    // 7. EvilWizard
    {
        auto& m = m_modeles[static_cast<std::size_t>(TC::EvilWizard)];
        m.charge = m.animIdle.chargerPlanche(AppConstants::CHEMIN_WIZARD_IDLE, AppConstants::NB_PLANS_WIZARD_IDLE, AppConstants::DUREE_PLAN_WIZARD_IDLE, true);
        calculerPivotsPieds(AppConstants::CHEMIN_WIZARD_IDLE, AppConstants::NB_PLANS_WIZARD_IDLE, m.pivotsX, m.basPiedsY);
        m.echelle = AppConstants::ECHELLE_WIZARD;
        m.decalageY = -8.0f;
    }

    // 8. Sorciere
    {
        auto& m = m_modeles[static_cast<std::size_t>(TC::Sorciere)];
        m.charge = m.animIdle.chargerPlanche(AppConstants::CHEMIN_SORCIERE_IDLE, AppConstants::NB_PLANS_SORCIERE_IDLE, AppConstants::DUREE_PLAN_SORCIERE_IDLE, true);
        calculerPivotsPieds(AppConstants::CHEMIN_SORCIERE_IDLE, AppConstants::NB_PLANS_SORCIERE_IDLE, m.pivotsX, m.basPiedsY);
        m.echelle = AppConstants::ECHELLE_SORCIERE;
        m.decalageY = 0.0f;
    }

    // 9. EvilWizard2
    {
        auto& m = m_modeles[static_cast<std::size_t>(TC::EvilWizard2)];
        m.charge = m.animIdle.chargerPlanche(AppConstants::CHEMIN_WIZARD2_IDLE, AppConstants::NB_PLANS_WIZARD2_IDLE, AppConstants::DUREE_PLAN_WIZARD2_IDLE, true);
        calculerPivotsPieds(AppConstants::CHEMIN_WIZARD2_IDLE, AppConstants::NB_PLANS_WIZARD2_IDLE, m.pivotsX, m.basPiedsY);
        m.echelle = AppConstants::ECHELLE_WIZARD2;
    }

    // 10. Necromancien
    {
        auto& m = m_modeles[static_cast<std::size_t>(TC::Necromancien)];
        m.charge = m.animIdle.chargerLigneGrille(
            AppConstants::CHEMIN_NECROMANCIEN_SHEET, AppConstants::COLONNES_NECROMANCIEN_SHEET, AppConstants::LIGNES_NECROMANCIEN_SHEET,
            AppConstants::LIGNE_NECROMANCIEN_IDLE, AppConstants::NB_PLANS_NECROMANCIEN_IDLE, AppConstants::DUREE_PLAN_NECROMANCIEN_IDLE, true
        );
        calculerPivotsGrille(
            AppConstants::CHEMIN_NECROMANCIEN_SHEET, AppConstants::COLONNES_NECROMANCIEN_SHEET, AppConstants::LIGNES_NECROMANCIEN_SHEET,
            AppConstants::LIGNE_NECROMANCIEN_IDLE, AppConstants::NB_PLANS_NECROMANCIEN_IDLE, m.pivotsX, m.basPiedsY
        );
        m.echelle = AppConstants::ECHELLE_NECROMANCIEN;
    }

    // 11. Golem
    {
        auto& m = m_modeles[static_cast<std::size_t>(TC::Golem)];
        m.charge = m.animIdle.chargerLigneGrille(
            AppConstants::CHEMIN_GOLEM_SHEET, AppConstants::COLONNES_GOLEM_SHEET, AppConstants::LIGNES_GOLEM_SHEET,
            AppConstants::LIGNE_GOLEM_IDLE, AppConstants::NB_PLANS_GOLEM_IDLE, AppConstants::DUREE_PLAN_GOLEM_IDLE, true
        );
        calculerPivotsGrille(
            AppConstants::CHEMIN_GOLEM_SHEET, AppConstants::COLONNES_GOLEM_SHEET, AppConstants::LIGNES_GOLEM_SHEET,
            AppConstants::LIGNE_GOLEM_IDLE, AppConstants::NB_PLANS_GOLEM_IDLE, m.pivotsX, m.basPiedsY
        );
        m.echelle = AppConstants::ECHELLE_GOLEM;
    }

    // --- Portraits Idle des Minions (HUD de combat) ---
    // 0. ChauveSouris
    {
        auto& m = m_modelesMinions[0];
        m.charge = m.animIdle.chargerPlanche(AppConstants::CHEMIN_BAT_FLY, AppConstants::NB_PLANS_BAT_FLY, AppConstants::DUREE_PLAN_BAT_FLY, true);
        calculerPivotsPieds(AppConstants::CHEMIN_BAT_FLY, AppConstants::NB_PLANS_BAT_FLY, m.pivotsX, m.basPiedsY);
        m.echelle = 1.45f;
        m.decalageY = -8.0f;
    }
    // 1. Slime
    {
        auto& m = m_modelesMinions[1];
        m.charge = m.animIdle.chargerPlanche(AppConstants::CHEMIN_SLIME_IDLE, AppConstants::NB_PLANS_SLIME_IDLE, AppConstants::DUREE_PLAN_SLIME_IDLE, true);
        calculerPivotsPieds(AppConstants::CHEMIN_SLIME_IDLE, AppConstants::NB_PLANS_SLIME_IDLE, m.pivotsX, m.basPiedsY);
        m.echelle = 1.20f;
        m.decalageY = -12.0f;
    }
    // 2. Rat
    {
        auto& m = m_modelesMinions[2];
        m.charge = m.animIdle.chargerPlanche(AppConstants::CHEMIN_RAT_IDLE, AppConstants::NB_PLANS_RAT_IDLE, AppConstants::DUREE_PLAN_RAT_IDLE, true);
        calculerPivotsPieds(AppConstants::CHEMIN_RAT_IDLE, AppConstants::NB_PLANS_RAT_IDLE, m.pivotsX, m.basPiedsY);
        m.echelle = 1.25f;
        m.decalageY = -6.0f;
    }
    // 3. Mimic
    {
        auto& m = m_modelesMinions[3];
        m.charge = m.animIdle.chargerPlanche(AppConstants::CHEMIN_MIMIC_IDLE_TRANSFORMED, AppConstants::NB_PLANS_MIMIC_IDLE_TRANSFORMED, AppConstants::DUREE_PLAN_MIMIC_IDLE_TRANSFORMED, true);
        calculerPivotsPieds(AppConstants::CHEMIN_MIMIC_IDLE_TRANSFORMED, AppConstants::NB_PLANS_MIMIC_IDLE_TRANSFORMED, m.pivotsX, m.basPiedsY);
        m.echelle = 1.35f;
        m.decalageY = -6.0f;
    }
    // 4. Squelette
    {
        auto& m = m_modelesMinions[4];
        m.charge = m.animIdle.chargerPlanche(AppConstants::CHEMIN_SQUELETTE_IDLE, AppConstants::NB_PLANS_SQUELETTE_IDLE, AppConstants::DUREE_PLAN_SQUELETTE_IDLE, true);
        calculerPivotsPieds(AppConstants::CHEMIN_SQUELETTE_IDLE, AppConstants::NB_PLANS_SQUELETTE_IDLE, m.pivotsX, m.basPiedsY);
        m.echelle = 1.50f;
    }
    // 5. Undead (NightBorne)
    {
        auto& m = m_modelesMinions[5];
        m.charge = m.animIdle.chargerLigneGrille(
            AppConstants::CHEMIN_UNDEAD_SHEET, AppConstants::COLONNES_UNDEAD_SHEET, AppConstants::LIGNES_UNDEAD_SHEET,
            AppConstants::LIGNE_UNDEAD_IDLE, AppConstants::NB_PLANS_UNDEAD_IDLE, AppConstants::DUREE_PLAN_UNDEAD_IDLE, true
        );
        calculerPivotsGrille(
            AppConstants::CHEMIN_UNDEAD_SHEET, AppConstants::COLONNES_UNDEAD_SHEET, AppConstants::LIGNES_UNDEAD_SHEET,
            AppConstants::LIGNE_UNDEAD_IDLE, AppConstants::NB_PLANS_UNDEAD_IDLE, m.pivotsX, m.basPiedsY
        );
        m.echelle = 1.35f;
    }
    // 6. FireDemon (séquence 001.png..006.png, orienté vers la gauche par défaut)
    {
        auto& m = m_modelesMinions[6];
        m.charge = m.animIdle.chargerSequenceNumerotee(
            AppConstants::CHEMIN_FIRE_DEMON_IDLE,
            AppConstants::NB_PLANS_FIRE_DEMON_IDLE,
            1,
            3,
            AppConstants::DUREE_PLAN_FIRE_DEMON_IDLE,
            true
        );
        m.echelle = 0.72f;
        m.regardeGaucheParDefaut = true;
    }
    // 7. LittleWorm (planche droite, grille 8x8, ligne 0, 8 plans)
    {
        auto& m = m_modelesMinions[7];
        const std::string cheminLw = "assets/Monsters/LittleWorm/Worm Sprite Sheet - Right.png";
        m.charge = m.animIdle.chargerLigneGrille(cheminLw, 8, 8, 0, 8, 0.12f, true);
        if (m.charge) {
            calculerPivotsGrille(cheminLw, 8, 8, 0, 8, m.pivotsX, m.basPiedsY);
        }
        m.echelle = 1.75f;
        m.decalageY = -10.0f;
    }
    // 8. Minotaure (orienté vers la gauche par défaut sur la spritesheet 16x3)
    {
        auto& m = m_modelesMinions[8];
        const std::string cheminMinotaure = "assets/Monsters/Minotaure/minotaur_288x160_SpriteSheet.png";
        m.charge = m.animIdle.chargerLigneGrille(cheminMinotaure, 16, 3, 0, 16, 0.08f, true);
        if (m.charge) {
            calculerPivotsGrille(cheminMinotaure, 16, 3, 0, 16, m.pivotsX, m.basPiedsY);
        }
        m.echelle = 0.56f;
        m.regardeGaucheParDefaut = true;
    }

    return true;
}

void ApercuCombattant::mettreAJour(float dt) {
    m_horlogeAnimation += dt;
    for (auto& m : m_modeles) {
        if (m.charge) {
            m.animIdle.mettreAJour(dt);
        }
    }
    for (auto& m : m_modelesMinions) {
        if (m.charge) {
            m.animIdle.mettreAJour(dt);
        }
    }
}

void ApercuCombattant::dessinerPortraitMinion(
    sf::RenderWindow& fenetre,
    const sf::FloatRect& zoneCadre,
    TypeMinionAssignation type,
    bool regarderADroite) const
{
    int idx = getIndexModeleMinion(type);
    if (idx < 0 || static_cast<std::size_t>(idx) >= m_modelesMinions.size()) {
        return;
    }

    const ModeleApercu& modele = m_modelesMinions[static_cast<std::size_t>(idx)];
    if (!modele.charge) {
        return;
    }

    sf::Sprite sprite;
    sprite.setTexture(modele.animIdle.getTextureActuelle(), true);
    sprite.setTextureRect(modele.animIdle.getRectActuel());

    sf::FloatRect bounds = sprite.getLocalBounds();
    std::size_t idxPlan = modele.animIdle.getIndexActuel();
    float origX = (idxPlan < modele.pivotsX.size()) ? modele.pivotsX[idxPlan] : (bounds.width * 0.5f);
    float origY = (idxPlan < modele.basPiedsY.size()) ? modele.basPiedsY[idxPlan] : bounds.height;

    sprite.setOrigin(origX, origY);

    float scaleAbs = modele.echelle;
    float scaleX = regarderADroite
        ? (modele.regardeGaucheParDefaut ? -scaleAbs : scaleAbs)
        : (modele.regardeGaucheParDefaut ? scaleAbs : -scaleAbs);

    sprite.setScale(scaleX, scaleAbs);
    sprite.setPosition(
        zoneCadre.left + zoneCadre.width * 0.5f,
        zoneCadre.top + zoneCadre.height - 10.0f + modele.decalageY
    );

    fenetre.draw(sprite);
}

ProtocoleReseau::TypeCombattantReseau ApercuCombattant::convertirChoixBoss(ChoixBoss1v1 choix) {
    switch (choix) {
    case ChoixBoss1v1::FireWorm:     return ProtocoleReseau::TypeCombattantReseau::FireWorm;
    case ChoixBoss1v1::EvilWizard:   return ProtocoleReseau::TypeCombattantReseau::EvilWizard;
    case ChoixBoss1v1::Sorciere:     return ProtocoleReseau::TypeCombattantReseau::Sorciere;
    case ChoixBoss1v1::EvilWizard2:  return ProtocoleReseau::TypeCombattantReseau::EvilWizard2;
    case ChoixBoss1v1::Necromancien: return ProtocoleReseau::TypeCombattantReseau::Necromancien;
    case ChoixBoss1v1::Golem:        return ProtocoleReseau::TypeCombattantReseau::Golem;
    case ChoixBoss1v1::Aleatoire:
    default:                         return ProtocoleReseau::TypeCombattantReseau::Aucun;
    }
}

std::string ApercuCombattant::getStatsCourtesCombattant(ProtocoleReseau::TypeCombattantReseau type) {
    using TC = ProtocoleReseau::TypeCombattantReseau;
    switch (type) {
    case TC::HeroKnight:     return "PV " + std::to_string(AppConstants::PV_MAX_HERO) + "  |  END " + std::to_string(static_cast<int>(AppConstants::ENDURANCE_MAX_HERO));
    case TC::Guerrier:       return "PV " + std::to_string(AppConstants::PV_MAX_GUERRIER) + "  |  END " + std::to_string(static_cast<int>(AppConstants::ENDURANCE_MAX_GUERRIER));
    case TC::Duelliste:      return "PV " + std::to_string(AppConstants::PV_MAX_DUELLISTE) + "  |  END " + std::to_string(static_cast<int>(AppConstants::ENDURANCE_MAX_DUELLISTE));
    case TC::LeafRanger:     return "PV " + std::to_string(AppConstants::PV_MAX_LEAF_RANGER) + "  |  END " + std::to_string(static_cast<int>(AppConstants::ENDURANCE_MAX_LEAF_RANGER));
    case TC::WaterPriestess: return "PV " + std::to_string(AppConstants::PV_MAX_WATER_PRIESTESS) + "  |  END " + std::to_string(static_cast<int>(AppConstants::ENDURANCE_MAX_WATER_PRIESTESS));
    case TC::FireWorm:       return "Boss  |  PV " + std::to_string(AppConstants::PV_MAX_WORM);
    case TC::EvilWizard:     return "Boss  |  PV " + std::to_string(AppConstants::PV_MAX_WIZARD);
    case TC::Sorciere:       return "Boss  |  PV " + std::to_string(AppConstants::PV_MAX_SORCIERE);
    case TC::EvilWizard2:    return "Boss  |  PV " + std::to_string(AppConstants::PV_MAX_WIZARD2);
    case TC::Necromancien:   return "Boss  |  PV " + std::to_string(AppConstants::PV_MAX_NECROMANCIEN);
    case TC::Golem:          return "Boss  |  PV " + std::to_string(AppConstants::PV_MAX_GOLEM);
    default:                 return "Aléatoire (Match)";
    }
}

void ApercuCombattant::dessinerSpriteModele(
    sf::RenderWindow& fenetre,
    ProtocoleReseau::TypeCombattantReseau type,
    float posX,
    float posSolY,
    float multEchelle,
    bool regarderADroite) const
{
    std::size_t idxModele = static_cast<std::size_t>(type);
    if (idxModele >= m_modeles.size() || !m_modeles[idxModele].charge) {
        return;
    }

    const ModeleApercu& modele = m_modeles[idxModele];
    sf::Sprite sprite;
    sprite.setTexture(modele.animIdle.getTextureActuelle(), true);
    sprite.setTextureRect(modele.animIdle.getRectActuel());

    sf::FloatRect bounds = sprite.getLocalBounds();
    std::size_t idxPlan = modele.animIdle.getIndexActuel();

    float origX = (idxPlan < modele.pivotsX.size()) ? modele.pivotsX[idxPlan] : (bounds.width * 0.5f);
    float origY = (idxPlan < modele.basPiedsY.size()) ? modele.basPiedsY[idxPlan] : bounds.height;

    sprite.setOrigin(origX, origY);

    float echelleFinale = modele.echelle * multEchelle;
    sprite.setScale(regarderADroite ? echelleFinale : -echelleFinale, echelleFinale);
    sprite.setPosition(posX, posSolY + modele.decalageY * multEchelle);

    fenetre.draw(sprite);
}

void ApercuCombattant::dessinerCombattantUnique(
    sf::RenderWindow& fenetre,
    const InterfacePixel* kitUi,
    const sf::FloatRect& zoneCadre,
    ProtocoleReseau::TypeCombattantReseau type,
    const std::string& etiquetteHaut,
    const std::string& nomAffiche,
    const std::string& sousInfo,
    bool regarderADroite) const
{
    if (kitUi == nullptr || !kitUi->estInitialisee()) {
        return;
    }

    const float centreX = zoneCadre.left + zoneCadre.width * 0.5f;

    kitUi->dessinerPanneauEncastre(fenetre, zoneCadre, 2.2f, sf::Color(175, 185, 215, 235));
    kitUi->dessinerOrnementsCoins(fenetre, zoneCadre, 2.0f, 6.0f);

    kitUi->getPolicePetite().dessinerTexteCentre(
        fenetre,
        etiquetteHaut,
        centreX,
        zoneCadre.top + 10.0f,
        1.65f,
        sf::Color(150, 235, 255)
    );

    kitUi->dessinerSeparateur(fenetre, centreX, zoneCadre.top + 32.0f, zoneCadre.width - 30.0f, 2.0f);

    const float solPreviewY = zoneCadre.top + zoneCadre.height - 62.0f;
    float multEchelle = (zoneCadre.height < 220.0f) ? 0.72f : 0.96f;

    sf::CircleShape socle(42.0f * multEchelle);
    socle.setOrigin(42.0f * multEchelle, 42.0f * multEchelle);
    socle.setScale(1.45f, 0.28f);
    socle.setPosition(centreX, solPreviewY - 2.0f);
    socle.setFillColor(sf::Color(95, 175, 245, 55));
    socle.setOutlineThickness(1.5f);
    socle.setOutlineColor(sf::Color(145, 215, 255, 110));
    fenetre.draw(socle);

    if (type == ProtocoleReseau::TypeCombattantReseau::Aucun) {
        float pulsation = 0.5f + 0.5f * std::sin(m_horlogeAnimation * 4.5f);
        float rayon = 30.0f * multEchelle;
        sf::CircleShape medaillon(rayon);
        medaillon.setOrigin(rayon, rayon);
        medaillon.setPosition(centreX, solPreviewY - 46.0f * multEchelle);
        medaillon.setFillColor(sf::Color(26, 32, 48, 230));
        medaillon.setOutlineThickness(2.0f);
        medaillon.setOutlineColor(sf::Color(245, 205, 95, static_cast<sf::Uint8>(155 + 90 * pulsation)));
        fenetre.draw(medaillon);

        kitUi->getPoliceTitre().dessinerTexteCentre(
            fenetre,
            "?",
            centreX,
            solPreviewY - 62.0f * multEchelle,
            1.9f * multEchelle,
            sf::Color(255, 230, 125)
        );
    }
    else {
        dessinerSpriteModele(fenetre, type, centreX, solPreviewY, multEchelle, regarderADroite);
    }

    kitUi->dessinerSeparateur(fenetre, centreX, zoneCadre.top + zoneCadre.height - 50.0f, zoneCadre.width - 30.0f, 2.0f);

    kitUi->getPoliceReguliere().dessinerTexteCentre(
        fenetre,
        nomAffiche,
        centreX,
        zoneCadre.top + zoneCadre.height - 40.0f,
        1.65f,
        sf::Color(255, 236, 150)
    );

    kitUi->getPolicePetite().dessinerTexteCentre(
        fenetre,
        sousInfo,
        centreX,
        zoneCadre.top + zoneCadre.height - 20.0f,
        1.50f,
        sf::Color(185, 215, 235)
    );
}

void ApercuCombattant::dessinerFaceAFace(
    sf::RenderWindow& fenetre,
    const InterfacePixel* kitUi,
    const sf::FloatRect& zoneCadre,
    ProtocoleReseau::TypeCombattantReseau typeGauche,
    const std::string& etiquetteGauche,
    const std::string& nomGauche,
    ProtocoleReseau::TypeCombattantReseau typeDroite,
    bool droiteEstAleatoire,
    const std::string& etiquetteDroite,
    const std::string& nomDroite) const
{
    if (kitUi == nullptr || !kitUi->estInitialisee()) {
        return;
    }

    const float centreX = zoneCadre.left + zoneCadre.width * 0.5f;
    const float gaucheX = zoneCadre.left + zoneCadre.width * 0.26f;
    const float droiteX = zoneCadre.left + zoneCadre.width * 0.74f;

    kitUi->dessinerPanneauEncastre(fenetre, zoneCadre, 2.2f, sf::Color(175, 185, 215, 235));
    kitUi->dessinerOrnementsCoins(fenetre, zoneCadre, 2.0f, 6.0f);

    kitUi->getPolicePetite().dessinerTexteCentre(
        fenetre,
        etiquetteGauche,
        gaucheX,
        zoneCadre.top + 12.0f,
        1.65f,
        sf::Color(150, 240, 190)
    );

    kitUi->getPolicePetite().dessinerTexteCentre(
        fenetre,
        etiquetteDroite,
        droiteX,
        zoneCadre.top + 12.0f,
        1.65f,
        sf::Color(250, 175, 155)
    );

    kitUi->dessinerSeparateur(fenetre, centreX, zoneCadre.top + 36.0f, zoneCadre.width - 32.0f, 2.0f);

    const float solPreviewY = zoneCadre.top + zoneCadre.height - 84.0f;

    auto dessinerSocle = [&](float posX, sf::Color couleur) {
        sf::CircleShape socle(36.0f);
        socle.setOrigin(36.0f, 36.0f);
        socle.setScale(1.4f, 0.28f);
        socle.setPosition(posX, solPreviewY - 2.0f);
        socle.setFillColor(sf::Color(couleur.r, couleur.g, couleur.b, 50));
        socle.setOutlineThickness(1.4f);
        socle.setOutlineColor(sf::Color(couleur.r, couleur.g, couleur.b, 115));
        fenetre.draw(socle);
        };

    dessinerSocle(gaucheX, sf::Color(115, 235, 175));
    dessinerSocle(droiteX, sf::Color(245, 130, 115));

    dessinerSpriteModele(fenetre, typeGauche, gaucheX, solPreviewY, 0.88f, true);

    if (droiteEstAleatoire || typeDroite == ProtocoleReseau::TypeCombattantReseau::Aucun) {
        float pulsation = 0.5f + 0.5f * std::sin(m_horlogeAnimation * 4.5f);
        sf::CircleShape medaillon(34.0f);
        medaillon.setOrigin(34.0f, 34.0f);
        medaillon.setPosition(droiteX, solPreviewY - 62.0f);
        medaillon.setFillColor(sf::Color(26, 32, 48, 230));
        medaillon.setOutlineThickness(2.2f);
        medaillon.setOutlineColor(sf::Color(245, 205, 95, static_cast<sf::Uint8>(155 + 90 * pulsation)));
        fenetre.draw(medaillon);

        kitUi->getPoliceTitre().dessinerTexteCentre(
            fenetre,
            "?",
            droiteX,
            solPreviewY - 78.0f,
            2.1f,
            sf::Color(255, 230, 125)
        );
    }
    else {
        dessinerSpriteModele(fenetre, typeDroite, droiteX, solPreviewY, 0.88f, false);
    }

    // Badge central VS
    kitUi->getPoliceTitre().dessinerTexteCentre(
        fenetre,
        "VS",
        centreX,
        solPreviewY - 72.0f,
        1.55f,
        sf::Color(255, 215, 105)
    );

    kitUi->dessinerSeparateur(fenetre, centreX, zoneCadre.top + zoneCadre.height - 68.0f, zoneCadre.width - 32.0f, 2.0f);

    kitUi->getPolicePetite().dessinerTexteCentre(
        fenetre,
        nomGauche,
        gaucheX,
        zoneCadre.top + zoneCadre.height - 52.0f,
        1.55f,
        sf::Color(185, 245, 205)
    );

    kitUi->getPolicePetite().dessinerTexteCentre(
        fenetre,
        nomDroite,
        droiteX,
        zoneCadre.top + zoneCadre.height - 52.0f,
        1.55f,
        sf::Color(255, 195, 180)
    );

    std::string resumeStats = getStatsCourtesCombattant(typeGauche) + "   |   " +
        (droiteEstAleatoire ? "Boss Aléatoire" : getStatsCourtesCombattant(typeDroite));
    kitUi->getPolicePetite().dessinerTexteCentre(
        fenetre,
        resumeStats,
        centreX,
        zoneCadre.top + zoneCadre.height - 26.0f,
        1.48f,
        sf::Color(180, 195, 220)
    );
}
