#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include "Animation.h"
#include "GestionnaireManette.h"

enum class TypeHeros {
    HeroKnight = 0,
    Guerrier = 1,
    Duelliste = 2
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

class Personnage {
public:
    Personnage(int pvMax, float enduranceMax, float vitesseMarche, float vitesseCourse, float echelleSprite);
    virtual ~Personnage() = default;

    // Charge les animations propres à chaque héros
    virtual bool initialiser(const sf::Font& police) = 0;
    virtual TypeHeros getTypeHeros() const = 0;
    virtual std::string getNomAffichage() const = 0;

    // Remet le héros debout avec tous ses PV et son endurance pour un nouveau duel
    void reinitialiserCombat();

    // Déclenche une action ponctuelle (saut, esquive/roulade ou attaque 1/2/3)
    bool sauter();
    virtual void rouler(const GestionnaireManette& manette, SourceControle source = SourceControle::ClavierEtManette);
    virtual void attaquer(int numeroAttaque);

    // Gestion des dégâts, de la garde et des impacts reçus
    // Renvoie vrai si le héros a encaissé les dégâts, faux si l'attaque a été bloquée
    virtual bool recevoirImpactProjectile(bool vientDeLaDroite, int degats);

    // Onde psychique : inflige des dégâts et étourdit si non bloquée
    virtual bool recevoirOndePsychique(float sourceX, int degats, float dureeStun);

    // Champ magnétique attractif (Evil Wizard) : attire le héros vers sourceX (ignorable en esquive)
    void appliquerAttractionMagnetique(float sourceX, float forcePixelsSec, float dt);

    void subirDegat(int degats);
    void basculerMort();

    // Empêche d'infliger plusieurs fois les dégâts d'un même coup
    void marquerCoupPorte();

    // Empêche d'étourdir plusieurs fois le boss durant la même esquive
    void marquerImpactRouladeEffectue();

    // Met à jour la physique, la plateforme, l'endurance, les barres flottantes et l'animation
    virtual void mettreAJour(
        float dt,
        bool estControle,
        const sf::FloatRect& hitboxPlateforme,
        const GestionnaireManette& manette,
        SourceControle source = SourceControle::ClavierEtManette
    );

    // Dessine le héros, sa barre de vie, sa barre d'endurance, les dégâts flottants et (optionnel) les hitboxes
    void dessiner(sf::RenderWindow& fenetre, bool afficherHitboxes = false) const;

    // Accesseurs de combat et de position
    float getPositionX() const;
    float getPositionY() const;
    int getPointsDeVie() const;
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
        float tempsRestant;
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

    std::vector<TexteDegatFlottant> m_degatsFlottants;
    sf::Text m_texteNomAttaque;
    float m_timerNomAttaque;
};