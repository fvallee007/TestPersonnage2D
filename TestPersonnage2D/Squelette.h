#pragma once
#include <SFML/Graphics.hpp>
#include "Minion.h"
#include "Animation.h"
#include "GestionnaireAudio.h"
#include "GestionnaireParticules.h"

enum class EtatSquelette {
    Invocation,
    Marche,
    Repos,
    Parade,
    Attaque,
    Degat,
    Mort,
    Termine
};

class Squelette : public Minion {
private:
    EtatSquelette m_etat;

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
    Animation m_animReact;

    bool m_paradeDisponible;

    void mettreAJourSprite();

public:
    Squelette();

    bool initialiser(const sf::Font* police = nullptr);
    void invoquerA(sf::Vector2f positionSol, bool regardeADroite);

    void mettreAJour(float dt, sf::Vector2f positionHero, bool heroEstMort,
        const std::vector<sf::FloatRect>& plateformes,
        GestionnaireParticules& particules, GestionnaireAudio* audio = nullptr);


    void dessiner(sf::RenderTarget& cible) const;

    int getIndexEtatReseau() const { return static_cast<int>(m_etat); }
    void appliquerEtatReseau(sf::Vector2f position, bool regardeADroite, int indexEtat, int pointsDeVie, int pointsDeVieMax, float dt);

    void subirDegats(int degats, GestionnaireAudio* audio = nullptr);
    void tuerInstantane(GestionnaireAudio* audio = nullptr);

    sf::FloatRect getHurtbox() const override;
    sf::FloatRect getHitboxAttaque() const override;
    bool aUneAttaqueActive() const override;
    void marquerAttaqueCommeTouchee() override;

    bool estEnInvocation() const { return m_etat == EtatSquelette::Invocation; }
    bool estVivant() const override {
        return m_etat != EtatSquelette::Invocation &&
            m_etat != EtatSquelette::Mort &&
            m_etat != EtatSquelette::Termine;
    }
    bool estTermine() const { return m_etat == EtatSquelette::Termine; }
    bool estEnParade() const { return m_etat == EtatSquelette::Parade; }
};