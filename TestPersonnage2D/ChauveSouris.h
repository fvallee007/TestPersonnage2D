#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include "Animation.h"
#include "Worm.h"

enum class EtatChauveSouris {
    Patrouille,
    AmorcerPique,
    Pique,
    Attaque,
    Remontee,
    Hurt,
    ChuteMort,
    EnAttenteRespawn
};

class ChauveSouris {
public:
    ChauveSouris();

    // Charge les 6 planches de sprites (fly, fly-to-fall, fall, attack, hurt, death)
    bool initialiser(const sf::Font& police);

    // Remet la Chauve-souris en vol pour le début de la manche du Fire Worm
    void reinitialiserCombat();

    // Déclenche une attaque en piqué vers la cible
    bool lancerPique(float cibleX, float cibleY);

    // Subit des dégâts ; renvoie vrai si ce coup vient d'abattre la Chauve-souris
    bool subirDegat(int degats);

    // Force la chute mortelle de la Chauve-souris lorsque son allié le Fire Worm est vaincu
    void forcerChuteFinManche();

    // Empêche d'infliger plusieurs fois les dégâts d'un même piqué
    void marquerMorsureDejaTouchee();

    // Met à jour la patrouille aérienne, le piqué, le respawn sur cooldown et l'ascension spectrale des trophées
    void mettreAJour(float dt, const ContexteCibleWorm& cible, bool wormEstEnChargePsychique, bool wormEstMort, bool iaActive);

    // Déclenche l'ascension d'une chauve-souris spectrale aux couleurs du palier de trophée atteint (10, 25, 50, 100)
    void declencherAscensionTrophee(const sf::Vector2f& positionDepart, int palierAtteint);

    // Affiche un compteur flottant discret (ex. "14 / 25") lors d'une élimination intermédiaire
    void afficherProgressionCompteur(const sf::Vector2f& positionDepart, int totalAbattues, int prochainPalier);

    // Dessine la Chauve-souris, sa barre de PV, les textes flottants et la chauve-souris spectrale de trophée
    void dessiner(sf::RenderWindow& fenetre, bool afficherHitboxes = false) const;

    // Accesseurs de combat et d'état
    sf::Vector2f getPosition() const;
    bool estActive() const;
    bool estEnAttenteRespawn() const;
    bool aUneAttaqueMorsureActive() const;
    sf::FloatRect getHurtbox() const;
    sf::FloatRect getHitboxMorsure() const;

    // Utilitaires statiques pour les paliers de trophées
    static int getProchainPalier(int totalAbattues);
    static int getPalierActuel(int totalAbattues);
    static std::string getNomPalier(int palier);
    static sf::Color getCouleurPalier(int palier);

private:
    struct TexteDegatFlottant {
        sf::Text texte;
        float tempsRestant;
        float dureeMax;
    };

    struct AscensionTrophee {
        bool active = false;
        sf::Vector2f position;
        float tempsEcoule = 0.0f;
        float dureeTotale = 2.65f;
        sf::Color couleur;
        sf::Text textePalier;
        sf::Text texteTitre;
        Animation animVol;
    };

    void changerEtat(EtatChauveSouris nouvelEtat);
    void reapparaitreEnVol();
    void ajouterTexteDegatFlottant(int degats);
    void mettreAJourBarreVieEtTextes(float dt);
    void mettreAJourSprite();
    void dessinerBarreVie(sf::RenderWindow& fenetre) const;

private:
    EtatChauveSouris m_etat;
    sf::Sprite m_sprite;
    sf::Font m_police;

    Animation m_animFly;
    Animation m_animFlyToFall;
    Animation m_animFall;
    Animation m_animAttack;
    Animation m_animHurt;
    Animation m_animDeath;

    sf::Vector2f m_position;
    sf::Vector2f m_velocite;
    sf::Vector2f m_ciblePique;
    bool m_regardeADroite;
    bool m_morsureDejaTouchee;
    bool m_estAuSolMort;
    float m_cotePatrouille;

    int m_pointsDeVie;
    int m_pointsDeVieMax;
    float m_vieAfficheeRetard;
    float m_timerPauseTrainee;

    float m_tempsVolSinus;
    float m_timerCooldownPique;
    float m_timerEtatMort;
    float m_timerRespawn;

    std::vector<TexteDegatFlottant> m_textesFlottants;
    AscensionTrophee m_ascensionTrophee;
};