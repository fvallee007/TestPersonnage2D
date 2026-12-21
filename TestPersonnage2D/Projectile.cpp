#include "Projectile.h"
#include "AppConstants.h"
#include "GestionnaireSprites.h"
#include <cmath>
#include <algorithm>

Projectile::Projectile()
    : m_type(TypeProjectile::BouleDeFeuWorm)
    , m_aOriginePersonnalisee(false)
    , m_position(0.0f, 0.0f)
    , m_direction(1.0f, 0.0f)
    , m_versLaDroite(true)
    , m_angleDegres(0.0f)
    , m_enExplosion(false)
    , m_detruit(false)
    , m_degatsVoleeAppliques(false)
{
}

bool Projectile::initialiser(const sf::Vector2f& positionDepart, const sf::Vector2f& directionNormalisee, TypeProjectile type) {
    m_type = type;
    m_aOriginePersonnalisee = false;
    m_degatsVoleeAppliques = false;
    m_originesDeplacement.clear();
    m_originesExplosion.clear();

    if (m_type == TypeProjectile::BrasGolem) {
        if (!m_animDeplacement.chargerGrille(
            AppConstants::CHEMIN_GOLEM_ARM_PROJECTILE,
            AppConstants::COLONNES_GOLEM_ARM_PROJ,
            AppConstants::LIGNES_GOLEM_ARM_PROJ,
            AppConstants::NB_PLANS_GOLEM_ARM_PROJ,
            AppConstants::DUREE_PLAN_GOLEM_ARM_PROJ,
            true)) {
            return false;
        }
        if (!m_animExplosion.chargerPlanche(
            AppConstants::CHEMIN_ORBE_SORCIERE_EXPLOSION,
            AppConstants::NB_PLANS_ORBE_SORCIERE_EXPLOSION,
            AppConstants::DUREE_PLAN_ORBE_SORCIERE_EXPLOSION,
            false)) {
            return false;
        }
    }
    else if (m_type == TypeProjectile::FlecheLeafRanger) {
        if (!m_animDeplacement.chargerSegmentsGrille(
            AppConstants::CHEMIN_LEAF_RANGER_PROJECTILES, AppConstants::COLONNES_LEAF_RANGER_PROJ, AppConstants::LIGNES_LEAF_RANGER_PROJ,
            { { 0, 1 },{ 1, 6 } }, 0.05f, true)) {
            return false;
        }
        if (!m_animExplosion.chargerLigneGrille(
            AppConstants::CHEMIN_LEAF_RANGER_PROJECTILES, AppConstants::COLONNES_LEAF_RANGER_PROJ, AppConstants::LIGNES_LEAF_RANGER_PROJ,
            3, 7, 0.045f, false)) {
            return false;
        }
    }
    else if (m_type == TypeProjectile::VoleeFlechesLeafRanger) {
        if (!m_animDeplacement.chargerLigneGrille(
            AppConstants::CHEMIN_LEAF_RANGER_PROJECTILES, AppConstants::COLONNES_LEAF_RANGER_PROJ, AppConstants::LIGNES_LEAF_RANGER_PROJ,
            7, 10, 0.065f, false)) {
            return false;
        }
        if (!m_animExplosion.chargerLigneGrille(
            AppConstants::CHEMIN_LEAF_RANGER_PROJECTILES, AppConstants::COLONNES_LEAF_RANGER_PROJ, AppConstants::LIGNES_LEAF_RANGER_PROJ,
            7, 10, 0.065f, false)) {
            return false;
        }
    }
    else if (m_type == TypeProjectile::OrbeArcaniqueSorciere || m_type == TypeProjectile::OrbeNecromancien) {
        if (!m_animDeplacement.chargerPlanche(
            AppConstants::CHEMIN_ORBE_SORCIERE_MOVE, AppConstants::NB_PLANS_ORBE_SORCIERE_MOVE, AppConstants::DUREE_PLAN_ORBE_SORCIERE_MOVE, true)) {
            return false;
        }

        if (!m_animExplosion.chargerPlanche(
            AppConstants::CHEMIN_ORBE_SORCIERE_EXPLOSION, AppConstants::NB_PLANS_ORBE_SORCIERE_EXPLOSION, AppConstants::DUREE_PLAN_ORBE_SORCIERE_EXPLOSION, false)) {
            return false;
        }
    }
    else {
        if (!m_animDeplacement.chargerPlanche(
            AppConstants::CHEMIN_FIREBALL_MOVE, AppConstants::NB_PLANS_FIREBALL_MOVE, AppConstants::DUREE_PLAN_FIREBALL_MOVE, true)) {
            return false;
        }

        if (!m_animExplosion.chargerPlanche(
            AppConstants::CHEMIN_FIREBALL_EXPLOSION, AppConstants::NB_PLANS_FIREBALL_EXPLOSION, AppConstants::DUREE_PLAN_FIREBALL_EXPLOSION, false)) {
            return false;
        }
    }

    const OriginesProjectileCache& cacheOrigines = GestionnaireSprites::obtenirOriginesProjectile(m_type);
    m_originesDeplacement = cacheOrigines.deplacement;
    m_originesExplosion = cacheOrigines.explosion;
    m_aOriginePersonnalisee = cacheOrigines.aOriginePersonnalisee;

    m_position = positionDepart;

    float longueur = std::sqrt(directionNormalisee.x * directionNormalisee.x + directionNormalisee.y * directionNormalisee.y);
    if (longueur > 0.0001f) {
        m_direction = sf::Vector2f(directionNormalisee.x / longueur, directionNormalisee.y / longueur);
    }
    else {
        m_direction = sf::Vector2f(1.0f, 0.0f);
    }

    m_versLaDroite = m_direction.x >= 0.0f;

    constexpr float RAD_TO_DEG = 57.2957795f;
    float absX = std::max(0.001f, std::abs(m_direction.x));
    float angleElevation = std::atan2(m_direction.y, absX) * RAD_TO_DEG;
    m_angleDegres = (m_type == TypeProjectile::VoleeFlechesLeafRanger)
        ? 0.0f
        : (m_versLaDroite ? angleElevation : -angleElevation);

    m_enExplosion = false;
    m_detruit = false;
    mettreAJourSprite();
    return true;
}

