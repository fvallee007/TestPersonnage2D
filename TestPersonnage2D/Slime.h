#pragma once
#include <SFML/Graphics.hpp>
#include "Animation.h"
#include "GestionnaireAudio.h"
#include "GestionnaireParticules.h"

enum class EtatSlime {
    Invocation,
    Marche,
    Repos,
    Attaque,
    Degat,
    Mort,
    Termine
};

class Slime {
private:
    sf::Sprite m_sprite;
    const sf::Font* m_police;
    sf::Vector2f m_position;
    sf::Vector2f m_vitesse;

    EtatSlime m_etat;
    bool m_regardeADroite;
    int m_pointsDeVie;
    int m_pointsDeVieMax;
    float m_vieAfficheeRetard;
    float m_timerPauseTrainee;

    float m_timerInvocation;
    float m_timerParticulesInvocation;
    float m_cooldownAttaque;
    float m_timerCadavre;
    bool m_attaqueDejaTouchee;

    Animation m_animIdle;
    Animation m_animWalk;
    Animation m_animAttack;
    Animation m_animHurt;
    Animation m_animDeath;

    void mettreAJourSprite();
    void mettreAJourBarreVie(float dt);
    void dessinerBarreVie(sf::RenderTarget& cible) const;

public:
    Slime();

    Slime(const Slime&) = delete;
    Slime& operator=(const Slime&) = delete;
    Slime(Slime&&) = delete;
    Slime& operator=(Slime&&) = delete;

    bool initialiser(const sf::Font* police = nullptr);
    void invoquerA(sf::Vector2f positionSol, bool regardeADroite);
    void mettreAJour(float dt, sf::Vector2f positionHero, bool heroEstMort,
        GestionnaireParticules& particules, GestionnaireAudio* audio = nullptr);
    void dessiner(sf::RenderTarget& cible) const;

    void subirDegats(int degats, GestionnaireAudio* audio = nullptr);
    void tuerInstantane(GestionnaireAudio* audio = nullptr);

    sf::FloatRect getHurtbox() const;
    sf::FloatRect getHitboxAttaque() const;
    bool aUneAttaqueActive() const;
    void marquerAttaqueCommeTouchee();

    bool estEnInvocation() const { return m_etat == EtatSlime::Invocation; }
    bool estVivant() const {
        return m_etat != EtatSlime::Invocation &&
            m_etat != EtatSlime::Mort &&
            m_etat != EtatSlime::Termine;
    }
    bool estTermine() const { return m_etat == EtatSlime::Termine; }
    int getPointsDeVie() const { return m_pointsDeVie; }
    int getPointsDeVieMax() const { return m_pointsDeVieMax; }
    sf::Vector2f getPosition() const { return m_position; }
};