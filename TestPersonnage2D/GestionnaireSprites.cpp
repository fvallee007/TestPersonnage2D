#include "GestionnaireSprites.h"
#include "AppConstants.h"
#include "Projectile.h"
#include <algorithm>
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

sf::Vector2f GestionnaireSprites::mesurerCentreRectangle(const sf::Image& img, const sf::IntRect& rect) {
    if (rect.width <= 0 || rect.height <= 0) {
        return sf::Vector2f(128.0f, 64.0f);
    }

    unsigned int debutX = static_cast<unsigned int>(std::max(0, rect.left));
    unsigned int debutY = static_cast<unsigned int>(std::max(0, rect.top));
    unsigned int finX = std::min(img.getSize().x, debutX + static_cast<unsigned int>(rect.width));
    unsigned int finY = std::min(img.getSize().y, debutY + static_cast<unsigned int>(rect.height));

    unsigned int minLocalX = static_cast<unsigned int>(rect.width);
    unsigned int maxLocalX = 0;
    unsigned int minLocalY = static_cast<unsigned int>(rect.height);
    unsigned int maxLocalY = 0;
    bool trouve = false;

    for (unsigned int y = debutY; y < finY; ++y) {
        for (unsigned int x = debutX; x < finX; ++x) {
            if (img.getPixel(x, y).a > 15) {
                unsigned int lx = x - debutX;
                unsigned int ly = y - debutY;
                if (lx < minLocalX) minLocalX = lx;
                if (lx > maxLocalX) maxLocalX = lx;
                if (ly < minLocalY) minLocalY = ly;
                if (ly > maxLocalY) maxLocalY = ly;
                trouve = true;
            }
        }
    }

    if (!trouve) {
        return sf::Vector2f(static_cast<float>(rect.width) * 0.5f, static_cast<float>(rect.height) * 0.5f);
    }

    return sf::Vector2f(
        (static_cast<float>(minLocalX) + static_cast<float>(maxLocalX)) * 0.5f,
        (static_cast<float>(minLocalY) + static_cast<float>(maxLocalY)) * 0.5f
    );
}

sf::Vector2f GestionnaireSprites::mesurerAncrageGaucheRectangle(const sf::Image& img, const sf::IntRect& rect) {
    if (rect.width <= 0 || rect.height <= 0) {
        return sf::Vector2f(128.0f, 64.0f);
    }

    unsigned int debutX = static_cast<unsigned int>(std::max(0, rect.left));
    unsigned int debutY = static_cast<unsigned int>(std::max(0, rect.top));
    unsigned int finX = std::min(img.getSize().x, debutX + static_cast<unsigned int>(rect.width));
    unsigned int finY = std::min(img.getSize().y, debutY + static_cast<unsigned int>(rect.height));

    unsigned int minLocalX = static_cast<unsigned int>(rect.width);
    unsigned int minLocalY = static_cast<unsigned int>(rect.height);
    unsigned int maxLocalY = 0;
    bool trouve = false;

    for (unsigned int y = debutY; y < finY; ++y) {
        for (unsigned int x = debutX; x < finX; ++x) {
            if (img.getPixel(x, y).a > 15) {
                unsigned int lx = x - debutX;
                unsigned int ly = y - debutY;
                if (lx < minLocalX) minLocalX = lx;
                if (ly < minLocalY) minLocalY = ly;
                if (ly > maxLocalY) maxLocalY = ly;
                trouve = true;
            }
        }
    }

    if (!trouve) {
        return sf::Vector2f(static_cast<float>(rect.width) * 0.5f, static_cast<float>(rect.height) * 0.5f);
    }

    return sf::Vector2f(
        static_cast<float>(minLocalX),
        (static_cast<float>(minLocalY) + static_cast<float>(maxLocalY)) * 0.5f
    );
}

