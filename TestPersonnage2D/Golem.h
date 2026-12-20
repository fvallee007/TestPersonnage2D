#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include "Ennemi.h"

enum class EtatGolem {
    Idle,
    Move,
    Attack1Frappe,
    Attack2BrasProjectile,
    Attack3Laser,
    ForteresseRunique,
    Death
};

class Golem : public Ennemi {
public:
    Golem();

    bool initialiser(const sf::Font& police) override;
    void reinitialiserCombat() override;
    TypeAdversaire getTypeAdversaire() const override { return TypeAdversaire::Golem; }
    std::string getNomAffichage() const override { return "GOLEM DE PIERRE"; }

    // Actions spécifiques du Golem de Pierre
    //bool sauter();
    bool lancerFrappeMelee();
    bool lancerBrasProjectile(float cibleX, float cibleY);
    bool lancerRayonLaser(float cibleX);
    bool activerForteresseRunique();
    void subirDegat(int degats) override;
    bool recevoirImpactRoulade(float dureeStun) override;

    void traiterEvenementControle(
        const sf::Event& evenement,
        const ContexteCibleEnnemi& cible,
        const GestionnaireManette& manette,
        GestionnaireAudio& audio,
        SourceControle source = SourceControle::ClavierEtManette
    ) override;

    void mettreAJour(
        float dt,
        bool estControle,
        const ContexteCibleEnnemi& cible,
        bool iaActive,
        const std::vector<sf::FloatRect>& plateformes,
        const GestionnaireManette& manette,
        GestionnaireAudio& audio,
        SourceControle source = SourceControle::ClavierEtManette
    ) override;

    bool verifierEtRecupererProjectile(EmissionProjectileEnnemi& outEmission) override;

    bool aUneAttaqueMeleeActive() const override;
    sf::FloatRect getHitboxMelee() const override;
    int getDegatsMelee() const override;
    void marquerMeleeDejaTouchee() override;

    void dessiner(sf::RenderWindow& fenetre, bool afficherHitboxes = false) const override;

    bool estMort() const override;

    std::vector<sf::FloatRect> getHurtboxes() const override;
    sf::FloatRect getHurtbox() const;

    bool sauter() override;
    void attaquer(int numeroAttaque) override;
    void esquiverOuDefendre(const GestionnaireManette& manette, SourceControle source = SourceControle::ClavierEtManette) override {
        (void)manette;
        (void)source;
        activerForteresseRunique();
    }

private:
    void changerEtat(EtatGolem nouvelEtat);
    bool estEnActionVerrouillee() const;
    bool estInvincibleForteresse() const;
    void mettreAJourIa(float dt, const ContexteCibleEnnemi& cible, const std::vector<sf::FloatRect>& plateformes);
    void calculerPivotsSegments(const std::vector<std::pair<int, int>>& segments, std::vector<float>& outPivotsX, std::vector<float>& outBasPiedsY);
    void mettreAJourSprite();

private:
    EtatGolem m_etat;

    Animation m_animIdle;
    Animation m_animMove;
    Animation m_animAttack1;
    Animation m_animAttack2;
    Animation m_animAttack3;
    Animation m_animForteresse;
    Animation m_animDeath;

    Animation m_animLaser;
    sf::Sprite m_spriteLaser;
    bool m_laserActif;
    float m_origineLaserX;
    float m_origineLaserY;

    std::vector<float> m_pivotsIdleX;
    std::vector<float> m_pivotsMoveX;
    std::vector<float> m_pivotsAttack1X;
    std::vector<float> m_pivotsAttack2X;
    std::vector<float> m_pivotsAttack3X;
    std::vector<float> m_pivotsForteresseX;
    std::vector<float> m_pivotsDeathX;

    std::vector<float> m_basIdleY;
    std::vector<float> m_basMoveY;
    std::vector<float> m_basAttack1Y;
    std::vector<float> m_basAttack2Y;
    std::vector<float> m_basAttack3Y;
    std::vector<float> m_basForteresseY;
    std::vector<float> m_basDeathY;

    bool m_estAuSol;
    bool m_surPlateforme;

    bool m_meleeDejaTouchee;
    bool m_projectileDejaTire;
    bool m_projectilePret;
    EmissionProjectileEnnemi m_prochainProjectile;

    float m_timerMaintienForteresse;
    float m_timerFlashBlindage;

    float m_cibleActuelleX;
    float m_cibleActuelleY;

    float m_timerCooldownMeleeIa;
    float m_timerCooldownBrasIa;
    float m_timerCooldownLaserIa;
    float m_timerCooldownForteresseIa;
    float m_timerCooldownSautIa;
};