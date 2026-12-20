#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include "Ennemi.h"

enum class EtatWizard {
    Idle,
    Move,
    Attack,
    TakeHit,
    Death
};

class EvilWizard : public Ennemi {
public:
    EvilWizard();

    bool initialiser(const sf::Font& police) override;
    void reinitialiserCombat() override;
    TypeAdversaire getTypeAdversaire() const override { return TypeAdversaire::EvilWizard; }
    std::string getNomAffichage() const override { return "EVIL WIZARD"; }

    // Actions spécifiques de l'Evil Wizard
    bool impulsionLevitation();
    bool attaquer();
    bool lancerChampMagnetique();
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

    // Accesseurs de combat polymorphiques et spécifiques
    bool estEnDeplacementVertical() const;
    bool estEnLevitationActive() const;
    bool verifierEtConsommerImpulsionLevitation();

    bool estChampMagnetiqueActif() const override;
    float getRayonChampMagnetique() const override;
    float getForceChampMagnetique() const override;

    bool estMort() const override;

    bool aUneAttaqueMeleeActive() const override;
    sf::FloatRect getHitboxMelee() const override;
    int getDegatsMelee() const override;
    void marquerMeleeDejaTouchee() override;

    std::vector<sf::FloatRect> getHurtboxes() const override;
    sf::FloatRect getHurtbox() const;

    bool sauter() override { return impulsionLevitation(); }
    void attaquer(int numeroAttaque) override;

private:
    void changerEtat(EtatWizard nouvelEtat);
    void mettreAJourIa(float dt, const ContexteCibleEnnemi& cible, const std::vector<sf::FloatRect>& plateformes);
    void calculerPivotsVisibles(const std::string& cheminFichier, int nbPlans, bool ignorerJetFlammeAvant, std::vector<float>& outPivotsX);
    float getCentreCorpsX() const;
    void mettreAJourSprite();

private:
    EtatWizard m_etat;

    Animation m_animIdle;
    Animation m_animMove;
    Animation m_animAttack;
    Animation m_animTakeHit;
    Animation m_animDeath;

    std::vector<float> m_pivotsIdleX;
    std::vector<float> m_pivotsMoveX;
    std::vector<float> m_pivotsAttackX;
    std::vector<float> m_pivotsTakeHitX;
    std::vector<float> m_pivotsDeathX;

    bool m_estAuSol;
    bool m_surPlateforme;
    bool m_hautMaintenuPrecedent;
    bool m_flammeDejaTouchee;
    bool m_enMouvementVerticalPrecedent;
    bool m_impulsionLevitationEnAttente;

    float m_timerCooldownAttaqueIa;
    float m_timerCooldownMagnetique;
    float m_timerCooldownSonLevitation;
    float m_timerChampMagnetiqueActif;
    float m_hauteurCibleLevitation;
};