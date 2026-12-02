#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include "Trophee.h"

struct EvenementTrophee {
    CategorieTrophee categorie;
    std::string titreTrophee;
    std::string nomNiveau;
    sf::Color couleurNiveau;
    int compteurActuel = 0;
    int palierAtteint = 0;
    int prochainPalier = 0;
    bool palierDebloque = false;
};

class GestionnaireTrophees {
public:
    GestionnaireTrophees();

    void initialiser(const sf::Font& police);

    // Enregistre l'élimination immédiate d'un minion (incrémente son espèce + le trophée global)
    std::vector<EvenementTrophee> enregistrerEliminationMinion(CategorieTrophee especeMinion, const sf::Vector2f& positionImpact);

    // Enregistre une réussite générale (ex: victoire de match Best of 3)
    EvenementTrophee enregistrerProgression(CategorieTrophee categorie, int delta = 1);

    // Met à jour et dessine les notifications flottantes de progression / déblocage de trophée
    void mettreAJour(float dt);
    void dessinerNotifications(sf::RenderWindow& fenetre) const;

    // Accès aux trophées et persistance config.cfg
    const std::vector<Trophee>& getTrophees() const { return m_trophees; }
    const Trophee* getTrophee(CategorieTrophee categorie) const;
    Trophee* getTropheeMutable(CategorieTrophee categorie);

    bool chargerDepuisCleValeur(const std::string& cle, int valeur);
    void ecrireDansFluxConfig(std::ostream& flux) const;

private:
    struct NotificationFlottante {
        sf::Text textePrincipal;
        sf::Text texteSecondaire;
        bool aTexteSecondaire = false;
        float tempsRestant = 0.0f;
        float dureeMax = 1.4f;
        float vitesseMontee = 38.0f;
    };

    void ajouterNotificationProgression(const sf::Vector2f& pos, const std::string& label, int compteur, int prochainPalier, sf::Color couleur);
    void ajouterNotificationDeblocage(const sf::Vector2f& pos, const EvenementTrophee& evt);

private:
    std::vector<Trophee> m_trophees;
    sf::Font m_police;
    bool m_policeChargee;
    std::vector<NotificationFlottante> m_notifications;
};