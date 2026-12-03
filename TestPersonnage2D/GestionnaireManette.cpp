#include "GestionnaireManette.h"
#include "AppConstants.h"
#include <cmath>

GestionnaireManette::GestionnaireManette()
    : m_connectee(false)
    , m_joystickId(0)
{
    reinitialiserBindingsParDefaut();
}

void GestionnaireManette::initialiser(int portExclu) {
    reinitialiserBindingsParDefaut();
    sf::Joystick::update();
    rechercherManetteActive(portExclu);
}

void GestionnaireManette::reinitialiserBindingsParDefaut() {
    m_bindings.clear();
    m_bindings[ActionManette::Sauter] = AppConstants::PS4_BOUTON_CROIX;
    m_bindings[ActionManette::Roulade] = AppConstants::PS4_BOUTON_ROND;
    m_bindings[ActionManette::Attaque1] = AppConstants::PS4_BOUTON_CARRE;
    m_bindings[ActionManette::Attaque2] = AppConstants::PS4_BOUTON_TRIANGLE;
    m_bindings[ActionManette::Attaque3] = AppConstants::PS4_BOUTON_R1;
    m_bindings[ActionManette::SubirDegatTest] = AppConstants::PS4_BOUTON_L1;
    m_bindings[ActionManette::ChangerPersonnage] = AppConstants::PS4_BOUTON_SHARE;
    m_bindings[ActionManette::Pause] = AppConstants::PS4_BOUTON_OPTIONS;
}

void GestionnaireManette::rechercherManetteActive(int portExclu) {
    m_connectee = false;
    for (unsigned int i = 0; i < sf::Joystick::Count; ++i) {
        if (portExclu >= 0 && static_cast<int>(i) == portExclu) {
            continue;
        }
        if (sf::Joystick::isConnected(i)) {
            m_joystickId = i;
            m_connectee = true;
            return;
        }
    }
}

bool GestionnaireManette::estPortValide(unsigned int joystickId) const {
    return m_connectee && joystickId == m_joystickId && sf::Joystick::isConnected(m_joystickId);
}

void GestionnaireManette::traiterConnexion(const sf::Event& evenement, int portExclu) {
    if (evenement.type == sf::Event::JoystickConnected) {
        unsigned int nouveauPort = evenement.joystickConnect.joystickId;
        if (!m_connectee && (portExclu < 0 || static_cast<int>(nouveauPort) != portExclu)) {
            m_joystickId = nouveauPort;
            m_connectee = true;
        }
    }
    else if (evenement.type == sf::Event::JoystickDisconnected) {
        if (m_connectee && evenement.joystickConnect.joystickId == m_joystickId) {
            rechercherManetteActive(portExclu);
        }
    }
}

ActionManette GestionnaireManette::traduireBoutonPresse(const sf::Event& evenement) const {
    if (evenement.type != sf::Event::JoystickButtonPressed || !estPortValide(evenement.joystickButton.joystickId)) {
        return ActionManette::Aucune;
    }

    unsigned int bouton = evenement.joystickButton.button;
    for (const auto& paire : m_bindings) {
        if (paire.second == bouton) {
            return paire.first;
        }
    }

    return ActionManette::Aucune;
}

unsigned int GestionnaireManette::getBoutonPourAction(ActionManette action) const {
    auto it = m_bindings.find(action);
    if (it != m_bindings.end()) {
        return it->second;
    }
    return 0;
}

void GestionnaireManette::assignerBoutonAction(ActionManette action, unsigned int bouton) {
    // Ne pas écraser le bouton dédié à l'ouverture de la Pause
    if (action == ActionManette::Pause || bouton == getBoutonPourAction(ActionManette::Pause)) {
        return;
    }

    unsigned int ancienBouton = getBoutonPourAction(action);

    // Si une autre action utilisait déjà ce bouton, on échange les deux assignations pour éviter les doublons
    for (auto& paire : m_bindings) {
        if (paire.first != action && paire.second == bouton) {
            paire.second = ancienBouton;
            break;
        }
    }

    m_bindings[action] = bouton;
}

void GestionnaireManette::copierBindingsDepuis(const GestionnaireManette& autre) {
    m_bindings = autre.m_bindings;
}

std::string GestionnaireManette::getNomBoutonPS4(unsigned int bouton) {
    switch (bouton) {
    case AppConstants::PS4_BOUTON_CARRE:    return "Carre";
    case AppConstants::PS4_BOUTON_CROIX:    return "Croix";
    case AppConstants::PS4_BOUTON_ROND:     return "Rond";
    case AppConstants::PS4_BOUTON_TRIANGLE: return "Triangle";
    case AppConstants::PS4_BOUTON_L1:       return "L1";
    case AppConstants::PS4_BOUTON_R1:       return "R1";
    case AppConstants::PS4_BOUTON_L2:       return "L2";
    case AppConstants::PS4_BOUTON_R2:       return "R2";
    case AppConstants::PS4_BOUTON_SHARE:    return "Share";
    case AppConstants::PS4_BOUTON_OPTIONS:  return "Options";
    case 10:                                return "L3 (Stick G)";
    case 11:                                return "R3 (Stick D)";
    case 12:                                return "Bouton PS";
    case 13:                                return "Pave Tactile";
    default:                                return "Bouton " + std::to_string(bouton);
    }
}

