#include "GestionnaireSprites.h"
#include "AppConstants.h"
#include <iostream>

const sf::Texture* GestionnaireSprites::obtenirTexture(const std::string& chemin) {
    if (chemin.empty()) {
        return nullptr;
    }

    auto it = m_cacheTextures.find(chemin);
    if (it != m_cacheTextures.end()) {
        return it->second.get();
    }

    auto texture = std::make_unique<sf::Texture>();
    if (!texture->loadFromFile(chemin)) {
        std::cerr << "[GestionnaireSprites] Impossible de charger : " << chemin << std::endl;
        return nullptr;
    }

    const sf::Texture* ptr = texture.get();
    m_cacheTextures.emplace(chemin, std::move(texture));
    return ptr;
}

void GestionnaireSprites::prechargerTexture(const std::string& chemin) {
    obtenirTexture(chemin);
}

void GestionnaireSprites::viderCache() {
    m_cacheTextures.clear();
}

DefinitionSpriteIdleMinion GestionnaireSprites::getDefinitionIdleMinion(TypeMinionAssignation type) {
    DefinitionSpriteIdleMinion def;

    switch (type) {
    case TypeMinionAssignation::ChauveSouris:
        def.mode = ModeChargementSprite::PlancheHorizontale;
        def.chemin = AppConstants::CHEMIN_BAT_FLY;
        def.nbPlans = AppConstants::NB_PLANS_BAT_FLY;
        def.dureePlan = AppConstants::DUREE_PLAN_BAT_FLY;
        def.echellePortrait = 1.45f;
        def.decalageYPortrait = -8.0f;
        break;

    case TypeMinionAssignation::Slime:
        def.mode = ModeChargementSprite::PlancheHorizontale;
        def.chemin = AppConstants::CHEMIN_SLIME_IDLE;
        def.nbPlans = AppConstants::NB_PLANS_SLIME_IDLE;
        def.dureePlan = AppConstants::DUREE_PLAN_SLIME_IDLE;
        def.echellePortrait = 1.20f;
        def.decalageYPortrait = -12.0f;
        break;

    case TypeMinionAssignation::Rat:
        def.mode = ModeChargementSprite::PlancheHorizontale;
        def.chemin = AppConstants::CHEMIN_RAT_IDLE;
        def.nbPlans = AppConstants::NB_PLANS_RAT_IDLE;
        def.dureePlan = AppConstants::DUREE_PLAN_RAT_IDLE;
        def.echellePortrait = 1.25f;
        def.decalageYPortrait = -6.0f;
        break;

    case TypeMinionAssignation::Mimic:
        def.mode = ModeChargementSprite::PlancheHorizontale;
        def.chemin = AppConstants::CHEMIN_MIMIC_IDLE_TRANSFORMED;
        def.nbPlans = AppConstants::NB_PLANS_MIMIC_IDLE_TRANSFORMED;
        def.dureePlan = AppConstants::DUREE_PLAN_MIMIC_IDLE_TRANSFORMED;
        def.echellePortrait = 1.35f;
        def.decalageYPortrait = -6.0f;
        break;

    case TypeMinionAssignation::Squelette:
        def.mode = ModeChargementSprite::PlancheHorizontale;
        def.chemin = AppConstants::CHEMIN_SQUELETTE_IDLE;
        def.nbPlans = AppConstants::NB_PLANS_SQUELETTE_IDLE;
        def.dureePlan = AppConstants::DUREE_PLAN_SQUELETTE_IDLE;
        def.echellePortrait = 1.50f;
        def.decalageYPortrait = 0.0f;
        break;

    case TypeMinionAssignation::Undead:
        def.mode = ModeChargementSprite::LigneGrille;
        def.chemin = AppConstants::CHEMIN_UNDEAD_SHEET;
        def.colonnes = AppConstants::COLONNES_UNDEAD_SHEET;
        def.lignes = AppConstants::LIGNES_UNDEAD_SHEET;
        def.ligneCible = AppConstants::LIGNE_UNDEAD_IDLE;
        def.nbPlans = AppConstants::NB_PLANS_UNDEAD_IDLE;
        def.dureePlan = AppConstants::DUREE_PLAN_UNDEAD_IDLE;
        def.echellePortrait = 1.35f;
        def.decalageYPortrait = 0.0f;
        break;

    case TypeMinionAssignation::FireDemon:
        def.mode = ModeChargementSprite::SequenceNumerotee;
        def.chemin = AppConstants::CHEMIN_FIRE_DEMON_IDLE;
        def.nbPlans = AppConstants::NB_PLANS_FIRE_DEMON_IDLE;
        def.indexDepartSequence = 1;
        def.nbChiffresSequence = 3;
        def.dureePlan = AppConstants::DUREE_PLAN_FIRE_DEMON_IDLE;
        def.echellePortrait = 0.72f;
        def.decalageYPortrait = 0.0f;
        def.regardeGaucheParDefaut = true;
        break;

    case TypeMinionAssignation::LittleWorm:
        def.mode = ModeChargementSprite::LigneGrille;
        def.chemin = "assets/Monsters/LittleWorm/Worm Sprite Sheet - Right.png";
        def.colonnes = 8;
        def.lignes = 8;
        def.ligneCible = 0;
        def.nbPlans = 8;
        def.dureePlan = 0.12f;
        def.echellePortrait = 1.75f;
        def.decalageYPortrait = -10.0f;
        break;

    case TypeMinionAssignation::Minotaure:
        def.mode = ModeChargementSprite::LigneGrille;
        def.chemin = "assets/Monsters/Minotaure/minotaur_288x160_SpriteSheet.png";
        def.colonnes = 16;
        def.lignes = 3;
        def.ligneCible = 0;
        def.nbPlans = 16;
        def.dureePlan = 0.08f;
        def.echellePortrait = 0.56f;
        def.decalageYPortrait = 0.0f;
        def.regardeGaucheParDefaut = true;
        break;

    default:
        break;
    }

    return def;
}

bool GestionnaireSprites::chargerAnimationIdleMinion(Animation& anim, TypeMinionAssignation type) {
    const DefinitionSpriteIdleMinion def = getDefinitionIdleMinion(type);
    if (def.chemin.empty()) {
        return false;
    }

    switch (def.mode) {
    case ModeChargementSprite::PlancheHorizontale:
        return anim.chargerPlanche(def.chemin, def.nbPlans, def.dureePlan, true);
    case ModeChargementSprite::LigneGrille:
        return anim.chargerLigneGrille(def.chemin, def.colonnes, def.lignes, def.ligneCible, def.nbPlans, def.dureePlan, true);
    case ModeChargementSprite::SequenceNumerotee:
        return anim.chargerSequenceNumerotee(
            def.chemin,
            def.nbPlans,
            def.indexDepartSequence,
            def.nbChiffresSequence,
            def.dureePlan,
            true
        );
    default:
        return false;
    }
}