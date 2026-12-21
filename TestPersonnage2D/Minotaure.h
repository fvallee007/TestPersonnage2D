#pragma once
#include <SFML/Graphics.hpp>
#include "Minion.h"
#include "GestionnaireAudio.h"
#include "GestionnaireParticules.h"
#include "GestionnaireSprites.h"

enum class EtatMinotaure {
    Repos,
    Marche,
    Attaque,
    Mort,
    Termine
};

class Minotaure : public Minion {
private:
    EtatMinotaure m_etat;

    const sf::Texture* m_texture = nullptr;
    int m_largeurFrame;
    int m_hauteurFrame;

    int m_frameActuelle;
    float m_timerFrame;
    float m_timerMort;
    float m_cooldownAttaque;

    // Gestion du double coup dans la même animation d'attaque
    bool m_premierCoupTouche;
    bool m_secondCoupTouche;

    void mettreAJourSprite();
    int getIndexCoupActif() const;

public:
    Minotaure();

    bool initialiser(const sf::Font* police = nullptr, GestionnaireSprites* sprites = nullptr);
    void faireApparaitreA(sf::Vector2f positionSol, bool regardeADroite);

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

    int getDegatsAttaque() const;

    bool estVivant() const override {
        return m_etat != EtatMinotaure::Mort && m_etat != EtatMinotaure::Termine;
    }
    bool estTermine() const { return m_etat == EtatMinotaure::Termine; }
};