#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <random>
#include <string>
#include "Animation.h"
#include "GestionnaireManette.h"
#include "InterfacePixel.h"

class SplashScreen {
public:
    SplashScreen();

    bool initialiser(const sf::Font& police, const InterfacePixel* kitUi = nullptr);
    void demarrer();

    // Déclenche le fondu au noir lent lorsqu'une touche, un clic ou un bouton manette est pressé
    bool traiterEvenement(const sf::Event& evenement, const GestionnaireManette& manette);

    // Retourne true au moment exact où le fondu au noir est terminé (prêt pour basculer sur l'accueil avec le fondu au blanc)
    bool mettreAJour(float dt);

    void dessiner(sf::RenderWindow& fenetre) const;

    bool estActif() const { return m_actif; }
    bool estEnTransitionSortie() const { return m_enTransitionSortie; }

private:
    struct ParticuleSplash {
        sf::Vector2f position;
        sf::Vector2f velocite;
        float taille = 4.0f;
        float vie = 0.0f;
        float vieMax = 1.0f;
        sf::Color couleur;
    };

    void calculerPivotsGrille(
        const std::string& cheminFichier,
        int colonnes,
        int lignes,
        int ligneCible,
        int nbPlansLigne,
        std::vector<float>& outPivotsX,
        std::vector<float>& outBasPiedsY
    );
    void emettreEtincelles(const sf::Vector2f& centre, int nombre, bool teinteCyan);
    void mettreAJourParticules(float dt);
    void mettreAJourSprites();

private:
    bool m_actif;
    float m_tempsEcoule;
    float m_dureeApproche;
    float m_timerParticulesAmbiantes;
    bool m_etincellesFaceAFaceEmises;

    bool m_enTransitionSortie;
    float m_tempsTransitionSortie;
    float m_dureeFonduNoir;

    Animation m_animHeroRun;
    Animation m_animHeroIdle;
    Animation m_animGolemMove;
    Animation m_animGolemIdle;

    std::vector<float> m_pivotsGolemMoveX;
    std::vector<float> m_basGolemMoveY;
    std::vector<float> m_pivotsGolemIdleX;
    std::vector<float> m_basGolemIdleY;

    sf::Sprite m_spriteHero;
    sf::Sprite m_spriteGolem;

    std::vector<ParticuleSplash> m_particules;
    std::mt19937 m_generateur;

    const InterfacePixel* m_kitUi;
    sf::Font m_police;
    sf::RectangleShape m_voileFond;
    sf::RectangleShape m_voileTransition;
    sf::Text m_titreSecours;
    sf::Text m_sousTitreSecours;
    sf::Text m_inviteSecours;
};