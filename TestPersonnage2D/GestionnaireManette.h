#pragma once
#include <SFML/Window.hpp>
#include <unordered_map>
#include <string>

enum class SourceControle {
    ClavierEtManette = 0,
    ClavierUniquement,
    ManetteUniquement
};

enum class ActionManette {
    Aucune = 0,
    Sauter,
    Roulade,
    Attaque1,
    Attaque2,
    Attaque3,
    SubirDegatTest,
    MortTest,
    ChangerPersonnage,
    ReinitialiserCombat,
    Pause
};

class GestionnaireManette {
public:
    GestionnaireManette();

    void initialiser(int portExclu = -1);
    void reinitialiserBindingsParDefaut();
    void traiterConnexion(const sf::Event& evenement, int portExclu = -1);
    void setFenetreActive(bool active) { m_fenetreActive = active; }
    bool estFenetreActive() const { return m_fenetreActive; }

    ActionManette traduireBoutonPresse(const sf::Event& evenement) const;

    unsigned int getBoutonPourAction(ActionManette action) const;
    void assignerBoutonAction(ActionManette action, unsigned int bouton);
    void copierBindingsDepuis(const GestionnaireManette& autre);
    static std::string getNomBoutonPS4(unsigned int bouton);
    static std::string getNomAction(ActionManette action);

    bool estConnectee() const;
    int getJoystickId() const;
    bool estGaucheMaintenu() const;
    bool estDroiteMaintenu() const;
    bool estBasMaintenu() const;
    bool estHautMaintenu() const;
    bool estCourseMaintenue() const;
    bool estGardeMaintenue() const;

private:
    void rechercherManetteActive(int portExclu = -1);
    bool estPortValide(unsigned int joystickId) const;
    bool estGachetteL2Active() const;
    bool estGachetteR2Active() const;

private:
    bool m_connectee;
    bool m_fenetreActive;
    unsigned int m_joystickId;
    std::unordered_map<ActionManette, unsigned int> m_bindings;
};