const OriginesProjectileCache& GestionnaireSprites::obtenirOriginesProjectile(TypeProjectile type) {
    static std::unordered_map<int, OriginesProjectileCache> s_cacheOrigines;

    const int cle = static_cast<int>(type);
    auto it = s_cacheOrigines.find(cle);
    if (it != s_cacheOrigines.end()) {
        return it->second;
    }

    OriginesProjectileCache cache;

    if (type == TypeProjectile::BrasGolem) {
        sf::Image imgBras;
        if (imgBras.loadFromFile(AppConstants::CHEMIN_GOLEM_ARM_PROJECTILE)) {
            int largCase = static_cast<int>(imgBras.getSize().x) / AppConstants::COLONNES_GOLEM_ARM_PROJ;
            int hautCase = static_cast<int>(imgBras.getSize().y) / AppConstants::LIGNES_GOLEM_ARM_PROJ;
            for (int i = 0; i < AppConstants::NB_PLANS_GOLEM_ARM_PROJ; ++i) {
                int col = i % AppConstants::COLONNES_GOLEM_ARM_PROJ;
                int lig = i / AppConstants::COLONNES_GOLEM_ARM_PROJ;
                cache.deplacement.push_back(mesurerCentreRectangle(imgBras, sf::IntRect(col * largCase, lig * hautCase, largCase, hautCase)));
            }
        }
        sf::Image imgExpl;
        if (imgExpl.loadFromFile(AppConstants::CHEMIN_ORBE_SORCIERE_EXPLOSION) && AppConstants::NB_PLANS_ORBE_SORCIERE_EXPLOSION > 0) {
            int largCaseExpl = static_cast<int>(imgExpl.getSize().x) / AppConstants::NB_PLANS_ORBE_SORCIERE_EXPLOSION;
            int hautCaseExpl = static_cast<int>(imgExpl.getSize().y);
            for (int i = 0; i < AppConstants::NB_PLANS_ORBE_SORCIERE_EXPLOSION; ++i) {
                cache.explosion.push_back(mesurerCentreRectangle(imgExpl, sf::IntRect(i * largCaseExpl, 0, largCaseExpl, hautCaseExpl)));
            }
        }
        cache.aOriginePersonnalisee = (!cache.deplacement.empty() && !cache.explosion.empty());
    }
    else if (type == TypeProjectile::FlecheLeafRanger) {
        sf::Image img;
        if (img.loadFromFile(AppConstants::CHEMIN_LEAF_RANGER_PROJECTILES)) {
            int largeurCase = static_cast<int>(img.getSize().x) / AppConstants::COLONNES_LEAF_RANGER_PROJ;
            int hauteurCase = static_cast<int>(img.getSize().y) / AppConstants::LIGNES_LEAF_RANGER_PROJ;

            cache.deplacement.push_back(mesurerCentreRectangle(img, sf::IntRect(0, 0, largeurCase, hauteurCase)));
            for (int col = 0; col < 6; ++col) {
                cache.deplacement.push_back(mesurerCentreRectangle(img, sf::IntRect(col * largeurCase, hauteurCase, largeurCase, hauteurCase)));
            }

            float ancrageYFixe = mesurerCentreRectangle(img, sf::IntRect(0, 3 * hauteurCase, largeurCase, hauteurCase)).y;
            for (int col = 0; col < 7; ++col) {
                sf::Vector2f bordGauche = mesurerAncrageGaucheRectangle(img, sf::IntRect(col * largeurCase, 3 * hauteurCase, largeurCase, hauteurCase));
                cache.explosion.emplace_back(bordGauche.x + 32.0f, ancrageYFixe);
            }
        }
        else {
            cache.explosion.assign(7, sf::Vector2f(128.0f, 64.0f));
        }
        cache.aOriginePersonnalisee = true;
    }
    else if (type == TypeProjectile::VoleeFlechesLeafRanger) {
        sf::Vector2f centreVolee(128.0f, 64.0f);
        sf::Image img;
        if (img.loadFromFile(AppConstants::CHEMIN_LEAF_RANGER_PROJECTILES)) {
            int largeurCase = static_cast<int>(img.getSize().x) / AppConstants::COLONNES_LEAF_RANGER_PROJ;
            int hauteurCase = static_cast<int>(img.getSize().y) / AppConstants::LIGNES_LEAF_RANGER_PROJ;
            centreVolee = mesurerCentreRectangle(img, sf::IntRect(4 * largeurCase, 7 * hauteurCase, largeurCase, hauteurCase));
        }
        sf::Vector2f ancrageVolee(centreVolee.x, 118.0f);
        cache.deplacement.assign(10, ancrageVolee);
        cache.explosion.assign(10, ancrageVolee);
        cache.aOriginePersonnalisee = true;
    }
    else if (type == TypeProjectile::OrbeArcaniqueSorciere || type == TypeProjectile::OrbeNecromancien) {
        sf::Image imgMove;
        if (imgMove.loadFromFile(AppConstants::CHEMIN_ORBE_SORCIERE_MOVE) && AppConstants::NB_PLANS_ORBE_SORCIERE_MOVE > 0) {
            int largCaseMove = static_cast<int>(imgMove.getSize().x) / AppConstants::NB_PLANS_ORBE_SORCIERE_MOVE;
            int hautCaseMove = static_cast<int>(imgMove.getSize().y);
            for (int i = 0; i < AppConstants::NB_PLANS_ORBE_SORCIERE_MOVE; ++i) {
                cache.deplacement.push_back(mesurerCentreRectangle(imgMove, sf::IntRect(i * largCaseMove, 0, largCaseMove, hautCaseMove)));
            }
        }

        sf::Image imgExpl;
        if (imgExpl.loadFromFile(AppConstants::CHEMIN_ORBE_SORCIERE_EXPLOSION) && AppConstants::NB_PLANS_ORBE_SORCIERE_EXPLOSION > 0) {
            int largCaseExpl = static_cast<int>(imgExpl.getSize().x) / AppConstants::NB_PLANS_ORBE_SORCIERE_EXPLOSION;
            int hautCaseExpl = static_cast<int>(imgExpl.getSize().y);
            for (int i = 0; i < AppConstants::NB_PLANS_ORBE_SORCIERE_EXPLOSION; ++i) {
                cache.explosion.push_back(mesurerCentreRectangle(imgExpl, sf::IntRect(i * largCaseExpl, 0, largCaseExpl, hautCaseExpl)));
            }
        }

        cache.aOriginePersonnalisee = (!cache.deplacement.empty() && !cache.explosion.empty());
    }

    auto res = s_cacheOrigines.emplace(cle, std::move(cache));
    return res.first->second;
}