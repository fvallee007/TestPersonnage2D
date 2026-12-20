#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <cstddef>
#include "Entite.h"
#include "Animation.h"
#include "GestionnaireManette.h"
#include "InterfacePixel.h"

enum class TypeHeros {
    HeroKnight = 0,
    Guerrier = 1,
    Duelliste = 2,
    LeafRanger = 3,
    WaterPriestess = 4
};

enum class EtatPersonnage {
    Idle,
    Walk,
    Run,
    Jump,
    Fall,
    Roll,
    Attack1,
    Attack2,
    Attack3,
    Block,
    BlockIdle,
    Hurt,
    Death
};

struct EmissionProjectileHeros {
    sf::Vector2f positionDepart;
    sf::Vector2f directionNormalisee;
    bool estVoleeFleches = false;
};

class Personnage : public Entite {
public:
    Personnage(int pvMax, float enduranceMax, float vitesseMarche, float vitesseCourse, float echelleSprite);
    virtual ~Personnage() = default;

    virtual void definirPositionCibleCombat(float cibleX, float cibleY) { (void)cibleX; (void)cibleY; }

    virtual TypeHeros getTypeHeros() const = 0;

    void reinitialiserCombat() override;

    bool sauter() override;
    void esquiverOuDefendre(const GestionnaireManette& manette, SourceControle source = SourceControle::ClavierEtManette) override {
        rouler(manette, source);
    }
    virtual void rouler(const GestionnaireManette& manette, SourceControle source = SourceControle::ClavierEtManette);
    void attaquer(int numeroAttaque) override;

    virtual bool verifierEtRecupererProjectile(EmissionProjectileHeros& outEmission) { (void)outEmission; return false; }

    virtual bool recevoirImpactProjectile(bool vientDeLaDroite, int degats);
    virtual bool recevoirOndePsychique(float sourceX, int degats, float dureeStun);
    void appliquerAttractionMagnetique(float sourceX, float forcePixelsSec, float dt);

    void subirDegat(int degats) override;
    void basculerMort();
    void marquerCoupPorte();
    void marquerImpactRouladeEffectue();

    void appliquerEtatReseau(
        const sf::Vector2f& position,
        const sf::Vector2f& velocite,
        bool regardeADroite,
        bool estAuSol,
        bool surPlateforme,
        int indexEtatAnim,
        int pointsDeVie,
        int pointsDeVieMax,
        float endurance,
        float enduranceMax,
        float dt
    );

    virtual void mettreAJour(
        float dt,
        bool estControle,
        const std::vector<sf::FloatRect>& plateformes,
        const GestionnaireManette& manette,
        SourceControle source = SourceControle::ClavierEtManette
    );

    void dessiner(sf::RenderWindow& fenetre, bool afficherHitboxes = false) const override;

    bool getEstAuSol() const { return m_estAuSol; }
    EtatPersonnage getEtat() const { return m_etat; }
    float getEndurance() const { return m_endurance; }
    float getEnduranceMax() const { return m_enduranceMax; }

    bool estMort() const override;
    bool estEnRoulade() const;
    virtual bool peutEtourdirParRoulade() const;
    virtual bool estEnGardeActive() const;
    bool estSurPlateforme() const;
    virtual bool aUneAttaqueActive() const = 0;
    virtual int getDegatsAttaqueActive() const = 0;
    virtual sf::FloatRect getHurtbox() const;
    virtual sf::FloatRect getHitboxAttaque() const;

protected:
    void initialiserPoliceEtTextes(const sf::Font& police);
    void calculerPivotsVisibles(const std::string& cheminFichier, int nbPlans, std::vector<float>& outPivotsX);
    float mesurerOffsetSolDepuisPlanche(const std::string& cheminFichier, int nbPlans) const;
    void changerEtat(EtatPersonnage nouvelEtat);
    void ajouterTexteDegatFlottant(int degats, bool estBloque, bool estCritique = false);
    void afficherNomAttaque(const std::string& nom, const sf::Color& couleur);
    void mettreAJourBarresEtTextes(float dt);
    void dessinerBarreVie(sf::RenderWindow& fenetre) const;

    virtual float getOffsetBarreVieY() const;
    virtual bool aUneAnimationChute() const { return false; }
    virtual bool peutParer() const { return false; }
    virtual float getReductionDegatsParade() const { return 1.0f; }
    virtual bool peutEsquiver() const { return true; }
    virtual float getVitesseEsquive() const;
    virtual float getDureeEsquive() const { return 0.0f; }
    virtual float getCoutEnduranceEsquive() const;
    virtual std::string getNomEsquive() const { return "ESQUIVE RAPIDE"; }
    virtual void mettreAJourSprite() = 0;

protected:
    EtatPersonnage m_etat;

    Animation m_animIdle;
    Animation m_animRun;
    Animation m_animJump;
    Animation m_animFall;
    Animation m_animRoll;
    Animation m_animAttack1;
    Animation m_animAttack2;
    Animation m_animAttack3;
    Animation m_animBlock;
    Animation m_animBlockIdle;
    Animation m_animHurt;
    Animation m_animDeath;

    bool m_estAuSol;
    bool m_surPlateforme;

    float m_vitesseMarche;
    float m_vitesseCourse;
    float m_echelleSprite;
    float m_offsetSolPieds;
    float m_dureePlanMarche;
    float m_dureePlanCourse;

    float m_timerSansActionSoin;
    float m_accumulateurRegenPv;

    float m_endurance;
    float m_enduranceMax;
    float m_enduranceAfficheeRetard;
    float m_timerPauseTraineeEndurance;
    float m_timerRegenEndurance;
    bool m_courseEpuisee;

    float m_timerEsquiveRestant;
    float m_timerCooldownRoulade;
    bool m_coupDejaPorte;
    bool m_rouladeDejaImpactee;
};