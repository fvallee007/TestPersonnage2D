#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include "Minion.h"
#include "Animation.h"
#include "GestionnaireAudio.h"
#include "GestionnaireParticules.h"

enum class EtatMimic {
    CoffreFerme,
    Ouverture,
    CoffreOuvert,
    Transformation,
    ReposTransforme,
    Marche,
    Attaque,
    Degat,
    Mort,
    Termine
};

class Mimic : public Minion {
private:
    EtatMimic m_etat;
    float m_cooldownAttaque;
    float m_timerCadavre;
    bool m_attaqueDejaTouchee;
    bool m_utiliseAttaque2;

    Animation m_animIdleClosed;
    Animation m_animOpening;
    Animation m_animIdleOpen;
    Animation m_animTransform;
    Animation m_animIdleTransformed;
    Animation m_animWalk;
    Animation m_animAttack1;
    Animation m_animAttack2;
    Animation m_animHurt;
    Animation m_animDeath;

    std::vector<float> m_basIdleClosedY;
    std::vector<float> m_basOpeningY;
    std::vector<float> m_basIdleOpenY;
    std::vector<float> m_basTransformY;
    std::vector<float> m_basIdleTransformedY;
    std::vector<float> m_basWalkY;
    std::vector<float> m_basAttack1Y;
    std::vector<float> m_basAttack2Y;
    std::vector<float> m_basHurtY;
    std::vector<float> m_basDeathY;

    void calculerBasPixelsVisibles(const std::string& cheminFichier, int nbPlans, std::vector<float>& outBasY);
    void mettreAJourSprite();
    void eveillerSiNecessaire();

public:
    Mimic();

    bool initialiser(const sf::Font* police = nullptr);
    void faireApparaitreA(sf::Vector2f positionSol, bool regardeADroite);

    void mettreAJour(float dt, sf::Vector2f positionHero, bool heroEstMort,
        const std::vector<sf::FloatRect>& plateformes,
        GestionnaireParticules& particules, GestionnaireAudio* audio = nullptr);


    void dessiner(sf::RenderTarget& cible) const;

    int getIndexEtatReseau() const { return static_cast<int>(m_etat); }
    bool utiliseAttaque2Reseau() const { return m_utiliseAttaque2; }
    void appliquerEtatReseau(sf::Vector2f position, bool regardeADroite, int indexEtat, bool attaque2, int pointsDeVie, int pointsDeVieMax, float dt);

    void subirDegats(int degats, GestionnaireAudio* audio = nullptr);
    void tuerInstantane(GestionnaireAudio* audio = nullptr);

    sf::FloatRect getHurtbox() const override;
    sf::FloatRect getHitboxAttaque() const override;
    bool aUneAttaqueActive() const override;
    void marquerAttaqueCommeTouchee() override;

    bool estVivant() const override {
        return m_etat != EtatMimic::Mort && m_etat != EtatMimic::Termine;
    }
    bool estTermine() const { return m_etat == EtatMimic::Termine; }
};