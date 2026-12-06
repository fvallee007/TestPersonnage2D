#include "GestionnaireReseau.h"
#include <cstdint>

GestionnaireReseau::GestionnaireReseau()
    : m_role(RoleReseauJcj::Aucun)
    , m_portUtilise(ProtocoleReseau::PORT_DEFAUT_JCJ)
    , m_adressePair("")
    , m_dernierStatut("Hors ligne")
    , m_ipPairUdp(sf::IpAddress::None)
    , m_portPairUdp(0)
    , m_pairConnecte(false)
    , m_deconnexionRecente(false)
    , m_timerEnvoiUdp(0.0f)
    , m_aNouvellesEntreesClient(false)
    , m_aNouveauSnapshot(false)
{
    m_listener.setBlocking(false);
    m_socketPair.setBlocking(false);
    m_socketUdp.setBlocking(false);
}

GestionnaireReseau::~GestionnaireReseau() {
    fermerConnexion(true);
}

std::string GestionnaireReseau::getAdresseLocale() {
    sf::IpAddress locale = sf::IpAddress::getLocalAddress();
    if (locale == sf::IpAddress::None) {
        return "127.0.0.1";
    }
    return locale.toString();
}

bool GestionnaireReseau::demarrerHote(unsigned short port) {
    fermerConnexion(false);

    m_portUtilise = port;
    m_listener.setBlocking(true);
    sf::Socket::Status statusListen = m_listener.listen(m_portUtilise);
    m_listener.setBlocking(false);

    if (statusListen != sf::Socket::Done) {
        m_dernierStatut = "Impossible d'ecouter sur le port " + std::to_string(m_portUtilise);
        m_role = RoleReseauJcj::Aucun;
        return false;
    }

    if (m_socketUdp.bind(m_portUtilise) != sf::Socket::Done) {
        m_listener.close();
        m_dernierStatut = "Erreur ouverture UDP sur le port " + std::to_string(m_portUtilise);
        m_role = RoleReseauJcj::Aucun;
        return false;
    }
    m_socketUdp.setBlocking(false);

    m_role = RoleReseauJcj::Hote;
    m_pairConnecte = false;
    m_deconnexionRecente = false;
    m_adressePair = "";
    m_portPairUdp = 0;
    m_dernierStatut = "En attente d'un joueur (" + getAdresseLocale() + ":" + std::to_string(m_portUtilise) + ")";
    return true;
}

bool GestionnaireReseau::connecterAuServeur(const std::string& adresseIp, unsigned short port) {
    fermerConnexion(false);

    sf::IpAddress cibleIp(adresseIp);
    if (cibleIp == sf::IpAddress::None) {
        m_dernierStatut = "Adresse IP invalide";
        return false;
    }

    m_portUtilise = port;
    m_socketPair.setBlocking(true);
    sf::Socket::Status statusConn = m_socketPair.connect(cibleIp, m_portUtilise, sf::seconds(4.0f));
    m_socketPair.setBlocking(false);

    if (statusConn != sf::Socket::Done) {
        m_socketPair.disconnect();
        m_dernierStatut = "Connexion impossible vers " + adresseIp + ":" + std::to_string(m_portUtilise);
        m_role = RoleReseauJcj::Aucun;
        return false;
    }

    if (m_socketUdp.bind(sf::Socket::AnyPort) != sf::Socket::Done) {
        m_socketPair.disconnect();
        m_dernierStatut = "Erreur liaison socket UDP client";
        m_role = RoleReseauJcj::Aucun;
        return false;
    }
    m_socketUdp.setBlocking(false);

    m_role = RoleReseauJcj::Client;
    m_pairConnecte = true;
    m_deconnexionRecente = false;
    m_adressePair = cibleIp.toString();
    m_ipPairUdp = cibleIp;
    m_portPairUdp = m_portUtilise;
    m_dernierStatut = "Connecte a l'hote " + m_adressePair + ":" + std::to_string(m_portUtilise);

    sf::Packet salut;
    salut << static_cast<std::uint8_t>(ProtocoleReseau::TypeMessageTcp::BonjourSalon);
    envoyerPaquetTcp(salut);
    return true;
}

