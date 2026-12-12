#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include "GestionnaireAudio.h"
#include "GestionnaireManette.h"
#include "GestionnaireConfig.h"
#include "InterfacePixel.h"
#include "ApercuCombattant.h"

enum class ActionMenuAccueil {
    Aucune = 0,
    LancerMatch,
    OuvrirSalonEnLigne,
    OuvrirTrophees,
    OuvrirParametres,
    DemanderQuitter,
    ConfigurationModifiee
};

class MenuAccueil {
public:
    MenuAccueil();

    void initialiser(const sf::Font& police, const InterfacePixel* kitUi = nullptr);

    void ouvrirAccueilPrincipal();
    void ouvrirPreparationSolo(ParametresGameplay& gameplay, GestionnaireAudio& audio);
    void ouvrirPreparation1v1(
        ParametresGameplay& gameplay,
        const GestionnaireManette& manette,
        const GestionnaireManette& manetteJ2,
        GestionnaireAudio& audio
    );

    bool estEnPreparation() const;
    bool estEnPreparationSolo() const;
    bool estEnPreparation1v1() const;

    void synchroniserDisponibilite1v1(
        ParametresGameplay& gameplay,
        const GestionnaireManette& manette,
        const GestionnaireManette& manetteJ2
    );

    ActionMenuAccueil traiterEvenement(
        const sf::Event& evenement,
        GestionnaireAudio& audio,
        const GestionnaireManette& manette,
        const GestionnaireManette& manetteJ2,
        ParametresGameplay& gameplay,
        const sf::Vector2f& posSourisLogique = sf::Vector2f(-1.0f, -1.0f)
    );

    ActionMenuAccueil mettreAJour(
        float dt,
        GestionnaireAudio& audio,
        const GestionnaireManette& manette,
        const GestionnaireManette& manetteJ2,
        ParametresGameplay& gameplay
    );

    void dessiner(
        sf::RenderWindow& fenetre,
        const GestionnaireManette& manette,
        const GestionnaireManette& manetteJ2,
        const ParametresGameplay& gameplay,
        float horlogeUiSec
    ) const;

private:
    enum class VueAccueil {
        TitrePrincipal,
        PreparationSolo,
        Preparation1v1
    };

    ActionMenuAccueil validerOptionMenuTitre(
        GestionnaireAudio& audio,
        const GestionnaireManette& manette,
        const GestionnaireManette& manetteJ2,
        ParametresGameplay& gameplay
    );

    bool ajusterOptionPreparation(
        int direction,
        GestionnaireAudio& audio,
        const GestionnaireManette& manette,
        const GestionnaireManette& manetteJ2,
        ParametresGameplay& gameplay
    );

    ActionMenuAccueil validerOptionPreparation(
        GestionnaireAudio& audio,
        const GestionnaireManette& manette,
        const GestionnaireManette& manetteJ2,
        ParametresGameplay& gameplay
    );

    void dessinerEcranTitre(
        sf::RenderWindow& fenetre,
        const GestionnaireManette& manette,
        const GestionnaireManette& manetteJ2,
        float horlogeUiSec
    ) const;

    void dessinerEcranPreparation(
        sf::RenderWindow& fenetre,
        const GestionnaireManette& manette,
        const GestionnaireManette& manetteJ2,
        const ParametresGameplay& gameplay
    ) const;

private:
    VueAccueil m_vueActuelle;

    std::size_t m_indexSelectionTitre;
    int m_indexSurvolTitre;
    bool m_clicMaintenuTitre;

    std::size_t m_indexSelectionPreparation;
    int m_indexSurvolPreparation;
    bool m_clicMaintenuPreparation;
    sf::Vector2f m_posSourisPreparation;

    float m_cooldownNavManette;

    const InterfacePixel* m_kitUi;
    ApercuCombattant m_apercuCombattant;
    sf::Font m_police;

    sf::RectangleShape m_voileFond;
    sf::RectangleShape m_panneauEcranTitre;
    sf::Text m_titrePrincipal;
    sf::Text m_sousTitrePrincipal;
    sf::Text m_inviteDemarrerTitre;

    mutable std::vector<sf::FloatRect> m_zonesClicTitre;
    mutable std::vector<sf::FloatRect> m_zonesClicPreparation;
    mutable ZonesClicStepper m_zonesStepperMaxEcran;
    mutable ZonesClicStepper m_zonesStepperMaxManche;
};