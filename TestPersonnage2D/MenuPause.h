#pragma once
#include <SFML/Graphics.hpp>
#include <array>
#include <vector>
#include <string>
#include "AppConstants.h"
#include "GestionnaireAudio.h"
#include "GestionnaireManette.h"
#include "GestionnaireConfig.h"
#include "GestionnaireTrophees.h"
#include "Minion.h"
#include "InterfacePixel.h"
#include "ApercuCombattant.h"
#include "DecorArene.h"


enum class ResultatMenuPause {
    Rien = 0,
    ReprendreDuel,
    RecommencerDuel,
    RetourEcranTitre,
    QuitterJeu,
    BasculerPleinEcran
};


class MenuPause {
public:
    MenuPause();

    void initialiser(const sf::Font& police, const InterfacePixel* kitUi = nullptr);
    void ouvrir();
    void ouvrirParametresTitre();
    void ouvrirTropheesTitre();
    void fermer();
    bool estOuvert() const;
    bool estModeParametresTitre() const;

    ResultatMenuPause traiterEvenement(
        const sf::Event& evenement,
        GestionnaireAudio& audio,
        GestionnaireManette& manette,
        const GestionnaireManette& manetteJ2,
        ParametresGameplay& gameplay,
        const sf::Vector2f& posSourisLogique = sf::Vector2f(-1.0f, -1.0f),
        bool pleinEcranActif = false
    );

    void mettreAJour(
        float dt,
        GestionnaireAudio& audio,
        const GestionnaireManette& manette,
        const GestionnaireManette& manetteJ2,
        ParametresGameplay& gameplay
    );

    void dessiner(
        sf::RenderWindow& fenetre,
        const GestionnaireAudio& audio,
        const GestionnaireManette& manette,
        const GestionnaireManette& manetteJ2,
        const GestionnaireTrophees& trophees,
        const ParametresGameplay& gameplay,
        bool pleinEcranActif = false
    ) const;


    static std::string getLibelleModeJeu(ModeJeu mode);
    static std::string getLibelleChoixBoss(ChoixBoss1v1 choix);
    static std::string getLibelleChoixHeros(TypeHeros heros);
    static std::string getLibelleChoixArene(ChoixArene arene);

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
    void appliquerGlissementSliderAudio(
        float sourisX,
        GestionnaireAudio& audio,
        bool jouerApercuSon
    );

    void dessinerApercuArene(
        sf::RenderWindow& fenetre,
        const sf::FloatRect& zoneCadre,
        ChoixArene choixArene,
        const std::string& etiquetteHaut
    ) const;
    std::string construireBarreVisuelle(float ratio, int largeurSegments = 16) const;


private:
    bool m_ouvert;
    bool m_modeParametresTitre;
    bool m_accesDirectTropheesTitre;
    PageMenu m_pageActuelle;
    std::size_t m_indexSelection;
    int m_indexSurvol;
    bool m_clicMaintenu;
    int m_indexSliderEnGlissement;
    sf::Vector2f m_posSouris;

    std::size_t m_indexSonEqualizer;
    bool m_enAttenteRemappage;
    std::vector<ActionManette> m_actionsRemappables;
    float m_cooldownNavigationManette;

    mutable float m_scrollTrophees;
    mutable float m_scrollTropheesMax;

    const InterfacePixel* m_kitUi;
    ApercuCombattant m_apercuCombattant;
    std::array<sf::RenderTexture, AppConstants::NB_ARENES> m_texturesApercuArenes;
    std::array<bool, AppConstants::NB_ARENES> m_apercuArenesCharges;
    sf::Font m_police;

    sf::RectangleShape m_voileFond;
    sf::RectangleShape m_panneauPrincipal;
    sf::Text m_titreMenu;
    sf::Text m_sousTitreMenu;
    sf::Text m_aideNavigation;
    mutable std::vector<sf::FloatRect> m_zonesClicOptions;
    mutable sf::FloatRect m_zoneSliderMusique;
    mutable sf::FloatRect m_zoneSliderSfx;
    mutable sf::FloatRect m_zoneSliderBalance;
    mutable ZonesClicStepper m_zonesStepperMaxEcran;
    mutable ZonesClicStepper m_zonesStepperMaxManche;
};