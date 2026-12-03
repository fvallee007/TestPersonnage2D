#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "Animation.h"
#include "GestionnaireManette.h"

enum class EtatPersonnage {
    Idle,
    Walk,
    Run,
    Jump,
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
    Personnage();

    // Charge toutes les animations du chevalier et sa police d'affichage
    bool initialiser(const sf::Font& police);

    // Remet le chevalier debout avec tous ses PV et son endurance pour un nouveau duel
    void reinitialiserCombat();

    // Déclenche une action ponctuelle (saut, roulade ou attaque 1/2/3)
    bool sauter();
    void rouler(const GestionnaireManette& manette, SourceControle source = SourceControle::ClavierEtManette);
    void attaquer(int numeroAttaque);

    // Gestion des dégâts, de la garde et des impacts reçus
    // Renvoie vrai si le chevalier a encaissé les dégâts, faux si l'attaque a été bloquée au bouclier
    bool recevoirImpactProjectile(bool vientDeLaDroite, int degats);

    // Onde psychique : inflige des dégâts et étourdit si le bouclier n'est pas levé
    bool recevoirOndePsychique(float sourceX, int degats, float dureeStun);

    // Champ magnétique attractif (Evil Wizard) : attire le chevalier vers sourceX (ignorable en roulade)
    void appliquerAttractionMagnetique(float sourceX, float forcePixelsSec, float dt);

    void subirDegat(int degats);
    void basculerMort();

    // Empêche d'infliger plusieurs fois les dégâts d'un même coup d'épée
    void marquerCoupPorte();

    // Empêche d'étourdir plusieurs fois le Worm durant la même roulade
    void marquerImpactRouladeEffectue();

    // Met à jour la physique, la plateforme, l'endurance, les barres flottantes et l'animation
    void mettreAJour(
        float dt,
        bool estControle,
        const sf::FloatRect& hitboxPlateforme,
        const GestionnaireManette& manette,
        SourceControle source = SourceControle::ClavierEtManette
    );

    // Dessine le chevalier, sa barre de vie, sa barre d'endurance, les dégâts flottants et (optionnel) les hitboxes
    void dessiner(sf::RenderWindow& fenetre, bool afficherHitboxes = false) const;

    // Accesseurs de combat et de position
    float getPositionX() const;
    float getPositionY() const;
    int getPointsDeVie() const;
    bool estMort() const;
    bool estEtourdi() const;
    bool estEnRoulade() const;
    bool peutEtourdirParRoulade() const;
    bool estEnGardeActive() const;
    bool estSurPlateforme() const;
    bool aUneAttaqueActive() const;
    int getDegatsAttaqueActive() const;
    sf::FloatRect getHurtbox() const;
    sf::FloatRect getHitboxAttaque() const;

private:
    struct TexteDegatFlottant {
        sf::Text texte;
        float tempsRestant;
    };

    void changerEtat(EtatPersonnage nouvelEtat);
    void ajouterTexteDegatFlottant(int degats, bool estBloque, bool estCritique = false);
    void afficherNomAttaque(const std::string& nom, const sf::Color& couleur);
    void mettreAJourBarresEtTextes(float dt);
    void mettreAJourSprite();
    void dessinerBarreVie(sf::RenderWindow& fenetre) const;

private:
    EtatPersonnage m_etat;
    sf::Sprite m_sprite;
    sf::Font m_police;

    Animation m_animIdle;
    Animation m_animRun;
    Animation m_animJump;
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

    float m_timerCooldownRoulade;
    float m_timerStun;
    bool m_coupDejaPorte;
    bool m_rouladeDejaImpactee;

    std::vector<TexteDegatFlottant> m_degatsFlottants;
    sf::Text m_texteNomAttaque;
    float m_timerNomAttaque;
};