#include "GestionnaireProjectiles.h"
#include <algorithm>

void GestionnaireProjectiles::vider() {
    m_projectiles.clear();
}

void GestionnaireProjectiles::ajouter(Projectile&& projectile) {
    m_projectiles.push_back(std::move(projectile));
}

void GestionnaireProjectiles::mettreAJour(float dt, GestionnaireAudio* audio) {
    for (auto& proj : m_projectiles) {
        bool etaitEnExplosion = proj.estEnExplosion();
        proj.mettreAJour(dt);
        if (audio && !etaitEnExplosion && proj.estEnExplosion()) {
            audio->jouerSon(IdSon::ExplosionBouleDeFeu, 0.92f);
        }
    }

    m_projectiles.erase(
        std::remove_if(m_projectiles.begin(), m_projectiles.end(),
            [](const Projectile& p) { return p.estDetruit(); }),
        m_projectiles.end()
    );
}

void GestionnaireProjectiles::dessiner(sf::RenderWindow& cible, bool afficherHitboxes) const {
    for (const auto& proj : m_projectiles) {
        proj.dessiner(cible, afficherHitboxes);
    }
}