#pragma once
#include <SFML/Network.hpp>
#include <SFML/System/Vector2.hpp>
#include <vector>
#include <string>
#include <cstdint>
#include "Personnage.h"
#include "Ennemi.h"
#include "DecorArene.h"
#include "Projectile.h"
#include "GestionnaireAudio.h"
#include "GestionnaireParticules.h"

enum class EtatMatch {
    SplashScreen,
    EcranTitre,
    PreparationSolo,
    Preparation1v1,
    SalonEnLigne,
    EnCombat,
    TransitionFinManche,
    FinManche,
    FonduFinMatch,
    FinMatch,
    EcranSortie
};


enum class TypeMinionAssignation {
    ChauveSouris,
    Slime,
    Rat,
    Mimic,
    Squelette,
    Undead,
    FireDemon,
    LittleWorm,
    Minotaure
};

namespace ProtocoleReseau {
    constexpr unsigned short PORT_DEFAUT_JCJ = 54000;
    constexpr float INTERVALLE_ENVOI_UDP_SEC = 1.0f / 60.0f;

    enum class TypeCombattantReseau : std::uint8_t {
        Aucun = 0,
        HeroKnight,
        Guerrier,
        Duelliste,
        LeafRanger,
        WaterPriestess,
        FireWorm,
        EvilWizard,
        Sorciere,
        EvilWizard2,
        Necromancien,
        Golem
    };

    enum class TypeMessageTcp : std::uint8_t {
        BonjourSalon = 1,
        SelectionCombattant,
        AttributionMinions,
        DemarrerMatch,
        EtatPauseHote,
        RetourSalon,
        DeconnexionVolontaire
    };

    struct PaquetEntreesClient {
        std::uint32_t sequence = 0;
        bool gauche = false;
        bool droite = false;
        bool haut = false;
        bool bas = false;
        bool courir = false;
        bool sauterPresse = false;
        bool esquivePresse = false;
        bool gardeMaintenue = false;
        bool attaque1Presse = false;
        bool attaque2Presse = false;
        bool attaque3Presse = false;
        bool invoquerMinionPresse = false;
    };

    struct EtatCombattantReseau {
        TypeCombattantReseau type = TypeCombattantReseau::HeroKnight;
        sf::Vector2f position;
        sf::Vector2f velocite;
        bool regardeADroite = true;
        bool estAuSol = true;
        bool surPlateforme = false;
        bool estMort = false;
        bool estEtourdi = false;
        bool estEnGarde = false;
        bool estEnRoulade = false;
        bool champMagnetiqueActif = false;
        bool chargePsychiqueActive = false;
        bool auraPsychiqueActive = false;
        float progressionChargePsychique = 0.0f;
        int indexEtatAnim = 0;
        std::size_t indexPlanAnim = 0;
        int pointsDeVie = 100;
        int pointsDeVieMax = 100;
        float endurance = 100.0f;
        float enduranceMax = 100.0f;
    };

    struct EtatProjectileReseau {
        sf::Vector2f position;
        sf::Vector2f direction;
        TypeProjectile typeProjectile = TypeProjectile::BouleDeFeuWorm;
        bool enExplosion = false;
        std::size_t indexPlan = 0;
    };


    struct EtatMinionReseau {
        TypeMinionAssignation espece = TypeMinionAssignation::Slime;
        bool appartientAuClient = false;
        bool actif = false;
        sf::Vector2f position;
        bool regardeADroite = true;
        int indexEtat = 0;
        bool drapeauSecondaire = false;
        int pointsDeVie = 0;
        int pointsDeVieMax = 1;
        std::size_t indexPlan = 0;
    };


    struct EvenementVisuelReseau {
        bool jouerSon = false;
        IdSon idSon = IdSon::EpeeAttaque1;
        float pitchSon = 1.0f;

        bool emettreParticules = false;
        sf::Vector2f positionParticules;
        TypeImpactParticule typeParticule = TypeImpactParticule::EpeeVersEnnemi;
        int directionParticule = 0;

        bool afficherDegatFlottant = false;
        sf::Vector2f positionDegat;
        int valeurDegat = 0;
        bool degatBloque = false;
        bool degatCritique = false;
    };

    struct SnapshotEtatJeu {
        std::uint32_t tick = 0;
        EtatMatch etatMatch = EtatMatch::EnCombat;
        bool enPauseHote = false;
        int mancheActuelle = 1;
        int victoiresHote = 0;
        int victoiresClient = 0;
        TypeMinionAssignation minionHote = TypeMinionAssignation::Slime;
        TypeMinionAssignation minionClient = TypeMinionAssignation::Rat;
        int invocationsRestantesHote = 0;
        int invocationsRestantesClient = 0;
        TypeArene typeArene = TypeArene::RempartsCite;

        EtatCombattantReseau combattantHote;
        EtatCombattantReseau combattantClient;
        std::vector<EtatProjectileReseau> projectiles;
        std::vector<EtatMinionReseau> minions;
        std::vector<EvenementVisuelReseau> evenements;
    };

    TypeCombattantReseau encoderHeros(TypeHeros type);
    TypeCombattantReseau encoderAdversaire(TypeAdversaire type);
    bool estCombattantHeros(TypeCombattantReseau type);
    TypeHeros decoderVersHeros(TypeCombattantReseau type);
    TypeAdversaire decoderVersAdversaire(TypeCombattantReseau type);

    void ecrireEntreesClient(sf::Packet& paquet, const PaquetEntreesClient& entrees);
    bool lireEntreesClient(sf::Packet& paquet, PaquetEntreesClient& outEntrees);

    void ecrireSnapshot(sf::Packet& paquet, const SnapshotEtatJeu& snapshot);
    bool lireSnapshot(sf::Packet& paquet, SnapshotEtatJeu& outSnapshot);
}