#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include "Ennemi.h"

enum class EtatWizard2 {
    Idle,
    Run,
    Jump,
    Fall,
    Attack1,
    Attack2,
    TakeHit,
    Death
};

class EvilWizard2 : public Ennemi {
public:
    EvilWizard2();

    bool initialiser(const sf::Font& police) override;
    void reinitialiserCombat() override;
    TypeAdversaire getTypeAdversaire() const override { return TypeAdversaire::EvilWizard2; }
    std::string getNomAffichage() const override { return "SORCIER D'OMBRE"; }

    // Actions spécifiques du Sorcier d'Ombre
    //bool sauter();
    bool attaquerSpectre();
    bool attaquerFaucheuse();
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

    void dessiner(sf::RenderWindow& fenetre, bool afficherHitboxes = false) const override;

    bool estMort() const override;

    bool aUneAttaqueMeleeActive() const override;
    sf::FloatRect getHitboxMelee() const override;
    int getDegatsMelee() const override;
    void marquerMeleeDejaTouchee() override;

    std::vector<sf::FloatRect> getHurtboxes() const override;
    sf::FloatRect getHurtbox() const;

    bool sauter() override;
    void attaquer(int numeroAttaque) override;

private:
    void changerEtat(EtatWizard2 nouvelEtat);
    void mettreAJourIa(float dt, const ContexteCibleEnnemi& cible, const std::vector<sf::FloatRect>& plateformes);
    void calculerPivotsVisibles(const std::string& cheminFichier, int nbPlans, bool ancrerSurCorpsAvantEffet, std::vector<float>& outPivotsX, std::vector<float>& outBasPiedsY);
    void mettreAJourSprite();

private:
    EtatWizard2 m_etat;

    Animation m_animIdle;
    Animation m_animRun;
    Animation m_animJump;
    Animation m_animFall;
    Animation m_animAttack1;
    Animation m_animAttack2;
    Animation m_animTakeHit;
    Animation m_animDeath;

    std::vector<float> m_pivotsIdleX;
    std::vector<float> m_pivotsRunX;
    std::vector<float> m_pivotsJumpX;
    std::vector<float> m_pivotsFallX;
    std::vector<float> m_pivotsAttack1X;
    std::vector<float> m_pivotsAttack2X;
    std::vector<float> m_pivotsTakeHitX;
    std::vector<float> m_pivotsDeathX;

    std::vector<float> m_basIdleY;
    std::vector<float> m_basRunY;
    std::vector<float> m_basJumpY;
    std::vector<float> m_basFallY;
    std::vector<float> m_basAttack1Y;
    std::vector<float> m_basAttack2Y;
    std::vector<float> m_basTakeHitY;
    std::vector<float> m_basDeathY;

    bool m_estAuSol;
    bool m_surPlateforme;
    bool m_attaqueDejaTouchee;

    float m_timerCooldownAttaqueIa;
    float m_timerCooldownSautIa;
};