#include "Entite.h"
#include "AppConstants.h"
#include <algorithm>

Entite::Entite(int pointsDeVieMax, float positionDepartX, float positionDepartY, bool regardeADroite)
    : m_position(positionDepartX, positionDepartY)
    , m_velocite(0.0f, 0.0f)
    , m_regardeADroite(regardeADroite)
    , m_pointsDeVie(pointsDeVieMax)
    , m_pointsDeVieMax(std::max(1, pointsDeVieMax))
    , m_vieAfficheeRetard(static_cast<float>(pointsDeVieMax))
    , m_timerPauseTrainee(0.0f)
    , m_timerStun(0.0f)
    , m_timerNomAttaque(0.0f)
{
}

bool Entite::estEtourdi() const {
    return m_timerStun > 0.0f;
}

void Entite::initialiserPoliceEtTextesBase(const sf::Font& police) {
    m_police = police;
    m_texteNomAttaque.setFont(m_police);
    m_texteNomAttaque.setCharacterSize(15);
    m_texteNomAttaque.setStyle(sf::Text::Bold);
}

void Entite::reinitialiserVieEtTextesBase() {
    m_pointsDeVie = m_pointsDeVieMax;
    m_vieAfficheeRetard = static_cast<float>(m_pointsDeVieMax);
    m_timerPauseTrainee = 0.0f;
    m_timerStun = 0.0f;
    m_degatsFlottants.clear();
    m_timerNomAttaque = 0.0f;
}

void Entite::ajouterTexteDegatFlottantBase(
    const std::string& texteStr,
    const sf::Color& couleur,
    unsigned int taillePolice,
    float posY)
{
    TexteDegatFlottant item;
    item.texte.setFont(m_police);
    item.texte.setStyle(sf::Text::Bold);
    item.texte.setCharacterSize(taillePolice);
    item.texte.setFillColor(couleur);
    item.texte.setString(texteStr);

    sf::FloatRect bounds = item.texte.getLocalBounds();
    item.texte.setOrigin(bounds.width / 2.0f, bounds.height / 2.0f);
    item.texte.setPosition(m_position.x, posY);
    item.tempsRestant = AppConstants::DUREE_AFFICHAGE_DEGAT_FLOTTANT;

    m_degatsFlottants.push_back(std::move(item));
}

void Entite::afficherNomAttaqueBase(const std::string& nom, const sf::Color& couleur, float posY) {
    m_texteNomAttaque.setString(nom);
    m_texteNomAttaque.setFillColor(couleur);
    sf::FloatRect bounds = m_texteNomAttaque.getLocalBounds();
    m_texteNomAttaque.setOrigin(bounds.width / 2.0f, bounds.height / 2.0f);
    m_texteNomAttaque.setPosition(m_position.x, posY);
    m_timerNomAttaque = AppConstants::DUREE_AFFICHAGE_NOM_ATTAQUE;
}

void Entite::mettreAJourTraineeVieEtTextes(float dt) {
    float vieCible = static_cast<float>(m_pointsDeVie);
    if (m_vieAfficheeRetard > vieCible) {
        if (m_timerPauseTrainee > 0.0f) {
            m_timerPauseTrainee = std::max(0.0f, m_timerPauseTrainee - dt);
        }
        else {
            m_vieAfficheeRetard = std::max(vieCible, m_vieAfficheeRetard - AppConstants::VITESSE_FONTE_TRAINEE_DEGAT * dt);
        }
    }
    else {
        m_vieAfficheeRetard = vieCible;
    }

    for (auto& item : m_degatsFlottants) {
        item.tempsRestant -= dt;
        item.texte.move(0.0f, -AppConstants::VITESSE_MONTEE_DEGAT_FLOTTANT * dt);

        float ratioAlpha = std::clamp(item.tempsRestant / AppConstants::DUREE_AFFICHAGE_DEGAT_FLOTTANT, 0.0f, 1.0f);
        sf::Color couleur = item.texte.getFillColor();
        couleur.a = static_cast<sf::Uint8>(255.0f * ratioAlpha);
        item.texte.setFillColor(couleur);
    }

    m_degatsFlottants.erase(
        std::remove_if(m_degatsFlottants.begin(), m_degatsFlottants.end(),
            [](const TexteDegatFlottant& item) { return item.tempsRestant <= 0.0f; }),
        m_degatsFlottants.end()
    );

    if (m_timerNomAttaque > 0.0f) {
        m_timerNomAttaque = std::max(0.0f, m_timerNomAttaque - dt);
        m_texteNomAttaque.move(0.0f, -AppConstants::VITESSE_MONTEE_NOM_ATTAQUE * dt);
        float ratioAlpha = std::clamp(m_timerNomAttaque / AppConstants::DUREE_AFFICHAGE_NOM_ATTAQUE, 0.0f, 1.0f);
        sf::Color couleur = m_texteNomAttaque.getFillColor();
        couleur.a = static_cast<sf::Uint8>(255.0f * ratioAlpha);
        m_texteNomAttaque.setFillColor(couleur);
    }
}