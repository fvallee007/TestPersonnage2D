#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "Projectile.h"
#include "GestionnaireAudio.h"

class GestionnaireProjectiles {
public:
    GestionnaireProjectiles() = default;

    void vider();
    void ajouter(Projectile&& projectile);

    void mettreAJour(float dt, GestionnaireAudio* audio = nullptr);
    void dessiner(sf::RenderWindow& cible, bool afficherHitboxes) const;

    std::vector<Projectile>& getProjectiles() { return m_projectiles; }
    const std::vector<Projectile>& getProjectiles() const { return m_projectiles; }

private:
    std::vector<Projectile> m_projectiles;
};