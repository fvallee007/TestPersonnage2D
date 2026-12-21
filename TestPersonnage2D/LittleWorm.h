#pragma once
#include <SFML/Graphics.hpp>
#include "Minion.h"
#include "GestionnaireAudio.h"
#include "GestionnaireParticules.h"
#include "GestionnaireSprites.h"

enum class EtatLittleWorm {
    Invocation,   // Monticule de terre apparaît et s'ouvre à la position de départ
    Repos,        // Idle (si le héros est mort)
    Saut,         // Émergence + arc de saut vers le héros (monticule figé au point de départ puis disparaît)
    Plongee,      // Le ver plonge dans le sol + nouveau monticule apparaît au point d'atterrissage
    SousTerre,    // Bref déplacement invisible sous terre avant la prochaine émergence
    Explosion,    // Attaque unique : explosion toxique au contact ou à 0 PV
    Termine
};

class LittleWorm : public Minion {
private:
    EtatLittleWorm m_etat;

    const sf::Texture* m_textureDroite = nullptr;
    const sf::Texture* m_textureGauche = nullptr;
    int m_largeurFrame;
    int m_hauteurFrame;

    // Positions indépendantes pour que le monticule ne suive JAMAIS le ver en plein saut
    sf::Sprite m_spriteTerreFront;
    sf::Sprite m_spriteTerreBehind;
    sf::Vector2f m_posTerre;
    bool m_afficherTerre;
    bool m_terreAnimee;
    int m_frameTerre;
    float m_timerFrameTerre;

    // Paramètres de saut / plongée
    sf::Vector2f m_posDepartSaut;
    sf::Vector2f m_posCibleSaut;
    float m_timerPhase;
    float m_timerParticulesInvocation;

    int m_frameActuelle;
    float m_timerFrame;
    bool m_attaqueDejaTouchee;
    bool m_explosionDeclenchee;

    void mettreAJourSprite();
    void mettreAJourSpritesTerre();
    void preparerProchainSaut(sf::Vector2f positionHero, const std::vector<sf::FloatRect>& plateformes);
    void declencherExplosion(GestionnaireParticules& particules, GestionnaireAudio* audio);

public:
    LittleWorm();

    bool initialiser(const sf::Font* police = nullptr, GestionnaireSprites* sprites = nullptr);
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

    bool estEnInvocation() const { return m_etat == EtatLittleWorm::Invocation; }
    bool estVivant() const override {
        return m_etat != EtatLittleWorm::Invocation &&
            m_etat != EtatLittleWorm::SousTerre &&
            m_etat != EtatLittleWorm::Explosion &&
            m_etat != EtatLittleWorm::Termine;
    }
    bool estTermine() const { return m_etat == EtatLittleWorm::Termine; }

    int getDegatsExplosion() const { return m_pointsDeVie; }
};