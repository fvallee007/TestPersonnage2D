#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <array>
#include <memory>
#include <random>
#include <string>
#include <cstdint>
#include "DecorArene.h"
#include "Personnage.h"
#include "HeroKnight.h"
#include "Guerrier.h"
#include "Duelliste.h"
#include "LeafRanger.h"
#include "Ennemi.h"
#include "Worm.h"
#include "EvilWizard.h"
#include "Sorciere.h"
#include "EvilWizard2.h"
#include "Necromancien.h"
#include "Minion.h"
#include "ChauveSouris.h"
#include "Slime.h"
#include "Rat.h"
#include "Mimic.h"
#include "Squelette.h"
#include "Undead.h"
#include "FireDemon.h"
#include "Projectile.h"
#include "GestionnaireParticules.h"
#include "MenuPause.h"
#include "EcransMatch.h"
#include "EcranSortie.h"
#include "SplashScreen.h"
#include "MenuAccueil.h"
#include "GestionnaireAudio.h"
#include "GestionnaireManette.h"
#include "GestionnaireConfig.h"
#include "GestionnaireTrophees.h"
#include "ProtocoleReseau.h"
#include "GestionnaireReseau.h"
#include "InterfacePixel.h"
#include "WaterPriestess.h"
#include "Golem.h"
#include "ApercuCombattant.h"
#include "GestionnaireEntrees.h"

class Jeu {
public:
    Jeu();

    // Prépare la fenêtre, le décor, les 3 héros, les 5 boss, les minions, les manettes, l'audio et l'interface
    bool initialiser();

    // Boucle principale (événements -> mise à jour -> rendu)
    void executer();

private:
    void traiterEvenements();
    void mettreAJour(float dt);
    void gererCollisions();
    void gererFinDeMancheSiNecessaire();
    void demarrerNouveauMatch();
    void demarrerMancheSuivante();
    void appliquerArenePourManche(int numeroManche);
    void retournerEcranTitre();
    void declencherFermetureDouce();
    void selectionnerHeros(TypeHeros type);
    void selectionnerAdversaire(TypeAdversaire type);
    void choisirAdversaireAleatoire();
    void selectionnerAdversaireDebutMatch();
    void resoudreAttributionMinionManche();
    TypeMinionAssignation getMinionFixePourAdversaire(TypeAdversaire type) const;
    int compterMinionsActifsEcran() const;
    bool invoquerMinionAllie(const sf::Vector2f& positionSol, bool regardeADroite);
    bool invoquerSqueletteAllie(const sf::Vector2f& positionSol, bool regardeADroite);
    void enregistrerEliminationMinion(CategorieTrophee especeMinion, const sf::Vector2f& positionImpact);
    void synchroniserDisponibiliteModeJeu();
    void sauvegarderConfiguration();

    sf::Vector2f calculerPositionInvocationDevantMaitre(float maitreX, float maitreY, bool regardeADroite, float decalageDevant) const;

    void appliquerRepulsionMinionsTerrestres(float dt);


    // Conversion coordonnées pixels fenêtre -> repère logique 1280x720 + maintien du ratio 16:9
    void mettreAJourVueFenetre(unsigned int largeurFenetre, unsigned int hauteurFenetre);
    sf::Vector2f convertirSourisVersLogique(int pixelX, int pixelY) const;
    void basculerPleinEcran();
    bool estEnPleinEcran() const { return m_pleinEcran; }



    // Salon & Combat JcJ en Ligne (Hôte / Client, 8 combattants sans doublon, minions distincts)
    void ouvrirSalonEnLigne();
    void fermerSalonEnLigneEtRetourTitre();
    void traiterEvenementsSalonEnLigne(const sf::Event& evenement, const sf::Vector2f& posSourisLogique);
    void ajusterOptionSalonEnLigne(int direction);
    void validerOptionSalonEnLigne();
    void dessinerSalonEnLigne();
    void synchroniserReseau(float dt);
    void tirerMinionsDistinctsEnLigne();
    void demarrerMatchEnLigneAutoritaire();
    bool invoquerMinionEnLignePourJoueur(bool estClient, const sf::Vector2f& positionSol, bool regardeADroite);
    ProtocoleReseau::PaquetEntreesClient capturerEntreesLocalesPourClient();
    ProtocoleReseau::SnapshotEtatJeu construireSnapshotHote();
    void appliquerSnapshotClient(const ProtocoleReseau::SnapshotEtatJeu& snapshot);
    static std::string getLibelleCombattantReseau(ProtocoleReseau::TypeCombattantReseau type);
    static std::string getLibelleMinionCourt(TypeMinionAssignation type);

    void rendre();

    void initialiserHud();
    void mettreAJourTexteHud();
    void mettreAJourScoreHud();

private:

    // Caméra monde (défilement horizontal sur LARGEUR_MONDE = 2560 px)
    sf::View m_vueMonde;
    float m_cameraCentreX;

