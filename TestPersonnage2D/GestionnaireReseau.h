#pragma once
#include <SFML/Network.hpp>
#include <string>
#include <vector>
#include <cstdint>
#include "ProtocoleReseau.h"
#include "Minion.h"

enum class RoleReseauJcj {
    Aucun = 0,
    Hote,
    Client
};

struct EvenementTcpRecu {
    ProtocoleReseau::TypeMessageTcp type = ProtocoleReseau::TypeMessageTcp::BonjourSalon;
    ProtocoleReseau::TypeCombattantReseau combattant = ProtocoleReseau::TypeCombattantReseau::Aucun;
    TypeMinionAssignation minionHote = TypeMinionAssignation::Slime;
    TypeMinionAssignation minionClient = TypeMinionAssignation::Rat;
    int maxMinionsEcran = 2;
    int maxInvocationsManche = 4;
    bool booleenEtat = false;
};

class GestionnaireReseau {
public:
    GestionnaireReseau();
    ~GestionnaireReseau();

    bool demarrerHote(unsigned short port = ProtocoleReseau::PORT_DEFAUT_JCJ);
    bool connecterAuServeur(const std::string& adresseIp, unsigned short port = ProtocoleReseau::PORT_DEFAUT_JCJ);
    void fermerConnexion(bool notifierPair = true);

    void mettreAJourReseau(float dt);

    // Envois TCP (salon, sélection sans doublon, minions sans doublon, démarrage, pause hôte, retour salon)
    bool envoyerSelectionCombattant(ProtocoleReseau::TypeCombattantReseau combattant);
    bool envoyerAttributionMinions(
        TypeMinionAssignation minionHote,
        TypeMinionAssignation minionClient,
        int maxMinionsEcran,
        int maxInvocationsManche
    );
    bool envoyerDemarrerMatch();
    bool envoyerEtatPauseHote(bool enPause);
    bool envoyerRetourSalon();

    // Envois / réceptions UDP (temps réel)
    bool envoyerEntreesClient(const ProtocoleReseau::PaquetEntreesClient& entrees);
    bool recevoirDernieresEntreesClient(ProtocoleReseau::PaquetEntreesClient& outEntrees);

    bool envoyerSnapshot(const ProtocoleReseau::SnapshotEtatJeu& snapshot);
    bool recevoirDernierSnapshot(ProtocoleReseau::SnapshotEtatJeu& outSnapshot);

    // Consommation des événements TCP reçus
    bool recupererProchainEvenementTcp(EvenementTcpRecu& outEvenement);

    // État et informations réseau
    RoleReseauJcj getRole() const { return m_role; }
    bool estActif() const { return m_role != RoleReseauJcj::Aucun; }
    bool estPairConnecte() const { return m_pairConnecte; }
    bool aDeconnexionRecente() const { return m_deconnexionRecente; }
    void consommerDeconnexionRecente() { m_deconnexionRecente = false; }
    const std::string& getDernierStatut() const { return m_dernierStatut; }
    const std::string& getAdressePair() const { return m_adressePair; }
    unsigned short getPortUtilise() const { return m_portUtilise; }
    static std::string getAdresseLocale();

private:
    bool envoyerPaquetTcp(sf::Packet& paquet);
    void traiterSocketsTcp();
    void traiterPaquetTcp(sf::Packet& paquet);
    void traiterSocketsUdp();
    void gererPertePair(const std::string& raison);

private:
    RoleReseauJcj m_role;
    unsigned short m_portUtilise;
    std::string m_adressePair;
    std::string m_dernierStatut;

    sf::TcpListener m_listener;
    sf::TcpSocket m_socketPair;
    sf::UdpSocket m_socketUdp;
    sf::IpAddress m_ipPairUdp;
    unsigned short m_portPairUdp;

    bool m_pairConnecte;
    bool m_deconnexionRecente;

    float m_timerEnvoiUdp;
    bool m_aNouvellesEntreesClient;
    ProtocoleReseau::PaquetEntreesClient m_dernieresEntreesClient;

    bool m_aNouveauSnapshot;
    ProtocoleReseau::SnapshotEtatJeu m_dernierSnapshot;

    std::vector<EvenementTcpRecu> m_fileEvenementsTcp;
};