void GestionnaireReseau::fermerConnexion(bool notifierPair) {
    if (notifierPair && m_pairConnecte) {
        sf::Packet paquetAdieu;
        paquetAdieu << static_cast<std::uint8_t>(ProtocoleReseau::TypeMessageTcp::DeconnexionVolontaire);
        m_socketPair.setBlocking(true);
        m_socketPair.send(paquetAdieu);
        m_socketPair.setBlocking(false);
    }

    m_socketPair.disconnect();
    m_listener.close();
    m_socketUdp.unbind();

    m_role = RoleReseauJcj::Aucun;
    m_pairConnecte = false;
    m_adressePair = "";
    m_ipPairUdp = sf::IpAddress::None;
    m_portPairUdp = 0;
    m_timerEnvoiUdp = 0.0f;
    m_aNouvellesEntreesClient = false;
    m_aNouveauSnapshot = false;
    m_fileEvenementsTcp.clear();
    m_dernierStatut = "Hors ligne";
}

void GestionnaireReseau::gererPertePair(const std::string& raison) {
    m_socketPair.disconnect();
    m_pairConnecte = false;
    m_adressePair = "";
    m_ipPairUdp = sf::IpAddress::None;
    m_portPairUdp = 0;
    m_aNouvellesEntreesClient = false;
    m_aNouveauSnapshot = false;
    m_deconnexionRecente = true;
    m_dernierStatut = raison;
}

bool GestionnaireReseau::envoyerPaquetTcp(sf::Packet& paquet) {
    if (!m_pairConnecte) {
        return false;
    }

    sf::Socket::Status st = m_socketPair.send(paquet);
    while (st == sf::Socket::Partial) {
        st = m_socketPair.send(paquet);
    }

    if (st == sf::Socket::Disconnected || st == sf::Socket::Error) {
        gererPertePair("Joueur deconnecte - retour au salon");
        return false;
    }
    return true;
}

bool GestionnaireReseau::envoyerSelectionCombattant(ProtocoleReseau::TypeCombattantReseau combattant) {
    sf::Packet paquet;
    paquet << static_cast<std::uint8_t>(ProtocoleReseau::TypeMessageTcp::SelectionCombattant)
        << static_cast<std::uint8_t>(combattant);
    return envoyerPaquetTcp(paquet);
}

bool GestionnaireReseau::envoyerAttributionMinions(
    TypeMinionAssignation minionHote,
    TypeMinionAssignation minionClient,
    int maxMinionsEcran,
    int maxInvocationsManche)
{
    sf::Packet paquet;
    paquet << static_cast<std::uint8_t>(ProtocoleReseau::TypeMessageTcp::AttributionMinions)
        << static_cast<std::uint8_t>(minionHote)
        << static_cast<std::uint8_t>(minionClient)
        << static_cast<sf::Int32>(maxMinionsEcran)
        << static_cast<sf::Int32>(maxInvocationsManche);
    return envoyerPaquetTcp(paquet);
}

bool GestionnaireReseau::envoyerDemarrerMatch() {
    sf::Packet paquet;
    paquet << static_cast<std::uint8_t>(ProtocoleReseau::TypeMessageTcp::DemarrerMatch);
    return envoyerPaquetTcp(paquet);
}

bool GestionnaireReseau::envoyerEtatPauseHote(bool enPause) {
    if (m_role != RoleReseauJcj::Hote) {
        return false;
    }
    sf::Packet paquet;
    paquet << static_cast<std::uint8_t>(ProtocoleReseau::TypeMessageTcp::EtatPauseHote)
        << enPause;
    return envoyerPaquetTcp(paquet);
}

