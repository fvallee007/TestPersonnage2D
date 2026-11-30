#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <array>
#include <memory>
#include <random>
#include "DecorArene.h"
#include "Personnage.h"
#include "Ennemi.h"
#include "Worm.h"
#include "EvilWizard.h"
#include "Sorciere.h"
#include "EvilWizard2.h"
#include "ChauveSouris.h"
#include "Projectile.h"
#include "GestionnaireParticules.h"
#include "GestionnaireAudio.h"
#include "GestionnaireManette.h"
#include "GestionnaireConfig.h"
#include "MenuPause.h"
#include "EcranSortie.h"
#include "EcransMatch.h"

enum class EtatMatch {
    EcranTitre,
    EnCombat,
    TransitionFinManche,
    FinManche,
    FonduFinMatch,
    FinMatch,
    EcranSortie
};

class Jeu {
public:
    Jeu();

    bool initialiser();
    void executer();

private:
    void initialiserHud();
    void initialiserEcranTitre();
    void mettreAJourTexteHud();
    void mettreAJourScoreHud();
    void selectionnerAdversaire(TypeAdversaire type);
    void choisirAdversaireAleatoire();
    void enregistrerEliminationChauveSouris(const sf::Vector2f& positionChauveSouris);
    void gererFinDeMancheSiNecessaire();
    void demarrerNouveauMatch();
    void demarrerMancheSuivante();
    void retournerEcranTitre();
    void declencherFermetureDouce();
    void traiterEvenements();
    void mettreAJour(float dt);
    void gererCollisions();
    void rendre();

private:
    sf::RenderWindow m_fenetre;
    DecorArene m_decor;
    Personnage m_hero;

    // Collection polymorphique des 4 adversaires héritant de Ennemi
    std::array<std::unique_ptr<Ennemi>, 4> m_ennemis;
    Ennemi* m_adversaireCourant;

    // Alliée volante du Fire Worm conservée dans Jeu
    ChauveSouris m_chauveSouris;

    std::vector<Projectile> m_projectiles;
    GestionnaireParticules m_particules;
    GestionnaireAudio m_audio;
    GestionnaireManette m_manette;
    MenuPause m_menuPause;
    EcranSortie m_ecranSortie;
    EcransMatch m_ecransMatch;

    sf::Font m_policeHud;
    sf::RectangleShape m_fondHud;
    sf::Text m_texteHud;

    // Bandeau supérieur droit du score Best of 3
    sf::RectangleShape m_fondScoreMatch;
    sf::Text m_texteScoreMatch;

    // Écran titre (accueil avant le match)
    sf::RectangleShape m_voileEcranTitre;
    sf::RectangleShape m_panneauEcranTitre;
    sf::Text m_titrePrincipal;
    sf::Text m_sousTitrePrincipal;
    sf::Text m_inviteDemarrerTitre;

    // Voile de fondu au noir lors de la fin complète d'un match
    sf::RectangleShape m_voileFonduFinMatch;

    EtatMatch m_etatMatch;
    std::vector<TypeAdversaire> m_ennemisElimines;
    std::mt19937 m_generateurAleatoire;
    int m_mancheActuelle;
    int m_victoiresHero;
    int m_victoiresAdversaire;
    int m_chauvesSourisAbattues;
    float m_tempsTransitionFin;
    bool m_heroGagneDerniereManche;

    bool m_controleHero;
    bool m_iaEnnemiActive;
    bool m_afficherHitboxes;
    bool m_manetteEtaitConnectee;
};