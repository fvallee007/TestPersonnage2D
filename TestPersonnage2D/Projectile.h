#pragma once
#include <SFML/Graphics.hpp>
#include <cstddef>
#include "Animation.h"

enum class TypeProjectile {
    BouleDeFeuWorm = 0,
    OrbeArcaniqueSorciere = 1
};

class Projectile {
public:
    Projectile();

    // Charge les animations de déplacement et d'explosion selon un vecteur de direction normalisé
    bool initialiser(
        const sf::Vector2f& positionDepart,
        const sf::Vector2f& directionNormalisee,
        TypeProjectile type = TypeProjectile::BouleDeFeuWorm
    );

    // Déplace le projectile et gère son explosion
    void mettreAJour(float dt);

    // Déclenche l'explosion au contact d'une cible
    void declencherExplosion();

    // Synchronisation réseau côté client
    void appliquerEtatReseau(const sf::Vector2f& position, const sf::Vector2f& direction, bool enExplosion);

    // Collisions et état
    sf::FloatRect getHitbox() const;
    TypeProjectile getType() const;
    sf::Vector2f getPosition() const { return m_position; }
    sf::Vector2f getDirection() const { return m_direction; }
    std::size_t getIndexPlan() const;
    int getDegats() const;
    bool vaVersLaDroite() const;
    bool estEnExplosion() const;
    bool estDetruit() const;

    // Dessine le projectile (et sa hitbox si F1 est activé)
    void dessiner(sf::RenderWindow& fenetre, bool afficherHitboxes = false) const;

private:
    void mettreAJourSprite();

private:
    TypeProjectile m_type;
    sf::Sprite m_sprite;
    Animation m_animDeplacement;
    Animation m_animExplosion;

    sf::Vector2f m_position;
    sf::Vector2f m_direction;
    bool m_versLaDroite;
    float m_angleDegres;
    bool m_enExplosion;
    bool m_detruit;
};