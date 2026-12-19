#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <cstddef>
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

struct EntreesReseauCombattant {
    bool actif = false;
    bool gauche = false;
    bool droite = false;
    bool haut = false;
    bool bas = false;
    bool courir = false;
    bool garde = false;
};

struct EmissionProjectileHeros {
    sf::Vector2f positionDepart;
    sf::Vector2f directionNormalisee;
    bool estVoleeFleches = false;
};
class Personnage {
public:
    Personnage(int pvMax, float enduranceMax, float vitesseMarche, float vitesseCourse, float echelleSprite);
    virtual ~Personnage() = default;

    virtual void definirPositionCibleCombat(float cibleX, float cibleY) { (void)cibleX; (void)cibleY; }

    virtual bool initialiser(const sf::Font& police) = 0;
    virtual TypeHeros getTypeHeros() const = 0;
    virtual std::string getNomAffichage() const = 0;

    void reinitialiserCombat();
    void definirKitUi(const InterfacePixel* kitUi) { m_kitUi = kitUi; }

    bool sauter();
    virtual void rouler(const GestionnaireManette& manette, SourceControle source = SourceControle::ClavierEtManette);
    virtual void attaquer(int numeroAttaque);

    virtual bool verifierEtRecupererProjectile(EmissionProjectileHeros& outEmission) { (void)outEmission; return false; }

    virtual bool recevoirImpactProjectile(bool vientDeLaDroite, int degats);
    virtual bool recevoirOndePsychique(float sourceX, int degats, float dureeStun);
    void appliquerAttractionMagnetique(float sourceX, float forcePixelsSec, float dt);

    void subirDegat(int degats);
    void basculerMort();
    void marquerCoupPorte();
    void marquerImpactRouladeEffectue();

    void definirEntreesReseau(const EntreesReseauCombattant& entrees) { m_entreesReseau = entrees; }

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

    void dessiner(sf::RenderWindow& fenetre, bool afficherHitboxes = false) const;

    float getPositionX() const;
    float getPositionY() const;
    sf::Vector2f getVelocite() const { return m_velocite; }
    bool getRegardeADroite() const { return m_regardeADroite; }
    bool getEstAuSol() const { return m_estAuSol; }
    EtatPersonnage getEtat() const { return m_etat; }
    int getPointsDeVie() const;
    int getPointsDeVieMax() const { return m_pointsDeVieMax; }
    float getEndurance() const { return m_endurance; }
    float getEnduranceMax() const { return m_enduranceMax; }

    void setPositionX(float x) {
        m_position.x = x;
        m_sprite.setPosition(m_position);
    }   

    bool estMort() const;
    bool estEtourdi() const;
    bool estEnRoulade() const;
    virtual bool peutEtourdirParRoulade() const;
    virtual bool estEnGardeActive() const;
    bool estSurPlateforme() const;
    virtual bool aUneAttaqueActive() const = 0;
    virtual int getDegatsAttaqueActive() const = 0;
    virtual sf::FloatRect getHurtbox() const;
    virtual sf::FloatRect getHitboxAttaque() const;

protected:
    struct TexteDegatFlottant {
        sf::Text texte;
        float tempsRestant = 0.0f;
    };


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
    sf::Sprite m_sprite;
    sf::Font m_police;

    const InterfacePixel* m_kitUi = nullptr;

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

    sf::Vector2f m_position;
    sf::Vector2f m_velocite;
    bool m_estAuSol;
    bool m_surPlateforme;
    bool m_regardeADroite;

    float m_vitesseMarche;
    float m_vitesseCourse;
    float m_echelleSprite;
    float m_offsetSolPieds;
    float m_dureePlanMarche;
    float m_dureePlanCourse;

    int m_pointsDeVie;
    int m_pointsDeVieMax;
    float m_vieAfficheeRetard;
    float m_timerPauseTrainee;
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
    float m_timerStun;
    bool m_coupDejaPorte;
    bool m_rouladeDejaImpactee;

    EntreesReseauCombattant m_entreesReseau;

    std::vector<TexteDegatFlottant> m_degatsFlottants;
    sf::Text m_texteNomAttaque;
    float m_timerNomAttaque;
};