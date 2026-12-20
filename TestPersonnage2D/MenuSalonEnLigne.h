#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <cstddef>
#include "InterfacePixel.h"
#include "ProtocoleReseau.h"
#include "GestionnaireReseau.h"
#include "GestionnaireAudio.h"
#include "GestionnaireConfig.h"
#include "ApercuCombattant.h"
#include "EcransMatch.h"

enum class ActionMenuSalonEnLigne {
    Aucune = 0,
    DemarrerHote,
    ConnecterClient,
    CyclerCombattant,
    TirerMinionsDistincts,
    ModifierMaxMinionsEcran,
    ModifierMaxInvocationsManche,
    LancerMatchEnLigne,
    FermerEtRetourTitre
};

struct ContexteSalonEnLigne {
    const InterfacePixel* kitUi = nullptr;
    ApercuCombattant* apercu = nullptr;
    const GestionnaireReseau* reseau = nullptr;
    const sf::RectangleShape* voileFond = nullptr;
    float horlogeUiSec = 0.0f;

    std::string ipSaisie;
    unsigned short portSaisi = 0;
    std::string messageNotification;

    ProtocoleReseau::TypeCombattantReseau combattantHote = ProtocoleReseau::TypeCombattantReseau::HeroKnight;
    ProtocoleReseau::TypeCombattantReseau combattantClient = ProtocoleReseau::TypeCombattantReseau::FireWorm;
    TypeMinionAssignation minionHote = TypeMinionAssignation::Slime;
    TypeMinionAssignation minionClient = TypeMinionAssignation::Rat;

    int maxMinionsEcran = 1;
    int maxInvocationsManche = 1;
    int directionAction = 0;

    std::string libelleCombattantMoi;
    std::string libelleCombattantAutre;
    std::string libelleMinionMoi;
    std::string libelleMinionAutre;
};

class MenuSalonEnLigne {
public:
    MenuSalonEnLigne();

    void reinitialiserOuverture(const std::string& messageNotification);

    ActionMenuSalonEnLigne traiterEvenement(
        const sf::Event& evenement,
        const sf::Vector2f& posSourisLogique,
        bool estClient,
        std::string& ipSaisieInOut,
        int& outDirection
    );

    void dessiner(sf::RenderWindow& fenetre, const ContexteSalonEnLigne& ctx) const;

    bool estSaisieIpActive() const { return m_saisieIpActive; }
    void setSaisieIpActive(bool active) { m_saisieIpActive = active; }

private:
    ActionMenuSalonEnLigne validerOption(bool estClient, int& outDirection);

private:
    std::size_t m_indexSelection;
    int m_indexSurvol;
    bool m_clicMaintenu;
    bool m_saisieIpActive;
    sf::Vector2f m_posSouris;

    mutable std::vector<sf::FloatRect> m_zonesClic;
    mutable sf::FloatRect m_zoneChampIp;
    mutable ZonesClicStepper m_zonesStepperMaxEcran;
    mutable ZonesClicStepper m_zonesStepperMaxManche;
};