std::string GestionnaireManette::getNomAction(ActionManette action) {
    switch (action) {
    case ActionManette::Sauter:            return "Sauter";
    case ActionManette::Roulade:           return "Roulade (Esquive)";
    case ActionManette::Attaque1:          return "Attaque 1 (15 PV)";
    case ActionManette::Attaque2:          return "Attaque 2 (20 PV)";
    case ActionManette::Attaque3:          return "Attaque 3 (30 PV)";
    case ActionManette::SubirDegatTest:    return "Subir Degat / Minion";
    case ActionManette::ChangerPersonnage: return "Changer Personnage";
    case ActionManette::Pause:             return "Menu Pause";
    default:                               return "Action";
    }
}

bool GestionnaireManette::estConnectee() const {
    return m_connectee && sf::Joystick::isConnected(m_joystickId);
}

int GestionnaireManette::getJoystickId() const {
    return estConnectee() ? static_cast<int>(m_joystickId) : -1;
}

bool GestionnaireManette::estGaucheMaintenu() const {
    if (!estConnectee()) {
        return false;
    }

    float stickX = sf::Joystick::hasAxis(m_joystickId, sf::Joystick::X)
        ? sf::Joystick::getAxisPosition(m_joystickId, sf::Joystick::X)
        : 0.0f;
    float dpadX = sf::Joystick::hasAxis(m_joystickId, sf::Joystick::PovX)
        ? sf::Joystick::getAxisPosition(m_joystickId, sf::Joystick::PovX)
        : 0.0f;

    return (stickX < -AppConstants::MANETTE_DEADZONE_STICK) || (dpadX < -50.0f);
}

bool GestionnaireManette::estDroiteMaintenu() const {
    if (!estConnectee()) {
        return false;
    }

    float stickX = sf::Joystick::hasAxis(m_joystickId, sf::Joystick::X)
        ? sf::Joystick::getAxisPosition(m_joystickId, sf::Joystick::X)
        : 0.0f;
    float dpadX = sf::Joystick::hasAxis(m_joystickId, sf::Joystick::PovX)
        ? sf::Joystick::getAxisPosition(m_joystickId, sf::Joystick::PovX)
        : 0.0f;

    return (stickX > AppConstants::MANETTE_DEADZONE_STICK) || (dpadX > 50.0f);
}

bool GestionnaireManette::estBasMaintenu() const {
    if (!estConnectee()) {
        return false;
    }

    float stickY = sf::Joystick::hasAxis(m_joystickId, sf::Joystick::Y)
        ? sf::Joystick::getAxisPosition(m_joystickId, sf::Joystick::Y)
        : 0.0f;
    // Note : sous Windows SFML, PovY est négatif quand on appuie vers le bas sur la croix PS4
    float dpadY = sf::Joystick::hasAxis(m_joystickId, sf::Joystick::PovY)
        ? sf::Joystick::getAxisPosition(m_joystickId, sf::Joystick::PovY)
        : 0.0f;

    return (stickY > 55.0f) || (dpadY < -50.0f);
}

bool GestionnaireManette::estHautMaintenu() const {
    if (!estConnectee()) {
        return false;
    }

    float stickY = sf::Joystick::hasAxis(m_joystickId, sf::Joystick::Y)
        ? sf::Joystick::getAxisPosition(m_joystickId, sf::Joystick::Y)
        : 0.0f;
    float dpadY = sf::Joystick::hasAxis(m_joystickId, sf::Joystick::PovY)
        ? sf::Joystick::getAxisPosition(m_joystickId, sf::Joystick::PovY)
        : 0.0f;

    return (stickY < -55.0f) || (dpadY > 50.0f);
}

bool GestionnaireManette::estGachetteL2Active() const {
    if (!estConnectee()) {
        return false;
    }

    // Bouton numérique L2 (DirectInput Windows natif sur DualShock 4)
    if (sf::Joystick::isButtonPressed(m_joystickId, AppConstants::PS4_BOUTON_L2)) {
        return true;
    }

    // Compatibilité émulation XInput (ex. DS4Windows : L2 sur axe Z > seuil, 0.0f au repos)
    if (sf::Joystick::hasAxis(m_joystickId, sf::Joystick::Z)) {
        float axeZ = sf::Joystick::getAxisPosition(m_joystickId, sf::Joystick::Z);
        if (axeZ > AppConstants::MANETTE_SEUIL_GACHETTE) {
            return true;
        }
    }

    return false;
}

bool GestionnaireManette::estGachetteR2Active() const {
    if (!estConnectee()) {
        return false;
    }

    // Bouton numérique R2 (DirectInput Windows natif sur DualShock 4)
    if (sf::Joystick::isButtonPressed(m_joystickId, AppConstants::PS4_BOUTON_R2)) {
        return true;
    }

    // Compatibilité émulation XInput (ex. DS4Windows : R2 sur axe Z < -seuil, 0.0f au repos)
    if (sf::Joystick::hasAxis(m_joystickId, sf::Joystick::Z)) {
        float axeZ = sf::Joystick::getAxisPosition(m_joystickId, sf::Joystick::Z);
        if (axeZ < -AppConstants::MANETTE_SEUIL_GACHETTE) {
            return true;
        }
    }

    return false;
}

bool GestionnaireManette::estCourseMaintenue() const {
    return estGachetteR2Active();
}

bool GestionnaireManette::estGardeMaintenue() const {
    if (!estConnectee()) {
        return false;
    }
    return estGachetteL2Active() || sf::Joystick::isButtonPressed(m_joystickId, AppConstants::PS4_BOUTON_L1);
}