    GestionnaireEntrees m_gestionnaireEntrees;

    void mettreAJourCameraMonde(float dt);

    enum class ActionTransitionNoir {
        Aucune = 0,
        NouveauMatch,
        MancheSuivante,
        MatchEnLigneAutoritaire,
        RetourEcranTitre
    };

    void declencherTransitionVersNoir(ActionTransitionNoir action);


    sf::RenderWindow m_fenetre;
    sf::View m_vueLogique;
    DecorArene m_decor;

    std::array<std::unique_ptr<Personnage>, 5> m_heros;
    Personnage* m_heroCourant;


    std::array<std::unique_ptr<Ennemi>, 6> m_ennemis;
    Ennemi* m_adversaireCourant;
    TypeAdversaire m_dernierAdversaireAffronte;

    std::vector<TypeAdversaire> m_ennemisElimines;
    ParametresGameplay m_gameplay;
    TypeMinionAssignation m_minionAssignationManche;
    int m_invocationsMinionManche;
    float m_timerInvocationMinionAuto;
    ChauveSouris m_chauveSouris;
    std::vector<std::unique_ptr<Slime>> m_slimes;
    std::vector<std::unique_ptr<Rat>> m_rats;
    std::vector<std::unique_ptr<Mimic>> m_mimics;
    std::vector<std::unique_ptr<Squelette>> m_squelettes;
    std::vector<std::unique_ptr<Undead>> m_undeads;
    std::vector<std::unique_ptr<FireDemon>> m_fireDemons;

    std::vector<Projectile> m_projectiles;
    GestionnaireParticules m_particules;

    MenuPause m_menuPause;
    MenuAccueil m_menuAccueil;
    EcransMatch m_ecransMatch;
    EcranSortie m_ecranSortie;
    SplashScreen m_splashScreen;

    ActionTransitionNoir m_actionTransitionNoir;
    bool m_transitionEnFermeture;
    float m_timerTransitionNoir;
    float m_dureeTransitionNoirTotale;


    GestionnaireAudio m_audio;
    GestionnaireManette m_manette;
    GestionnaireManette m_manetteJ2;
    GestionnaireTrophees m_trophees;
    InterfacePixel m_kitUi;
    ApercuCombattant m_apercuSalonEnLigne;

    // État Réseau JcJ en Ligne
    GestionnaireReseau m_reseau;
    std::string m_ipSaisieSalon;
    unsigned short m_portSaisiSalon;
    bool m_saisieIpActive;
    std::size_t m_indexSelectionSalon;
    int m_indexSurvolSalon;
    bool m_clicMaintenuSalon;
    sf::Vector2f m_posSourisSalon;
    float m_horlogeUiSec;
    ProtocoleReseau::TypeCombattantReseau m_combattantHoteReseau;
    ProtocoleReseau::TypeCombattantReseau m_combattantClientReseau;
    TypeMinionAssignation m_minionHoteReseau;
    TypeMinionAssignation m_minionClientReseau;
    int m_invocationsHoteReseau;
    int m_invocationsClientReseau;
    bool m_enPauseReseauHote;
    std::uint32_t m_tickReseau;
    std::uint32_t m_sequenceEntreesClient;
    float m_timerEnvoiReseau;
    ProtocoleReseau::PaquetEntreesClient m_entreesClientCourantes;
    ProtocoleReseau::PaquetEntreesClient m_entreesClientPrecedentes;
    std::vector<ProtocoleReseau::EvenementVisuelReseau> m_evenementsVisuelsTick;
    mutable std::vector<sf::FloatRect> m_zonesClicSalon;
    mutable sf::FloatRect m_zoneChampIpSalon;
    mutable ZonesClicStepper m_zonesStepperSalonMaxEcran;
    mutable ZonesClicStepper m_zonesStepperSalonMaxManche;
    std::string m_messageNotificationSalon;

    // État miroir côté Client pour affichage JcJ
    ProtocoleReseau::SnapshotEtatJeu m_dernierSnapshotRecu;
    bool m_aSnapshotClientValide;

    EtatMatch m_etatMatch;
    std::mt19937 m_generateurAleatoire;
    int m_mancheActuelle;
    int m_victoiresHero;
    int m_victoiresAdversaire;
    float m_tempsTransitionFin;
    bool m_heroGagneDerniereManche;

    bool m_controleHero;
    bool m_afficherHitboxes;
    bool m_manetteEtaitConnectee;
    bool m_manetteJ2EtaitConnectee;


    sf::Font m_policeHud;
    sf::Text m_texteHud;
    sf::RectangleShape m_fondHud;

    sf::Text m_texteScoreMatch;
    sf::RectangleShape m_fondScoreMatch;

    sf::RectangleShape m_voileEcranTitre;
    sf::RectangleShape m_voileFonduFinMatch;

    bool m_pleinEcran;
    bool m_deplacementFenetreActif;
    sf::Vector2i m_decalageDeplacementFenetre;
};