bool GestionnaireReseau::envoyerRetourSalon() {
    sf::Packet paquet;
    paquet << static_cast<std::uint8_t>(ProtocoleReseau::TypeMessageTcp::RetourSalon);
    return envoyerPaquetTcp(paquet);
}

void GestionnaireReseau::traiterPaquetTcp(sf::Packet& paquet) {
    std::uint8_t typeRaw = 0;
    if (!(paquet >> typeRaw)) {
        return;
    }

    EvenementTcpRecu evt;
    evt.type = static_cast<ProtocoleReseau::TypeMessageTcp>(typeRaw);

    switch (evt.type) {
    case ProtocoleReseau::TypeMessageTcp::BonjourSalon:
        m_fileEvenementsTcp.push_back(evt);
        break;

    case ProtocoleReseau::TypeMessageTcp::SelectionCombattant: {
        std::uint8_t combRaw = 0;
        if (paquet >> combRaw) {
            evt.combattant = static_cast<ProtocoleReseau::TypeCombattantReseau>(combRaw);
            m_fileEvenementsTcp.push_back(evt);
        }
        break;
    }

    case ProtocoleReseau::TypeMessageTcp::AttributionMinions: {
        std::uint8_t mHoteRaw = 0;
        std::uint8_t mClientRaw = 0;
        sf::Int32 maxEcran = 2;
        sf::Int32 maxManche = 4;
        if (paquet >> mHoteRaw >> mClientRaw >> maxEcran >> maxManche) {
            evt.minionHote = static_cast<TypeMinionAssignation>(mHoteRaw);
            evt.minionClient = static_cast<TypeMinionAssignation>(mClientRaw);
            evt.maxMinionsEcran = maxEcran;
            evt.maxInvocationsManche = maxManche;
            m_fileEvenementsTcp.push_back(evt);
        }
        break;
    }

    case ProtocoleReseau::TypeMessageTcp::DemarrerMatch:
    case ProtocoleReseau::TypeMessageTcp::RetourSalon:
        m_fileEvenementsTcp.push_back(evt);
        break;

    case ProtocoleReseau::TypeMessageTcp::EtatPauseHote: {
        bool enPause = false;
        if (paquet >> enPause) {
            evt.booleenEtat = enPause;
            m_fileEvenementsTcp.push_back(evt);
        }
        break;
    }

    case ProtocoleReseau::TypeMessageTcp::DeconnexionVolontaire:
        gererPertePair("L'autre joueur a quitte - retour au salon");
        break;
    }
}

void GestionnaireReseau::traiterSocketsTcp() {
    if (m_role == RoleReseauJcj::Hote && !m_pairConnecte) {
        sf::Socket::Status statusAccept = m_listener.accept(m_socketPair);
        if (statusAccept == sf::Socket::Done) {
            m_socketPair.setBlocking(false);
            m_pairConnecte = true;
            m_deconnexionRecente = false;
            m_adressePair = m_socketPair.getRemoteAddress().toString();
            m_ipPairUdp = m_socketPair.getRemoteAddress();
            m_portPairUdp = m_portUtilise;
            m_dernierStatut = "Joueur connecte (" + m_adressePair + ")";

            EvenementTcpRecu evt;
            evt.type = ProtocoleReseau::TypeMessageTcp::BonjourSalon;
            m_fileEvenementsTcp.push_back(evt);
        }
    }

    if (!m_pairConnecte) {
        return;
    }

    while (true) {
        sf::Packet paquet;
        sf::Socket::Status st = m_socketPair.receive(paquet);
        if (st == sf::Socket::Done) {
            traiterPaquetTcp(paquet);
        }
        else if (st == sf::Socket::NotReady) {
            break;
        }
        else {
            gererPertePair("Connexion interrompue - retour au salon");
            break;
        }
    }
}

