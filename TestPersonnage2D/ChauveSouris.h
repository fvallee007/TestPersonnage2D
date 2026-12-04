#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include "Minion.h"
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

class ChauveSouris : public Minion {
public:
    ChauveSouris();

    bool initialiser(const sf::Font& police);
    void reinitialiserCombat();
    void placerEnAttente();
    void invoquerEnVol(float positionX, bool regardeADroite);
    bool lancerPique(float cibleX, float cibleY);
    bool subirDegat(int degats);
    void forcerChuteFinManche();

    sf::FloatRect getHurtbox() const override;
    sf::FloatRect getHitboxAttaque() const override;
    bool aUneAttaqueActive() const override;
    void marquerAttaqueCommeTouchee() override;
    bool estVivant() const override { return estActive(); }

    void mettreAJour(float dt, const ContexteCibleWorm& cible, bool wormEstEnChargePsychique, bool wormEstMort, bool iaActive);
    void declencherAscensionTrophee(const sf::Vector2f& positionDepart, int palierAtteint);
    void afficherProgressionCompteur(const sf::Vector2f& positionDepart, int totalAbattues, int prochainPalier);
    void dessiner(sf::RenderWindow& fenetre, bool afficherHitboxes = false) const;

    bool estActive() const;
    bool estEnAttenteRespawn() const;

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
    void ajouterTexteDegatFlottant(int degats);
    void mettreAJourBarreVieEtTextes(float dt);
    void mettreAJourSprite();

private:
    EtatChauveSouris m_etat;

    Animation m_animFly;
    Animation m_animFlyToFall;
    Animation m_animFall;
    Animation m_animAttack;
    Animation m_animHurt;
    Animation m_animDeath;

    sf::Vector2f m_ciblePique;
    bool m_morsureDejaTouchee;
    bool m_estAuSolMort;
    float m_cotePatrouille;

    float m_tempsVolSinus;
    float m_timerCooldownPique;
    float m_timerEtatMort;

    std::vector<TexteDegatFlottant> m_textesFlottants;
    AscensionTrophee m_ascensionTrophee;
};