#include "Projectile.h"
#include "AppConstants.h"
#include <cmath>
#include <algorithm>

Projectile::Projectile()
    : m_type(TypeProjectile::BouleDeFeuWorm)
    , m_position(0.0f, 0.0f)
    , m_direction(1.0f, 0.0f)
    , m_versLaDroite(true)
    , m_angleDegres(0.0f)
    , m_enExplosion(false)
    , m_detruit(false)
{
}

bool Projectile::initialiser(const sf::Vector2f& positionDepart, const sf::Vector2f& directionNormalisee, TypeProjectile type) {
    m_type = type;

    if (m_type == TypeProjectile::OrbeArcaniqueSorciere) {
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
    m_angleDegres = m_versLaDroite ? angleElevation : -angleElevation;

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
    m_angleDegres = m_versLaDroite ? angleElevation : -angleElevation;

    if (enExplosion && !m_enExplosion) {
        declencherExplosion();
    }
    mettreAJourSprite();
}

void Projectile::declencherExplosion() {
    if (!m_enExplosion) {
        m_enExplosion = true;
        m_animExplosion.reinitialiser();
    }
}

void Projectile::mettreAJour(float dt) {
    if (m_detruit) {
        return;
    }

    float vitesse = (m_type == TypeProjectile::OrbeArcaniqueSorciere)
        ? AppConstants::VITESSE_ORBE_SORCIERE
        : AppConstants::VITESSE_FIREBALL;

    if (!m_enExplosion) {
        m_position += m_direction * (vitesse * dt);
        m_animDeplacement.mettreAJour(dt);

        if (m_position.y >= AppConstants::POSITION_SOL_Y - 12.0f) {
            m_position.y = AppConstants::POSITION_SOL_Y - 12.0f;
            declencherExplosion();
        }
        else if (m_position.x < -100.0f || m_position.x > static_cast<float>(AppConstants::LARGEUR_FENETRE) + 100.0f ||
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
    m_sprite.setOrigin(bounds.width / 2.0f, bounds.height / 2.0f);

    float echelle = (m_type == TypeProjectile::OrbeArcaniqueSorciere)
        ? AppConstants::ECHELLE_ORBE_SORCIERE
        : AppConstants::ECHELLE_FIREBALL;
    float echelleX = m_versLaDroite ? echelle : -echelle;
    m_sprite.setScale(echelleX, echelle);
    m_sprite.setRotation(m_enExplosion ? 0.0f : m_angleDegres);
    m_sprite.setPosition(m_position);
}

sf::FloatRect Projectile::getHitbox() const {
    return sf::FloatRect(m_position.x - 16.0f, m_position.y - 16.0f, 32.0f, 32.0f);
}

TypeProjectile Projectile::getType() const {
    return m_type;
}

std::size_t Projectile::getIndexPlan() const {
    return m_enExplosion ? m_animExplosion.getIndexActuel() : m_animDeplacement.getIndexActuel();
}

int Projectile::getDegats() const {
    return (m_type == TypeProjectile::OrbeArcaniqueSorciere)
        ? AppConstants::DEGATS_ORBE_SORCIERE
        : AppConstants::DEGATS_FIREBALL;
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
            sf::Color couleurHit = (m_type == TypeProjectile::OrbeArcaniqueSorciere)
                ? sf::Color(175, 95, 255)
                : sf::Color(255, 140, 0);
            rectHit.setFillColor(sf::Color(couleurHit.r, couleurHit.g, couleurHit.b, 65));
            rectHit.setOutlineThickness(1.5f);
            rectHit.setOutlineColor(couleurHit);
            fenetre.draw(rectHit);
        }
    }
}