bool GestionnaireReseau::envoyerEntreesClient(const ProtocoleReseau::PaquetEntreesClient& entrees) {
    if (m_role != RoleReseauJcj::Client || !m_pairConnecte || m_ipPairUdp == sf::IpAddress::None || m_portPairUdp == 0) {
        return false;
    }

    sf::Packet paquet;
    ProtocoleReseau::ecrireEntreesClient(paquet, entrees);
    sf::Socket::Status st = m_socketUdp.send(paquet, m_ipPairUdp, m_portPairUdp);
    return (st == sf::Socket::Done);
}

bool GestionnaireReseau::recevoirDernieresEntreesClient(ProtocoleReseau::PaquetEntreesClient& outEntrees) {
    if (!m_aNouvellesEntreesClient) {
        return false;
    }
    outEntrees = m_dernieresEntreesClient;
    m_aNouvellesEntreesClient = false;
    return true;
}

bool GestionnaireReseau::envoyerSnapshot(const ProtocoleReseau::SnapshotEtatJeu& snapshot) {
    if (m_role != RoleReseauJcj::Hote || !m_pairConnecte || m_ipPairUdp == sf::IpAddress::None || m_portPairUdp == 0) {
        return false;
    }

    sf::Packet paquet;
    ProtocoleReseau::ecrireSnapshot(paquet, snapshot);
    sf::Socket::Status st = m_socketUdp.send(paquet, m_ipPairUdp, m_portPairUdp);
    return (st == sf::Socket::Done);
}

bool GestionnaireReseau::recevoirDernierSnapshot(ProtocoleReseau::SnapshotEtatJeu& outSnapshot) {
    if (!m_aNouveauSnapshot) {
        return false;
    }
    outSnapshot = m_dernierSnapshot;
    m_aNouveauSnapshot = false;
    return true;
}

void GestionnaireReseau::traiterSocketsUdp() {
    if (m_role == RoleReseauJcj::Aucun) {
        return;
    }

    while (true) {
        sf::Packet paquet;
        sf::IpAddress expediteurIp = sf::IpAddress::None;
        unsigned short expediteurPort = 0;

        sf::Socket::Status st = m_socketUdp.receive(paquet, expediteurIp, expediteurPort);
        if (st != sf::Socket::Done) {
            break;
        }

        if (m_role == RoleReseauJcj::Hote && m_pairConnecte) {
            if (expediteurIp == m_ipPairUdp) {
                m_portPairUdp = expediteurPort;
                ProtocoleReseau::PaquetEntreesClient entrees;
                if (ProtocoleReseau::lireEntreesClient(paquet, entrees)) {
                    if (!m_aNouvellesEntreesClient || entrees.sequence >= m_dernieresEntreesClient.sequence) {
                        m_dernieresEntreesClient = entrees;
                        m_aNouvellesEntreesClient = true;
                    }
                }
            }
        }
        else if (m_role == RoleReseauJcj::Client && m_pairConnecte) {
            if (expediteurIp == m_ipPairUdp) {
                ProtocoleReseau::SnapshotEtatJeu snap;
                if (ProtocoleReseau::lireSnapshot(paquet, snap)) {
                    if (!m_aNouveauSnapshot || snap.tick >= m_dernierSnapshot.tick) {
                        m_dernierSnapshot = snap;
                        m_aNouveauSnapshot = true;
                    }
                }
            }
        }
    }
}

void GestionnaireReseau::mettreAJourReseau(float dt) {
    m_timerEnvoiUdp += dt;
    traiterSocketsTcp();
    traiterSocketsUdp();
}

bool GestionnaireReseau::recupererProchainEvenementTcp(EvenementTcpRecu& outEvenement) {
    if (m_fileEvenementsTcp.empty()) {
        return false;
    }
    outEvenement = m_fileEvenementsTcp.front();
    m_fileEvenementsTcp.erase(m_fileEvenementsTcp.begin());
    return true;
}