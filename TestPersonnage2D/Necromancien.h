#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include "Ennemi.h"

enum class EtatNecromancien {
    Idle,
    Move,
    Attack1Malediction,
    Attack2Invocation,
    Attack3Projectile,
    TakeHit,
    Death
};

class Necromancien : public Ennemi {
public:
    Necromancien();

    bool initialiser(const sf::Font& police) override;
    void reinitialiserCombat() override;
    TypeAdversaire getTypeAdversaire() const override { return TypeAdversaire::Necromancien; }
    std::string getNomAffichage() const override { return "NECROMANCIEN"; }

    // Actions spécifiques du Nécromancien
    //bool sauter();
    bool lancerMalediction(float cibleX, float cibleY);
    bool lancerInvocationSquelette();
    bool lancerProjectileCramoisi(float cibleX, float cibleY);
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
    bool verifierEtRecupererZone(EmissionZoneEnnemi& outZone) override;
    bool verifierEtRecupererInvocationSquelette(sf::Vector2f& outPositionSol, bool& outRegardeADroite);

    void dessiner(sf::RenderWindow& fenetre, bool afficherHitboxes = false) const override;

    bool estMort() const override;

    std::vector<sf::FloatRect> getHurtboxes() const override;
    sf::FloatRect getHurtbox() const;

    bool sauter() override;
    void attaquer(int numeroAttaque) override;

private:
    void changerEtat(EtatNecromancien nouvelEtat);
    bool estEnActionVerrouillee() const;
    void mettreAJourIa(float dt, const ContexteCibleEnnemi& cible, const std::vector<sf::FloatRect>& plateformes);
    void calculerPivotsGrille(int ligneCible, int nbPlansLigne, std::vector<float>& outPivotsX, std::vector<float>& outBasPiedsY);
    void mettreAJourSprite();

private:
    EtatNecromancien m_etat;

    Animation m_animIdle;
    Animation m_animMove;
    Animation m_animAttack1;
    Animation m_animAttack2;
    Animation m_animAttack3;
    Animation m_animTakeHit;
    Animation m_animDeath;

    Animation m_animThunderstrike;
    sf::Sprite m_spriteThunderstrike;
    bool m_thunderstrikeActif;

    std::vector<float> m_pivotsIdleX;
    std::vector<float> m_pivotsMoveX;
    std::vector<float> m_pivotsAttack1X;
    std::vector<float> m_pivotsAttack2X;
    std::vector<float> m_pivotsAttack3X;
    std::vector<float> m_pivotsTakeHitX;
    std::vector<float> m_pivotsDeathX;

    std::vector<float> m_basIdleY;
    std::vector<float> m_basMoveY;
    std::vector<float> m_basAttack1Y;
    std::vector<float> m_basAttack2Y;
    std::vector<float> m_basAttack3Y;
    std::vector<float> m_basTakeHitY;
    std::vector<float> m_basDeathY;

    bool m_estAuSol;
    bool m_surPlateforme;

    bool m_projectileDejaTire;
    bool m_projectilePret;
    EmissionProjectileEnnemi m_prochainProjectile;

    bool m_zoneMaledictionPrete;
    bool m_zoneMaledictionDeclenchee;
    sf::Vector2f m_cibleMalediction;
    float m_timerPreavisMalediction;

    bool m_invocationDejaDeclenchee;
    bool m_invocationPrete;
    sf::Vector2f m_positionInvocation;
    bool m_directionInvocation;

    float m_cibleActuelleX;
    float m_cibleActuelleY;

    float m_timerCooldownTirIa;
    float m_timerCooldownInvocationIa;
    float m_timerCooldownMaledictionIa;
    float m_timerCooldownSautIa;
};