void Projectile::appliquerEtatReseau(const sf::Vector2f& position, const sf::Vector2f& direction, bool enExplosion) {
    m_position = position;
    m_direction = direction;
    m_versLaDroite = m_direction.x >= 0.0f;
    constexpr float RAD_TO_DEG = 57.2957795f;
    float absX = std::max(0.001f, std::abs(m_direction.x));
    float angleElevation = std::atan2(m_direction.y, absX) * RAD_TO_DEG;
    m_angleDegres = (m_type == TypeProjectile::VoleeFlechesLeafRanger)
        ? 0.0f
        : (m_versLaDroite ? angleElevation : -angleElevation);

    if (enExplosion && !m_enExplosion) {
        declencherExplosion();
    }
    mettreAJourSprite();
}

void Projectile::declencherExplosion() {
    if (m_type == TypeProjectile::VoleeFlechesLeafRanger) {
        m_degatsVoleeAppliques = true;
        return;
    }
    if (!m_enExplosion) {
        m_enExplosion = true;
        m_animExplosion.reinitialiser();
    }
}

void Projectile::mettreAJour(float dt) {
    if (m_detruit) {
        return;
    }

    if (m_type == TypeProjectile::VoleeFlechesLeafRanger) {
        m_animDeplacement.mettreAJour(dt);
        if (m_animDeplacement.estTerminee()) {
            m_detruit = true;
        }
        mettreAJourSprite();
        return;
    }

    float vitesse = AppConstants::VITESSE_FIREBALL;
    if (estProjectileHeros()) {
        vitesse = AppConstants::VITESSE_FLECHE_LEAF_RANGER;
    }
    else if (m_type == TypeProjectile::BrasGolem) {
        vitesse = AppConstants::VITESSE_BRAS_GOLEM;
    }
    else if (m_type == TypeProjectile::OrbeArcaniqueSorciere || m_type == TypeProjectile::OrbeNecromancien) {
        vitesse = AppConstants::VITESSE_ORBE_SORCIERE;
    }

    if (!m_enExplosion) {
        m_position += m_direction * (vitesse * dt);
        m_animDeplacement.mettreAJour(dt);

        if (m_position.y >= AppConstants::POSITION_SOL_Y - 12.0f) {
            m_position.y = AppConstants::POSITION_SOL_Y - 12.0f;
            declencherExplosion();
        }
        else if (m_position.x < -100.0f || m_position.x > static_cast<float>(AppConstants::LARGEUR_MONDE) + 100.0f ||
            m_position.y < -100.0f) {
            m_detruit = true;
        }
    }
    else {
        m_animExplosion.mettreAJour(dt);
        if (m_animExplosion.estTerminee()) {
            m_detruit = true;
        }
    }

    mettreAJourSprite();
}

