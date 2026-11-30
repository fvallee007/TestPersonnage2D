#include "Animation.h"
#include <iostream>

Animation::Animation()
    : m_estPlancheUnique(false)
    , m_dureeParPlan(0.1f)
    , m_tempsEcoule(0.0f)
    , m_indexActuel(0)
    , m_enBoucle(true)
    , m_terminee(false)
{
}

bool Animation::charger(const std::string& prefixeChemin, int nombrePlans, float dureeParPlan, bool enBoucle, const std::string& extension) {
    m_textures.clear();
    m_rectangles.clear();
    m_estPlancheUnique = false;
    m_dureeParPlan = dureeParPlan;
    m_enBoucle = enBoucle;
    reinitialiser();

    for (int i = 0; i < nombrePlans; ++i) {
        std::string cheminComplet = prefixeChemin + std::to_string(i) + extension;
        auto texture = std::make_unique<sf::Texture>();

        if (!texture->loadFromFile(cheminComplet)) {
            std::cerr << "[Erreur] Impossible de charger la texture : " << cheminComplet << std::endl;
            return false;
        }

        sf::Vector2u taille = texture->getSize();
        m_rectangles.emplace_back(0, 0, static_cast<int>(taille.x), static_cast<int>(taille.y));
        m_textures.push_back(std::move(texture));
    }

    return !m_textures.empty();
}

bool Animation::chargerPlanche(const std::string& cheminFichier, int nombrePlans, float dureeParPlan, bool enBoucle) {
    m_textures.clear();
    m_rectangles.clear();
    m_estPlancheUnique = true;
    m_dureeParPlan = dureeParPlan;
    m_enBoucle = enBoucle;
    reinitialiser();

    if (nombrePlans <= 0) {
        return false;
    }

    auto texture = std::make_unique<sf::Texture>();
    if (!texture->loadFromFile(cheminFichier)) {
        std::cerr << "[Erreur] Impossible de charger la planche de sprites : " << cheminFichier << std::endl;
        return false;
    }

    sf::Vector2u tailleTotale = texture->getSize();
    int largeurPlan = static_cast<int>(tailleTotale.x) / nombrePlans;
    int hauteurPlan = static_cast<int>(tailleTotale.y);

    for (int i = 0; i < nombrePlans; ++i) {
        m_rectangles.emplace_back(i * largeurPlan, 0, largeurPlan, hauteurPlan);
    }

    m_textures.push_back(std::move(texture));
    return !m_rectangles.empty();
}

void Animation::mettreAJour(float dt) {
    if (m_rectangles.empty() || m_terminee) {
        return;
    }

    m_tempsEcoule += dt;

    while (m_tempsEcoule >= m_dureeParPlan) {
        m_tempsEcoule -= m_dureeParPlan;
        m_indexActuel++;

        if (m_indexActuel >= m_rectangles.size()) {
            if (m_enBoucle) {
                m_indexActuel = 0;
            }
            else {
                m_indexActuel = m_rectangles.size() - 1;
                m_terminee = true;
                break;
            }
        }
    }
}

void Animation::reinitialiser() {
    m_tempsEcoule = 0.0f;
    m_indexActuel = 0;
    m_terminee = false;
}

void Animation::setDureeParPlan(float nouvelleDuree) {
    m_dureeParPlan = nouvelleDuree;
}

const sf::Texture& Animation::getTextureActuelle() const {
    if (m_estPlancheUnique) {
        return *m_textures[0];
    }
    return *m_textures[m_indexActuel];
}

sf::IntRect Animation::getRectActuel() const {
    return m_rectangles[m_indexActuel];
}

std::size_t Animation::getIndexActuel() const {
    return m_indexActuel;
}

bool Animation::estTerminee() const {
    return m_terminee;
}