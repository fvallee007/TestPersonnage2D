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

    // Détecte une manette PS4 connectée au démarrage (en ignorant éventuellement un port déjà attribué) et charge les touches par défaut
    void initialiser(int portExclu = -1);

    // Restaure la configuration des boutons PS4 par défaut
    void reinitialiserBindingsParDefaut();

    // Gère le branchement / débranchement à chaud (hot-plug)
    void traiterConnexion(const sf::Event& evenement, int portExclu = -1);

    // Traduit un appui de bouton manette en action ponctuelle de jeu
    ActionManette traduireBoutonPresse(const sf::Event& evenement) const;

    // Gestion du remappage dynamique des boutons
    unsigned int getBoutonPourAction(ActionManette action) const;
    void assignerBoutonAction(ActionManette action, unsigned int bouton);
    void copierBindingsDepuis(const GestionnaireManette& autre);
    static std::string getNomBoutonPS4(unsigned int bouton);
    static std::string getNomAction(ActionManette action);

    // État continu de la manette (stick gauche, D-pad, L2/R2)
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
    unsigned int m_joystickId;
    std::unordered_map<ActionManette, unsigned int> m_bindings;
};