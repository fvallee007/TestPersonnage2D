#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "InterfacePixel.h"

enum class ModeAttributionMinion { Fixe, Aleatoire };

class Minion {
protected:
    static const InterfacePixel* s_kitUi;

    const sf::Font* m_police;
    sf::Sprite m_sprite;
    sf::Vector2f m_position;
    sf::Vector2f m_vitesse;
    bool m_regardeADroite;

    int m_pointsDeVie;
    int m_pointsDeVieMax;
    float m_vieAfficheeRetard;
    float m_timerPauseTrainee;

    float m_offsetBarreVieY;
    float m_largeurBarreVie;
    float m_hauteurBarreVie;
    sf::Color m_couleurVie;
    sf::Color m_couleurContour;

    bool m_surPlateforme;

    void initialiserBase(const sf::Font* police);
    void reinitialiserStatsVie();
    void appliquerGraviteEtPlateformes(float dt, const std::vector<sf::FloatRect>& plateformes);
    void mettreAJourBarreVie(float dt);
    void dessinerBarreVie(sf::RenderTarget& cible, bool afficherTextePv = true, float decalageX = 0.0f) const;

public:
    Minion(int pointsDeVieMax, float offsetBarreVieY, float largeurBarreVie, float hauteurBarreVie,
        sf::Color couleurVie, sf::Color couleurContour);
    virtual ~Minion() = default;

    static void definirKitUiGlobal(const InterfacePixel* kitUi) { s_kitUi = kitUi; }

    virtual sf::FloatRect getHurtbox() const = 0;
    virtual sf::FloatRect getHitboxAttaque() const = 0;
    virtual bool aUneAttaqueActive() const = 0;
    virtual void marquerAttaqueCommeTouchee() = 0;
    virtual bool estVivant() const = 0;

    sf::Vector2f getPosition() const { return m_position; }
    int getPointsDeVie() const { return m_pointsDeVie; }
    int getPointsDeVieMax() const { return m_pointsDeVieMax; }

    void appliquerReculHorizontal(float deltaX, const std::vector<sf::FloatRect>& plateformes);
    void appliquerRepulsionAvec(Minion& autre, float distanceMin, float forceRepulsion, float dt, const std::vector<sf::FloatRect>& plateformes);
    bool estSurUnePlateforme() const { return m_surPlateforme; }
    bool getRegardeADroite() const { return m_regardeADroite; }
};