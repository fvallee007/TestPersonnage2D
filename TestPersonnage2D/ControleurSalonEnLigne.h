#pragma once
#include <SFML/Graphics.hpp>
#include <array>
#include <random>
#include <string>
#include "MenuSalonEnLigne.h"
#include "ApercuCombattant.h"
#include "GestionnaireReseau.h"
#include "GestionnaireMatch.h"
#include "GestionnaireConfig.h"
#include "GestionnaireAudio.h"
#include "InterfacePixel.h"
#include "ProtocoleReseau.h"

enum class ResultatSalonEnLigne {
    Aucun = 0,
    LancerMatchEnLigneAutoritaire,
    RetourEcranTitre
};

class ControleurSalonEnLigne {
public:
    ControleurSalonEnLigne();

    bool initialiser();
    void mettreAJour(float dt);

    const ApercuCombattant& getApercu() const { return m_apercuSalonEnLigne; }

    void ouvrir(
        ParametresGameplay& gameplay,
        GestionnaireMatch& match,
        std::mt19937& rng,
        GestionnaireAudio& audio
    );

    void fermerEtDeconnecter(
        GestionnaireReseau& reseau,
        ParametresGameplay& gameplay
    );

    ResultatSalonEnLigne traiterEvenement(
        const sf::Event& evenement,
        const sf::Vector2f& posSourisLogique,
        GestionnaireReseau& reseau,
        GestionnaireMatch& match,
        ParametresGameplay& gameplay,
        std::mt19937& rng,
        GestionnaireAudio& audio
    );

    void dessiner(
        sf::RenderWindow& fenetre,
        InterfacePixel& kitUi,
        GestionnaireReseau& reseau,
        const sf::RectangleShape& voileFond,
        float horlogeUiSec,
        const ParametresGameplay& gameplay
    );

    void resoudreDoublonCombattant(
        ProtocoleReseau::TypeCombattantReseau& cible,
        ProtocoleReseau::TypeCombattantReseau interdit,
        int direction = 1
    ) const;

    static std::string getLibelleCombattantReseau(ProtocoleReseau::TypeCombattantReseau type);
    static std::string getLibelleMinionCourt(TypeMinionAssignation type);

    // Accesseurs directs pour la synchronisation réseau et le HUD dans Jeu
    ProtocoleReseau::TypeCombattantReseau& getCombattantHote() { return m_combattantHoteReseau; }
    ProtocoleReseau::TypeCombattantReseau& getCombattantClient() { return m_combattantClientReseau; }
    ProtocoleReseau::TypeCombattantReseau getCombattantHote() const { return m_combattantHoteReseau; }
    ProtocoleReseau::TypeCombattantReseau getCombattantClient() const { return m_combattantClientReseau; }

    TypeMinionAssignation& getMinionHote() { return m_minionHoteReseau; }
    TypeMinionAssignation& getMinionClient() { return m_minionClientReseau; }
    TypeMinionAssignation getMinionHote() const { return m_minionHoteReseau; }
    TypeMinionAssignation getMinionClient() const { return m_minionClientReseau; }

    void setMessageNotification(const std::string& message) { m_messageNotificationSalon = message; }
    const std::string& getMessageNotification() const { return m_messageNotificationSalon; }

private:
    static const std::array<ProtocoleReseau::TypeCombattantReseau, 11> ROSTER_JCJ_COMPLET;

    MenuSalonEnLigne m_menuSalonEnLigne;
    ApercuCombattant m_apercuSalonEnLigne;

    std::string m_ipSaisieSalon;
    unsigned short m_portSaisiSalon;
    std::string m_messageNotificationSalon;

    ProtocoleReseau::TypeCombattantReseau m_combattantHoteReseau;
    ProtocoleReseau::TypeCombattantReseau m_combattantClientReseau;
    TypeMinionAssignation m_minionHoteReseau;
    TypeMinionAssignation m_minionClientReseau;
};