#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include "GestionnaireAudio.h"
#include "GestionnaireManette.h"
#include "GestionnaireConfig.h"
#include "GestionnaireTrophees.h"
#include "Minion.h"

enum class ResultatMenuPause {
    Rien = 0,
    ReprendreDuel,
    RecommencerDuel,
    RetourEcranTitre,
    QuitterJeu
};

class MenuPause {
public:
    MenuPause();

    // Initialise les éléments graphiques du menu Pause / Paramètres
    void initialiser(const sf::Font& police);

    // Ouvre le menu Pause en cours de match
    void ouvrir();

    // Ouvre le menu Paramètres depuis l'écran titre
    void ouvrirParametresTitre();

    // Ouvre directement la page des Trophées depuis l'écran titre
    void ouvrirTropheesTitre();

    void fermer();
    bool estOuvert() const;
    bool estModeParametresTitre() const;

    // Traite la navigation clavier, souris et manette PS4 dans le menu et ses sous-menus
    ResultatMenuPause traiterEvenement(
        const sf::Event& evenement,
        GestionnaireAudio& audio,
        GestionnaireManette& manette,
        const GestionnaireManette& manetteJ2,
        ParametresGameplay& gameplay
    );

    // Met à jour la navigation continue (stick analogique / D-Pad avec répétition douce)
    void mettreAJour(
        float dt,
        GestionnaireAudio& audio,
        const GestionnaireManette& manette,
        const GestionnaireManette& manetteJ2,
        ParametresGameplay& gameplay
    );

    // Dessine l'overlay sombre et la fenêtre du menu actif
    void dessiner(
        sf::RenderWindow& fenetre,
        const GestionnaireAudio& audio,
        const GestionnaireManette& manette,
        const GestionnaireManette& manetteJ2,
        const GestionnaireTrophees& trophees,
        const ParametresGameplay& gameplay
    ) const;

    static std::string getLibelleModeJeu(ModeJeu mode);
    static std::string getLibelleChoixBoss(ChoixBoss1v1 choix);

private:
    enum class PageMenu {
        Principal,
        GameplayHub,
        GameplayHeros,
        GameplayEnnemi,
        GameplayMinions,
        Trophees,
        ReglagesAudio,
        ReglagesManette
    };

    void changerPage(PageMenu nouvellePage);
    std::size_t getNombreOptionsPage() const;
    void deplacerSelection(int delta);
    void cyclerModeJeuDisponible(
        int direction,
        GestionnaireAudio& audio,
        const GestionnaireManette& manette,
        const GestionnaireManette& manetteJ2,
        ParametresGameplay& gameplay
    );
    void ajusterValeurHorizontale(
        int direction,
        GestionnaireAudio& audio,
        const GestionnaireManette& manette,
        const GestionnaireManette& manetteJ2,
        ParametresGameplay& gameplay
    );
    ResultatMenuPause validerSelection(
        GestionnaireAudio& audio,
        GestionnaireManette& manette,
        const GestionnaireManette& manetteJ2,
        ParametresGameplay& gameplay
    );
    void gererClicSouris(
        const sf::Vector2f& posSouris,
        GestionnaireAudio& audio,
        GestionnaireManette& manette,
        const GestionnaireManette& manetteJ2,
        ParametresGameplay& gameplay,
        ResultatMenuPause& outResultat
    );
    std::string construireBarreVisuelle(float ratio, int largeurSegments = 16) const;

private:
    bool m_ouvert;
    bool m_modeParametresTitre;
    bool m_accesDirectTropheesTitre;
    PageMenu m_pageActuelle;
    std::size_t m_indexSelection;

    // État de l'égaliseur audio dans le sous-menu Audio
    std::size_t m_indexSonEqualizer;

    // État d'attente d'un bouton PS4 dans le sous-menu Manette
    bool m_enAttenteRemappage;
    std::vector<ActionManette> m_actionsRemappables;

    // Anti-rebond pour la navigation au stick analogique / D-pad
    float m_cooldownNavigationManette;

    // Éléments graphiques SFML
    sf::Font m_police;
    sf::RectangleShape m_voileFond;
    sf::RectangleShape m_panneauPrincipal;
    sf::Text m_titreMenu;
    sf::Text m_sousTitreMenu;
    sf::Text m_aideNavigation;
    mutable std::vector<sf::FloatRect> m_zonesClicOptions;
};