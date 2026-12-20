#pragma once
#include <SFML/Graphics.hpp>
#include <cstdint>
#include <string>
#include <vector>
#include "ProtocoleReseau.h"
#include "GestionnaireReseau.h"
#include "GestionnaireManette.h"
#include "GestionnaireMinions.h"
#include "GestionnaireParticules.h"
#include "GestionnaireAudio.h"
#include "DecorArene.h"
#include "Personnage.h"
#include "Ennemi.h"
#include "Projectile.h"

struct ContexteCaptureSnapshot {
    EtatMatch etatMatch = EtatMatch::EnCombat;
    bool enPauseHote = false;
    int mancheActuelle = 1;
    int victoiresHote = 0;
    int victoiresClient = 0;
    ProtocoleReseau::TypeCombattantReseau combattantHote = ProtocoleReseau::TypeCombattantReseau::HeroKnight;
    ProtocoleReseau::TypeCombattantReseau combattantClient = ProtocoleReseau::TypeCombattantReseau::FireWorm;
    TypeMinionAssignation minionHote = TypeMinionAssignation::Slime;
    TypeMinionAssignation minionClient = TypeMinionAssignation::Rat;
    int invocationsHote = 0;
    int invocationsClient = 0;
    int maxInvocationsManche = 4;
    TypeArene typeArene = TypeArene::RempartsCite;
    const Personnage* hero = nullptr;
    const Ennemi* adversaire = nullptr;
    const std::vector<Projectile>* projectiles = nullptr;
    const GestionnaireMinions* minions = nullptr;
};

struct ContexteApplicationSnapshot {
    int maxInvocationsManche = 4;
    DecorArene* decor = nullptr;
    Personnage* hero = nullptr;
    Ennemi* adversaire = nullptr;
    std::vector<Projectile>* projectiles = nullptr;
    GestionnaireMinions* minions = nullptr;
    const sf::Font* policeHud = nullptr;
    GestionnaireAudio* audio = nullptr;
    GestionnaireParticules* particules = nullptr;
};

class GestionnaireSessionReseau {
public:
    GestionnaireSessionReseau();

    void reinitialiserMatch();

    ProtocoleReseau::PaquetEntreesClient capturerEntreesLocalesPourClient(
        const sf::RenderWindow& fenetre,
        const GestionnaireManette& manette
    );

    ProtocoleReseau::SnapshotEtatJeu construireSnapshotHote(const ContexteCaptureSnapshot& ctx);

    void appliquerSnapshotClient(
        const ProtocoleReseau::SnapshotEtatJeu& snapshot,
        ContexteApplicationSnapshot& ctx,
        bool& outEnPauseHote,
        int& outMancheActuelle,
        int& outVictoiresHote,
        int& outVictoiresClient,
        TypeMinionAssignation& outMinionHote,
        TypeMinionAssignation& outMinionClient,
        int& outInvocationsHote,
        int& outInvocationsClient,
        ProtocoleReseau::TypeCombattantReseau& outCombattantHote,
        ProtocoleReseau::TypeCombattantReseau& outCombattantClient
    );

    void ajouterEvenementVisuel(const ProtocoleReseau::EvenementVisuelReseau& evt);
    void viderEvenementsVisuels();

    bool aSnapshotClientValide() const { return m_aSnapshotClientValide; }
    void invaliderSnapshotClient() { m_aSnapshotClientValide = false; }
    const ProtocoleReseau::SnapshotEtatJeu& getDernierSnapshotRecu() const { return m_dernierSnapshotRecu; }

    ProtocoleReseau::PaquetEntreesClient& getEntreesClientCourantes() { return m_entreesClientCourantes; }
    ProtocoleReseau::PaquetEntreesClient& getEntreesClientPrecedentes() { return m_entreesClientPrecedentes; }
    const ProtocoleReseau::PaquetEntreesClient& getEntreesClientCourantes() const { return m_entreesClientCourantes; }
    const ProtocoleReseau::PaquetEntreesClient& getEntreesClientPrecedentes() const { return m_entreesClientPrecedentes; }

    float& getTimerEnvoiReseau() { return m_timerEnvoiReseau; }

private:
    std::uint32_t m_tickReseau;
    std::uint32_t m_sequenceEntreesClient;
    float m_timerEnvoiReseau;
    ProtocoleReseau::PaquetEntreesClient m_entreesClientCourantes;
    ProtocoleReseau::PaquetEntreesClient m_entreesClientPrecedentes;
    std::vector<ProtocoleReseau::EvenementVisuelReseau> m_evenementsVisuelsTick;
    ProtocoleReseau::SnapshotEtatJeu m_dernierSnapshotRecu;
    bool m_aSnapshotClientValide;
};