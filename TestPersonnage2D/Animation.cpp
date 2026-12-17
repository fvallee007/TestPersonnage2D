#include "Animation.h"
#include <iomanip>
#include <sstream>
#include <iostream>
#include <algorithm>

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
    return chargerGrille(cheminFichier, nombrePlans, 1, nombrePlans, dureeParPlan, enBoucle);
}

bool Animation::chargerGrille(const std::string& cheminFichier, int colonnes, int lignes, int nombrePlansActifs, float dureeParPlan, bool enBoucle) {
    m_textures.clear();
    m_rectangles.clear();
    m_estPlancheUnique = true;
    m_dureeParPlan = dureeParPlan;
    m_enBoucle = enBoucle;
    reinitialiser();

    if (colonnes <= 0 || lignes <= 0 || nombrePlansActifs <= 0) {
        return false;
    }

    auto texture = std::make_unique<sf::Texture>();
    if (!texture->loadFromFile(cheminFichier)) {
        std::cerr << "[Erreur] Impossible de charger la planche de sprites : " << cheminFichier << std::endl;
        return false;
    }

    sf::Vector2u tailleTotale = texture->getSize();
    int largeurPlan = static_cast<int>(tailleTotale.x) / colonnes;
    int hauteurPlan = static_cast<int>(tailleTotale.y) / lignes;
    int totalMax = std::min(nombrePlansActifs, colonnes * lignes);

    for (int i = 0; i < totalMax; ++i) {
        int col = i % colonnes;
        int lig = i / colonnes;
        m_rectangles.emplace_back(col * largeurPlan, lig * hauteurPlan, largeurPlan, hauteurPlan);
    }

    m_textures.push_back(std::move(texture));
    return !m_rectangles.empty();
}

bool Animation::chargerLigneGrille(const std::string& cheminFichier, int colonnes, int lignes, int ligneCible, int nombrePlansLigne, float dureeParPlan, bool enBoucle) {
    m_textures.clear();
    m_rectangles.clear();
    m_estPlancheUnique = true;
    m_dureeParPlan = dureeParPlan;
    m_enBoucle = enBoucle;
    reinitialiser();

    if (colonnes <= 0 || lignes <= 0 || ligneCible < 0 || ligneCible >= lignes || nombrePlansLigne <= 0) {
        return false;
    }

    auto texture = std::make_unique<sf::Texture>();
    if (!texture->loadFromFile(cheminFichier)) {
        std::cerr << "[Erreur] Impossible de charger la planche de sprites : " << cheminFichier << std::endl;
        return false;
    }

    sf::Vector2u tailleTotale = texture->getSize();
    int largeurPlan = static_cast<int>(tailleTotale.x) / colonnes;
    int hauteurPlan = static_cast<int>(tailleTotale.y) / lignes;
    int nbCols = std::min(nombrePlansLigne, colonnes);

    for (int col = 0; col < nbCols; ++col) {
        m_rectangles.emplace_back(col * largeurPlan, ligneCible * hauteurPlan, largeurPlan, hauteurPlan);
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

bool Animation::chargerSegmentsGrille(const std::string& cheminFichier, int colonnes, int lignes, const std::vector<std::pair<int, int>>& segmentsLignePlans, float dureeParPlan, bool enBoucle) {
    m_textures.clear();
    m_rectangles.clear();
    m_estPlancheUnique = true;
    m_dureeParPlan = dureeParPlan;
    m_enBoucle = enBoucle;
    reinitialiser();

    if (colonnes <= 0 || lignes <= 0 || segmentsLignePlans.empty()) {
        return false;
    }

    auto texture = std::make_unique<sf::Texture>();
    if (!texture->loadFromFile(cheminFichier)) {
        std::cerr << "[Erreur] Impossible de charger la planche de sprites : " << cheminFichier << std::endl;
        return false;
    }

    sf::Vector2u tailleTotale = texture->getSize();
    int largeurPlan = static_cast<int>(tailleTotale.x) / colonnes;
    int hauteurPlan = static_cast<int>(tailleTotale.y) / lignes;

    for (const auto& segment : segmentsLignePlans) {
        int ligneCible = segment.first;
        int nombrePlansLigne = segment.second;
        if (ligneCible < 0 || ligneCible >= lignes || nombrePlansLigne <= 0) {
            continue;
        }
        int nbCols = std::min(nombrePlansLigne, colonnes);
        for (int col = 0; col < nbCols; ++col) {
            m_rectangles.emplace_back(col * largeurPlan, ligneCible * hauteurPlan, largeurPlan, hauteurPlan);
        }
    }

    m_textures.push_back(std::move(texture));
    return !m_rectangles.empty();
}

bool Animation::chargerSequenceNumerotee(
    const std::string& prefixeChemin,
    int nombrePlans,
    int indexDepart,
    int nbChiffres,
    float dureeParPlan,
    bool enBoucle,
    const std::string& extension)
{
    m_textures.clear();
    m_rectangles.clear();
    m_estPlancheUnique = false;
    m_dureeParPlan = dureeParPlan;
    m_enBoucle = enBoucle;
    reinitialiser();

    for (int i = 0; i < nombrePlans; ++i) {
        std::ostringstream oss;
        oss << std::setw(nbChiffres) << std::setfill('0') << (indexDepart + i);
        std::string cheminComplet = prefixeChemin + oss.str() + extension;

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