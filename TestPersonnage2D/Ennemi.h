#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include "Entite.h"
#include "Animation.h"
#include "GestionnaireAudio.h"
#include "GestionnaireManette.h"
#include "EcransMatch.h"
#include "InterfacePixel.h"

struct ContexteCibleEnnemi {
    float positionX = 0.0f;
    float positionY = 0.0f;
    float centreHurtboxY = 0.0f;
    bool estMort = false;
    bool estEtourdi = false;
    bool estEnGarde = false;
    bool estSurPlateforme = false;
};

using ContexteCibleWorm = ContexteCibleEnnemi;

struct EmissionProjectileEnnemi {
    sf::Vector2f positionDepart;
    sf::Vector2f directionNormalisee;
    bool estOrbeSorciere = false;
    bool estOrbeNecromancien = false;
    bool estBrasGolem = false;
    IdSon sonTir = IdSon::TirBouleDeFeu;
};


struct EmissionZoneEnnemi {
    sf::Vector2f centre;
    float rayon = 0.0f;
    int degats = 0;
    float dureeStun = 0.0f;
    bool estOndePsychiqueWorm = false;
    IdSon sonExplosion = IdSon::OndePsychiqueExplosion;
};

class Ennemi : public Entite {
public:
    Ennemi(int pointsDeVieMax, float offsetBarreVieY, sf::Color couleurBarreVie);
    virtual ~Ennemi() = default;

    virtual TypeAdversaire getTypeAdversaire() const = 0;

    virtual void definirPositionCibleCombat(float cibleX, float cibleY) {
        m_cibleCombatX = cibleX;
        m_cibleCombatY = cibleY;
    }

    virtual bool recevoirImpactRoulade(float dureeStun) = 0;
    virtual void actionTestMortOuRelever() {}

    virtual void traiterEvenementControle(
        const sf::Event& evenement,
        const ContexteCibleEnnemi& cible,
        const GestionnaireManette& manette,
        GestionnaireAudio& audio,
        SourceControle source = SourceControle::ClavierEtManette
    ) = 0;

    virtual void mettreAJour(
        float dt,
        bool estControle,
        const ContexteCibleEnnemi& cible,
        bool iaActive,
        const std::vector<sf::FloatRect>& plateformes,
        const GestionnaireManette& manette,
        GestionnaireAudio& audio,
        SourceControle source = SourceControle::ClavierEtManette
    ) = 0;

    virtual bool verifierEtRecupererProjectile(EmissionProjectileEnnemi& outEmission) { (void)outEmission; return false; }
    virtual bool verifierEtRecupererZone(EmissionZoneEnnemi& outZone) { (void)outZone; return false; }

    virtual bool aUneAttaqueMeleeActive() const { return false; }
    virtual sf::FloatRect getHitboxMelee() const { return sf::FloatRect(); }
    virtual int getDegatsMelee() const { return 0; }
    virtual void marquerMeleeDejaTouchee() {}

    virtual bool estChampMagnetiqueActif() const { return false; }
    virtual float getRayonChampMagnetique() const { return 0.0f; }
    virtual float getForceChampMagnetique() const { return 0.0f; }

    virtual std::vector<sf::FloatRect> getHurtboxes() const = 0;

    void appliquerEtatReseau(
        const sf::Vector2f& position,
        const sf::Vector2f& velocite,
        bool regardeADroite,
        int pointsDeVie,
        int pointsDeVieMax,
        float dt
    );

protected:
    void initialiserHudEnnemi(const sf::Font& police);
    void reinitialiserHudEnnemi();
    void ajouterTexteDegatFlottant(int degats, float offsetVerticalSuppl = 18.0f);
    void afficherNomAttaqueFlottant(const std::string& nom, const sf::Color& couleur, float offsetVerticalSuppl = 36.0f);
    void mettreAJourHudEnnemi(float dt);
    void dessinerBarreVieEnnemi(sf::RenderWindow& fenetre) const;

protected:
    float m_timerImmuniteStun;

    float m_offsetBarreVieY;
    sf::Color m_couleurBarreVie;

    float m_cibleCombatX = 0.0f;
    float m_cibleCombatY = 0.0f;

};