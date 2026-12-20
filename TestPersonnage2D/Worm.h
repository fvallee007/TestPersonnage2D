#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <random>
#include "Ennemi.h"
#include "Animation.h"
#include "AppConstants.h"

enum class EtatWorm {
    Repos,
    Marche,
    Attaque,
    OndePsychique,
    Degat,
    Mort
};

class Worm : public Ennemi {
private:
    EtatWorm m_etat;
    bool m_iaActive;
    bool m_bouleTireePendantAttaque;
    bool m_ondePsychiqueDeclenchee;
    bool m_demandeInvocationSlime;
    float m_timerOndePsychique;
    float m_cooldownOndePsychique;
    float m_cooldownInvocationSlime;
    float m_timerRetournement;

    float m_cooldownTirIA;
    int m_directionPatrouilleIA;
    float m_timerDecisionIA;
    std::mt19937 m_generateurIA;

    sf::Vector2f m_cibleTirEnCours;
    bool m_utiliseCibleTir;

    bool m_aProjectileEnAttente;
    EmissionProjectileEnnemi m_projectileEnAttente;

    bool m_aZoneEnAttente;
    EmissionZoneEnnemi m_zoneEnAttente;

    Animation m_animIdle;
    Animation m_animWalk;
    Animation m_animAttack;
    Animation m_animGetHit;
    Animation m_animDeath;

    void mettreAJourSprite();
    void lancerAttaqueBouleDeFeu(GestionnaireAudio& audio, bool utiliserVisee = false, sf::Vector2f cibleVisee = sf::Vector2f(0.0f, 0.0f));
    void lancerOndePsychique(GestionnaireAudio& audio);
    float aleatoireIA(float min, float max);

public:
    Worm();

    bool initialiser(const sf::Font& police) override;
    void reinitialiserCombat() override;
    TypeAdversaire getTypeAdversaire() const override { return TypeAdversaire::FireWorm; }
    std::string getNomAffichage() const override { return "FIRE WORM"; }

    void subirDegat(int degats) override;
    bool recevoirImpactRoulade(float dureeStun) override;
    bool verifierEtRecupererInvocationSlime(sf::Vector2f& positionInvocation, bool& regardeADroite);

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

    std::vector<sf::FloatRect> getHurtboxes() const override;
    bool estMort() const override { return m_etat == EtatWorm::Mort; }
    bool estEnRage() const { return !estMort() && m_pointsDeVie <= AppConstants::SEUIL_PV_RAGE_WORM; }
    bool estEnChargePsychique() const { return m_etat == EtatWorm::OndePsychique && m_timerOndePsychique < AppConstants::DUREE_CHARGE_PSYCHIQUE; }
    bool aUneAuraPsychiqueActive() const { return m_etat == EtatWorm::OndePsychique && !m_ondePsychiqueDeclenchee && m_timerOndePsychique >= AppConstants::DUREE_CHARGE_PSYCHIQUE; }
    float getProgressionChargePsychique() const;

    void dessiner(sf::RenderWindow& fenetre, bool afficherHitboxes = false) const override;

    void attaquer(int numeroAttaque) override;
};