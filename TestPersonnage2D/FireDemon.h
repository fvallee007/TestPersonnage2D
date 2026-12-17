#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include "Minion.h"
#include "Animation.h"
#include "GestionnaireAudio.h"
#include "GestionnaireParticules.h"

enum class EtatFireDemon {
    Repos,
    Marche,
    Attaque,
    Degat,
    Mort,
    Termine
};

class FireDemon : public Minion {
private:
    EtatFireDemon m_etat;
    float m_cooldownAttaque;
    float m_timerRepli;
    float m_timerCadavre;
    bool m_attaqueDejaTouchee;

    Animation m_animIdle;
    Animation m_animWalk;
    Animation m_animAttack;
    Animation m_animHurt;
    Animation m_animDeath;

    std::vector<float> m_basIdleY;
    std::vector<float> m_basWalkY;
    std::vector<float> m_basAttackY;
    std::vector<float> m_basHurtY;
    std::vector<float> m_basDeathY;

    void calculerBasPixelsSequence(
        const std::string& dossierBase,
        int nbPlans,
        std::vector<float>& outBasY
    );
    void mettreAJourSprite();

public:
    FireDemon();

    bool initialiser(const sf::Font* police = nullptr);
    void faireApparaitreA(sf::Vector2f positionSol, bool regardeADroite);

    void mettreAJour(
        float dt,
        sf::Vector2f positionHero,
        bool heroEstMort,
        const std::vector<sf::FloatRect>& plateformes,
        GestionnaireParticules& particules,
        GestionnaireAudio* audio = nullptr
    );

    void dessiner(sf::RenderTarget& cible) const;

    int getIndexEtatReseau() const { return static_cast<int>(m_etat); }
    void appliquerEtatReseau(
        sf::Vector2f position,
        bool regardeADroite,
        int indexEtat,
        int pointsDeVie,
        int pointsDeVieMax,
        float dt
    );

    void subirDegats(int degats, GestionnaireAudio* audio = nullptr);
    void tuerInstantane(GestionnaireAudio* audio = nullptr);

    sf::FloatRect getHurtbox() const override;
    sf::FloatRect getHitboxAttaque() const override;
    bool aUneAttaqueActive() const override;
    void marquerAttaqueCommeTouchee() override;

    bool estVivant() const override {
        return m_etat != EtatFireDemon::Mort && m_etat != EtatFireDemon::Termine;
    }
    bool estTermine() const { return m_etat == EtatFireDemon::Termine; }
};