void Projectile::mettreAJourSprite() {
    const Animation& animActive = m_enExplosion ? m_animExplosion : m_animDeplacement;
    m_sprite.setTexture(animActive.getTextureActuelle(), true);
    m_sprite.setTextureRect(animActive.getRectActuel());

    sf::FloatRect bounds = m_sprite.getLocalBounds();
    if (m_aOriginePersonnalisee) {
        std::size_t idx = animActive.getIndexActuel();
        if (m_enExplosion) {
            if (idx < m_originesExplosion.size()) {
                m_sprite.setOrigin(m_originesExplosion[idx]);
            }
            else {
                m_sprite.setOrigin(bounds.width / 2.0f, bounds.height / 2.0f);
            }
        }
        else {
            if (idx < m_originesDeplacement.size()) {
                m_sprite.setOrigin(m_originesDeplacement[idx]);
            }
            else {
                m_sprite.setOrigin(bounds.width / 2.0f, bounds.height / 2.0f);
            }
        }
    }
    else {
        m_sprite.setOrigin(bounds.width / 2.0f, bounds.height / 2.0f);
    }

    float echelle = AppConstants::ECHELLE_FIREBALL;
    if (estProjectileHeros()) {
        echelle = AppConstants::ECHELLE_FLECHE_LEAF_RANGER;
    }
    else if (m_type == TypeProjectile::BrasGolem) {
        echelle = m_enExplosion ? AppConstants::ECHELLE_ORBE_SORCIERE : AppConstants::ECHELLE_BRAS_GOLEM;
    }
    else if (m_type == TypeProjectile::OrbeArcaniqueSorciere || m_type == TypeProjectile::OrbeNecromancien) {
        echelle = AppConstants::ECHELLE_ORBE_SORCIERE;
    }

    // Sur arm_projectile_glowing.png, le bras pointe vers la gauche par défaut
    float echelleX = (m_type == TypeProjectile::BrasGolem && !m_enExplosion)
        ? (m_versLaDroite ? -echelle : echelle)
        : (m_versLaDroite ? echelle : -echelle);
    m_sprite.setScale(echelleX, echelle);
    m_sprite.setRotation(m_enExplosion ? 0.0f : m_angleDegres);
    m_sprite.setPosition(m_position);

    if (m_type == TypeProjectile::OrbeNecromancien) {
        m_sprite.setColor(sf::Color(255, 0, 0));
    }
    else if (m_type == TypeProjectile::BrasGolem && m_enExplosion) {
        m_sprite.setColor(sf::Color(115, 235, 255));
    }
    else {
        m_sprite.setColor(sf::Color::White);
    }
}

sf::FloatRect Projectile::getHitbox() const {
    if (m_type == TypeProjectile::VoleeFlechesLeafRanger) {
        if (m_degatsVoleeAppliques || m_animDeplacement.getIndexActuel() < 2) {
            return sf::FloatRect(0.0f, 0.0f, 0.0f, 0.0f);
        }
        return sf::FloatRect(m_position.x - 65.0f, m_position.y - 165.0f, 130.0f, 175.0f);
    }
    if (m_type == TypeProjectile::FlecheLeafRanger) {
        return sf::FloatRect(m_position.x - 24.0f, m_position.y - 10.0f, 48.0f, 20.0f);
    }
    if (m_type == TypeProjectile::BrasGolem) {
        return sf::FloatRect(m_position.x - 32.0f, m_position.y - 14.0f, 64.0f, 28.0f);
    }
    return sf::FloatRect(m_position.x - 16.0f, m_position.y - 16.0f, 32.0f, 32.0f);
}

TypeProjectile Projectile::getType() const {
    return m_type;
}

std::size_t Projectile::getIndexPlan() const {
    return m_enExplosion ? m_animExplosion.getIndexActuel() : m_animDeplacement.getIndexActuel();
}

int Projectile::getDegats() const {
    if (m_type == TypeProjectile::FlecheLeafRanger) {
        return AppConstants::DEGATS_LEAF_RANGER_FLECHE;
    }
    if (m_type == TypeProjectile::VoleeFlechesLeafRanger) {
        return AppConstants::DEGATS_LEAF_RANGER_FLECHE_RONCE;
    }
    if (m_type == TypeProjectile::BrasGolem) {
        return AppConstants::DEGATS_BRAS_GOLEM;
    }
    if (m_type == TypeProjectile::OrbeNecromancien) {
        return AppConstants::DEGATS_ORBE_NECROMANCIEN;
    }
    return (m_type == TypeProjectile::OrbeArcaniqueSorciere)
        ? AppConstants::DEGATS_ORBE_SORCIERE
        : AppConstants::DEGATS_FIREBALL;
}

bool Projectile::estProjectileHeros() const {
    return m_type == TypeProjectile::FlecheLeafRanger || m_type == TypeProjectile::VoleeFlechesLeafRanger;
}

bool Projectile::vaVersLaDroite() const {
    return m_versLaDroite;
}

bool Projectile::estEnExplosion() const {
    return m_enExplosion;
}

bool Projectile::estDetruit() const {
    return m_detruit;
}

void Projectile::dessiner(sf::RenderWindow& fenetre, bool afficherHitboxes) const {
    if (!m_detruit) {
        fenetre.draw(m_sprite);

        if (afficherHitboxes && !m_enExplosion) {
            sf::FloatRect hb = getHitbox();
            sf::RectangleShape rectHit(sf::Vector2f(hb.width, hb.height));
            rectHit.setPosition(hb.left, hb.top);
            sf::Color couleurHit = estProjectileHeros()
                ? sf::Color(110, 245, 130)
                : ((m_type == TypeProjectile::OrbeNecromancien)
                    ? sf::Color(255, 70, 95)
                    : ((m_type == TypeProjectile::OrbeArcaniqueSorciere)
                        ? sf::Color(175, 95, 255)
                        : sf::Color(255, 140, 0)));
            rectHit.setFillColor(sf::Color(couleurHit.r, couleurHit.g, couleurHit.b, 65));
            rectHit.setOutlineThickness(1.5f);
            rectHit.setOutlineColor(couleurHit);
            fenetre.draw(rectHit);
        }
    }
}

void Projectile::setPositionX(float x) {
    m_position.x = x;
    m_sprite.setPosition(m_position);
}