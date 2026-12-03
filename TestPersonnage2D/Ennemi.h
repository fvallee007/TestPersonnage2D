#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include "Animation.h"
#include "GestionnaireAudio.h"
#include "GestionnaireManette.h"
#include "EcransMatch.h"

// Contexte partagé de la cible (le Chevalier) transmis à chaque ennemi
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

// Description générique d'un projectile émis par un ennemi
struct EmissionProjectileEnnemi {
    sf::Vector2f positionDepart;
    sf::Vector2f directionNormalisee;
    bool estOrbeSorciere = false;
    IdSon sonTir = IdSon::TirBouleDeFeu;
};

// Description générique d'une attaque de zone / onde émise par un ennemi
struct EmissionZoneEnnemi {
    sf::Vector2f centre;
    float rayon = 0.0f;
    int degats = 0;
    float dureeStun = 0.0f;
    bool estOndePsychiqueWorm = false;
    IdSon sonExplosion = IdSon::OndePsychiqueExplosion;
};

class Ennemi {
public:
    Ennemi(int pointsDeVieMax, float offsetBarreVieY, sf::Color couleurBarreVie);
    virtual ~Ennemi() = default;

    // Cycle de vie et identification
    virtual bool initialiser(const sf::Font& police) = 0;
    virtual void reinitialiserCombat() = 0;
    virtual TypeAdversaire getTypeAdversaire() const = 0;
    virtual std::string getNomAffichage() const = 0;

    // Actions de combat
    virtual void subirDegat(int degats) = 0;
    virtual bool recevoirImpactRoulade(float dureeStun) = 0;
    virtual void actionTestMortOuRelever() {}

    // Entrées joueur lorsque le contrôle manuel est basculé sur l'ennemi (Tab ou 1v1 Local)
    virtual void traiterEvenementControle(
        const sf::Event& evenement,
        const ContexteCibleEnnemi& cible,
        const GestionnaireManette& manette,
        GestionnaireAudio& audio,
        SourceControle source = SourceControle::ClavierEtManette
    ) = 0;

    // Mise à jour principale (IA, physique, animations, HUD flottant)
    virtual void mettreAJour(
        float dt,
        bool estControle,
        const ContexteCibleEnnemi& cible,
        bool iaActive,
        const sf::FloatRect& hitboxPlateforme,
        const GestionnaireManette& manette,
        GestionnaireAudio& audio,
        SourceControle source = SourceControle::ClavierEtManette
    ) = 0;

    // Extraction polymorphique des capacités spéciales (tirs, zones, attaque de mêlée, champ magnétique)
    virtual bool verifierEtRecupererProjectile(EmissionProjectileEnnemi& outEmission) { (void)outEmission; return false; }
    virtual bool verifierEtRecupererZone(EmissionZoneEnnemi& outZone) { (void)outZone; return false; }

    virtual bool aUneAttaqueMeleeActive() const { return false; }
    virtual sf::FloatRect getHitboxMelee() const { return sf::FloatRect(); }
    virtual int getDegatsMelee() const { return 0; }
    virtual void marquerMeleeDejaTouchee() {}

    virtual bool estChampMagnetiqueActif() const { return false; }
    virtual float getRayonChampMagnetique() const { return 0.0f; }
    virtual float getForceChampMagnetique() const { return 0.0f; }

    // Collisions défensives (prend en charge les ennemis à une ou plusieurs hurtboxes comme le Worm)
    virtual std::vector<sf::FloatRect> getHurtboxes() const = 0;
    virtual bool estMort() const = 0;
    virtual bool estEtourdi() const;

    // Rendu
    virtual void dessiner(sf::RenderWindow& fenetre, bool afficherHitboxes = false) const = 0;

    // Accesseurs communs
    float getPositionX() const;
    float getPositionY() const;
    int getPointsDeVie() const;
    int getPointsDeVieMax() const;

protected:
    struct TexteDegatFlottant {
        sf::Text texte;
        float tempsRestant;
    };

    void initialiserHudEnnemi(const sf::Font& police);
    void reinitialiserHudEnnemi();
    void ajouterTexteDegatFlottant(int degats, float offsetVerticalSuppl = 18.0f);
    void afficherNomAttaqueFlottant(const std::string& nom, const sf::Color& couleur, float offsetVerticalSuppl = 36.0f);
    void mettreAJourHudEnnemi(float dt);
    void dessinerBarreVieEnnemi(sf::RenderWindow& fenetre) const;

protected:
    sf::Sprite m_sprite;
    sf::Font m_police;

    sf::Vector2f m_position;
    sf::Vector2f m_velocite;
    bool m_regardeADroite;

    int m_pointsDeVie;
    int m_pointsDeVieMax;
    float m_vieAfficheeRetard;
    float m_timerPauseTrainee;

    float m_timerStun;
    float m_timerImmuniteStun;

    float m_offsetBarreVieY;
    sf::Color m_couleurBarreVie;

    std::vector<TexteDegatFlottant> m_degatsFlottants;
    sf::Text m_texteNomAttaque;
    float m_timerNomAttaque;
};