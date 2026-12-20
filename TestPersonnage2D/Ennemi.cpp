#include "Ennemi.h"
#include "AppConstants.h"
#include <algorithm>
#include <string>

Ennemi::Ennemi(int pointsDeVieMax, float offsetBarreVieY, sf::Color couleurBarreVie)
    : Entite(pointsDeVieMax, 0.0f, AppConstants::POSITION_SOL_Y, false)
    , m_timerImmuniteStun(0.0f)
    , m_offsetBarreVieY(offsetBarreVieY)
    , m_couleurBarreVie(couleurBarreVie)
{
}

void Ennemi::appliquerEtatReseau(
    const sf::Vector2f& position,
    const sf::Vector2f& velocite,
    bool regardeADroite,
    int pointsDeVie,
    int pointsDeVieMax,
    float dt)
{
    m_position = position;
    m_velocite = velocite;
    m_regardeADroite = regardeADroite;
    m_pointsDeVie = pointsDeVie;
    m_pointsDeVieMax = std::max(1, pointsDeVieMax);
    m_sprite.setPosition(m_position);
    mettreAJourHudEnnemi(dt);
}

void Ennemi::initialiserHudEnnemi(const sf::Font& police) {
    initialiserPoliceEtTextesBase(police);
}

void Ennemi::reinitialiserHudEnnemi() {
    reinitialiserVieEtTextesBase();
    m_timerImmuniteStun = 0.0f;
}

void Ennemi::ajouterTexteDegatFlottant(int degats, float offsetVerticalSuppl) {
    if (degats <= 0) {
        return;
    }

    ajouterTexteDegatFlottantBase(
        "-" + std::to_string(degats),
        degats >= AppConstants::DEGATS_ATTAQUE3 ? sf::Color(255, 220, 75) : sf::Color(255, 110, 95),
        degats >= AppConstants::DEGATS_ATTAQUE3 ? 22 : 18,
        m_position.y - m_offsetBarreVieY - offsetVerticalSuppl - 4.0f
    );
}

void Ennemi::afficherNomAttaqueFlottant(const std::string& nom, const sf::Color& couleur, float offsetVerticalSuppl) {
    afficherNomAttaqueBase(nom, couleur, m_position.y - m_offsetBarreVieY - offsetVerticalSuppl - 4.0f);
}

void Ennemi::mettreAJourHudEnnemi(float dt) {
    mettreAJourTraineeVieEtTextes(dt);
}

void Ennemi::dessinerBarreVieEnnemi(sf::RenderWindow& fenetre) const {
    if (!estMort()) {
        float haut = m_position.y - m_offsetBarreVieY;
        float ratioRetard = std::clamp(m_vieAfficheeRetard / static_cast<float>(m_pointsDeVieMax), 0.0f, 1.0f);
        float ratioVie = std::clamp(static_cast<float>(m_pointsDeVie) / static_cast<float>(m_pointsDeVieMax), 0.0f, 1.0f);

        if (m_kitUi != nullptr && m_kitUi->estHudCombatCharge()) {
            // Lot 3 : boss_frame_160x18 + boss_damage_chip_128x8 + boss_fill_128x8
            m_kitUi->dessinerBarreVieBoss(
                fenetre,
                m_position.x,
                haut - 6.0f,
                ratioVie,
                ratioRetard,
                1.05f
            );

            // Lot 4 : PV numériques en chiffres pixel art rouges/or
            m_kitUi->dessinerChiffresHud(
                fenetre,
                std::to_string(m_pointsDeVie),
                m_position.x + 8.0f,
                haut - 16.0f,
                CouleurChiffresHud::Rouge,
                1.35f
            );
        }
        else {
            float largeur = AppConstants::BARRE_VIE_LARGEUR;
            float hauteur = AppConstants::BARRE_VIE_HAUTEUR;
            float gauche = m_position.x - largeur / 2.0f;

            sf::RectangleShape fond(sf::Vector2f(largeur + 4.0f, hauteur + 4.0f));
            fond.setPosition(gauche - 2.0f, haut - 2.0f);
            fond.setFillColor(sf::Color(12, 12, 18, 215));
            fond.setOutlineThickness(1.0f);
            fond.setOutlineColor(sf::Color(200, 185, 130, 210));
            fenetre.draw(fond);

            if (ratioRetard > 0.0f) {
                sf::RectangleShape barreRetard(sf::Vector2f(largeur * ratioRetard, hauteur));
                barreRetard.setPosition(gauche, haut);
                barreRetard.setFillColor(sf::Color(215, 45, 45, 235));
                fenetre.draw(barreRetard);
            }

            if (ratioVie > 0.0f) {
                sf::RectangleShape barreVie(sf::Vector2f(largeur * ratioVie, hauteur));
                barreVie.setPosition(gauche, haut);
                barreVie.setFillColor(m_couleurBarreVie);
                fenetre.draw(barreVie);
            }

            sf::Text textePv(std::to_string(m_pointsDeVie), m_police, 13);
            textePv.setStyle(sf::Text::Bold);
            textePv.setFillColor(m_couleurBarreVie);
            sf::FloatRect rectPv = textePv.getLocalBounds();
            textePv.setPosition(m_position.x - rectPv.width / 2.0f, haut - 18.0f);
            fenetre.draw(textePv);
        }

        if (m_timerNomAttaque > 0.0f) {
            fenetre.draw(m_texteNomAttaque);
        }
    }

    for (const auto& item : m_degatsFlottants) {
        fenetre.draw(item.texte);
    }
}