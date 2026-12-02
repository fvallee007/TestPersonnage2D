#pragma once
#include <SFML/Graphics.hpp>

enum class ModeAttributionMinion {
    Fixe,
    Aleatoire
};

class Minion {
public:
    Minion(int pointsDeVieMax, float offsetBarreVieY, float largeurBarreVie, float hauteurBarreVie,
        sf::Color couleurVie, sf::Color couleurContour);
    virtual ~Minion() = default;

    Minion(const Minion&) = delete;
    Minion& operator=(const Minion&) = delete;
    Minion(Minion&&) = delete;
    Minion& operator=(Minion&&) = delete;

    virtual void initialiserBase(const sf::Font* police);
    virtual void reinitialiserStatsVie();
    virtual void mettreAJourBarreVie(float dt);
    virtual void dessinerBarreVie(sf::RenderTarget& cible, bool afficherTextePv = true) const;

    virtual bool estVivant() const = 0;
    virtual sf::FloatRect getHurtbox() const = 0;
    virtual sf::FloatRect getHitboxAttaque() const = 0;
    virtual bool aUneAttaqueActive() const = 0;
    virtual void marquerAttaqueCommeTouchee() = 0;
    virtual sf::Vector2f getPosition() const { return m_position; }
    int getPointsDeVie() const { return m_pointsDeVie; }
    int getPointsDeVieMax() const { return m_pointsDeVieMax; }

protected:
    sf::Sprite m_sprite;
    const sf::Font* m_police;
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
};