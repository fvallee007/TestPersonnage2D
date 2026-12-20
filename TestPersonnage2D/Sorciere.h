#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include "Ennemi.h"

enum class EtatSorciere {
    Idle,
    Walk,
    Run,
    Jump,
    Attack,
    GetHit,
    Death
};

class Sorciere : public Ennemi {
public:
    Sorciere();

    bool initialiser(const sf::Font& police) override;
    void reinitialiserCombat() override;
    TypeAdversaire getTypeAdversaire() const override { return TypeAdversaire::Sorciere; }
    std::string getNomAffichage() const override { return "SORCIERE"; }

    // Actions spécifiques de la Sorcière
    //bool sauter();
    bool attaquer();
    bool invoquerZoneFoudre(float cibleX, float cibleY);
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

    void dessiner(sf::RenderWindow& fenetre, bool afficherHitboxes = false) const override;

    bool estMort() const override;
    bool aUneZoneFoudreEnPreparation() const;
    std::vector<sf::FloatRect> getHurtboxes() const override;
    sf::FloatRect getHurtbox() const;

    bool sauter() override;
    void attaquer(int numeroAttaque) override;

private:
    void changerEtat(EtatSorciere nouvelEtat);
    void declencherVfxIncantation();
    void mettreAJourVfx(float dt);
    void mettreAJourIa(float dt, const ContexteCibleEnnemi& cible, const std::vector<sf::FloatRect>& plateformes);
    void calculerPivotsVisibles(const std::string& cheminFichier, int nbPlans, bool ancrerSurCorpsAvantProjection, std::vector<float>& outPivotsX, std::vector<float>& outBasPiedsY);
    void mettreAJourSprite();

private:
    EtatSorciere m_etat;

    Animation m_animIdle;
    Animation m_animWalk;
    Animation m_animRun;
    Animation m_animJump;
    Animation m_animAttack;
    Animation m_animGetHit;
    Animation m_animDeath;

    // VFX PixelFX : incantation (arcane-cast) dans la main + pluie arcanique (arcane-rain) au sol
    Animation m_animVfxCast;
    sf::Sprite m_spriteVfxCast;
    bool m_vfxCastActif;

    Animation m_animVfxRain;
    sf::Sprite m_spriteVfxRain;
    bool m_zoneFoudreActive;
    bool m_degatsZoneFoudreDeclenches;
    sf::Vector2f m_centreZoneFoudre;

    std::vector<float> m_pivotsIdleX;
    std::vector<float> m_pivotsWalkX;
    std::vector<float> m_pivotsRunX;
    std::vector<float> m_pivotsJumpX;
    std::vector<float> m_pivotsAttackX;
    std::vector<float> m_pivotsGetHitX;
    std::vector<float> m_pivotsDeathX;

    std::vector<float> m_basIdleY;
    std::vector<float> m_basWalkY;
    std::vector<float> m_basRunY;
    std::vector<float> m_basJumpY;
    std::vector<float> m_basAttackY;
    std::vector<float> m_basGetHitY;
    std::vector<float> m_basDeathY;

    bool m_estAuSol;
    bool m_surPlateforme;
    bool m_tirDejaEffectue;

    sf::Vector2f m_cibleMemorisee;
    std::vector<sf::FloatRect> m_plateformesCourantes;

    float m_timerCooldownTirIa;
    float m_timerCooldownZoneFoudre;
    float m_timerCooldownSautIa;
};