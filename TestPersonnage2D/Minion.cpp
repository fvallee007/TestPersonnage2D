#include "Minion.h"
#include "AppConstants.h"
#include <algorithm>
#include <string>
#include <cstdint>
#include <cmath>

const InterfacePixel* Minion::s_kitUi = nullptr;

Minion::Minion(int pointsDeVieMax, float offsetBarreVieY, float largeurBarreVie, float hauteurBarreVie,
    sf::Color couleurVie, sf::Color couleurContour)
    : m_police(nullptr)
    , m_position(0.0f, AppConstants::POSITION_SOL_Y)
    , m_vitesse(0.0f, 0.0f)
    , m_regardeADroite(false)
    , m_surPlateforme(false)
    , m_pointsDeVie(std::max(1, pointsDeVieMax))
    , m_pointsDeVieMax(std::max(1, pointsDeVieMax))
    , m_vieAfficheeRetard(static_cast<float>(std::max(1, pointsDeVieMax)))
    , m_timerPauseTrainee(0.0f)
    , m_offsetBarreVieY(offsetBarreVieY)
    , m_largeurBarreVie(largeurBarreVie)
    , m_hauteurBarreVie(hauteurBarreVie)
    , m_couleurVie(couleurVie)
    , m_couleurContour(couleurContour)
{
    
}


void Minion::initialiserBase(const sf::Font* police) {
    m_police = police;
    reinitialiserStatsVie();
}

void Minion::reinitialiserStatsVie() {
    m_pointsDeVie = m_pointsDeVieMax;
    m_vieAfficheeRetard = static_cast<float>(m_pointsDeVieMax);
    m_timerPauseTrainee = 0.0f;
}

void Minion::mettreAJourBarreVie(float dt) {
    float vieActuelle = static_cast<float>(m_pointsDeVie);
    if (m_vieAfficheeRetard < vieActuelle) {
        m_vieAfficheeRetard = vieActuelle;
        m_timerPauseTrainee = 0.0f;
        return;
    }

    if (m_vieAfficheeRetard > vieActuelle) {
        if (m_timerPauseTrainee > 0.0f) {
            m_timerPauseTrainee = std::max(0.0f, m_timerPauseTrainee - dt);
        }
        else {
            m_vieAfficheeRetard = std::max(
                vieActuelle,
                m_vieAfficheeRetard - AppConstants::VITESSE_FONTE_TRAINEE_DEGAT * dt
            );
        }
    }
}

void Minion::dessinerBarreVie(sf::RenderTarget& cible, bool afficherTextePv, float decalageX) const {
    if (!estVivant() || m_pointsDeVieMax <= 0) {
        return;
    }

    float centreX = m_position.x + decalageX;
    float y = m_position.y - m_offsetBarreVieY;
    float ratioRetard = std::clamp(m_vieAfficheeRetard / static_cast<float>(m_pointsDeVieMax), 0.0f, 1.0f);
    float ratioActuel = std::clamp(static_cast<float>(m_pointsDeVie) / static_cast<float>(m_pointsDeVieMax), 0.0f, 1.0f);

    if (s_kitUi != nullptr && s_kitUi->estHudCombatCharge()) {
        float largeurPixel = std::max(38.0f, m_largeurBarreVie + 6.0f);
        float hauteurPixel = std::max(8.0f, m_hauteurBarreVie + 2.0f);

        s_kitUi->dessinerBarreVieMinion(
            cible,
            centreX,
            y,
            largeurPixel,
            hauteurPixel,
            ratioActuel,
            ratioRetard,
            m_couleurVie
        );

        if (afficherTextePv) {
            s_kitUi->dessinerChiffresHud(
                cible,
                std::to_string(m_pointsDeVie),
                centreX,
                y - 9.0f,
                CouleurChiffresHud::Blanc,
                1.05f
            );
        }
        return;
    }

    float x = centreX - m_largeurBarreVie / 2.0f;

    sf::RectangleShape fond(sf::Vector2f(m_largeurBarreVie + 2.0f, m_hauteurBarreVie + 2.0f));
    fond.setPosition(x - 1.0f, y - 1.0f);
    fond.setFillColor(sf::Color(10, 10, 14, 210));
    fond.setOutlineColor(m_couleurContour);
    fond.setOutlineThickness(1.0f);
    cible.draw(fond);

    if (ratioRetard > 0.0f) {
        sf::RectangleShape barreRouge(sf::Vector2f(m_largeurBarreVie * ratioRetard, m_hauteurBarreVie));
        barreRouge.setPosition(x, y);
        barreRouge.setFillColor(sf::Color(220, 50, 50, 235));
        cible.draw(barreRouge);
    }

    if (ratioActuel > 0.0f) {
        sf::RectangleShape barreVie(sf::Vector2f(m_largeurBarreVie * ratioActuel, m_hauteurBarreVie));
        barreVie.setPosition(x, y);
        barreVie.setFillColor(m_couleurVie);
        cible.draw(barreVie);
    }

    if (afficherTextePv && m_police != nullptr) {
        sf::Text textePv(std::to_string(m_pointsDeVie), *m_police, 11);
        textePv.setStyle(sf::Text::Bold);
        textePv.setFillColor(m_couleurVie);
        sf::FloatRect rect = textePv.getLocalBounds();
        textePv.setPosition(centreX - rect.width / 2.0f, y - 14.0f);
        cible.draw(textePv);
    }
}


void Minion::appliquerGraviteEtPlateformes(float dt, const std::vector<sf::FloatRect>& plateformes) {
    float ancienY = m_position.y;

    bool estPose = (m_position.y >= AppConstants::POSITION_SOL_Y - 0.5f) || m_surPlateforme;
    if (!estPose || m_vitesse.y != 0.0f) {
        m_vitesse.y += AppConstants::GRAVITE * dt;
        m_position.y += m_vitesse.y * dt;
    }

    bool surUnePlateforme = false;
    for (const auto& plat : plateformes) {
        bool dansLaLargeurPlateforme = (m_position.x >= plat.left + 10.0f) &&
            (m_position.x <= plat.left + plat.width - 10.0f);

        if (m_surPlateforme && std::abs(ancienY - plat.top) <= 6.0f && m_vitesse.y >= 0.0f) {
            if (dansLaLargeurPlateforme) {
                m_position.y = plat.top;
                m_vitesse.y = 0.0f;
                surUnePlateforme = true;
                break;
            }
        }
        else if (m_vitesse.y >= 0.0f && dansLaLargeurPlateforme &&
            ancienY <= plat.top + 6.0f && m_position.y >= plat.top) {
            m_position.y = plat.top;
            m_vitesse.y = 0.0f;
            surUnePlateforme = true;
            break;
        }
    }

    m_surPlateforme = surUnePlateforme;
    if (!m_surPlateforme && m_position.y >= AppConstants::POSITION_SOL_Y) {
        m_position.y = AppConstants::POSITION_SOL_Y;
        m_vitesse.y = 0.0f;
    }
}


void Minion::appliquerReculHorizontal(float deltaX, const std::vector<sf::FloatRect>& plateformes) {
    if (!estVivant() || std::abs(deltaX) < 0.01f) {
        return;
    }

    float nouvelleX = m_position.x + deltaX;
    float minX = 28.0f;
    float maxX = static_cast<float>(AppConstants::LARGEUR_FENETRE) - 28.0f;

    if (m_surPlateforme) {
        for (const auto& plat : plateformes) {
            if (std::abs(m_position.y - plat.top) <= 6.0f &&
                m_position.x >= plat.left && m_position.x <= plat.left + plat.width) {
                minX = std::max(minX, plat.left + 14.0f);
                maxX = std::min(maxX, plat.left + plat.width - 14.0f);
                break;
            }
        }
    }

    if (minX <= maxX) {
        m_position.x = std::clamp(nouvelleX, minX, maxX);
    }
}


void Minion::appliquerRepulsionAvec(Minion& autre, float distanceMin, float forceRepulsion, float dt, const std::vector<sf::FloatRect>& plateformes) {
    if (!estVivant() || !autre.estVivant() || this == &autre) {
        return;
    }

    if (std::abs(m_position.y - autre.m_position.y) > 36.0f) {
        return;
    }

    float dx = autre.m_position.x - m_position.x;
    float dist = std::abs(dx);
    if (dist >= distanceMin) {
        return;
    }

    float dir = (dx >= 0.0f) ? 1.0f : -1.0f;
    if (dist < 0.5f) {
        dir = (reinterpret_cast<std::uintptr_t>(this) < reinterpret_cast<std::uintptr_t>(&autre)) ? 1.0f : -1.0f;
    }

    float chevauchement = (distanceMin - dist) / distanceMin;
    float deplacement = (0.35f + 0.65f * chevauchement) * forceRepulsion * dt * 0.5f;

    appliquerReculHorizontal(-dir * deplacement, plateformes);
    autre.appliquerReculHorizontal(dir * deplacement, plateformes);
}