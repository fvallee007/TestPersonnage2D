#include "MenuAccueil.h"
#include "MenuPause.h"
#include "AppConstants.h"
#include <algorithm>
#include <array>

namespace {
    constexpr std::size_t NOMBRE_OPTIONS_ECRAN_TITRE = 6;
    constexpr std::size_t NOMBRE_OPTIONS_PREP_SOLO = 8;
    constexpr std::size_t NOMBRE_OPTIONS_PREP_1V1 = 9;
    constexpr int NOMBRE_CHOIX_ARENE = 8;
}

MenuAccueil::MenuAccueil()
    : m_vueActuelle(VueAccueil::TitrePrincipal)
    , m_indexSelectionTitre(0)
    , m_indexSurvolTitre(-1)
    , m_clicMaintenuTitre(false)
    , m_indexSelectionPreparation(0)
    , m_indexSurvolPreparation(-1)
    , m_clicMaintenuPreparation(false)
    , m_posSourisPreparation(-1.0f, -1.0f)
    , m_cooldownNavManette(0.0f)
    , m_kitUi(nullptr)
{
}

void MenuAccueil::initialiser(const sf::Font& police, const InterfacePixel* kitUi) {
    m_police = police;
    m_kitUi = kitUi;
    m_apercuCombattant.initialiser();

    m_voileFond.setSize(sf::Vector2f(
        static_cast<float>(AppConstants::LARGEUR_FENETRE),
        static_cast<float>(AppConstants::HAUTEUR_FENETRE)
    ));
    m_voileFond.setFillColor(sf::Color(10, 12, 22, 165));

    m_panneauEcranTitre.setSize(sf::Vector2f(780.0f, 530.0f));
    m_panneauEcranTitre.setPosition(
        (static_cast<float>(AppConstants::LARGEUR_FENETRE) - 780.0f) / 2.0f,
        88.0f
    );
    m_panneauEcranTitre.setFillColor(sf::Color(16, 18, 28, 238));
    m_panneauEcranTitre.setOutlineThickness(2.0f);
    m_panneauEcranTitre.setOutlineColor(sf::Color(225, 185, 85));

    m_titrePrincipal.setFont(m_police);
    m_titrePrincipal.setCharacterSize(34);
    m_titrePrincipal.setStyle(sf::Text::Bold);
    m_titrePrincipal.setFillColor(sf::Color(255, 232, 130));
    m_titrePrincipal.setString("HERO KNIGHT  -  DEFI DE L'ARENE");

    sf::FloatRect bTitre = m_titrePrincipal.getLocalBounds();
    m_titrePrincipal.setPosition(
        (static_cast<float>(AppConstants::LARGEUR_FENETRE) - bTitre.width) / 2.0f,
        112.0f
    );

    m_sousTitrePrincipal.setFont(m_police);
    m_sousTitrePrincipal.setCharacterSize(16);
    m_sousTitrePrincipal.setFillColor(sf::Color(200, 210, 230));

    m_inviteDemarrerTitre.setFont(m_police);
    m_inviteDemarrerTitre.setCharacterSize(14);
    m_inviteDemarrerTitre.setFillColor(sf::Color(165, 175, 195));
}


void MenuAccueil::ouvrirAccueilPrincipal() {
    m_vueActuelle = VueAccueil::TitrePrincipal;
    m_indexSurvolTitre = -1;
    m_clicMaintenuTitre = false;
    m_indexSurvolPreparation = -1;
    m_clicMaintenuPreparation = false;
}

bool MenuAccueil::estEnPreparation() const {
    return m_vueActuelle == VueAccueil::PreparationSolo || m_vueActuelle == VueAccueil::Preparation1v1;
}

bool MenuAccueil::estEnPreparationSolo() const {
    return m_vueActuelle == VueAccueil::PreparationSolo;
}

bool MenuAccueil::estEnPreparation1v1() const {
    return m_vueActuelle == VueAccueil::Preparation1v1;
}

void MenuAccueil::synchroniserDisponibilite1v1(
    ParametresGameplay& gameplay,
    const GestionnaireManette& manette,
    const GestionnaireManette& manetteJ2)
{
    if (!manette.estConnectee()) {
        if (m_vueActuelle == VueAccueil::Preparation1v1) {
            m_vueActuelle = VueAccueil::TitrePrincipal;
        }
    }
    else if (gameplay.modeJeu == ModeJeu::UnContreUnDeuxManettes && !manetteJ2.estConnectee()) {
        gameplay.modeJeu = ModeJeu::UnContreUnClavierManette;
    }
}

void MenuAccueil::ouvrirPreparationSolo(ParametresGameplay& gameplay, GestionnaireAudio& audio) {
    gameplay.modeJeu = ModeJeu::Solo;
    m_indexSelectionPreparation = 0;
    m_indexSurvolPreparation = -1;
    m_clicMaintenuPreparation = false;
    m_cooldownNavManette = 0.18f;
    m_vueActuelle = VueAccueil::PreparationSolo;
    audio.jouerSon(IdSon::ParadeBouclier);
}

void MenuAccueil::ouvrirPreparation1v1(
    ParametresGameplay& gameplay,
    const GestionnaireManette& manette,
    const GestionnaireManette& manetteJ2,
    GestionnaireAudio& audio)
{
    if (!manette.estConnectee()) {
        return;
    }

    if (gameplay.modeJeu == ModeJeu::Solo || gameplay.modeJeu == ModeJeu::EnLigneJcJ) {
        gameplay.modeJeu = manetteJ2.estConnectee()
            ? ModeJeu::UnContreUnDeuxManettes
            : ModeJeu::UnContreUnClavierManette;
    }
    else if (gameplay.modeJeu == ModeJeu::UnContreUnDeuxManettes && !manetteJ2.estConnectee()) {
        gameplay.modeJeu = ModeJeu::UnContreUnClavierManette;
    }

    m_indexSelectionPreparation = 0;
    m_indexSurvolPreparation = -1;
    m_clicMaintenuPreparation = false;
    m_cooldownNavManette = 0.18f;
    m_vueActuelle = VueAccueil::Preparation1v1;
    audio.jouerSon(IdSon::ParadeBouclier);
}

bool MenuAccueil::ajusterOptionPreparation(
    int direction,
    GestionnaireAudio& audio,
    const GestionnaireManette& manette,
    const GestionnaireManette& manetteJ2,
    ParametresGameplay& gameplay)
{
    if (m_vueActuelle == VueAccueil::PreparationSolo) {
        if (m_indexSelectionPreparation == 0) {
            int val = (static_cast<int>(gameplay.choixHeros) + direction) % AppConstants::NB_HEROS_JOUABLES;
            if (val < 0) val += AppConstants::NB_HEROS_JOUABLES;
            gameplay.choixHeros = static_cast<TypeHeros>(val);
        }
        else if (m_indexSelectionPreparation == 1) {
            int val = (static_cast<int>(gameplay.choixArene) + direction) % AppConstants::NB_CHOIX_ARENE;
            if (val < 0) val += AppConstants::NB_CHOIX_ARENE;
            gameplay.choixArene = static_cast<ChoixArene>(val);
        }
        else if (m_indexSelectionPreparation == 2) {
            gameplay.iaEnnemiActive = !gameplay.iaEnnemiActive;
        }
        else if (m_indexSelectionPreparation == 3) {
            gameplay.modeMinion = (gameplay.modeMinion == ModeAttributionMinion::Fixe)
                ? ModeAttributionMinion::Aleatoire
                : ModeAttributionMinion::Fixe;
        }
        else if (m_indexSelectionPreparation == 4) {
            gameplay.maxMinionsEcran = std::clamp(
                gameplay.maxMinionsEcran + direction,
                AppConstants::MIN_MINIONS_SIMULTANES,
                AppConstants::MAX_MINIONS_SIMULTANES_CONFIG
            );
        }
        else if (m_indexSelectionPreparation == 5) {
            gameplay.maxInvocationsManche = std::clamp(
                gameplay.maxInvocationsManche + direction,
                AppConstants::MIN_INVOCATIONS_MANCHE,
                AppConstants::MAX_INVOCATIONS_MANCHE
            );
        }
        else {
            return false;
        }
    }
    else if (m_vueActuelle == VueAccueil::Preparation1v1) {
        if (m_indexSelectionPreparation == 0) {
            int val = (static_cast<int>(gameplay.choixHeros) + direction) % AppConstants::NB_HEROS_JOUABLES;
            if (val < 0) val += AppConstants::NB_HEROS_JOUABLES;
            gameplay.choixHeros = static_cast<TypeHeros>(val);
        }
        else if (m_indexSelectionPreparation == 1) {
            if (manette.estConnectee() && manetteJ2.estConnectee()) {
                gameplay.modeJeu = (gameplay.modeJeu == ModeJeu::UnContreUnClavierManette)
                    ? ModeJeu::UnContreUnDeuxManettes
                    : ModeJeu::UnContreUnClavierManette;
            }
            else if (manette.estConnectee()) {
                gameplay.modeJeu = ModeJeu::UnContreUnClavierManette;
            }
        }
        else if (m_indexSelectionPreparation == 2) {
            int val = (static_cast<int>(gameplay.choixBoss1v1) + direction) % AppConstants::NB_CHOIX_BOSS_1V1;
            if (val < 0) val += AppConstants::NB_CHOIX_BOSS_1V1;
            gameplay.choixBoss1v1 = static_cast<ChoixBoss1v1>(val);
        }
        else if (m_indexSelectionPreparation == 3) {
            int val = (static_cast<int>(gameplay.choixArene) + direction) % AppConstants::NB_CHOIX_ARENE;
            if (val < 0) val += AppConstants::NB_CHOIX_ARENE;
            gameplay.choixArene = static_cast<ChoixArene>(val);
        }
        else if (m_indexSelectionPreparation == 4) {
            gameplay.modeMinion = (gameplay.modeMinion == ModeAttributionMinion::Fixe)
                ? ModeAttributionMinion::Aleatoire
                : ModeAttributionMinion::Fixe;
        }
        else if (m_indexSelectionPreparation == 5) {
            gameplay.maxMinionsEcran = std::clamp(
                gameplay.maxMinionsEcran + direction,
                AppConstants::MIN_MINIONS_SIMULTANES,
                AppConstants::MAX_MINIONS_SIMULTANES_CONFIG
            );
        }
        else if (m_indexSelectionPreparation == 6) {
            gameplay.maxInvocationsManche = std::clamp(
                gameplay.maxInvocationsManche + direction,
                AppConstants::MIN_INVOCATIONS_MANCHE,
                AppConstants::MAX_INVOCATIONS_MANCHE
            );
        }
        else {
            return false;
        }
    }
    else {
        return false;
    }

    audio.jouerSon(IdSon::ParadeBouclier);
    return true;
}


ActionMenuAccueil MenuAccueil::validerOptionPreparation(
    GestionnaireAudio& audio,
    const GestionnaireManette& manette,
    const GestionnaireManette& manetteJ2,
    ParametresGameplay& gameplay)
{
    m_clicMaintenuPreparation = false;
    if (m_vueActuelle == VueAccueil::PreparationSolo) {
        if (m_indexSelectionPreparation <= 5) {
            if (ajusterOptionPreparation(1, audio, manette, manetteJ2, gameplay)) {
                return ActionMenuAccueil::ConfigurationModifiee;
            }
        }
        else if (m_indexSelectionPreparation == 6) {
            return ActionMenuAccueil::LancerMatch;
        }
        else {
            ouvrirAccueilPrincipal();
        }
    }
    else if (m_vueActuelle == VueAccueil::Preparation1v1) {
        if (m_indexSelectionPreparation <= 6) {
            if (ajusterOptionPreparation(1, audio, manette, manetteJ2, gameplay)) {
                return ActionMenuAccueil::ConfigurationModifiee;
            }
        }
        else if (m_indexSelectionPreparation == 7) {
            return ActionMenuAccueil::LancerMatch;
        }
        else {
            ouvrirAccueilPrincipal();
        }
    }
    return ActionMenuAccueil::Aucune;
}

ActionMenuAccueil MenuAccueil::validerOptionMenuTitre(
    GestionnaireAudio& audio,
    const GestionnaireManette& manette,
    const GestionnaireManette& manetteJ2,
    ParametresGameplay& gameplay)
{
    m_clicMaintenuTitre = false;
    if (m_indexSelectionTitre == 0) {
        ouvrirPreparationSolo(gameplay, audio);
        return ActionMenuAccueil::ConfigurationModifiee;
    }
    if (m_indexSelectionTitre == 1) {
        if (manette.estConnectee()) {
            ouvrirPreparation1v1(gameplay, manette, manetteJ2, audio);
            return ActionMenuAccueil::ConfigurationModifiee;
        }
        return ActionMenuAccueil::Aucune;
    }
    if (m_indexSelectionTitre == 2) {
        return ActionMenuAccueil::OuvrirSalonEnLigne;
    }
    if (m_indexSelectionTitre == 3) {
        return ActionMenuAccueil::OuvrirTrophees;
    }
    if (m_indexSelectionTitre == 4) {
        return ActionMenuAccueil::OuvrirParametres;
    }
    return ActionMenuAccueil::DemanderQuitter;
}

ActionMenuAccueil MenuAccueil::traiterEvenement(
    const sf::Event& evenement,
    GestionnaireAudio& audio,
    const GestionnaireManette& manette,
    const GestionnaireManette& manetteJ2,
    ParametresGameplay& gameplay,
    const sf::Vector2f& posSourisLogique)
{
    if (estEnPreparation()) {
        bool estSolo = (m_vueActuelle == VueAccueil::PreparationSolo);
        std::size_t nbOpts = estSolo ? NOMBRE_OPTIONS_PREP_SOLO : NOMBRE_OPTIONS_PREP_1V1;
        std::size_t idxMaxEcran = estSolo ? 4 : 5;
        std::size_t idxMaxManche = estSolo ? 5 : 6;
        std::size_t idxValider = estSolo ? 6 : 7;

        if (evenement.type == sf::Event::KeyPressed) {
            if (evenement.key.code == sf::Keyboard::Up || evenement.key.code == sf::Keyboard::W) {
                m_indexSelectionPreparation = (m_indexSelectionPreparation == 0) ? (nbOpts - 1) : (m_indexSelectionPreparation - 1);
                m_indexSurvolPreparation = -1;
            }
            else if (evenement.key.code == sf::Keyboard::Down || evenement.key.code == sf::Keyboard::S) {
                m_indexSelectionPreparation = (m_indexSelectionPreparation + 1) % nbOpts;
                m_indexSurvolPreparation = -1;
            }
            else if (evenement.key.code == sf::Keyboard::Left || evenement.key.code == sf::Keyboard::A) {
                if (ajusterOptionPreparation(-1, audio, manette, manetteJ2, gameplay)) {
                    return ActionMenuAccueil::ConfigurationModifiee;
                }
            }
            else if (evenement.key.code == sf::Keyboard::Right || evenement.key.code == sf::Keyboard::D) {
                if (ajusterOptionPreparation(1, audio, manette, manetteJ2, gameplay)) {
                    return ActionMenuAccueil::ConfigurationModifiee;
                }
            }
            else if (evenement.key.code == sf::Keyboard::Enter || evenement.key.code == sf::Keyboard::Space) {
                return validerOptionPreparation(audio, manette, manetteJ2, gameplay);
            }
            else if (evenement.key.code == sf::Keyboard::Escape) {
                ouvrirAccueilPrincipal();
            }
        }
        else if (evenement.type == sf::Event::JoystickButtonPressed) {
            unsigned int bouton = evenement.joystickButton.button;
            if (bouton == AppConstants::PS4_BOUTON_CROIX) {
                return validerOptionPreparation(audio, manette, manetteJ2, gameplay);
            }
            else if (bouton == AppConstants::PS4_BOUTON_ROND) {
                ouvrirAccueilPrincipal();
            }
        }
        else if (evenement.type == sf::Event::MouseMoved) {
            m_posSourisPreparation = (posSourisLogique.x >= 0.0f || posSourisLogique.y >= 0.0f)
                ? posSourisLogique
                : sf::Vector2f(static_cast<float>(evenement.mouseMove.x), static_cast<float>(evenement.mouseMove.y));
            m_indexSurvolPreparation = -1;
            for (std::size_t i = 0; i < m_zonesClicPreparation.size(); ++i) {
                if (m_zonesClicPreparation[i].contains(m_posSourisPreparation)) {
                    m_indexSurvolPreparation = static_cast<int>(i);
                    m_indexSelectionPreparation = i;
                    break;
                }
            }
        }
        else if (evenement.type == sf::Event::MouseButtonPressed && evenement.mouseButton.button == sf::Mouse::Left) {
            sf::Vector2f posSouris = (posSourisLogique.x >= 0.0f || posSourisLogique.y >= 0.0f)
                ? posSourisLogique
                : sf::Vector2f(static_cast<float>(evenement.mouseButton.x), static_cast<float>(evenement.mouseButton.y));
            m_posSourisPreparation = posSouris;

            for (std::size_t i = 0; i < m_zonesClicPreparation.size(); ++i) {
                if (m_zonesClicPreparation[i].contains(posSouris)) {
                    m_indexSelectionPreparation = i;
                    m_indexSurvolPreparation = static_cast<int>(i);
                    m_clicMaintenuPreparation = true;

                    if (i == idxMaxEcran) {
                        int dir = m_zonesStepperMaxEcran.zoneMoins.contains(posSouris)
                            ? -1
                            : (m_zonesStepperMaxEcran.zonePlus.contains(posSouris)
                                ? 1
                                : (posSouris.x < (m_zonesClicPreparation[i].left + m_zonesClicPreparation[i].width * 0.65f) ? -1 : 1));
                        if (ajusterOptionPreparation(dir, audio, manette, manetteJ2, gameplay)) {
                            return ActionMenuAccueil::ConfigurationModifiee;
                        }
                    }
                    else if (i == idxMaxManche) {
                        int dir = m_zonesStepperMaxManche.zoneMoins.contains(posSouris)
                            ? -1
                            : (m_zonesStepperMaxManche.zonePlus.contains(posSouris)
                                ? 1
                                : (posSouris.x < (m_zonesClicPreparation[i].left + m_zonesClicPreparation[i].width * 0.65f) ? -1 : 1));
                        if (ajusterOptionPreparation(dir, audio, manette, manetteJ2, gameplay)) {
                            return ActionMenuAccueil::ConfigurationModifiee;
                        }
                    }
                    else if (i < idxValider) {
                        float milieuX = m_zonesClicPreparation[i].left + m_zonesClicPreparation[i].width * 0.65f;
                        if (ajusterOptionPreparation(posSouris.x < milieuX ? -1 : 1, audio, manette, manetteJ2, gameplay)) {
                            return ActionMenuAccueil::ConfigurationModifiee;
                        }
                    }
                    break;
                }
            }
        }
        else if (evenement.type == sf::Event::MouseButtonReleased && evenement.mouseButton.button == sf::Mouse::Left) {
            bool etaitMaintenu = m_clicMaintenuPreparation;
            m_clicMaintenuPreparation = false;
            if (etaitMaintenu) {
                sf::Vector2f posSouris = (posSourisLogique.x >= 0.0f || posSourisLogique.y >= 0.0f)
                    ? posSourisLogique
                    : sf::Vector2f(static_cast<float>(evenement.mouseButton.x), static_cast<float>(evenement.mouseButton.y));
                if (m_indexSelectionPreparation >= idxValider &&
                    m_indexSelectionPreparation < m_zonesClicPreparation.size() &&
                    m_zonesClicPreparation[m_indexSelectionPreparation].contains(posSouris)) {
                    return validerOptionPreparation(audio, manette, manetteJ2, gameplay);
                }
            }
        }

        return ActionMenuAccueil::Aucune;
    }

    if (evenement.type == sf::Event::KeyPressed) {
        if (evenement.key.code == sf::Keyboard::Up || evenement.key.code == sf::Keyboard::W) {
            m_indexSelectionTitre = (m_indexSelectionTitre == 0)
                ? (NOMBRE_OPTIONS_ECRAN_TITRE - 1)
                : (m_indexSelectionTitre - 1);
            m_indexSurvolTitre = -1;
        }
        else if (evenement.key.code == sf::Keyboard::Down || evenement.key.code == sf::Keyboard::S) {
            m_indexSelectionTitre = (m_indexSelectionTitre + 1) % NOMBRE_OPTIONS_ECRAN_TITRE;
            m_indexSurvolTitre = -1;
        }
        else if (evenement.key.code == sf::Keyboard::Enter || evenement.key.code == sf::Keyboard::Space) {
            return validerOptionMenuTitre(audio, manette, manetteJ2, gameplay);
        }
        else if (evenement.key.code == sf::Keyboard::Escape) {
            return ActionMenuAccueil::DemanderQuitter;
        }
    }
    else if (evenement.type == sf::Event::JoystickButtonPressed) {
        unsigned int bouton = evenement.joystickButton.button;
        if (bouton == AppConstants::PS4_BOUTON_CROIX) {
            return validerOptionMenuTitre(audio, manette, manetteJ2, gameplay);
        }
        else if (bouton == AppConstants::PS4_BOUTON_ROND) {
            return ActionMenuAccueil::DemanderQuitter;
        }
    }
    else if (evenement.type == sf::Event::MouseMoved) {
        sf::Vector2f posSouris = (posSourisLogique.x >= 0.0f || posSourisLogique.y >= 0.0f)
            ? posSourisLogique
            : sf::Vector2f(static_cast<float>(evenement.mouseMove.x), static_cast<float>(evenement.mouseMove.y));
        m_indexSurvolTitre = -1;
        for (std::size_t i = 0; i < m_zonesClicTitre.size(); ++i) {
            if (m_zonesClicTitre[i].contains(posSouris)) {
                m_indexSurvolTitre = static_cast<int>(i);
                m_indexSelectionTitre = i;
                break;
            }
        }
    }
    else if (evenement.type == sf::Event::MouseButtonPressed && evenement.mouseButton.button == sf::Mouse::Left) {
        sf::Vector2f posSouris = (posSourisLogique.x >= 0.0f || posSourisLogique.y >= 0.0f)
            ? posSourisLogique
            : sf::Vector2f(static_cast<float>(evenement.mouseButton.x), static_cast<float>(evenement.mouseButton.y));
        for (std::size_t i = 0; i < m_zonesClicTitre.size(); ++i) {
            if (m_zonesClicTitre[i].contains(posSouris)) {
                m_indexSelectionTitre = i;
                m_indexSurvolTitre = static_cast<int>(i);
                m_clicMaintenuTitre = true;
                break;
            }
        }
    }
    else if (evenement.type == sf::Event::MouseButtonReleased && evenement.mouseButton.button == sf::Mouse::Left) {
        bool etaitMaintenu = m_clicMaintenuTitre;
        m_clicMaintenuTitre = false;
        if (etaitMaintenu) {
            sf::Vector2f posSouris = (posSourisLogique.x >= 0.0f || posSourisLogique.y >= 0.0f)
                ? posSourisLogique
                : sf::Vector2f(static_cast<float>(evenement.mouseButton.x), static_cast<float>(evenement.mouseButton.y));
            for (std::size_t i = 0; i < m_zonesClicTitre.size(); ++i) {
                if (m_zonesClicTitre[i].contains(posSouris) && i == m_indexSelectionTitre) {
                    return validerOptionMenuTitre(audio, manette, manetteJ2, gameplay);
                }
            }
        }
    }

    return ActionMenuAccueil::Aucune;
}

ActionMenuAccueil MenuAccueil::mettreAJour(
    float dt,
    GestionnaireAudio& audio,
    const GestionnaireManette& manette,
    const GestionnaireManette& manetteJ2,
    ParametresGameplay& gameplay)
{
    if (estEnPreparation()) {
        m_apercuCombattant.mettreAJour(dt);
    }

    if (m_cooldownNavManette > 0.0f) {
        m_cooldownNavManette = std::max(0.0f, m_cooldownNavManette - dt);
        return ActionMenuAccueil::Aucune;
    }

    if (!manette.estConnectee()) {
        return ActionMenuAccueil::Aucune;
    }

    if (estEnPreparation()) {
        std::size_t nbOpts = (m_vueActuelle == VueAccueil::PreparationSolo)
            ? NOMBRE_OPTIONS_PREP_SOLO
            : NOMBRE_OPTIONS_PREP_1V1;

        if (manette.estHautMaintenu()) {
            m_indexSelectionPreparation = (m_indexSelectionPreparation == 0) ? (nbOpts - 1) : (m_indexSelectionPreparation - 1);
            m_indexSurvolPreparation = -1;
            m_cooldownNavManette = 0.17f;
        }
        else if (manette.estBasMaintenu()) {
            m_indexSelectionPreparation = (m_indexSelectionPreparation + 1) % nbOpts;
            m_indexSurvolPreparation = -1;
            m_cooldownNavManette = 0.17f;
        }
        else if (manette.estGaucheMaintenu()) {
            m_cooldownNavManette = 0.16f;
            if (ajusterOptionPreparation(-1, audio, manette, manetteJ2, gameplay)) {
                return ActionMenuAccueil::ConfigurationModifiee;
            }
        }
        else if (manette.estDroiteMaintenu()) {
            m_cooldownNavManette = 0.16f;
            if (ajusterOptionPreparation(1, audio, manette, manetteJ2, gameplay)) {
                return ActionMenuAccueil::ConfigurationModifiee;
            }
        }
    }
    else {
        if (manette.estHautMaintenu()) {
            m_indexSelectionTitre = (m_indexSelectionTitre == 0)
                ? (NOMBRE_OPTIONS_ECRAN_TITRE - 1)
                : (m_indexSelectionTitre - 1);
            m_indexSurvolTitre = -1;
            m_cooldownNavManette = 0.18f;
        }
        else if (manette.estBasMaintenu()) {
            m_indexSelectionTitre = (m_indexSelectionTitre + 1) % NOMBRE_OPTIONS_ECRAN_TITRE;
            m_indexSurvolTitre = -1;
            m_cooldownNavManette = 0.18f;
        }
    }

    return ActionMenuAccueil::Aucune;
}


void MenuAccueil::dessiner(
    sf::RenderWindow& fenetre,
    const GestionnaireManette& manette,
    const GestionnaireManette& manetteJ2,
    const ParametresGameplay& gameplay,
    float horlogeUiSec) const
{
    if (estEnPreparation()) {
        dessinerEcranPreparation(fenetre, manette, manetteJ2, gameplay);
    }
    else {
        dessinerEcranTitre(fenetre, manette, manetteJ2, horlogeUiSec);
    }
}

void MenuAccueil::dessinerEcranTitre(
    sf::RenderWindow& fenetre,
    const GestionnaireManette& manette,
    const GestionnaireManette& manetteJ2,
    float horlogeUiSec) const
{
    fenetre.draw(m_voileFond);

    const float centreX = static_cast<float>(AppConstants::LARGEUR_FENETRE) * 0.5f;
    const sf::FloatRect zonePanneau(centreX - 410.0f, 66.0f, 820.0f, 584.0f);
    bool manetteActive = manette.estConnectee();
    bool manetteJ2Active = manetteJ2.estConnectee();
    bool unContreUnDisponible = manetteActive;

    if (m_kitUi != nullptr && m_kitUi->estInitialisee()) {
        m_kitUi->dessinerPanneauPierre(fenetre, zonePanneau, 3.0f, true);
        m_kitUi->dessinerOrnementsCoins(fenetre, zonePanneau, 3.0f, 8.0f);

        m_kitUi->dessinerCadreTitrePierre(fenetre, centreX, 34.0f, 720.0f, 78.0f);
        m_kitUi->getPoliceTitre().dessinerTexteCentre(
            fenetre,
            "HERO KNIGHT  -  DÉFI DE L'ARÈNE",
            centreX,
            60.0f,
            2.0f,
            sf::Color(255, 232, 130)
        );

        m_kitUi->dessinerSeparateur(fenetre, centreX, 134.0f, 640.0f, 2.5f);

        std::string texteStatutManettes = "BEST OF 3   |   Manette 1 : " +
            std::string(manetteActive ? "OK" : "Absente") +
            "   |   Manette 2 : " +
            std::string(manetteJ2Active ? "OK" : "Absente");

        m_kitUi->getPoliceReguliere().dessinerTexteCentre(
            fenetre,
            texteStatutManettes,
            centreX,
            156.0f,
            2.0f,
            sf::Color(205, 220, 240)
        );

        m_kitUi->dessinerSeparateur(fenetre, centreX, 186.0f, 640.0f, 2.5f);

        const std::array<std::string, NOMBRE_OPTIONS_ECRAN_TITRE> optionsTitre = {
            "JEU SOLO",
            unContreUnDisponible ? "JEU 1C1 LOCAL" : "JEU 1C1 LOCAL [Manette requise]",
            "JEU EN LIGNE (JCJ)",
            "TROPHÉES & RÉUSSITES",
            "PARAMÈTRES",
            "QUITTER LE JEU"
        };

        m_zonesClicTitre.clear();
        const float largBtn = 540.0f;
        const float hautBtn = 48.0f;
        const float posXBtn = centreX - largBtn * 0.5f;
        float posYBtn = 212.0f;

        for (std::size_t i = 0; i < optionsTitre.size(); ++i) {
            bool estSel = (i == m_indexSelectionTitre);
            bool estSurvol = (static_cast<int>(i) == m_indexSurvolTitre);
            bool estVerrouille = (i == 1 && !unContreUnDisponible);

            sf::FloatRect zoneBtn(posXBtn, posYBtn, largBtn, hautBtn);
            EtatBoutonPierre etatBtn = EtatBoutonPierre::Normal;

            if (estVerrouille) etatBtn = EtatBoutonPierre::Disabled;
            else if (estSel && m_clicMaintenuTitre && estSurvol) etatBtn = EtatBoutonPierre::Pressed;
            else if (estSurvol && !estSel) etatBtn = EtatBoutonPierre::Hover;
            else if (estSel) etatBtn = EtatBoutonPierre::Focused;

            std::string libelleBtn = estSel ? ("> " + optionsTitre[i] + " <") : optionsTitre[i];
            m_kitUi->dessinerBoutonLarge(fenetre, zoneBtn, libelleBtn, etatBtn, 3.0f, 1.45f);

            m_zonesClicTitre.push_back(zoneBtn);
            posYBtn += 56.0f;
        }

        const sf::FloatRect zonePied(centreX - 350.0f, 562.0f, 700.0f, 44.0f);
        m_kitUi->dessinerPanneauEncastre(fenetre, zonePied, 2.0f);

        std::string texteAide = manetteActive
            ? "Haut/Bas : Choisir   |   Croix / Entrée : Valider   |   Rond / Échap : Quitter"
            : "Haut/Bas : Choisir   |   Entrée / Espace : Valider   |   Échap : Quitter";

        m_kitUi->getPolicePetite().dessinerTexteCentre(
            fenetre,
            texteAide,
            centreX,
            577.0f,
            2.0f,
            sf::Color(180, 195, 220)
        );

        m_kitUi->dessinerInviteClignotanteTitre(
            fenetre,
            centreX,
            628.0f,
            horlogeUiSec,
            manetteActive,
            2.0f
        );
        return;
    }

    fenetre.draw(m_panneauEcranTitre);
    fenetre.draw(m_titrePrincipal);

    sf::Text sousTitre = m_sousTitrePrincipal;
    sousTitre.setString("BEST OF 3  -  Manette 1 : " + std::string(manetteActive ? "OK" : "Absente") +
        "  |  Manette 2 : " + std::string(manetteJ2Active ? "OK" : "Absente"));
    sf::FloatRect bSous = sousTitre.getLocalBounds();
    sousTitre.setPosition((static_cast<float>(AppConstants::LARGEUR_FENETRE) - bSous.width) / 2.0f, 158.0f);
    fenetre.draw(sousTitre);

    const std::array<std::string, NOMBRE_OPTIONS_ECRAN_TITRE> optionsTitre = {
        "JEU SOLO",
        unContreUnDisponible ? "JEU 1C1 LOCAL" : "JEU 1C1 LOCAL [Manette requise]",
        "JEU EN LIGNE (JCJ)",
        "TROPHEES & REUSSITES",
        "PARAMETRES",
        "QUITTER LE JEU"
    };

    m_zonesClicTitre.clear();
    float largBtn = 480.0f;
    float hautBtn = 42.0f;
    float posXBtn = (static_cast<float>(AppConstants::LARGEUR_FENETRE) - largBtn) / 2.0f;
    float posYBtn = 200.0f;

    for (std::size_t i = 0; i < optionsTitre.size(); ++i) {
        bool estSel = (i == m_indexSelectionTitre);
        bool estVerrouille = (i == 1 && !unContreUnDisponible);

        sf::RectangleShape btn(sf::Vector2f(largBtn, hautBtn));
        btn.setPosition(posXBtn, posYBtn);
        btn.setFillColor(estSel ? sf::Color(65, 85, 130, 235) : sf::Color(26, 30, 44, 210));
        btn.setOutlineThickness(estSel ? 2.0f : 1.0f);
        btn.setOutlineColor(estSel ? sf::Color(245, 210, 105) : sf::Color(90, 95, 115));
        fenetre.draw(btn);

        sf::Text txt;
        txt.setFont(m_police);
        txt.setCharacterSize(17);
        txt.setStyle(sf::Text::Bold);
        txt.setFillColor(estVerrouille
            ? (estSel ? sf::Color(175, 170, 150) : sf::Color(135, 140, 155))
            : (estSel ? sf::Color(255, 240, 165) : sf::Color(210, 215, 230)));
        txt.setString((estSel ? "> " : "  ") + optionsTitre[i]);
        sf::FloatRect bTxt = txt.getLocalBounds();
        txt.setPosition(posXBtn + (largBtn - bTxt.width) / 2.0f - bTxt.left, posYBtn + 9.0f);
        fenetre.draw(txt);

        m_zonesClicTitre.push_back(btn.getGlobalBounds());
        posYBtn += 50.0f;
    }

    sf::Text invite = m_inviteDemarrerTitre;
    invite.setString(manetteActive
        ? "Haut/Bas : Choisir   |   Croix / Entree : Valider   |   Rond / Echap : Quitter"
        : "Haut/Bas : Choisir   |   Entree / Espace : Valider   |   Echap : Quitter");
    sf::FloatRect bInv = invite.getLocalBounds();
    invite.setPosition((static_cast<float>(AppConstants::LARGEUR_FENETRE) - bInv.width) / 2.0f, 584.0f);
    fenetre.draw(invite);
}

void MenuAccueil::dessinerEcranPreparation(
    sf::RenderWindow& fenetre,
    const GestionnaireManette& manette,
    const GestionnaireManette& manetteJ2,
    const ParametresGameplay& gameplay) const
{
    fenetre.draw(m_voileFond);

    bool estSolo = (m_vueActuelle == VueAccueil::PreparationSolo);
    const float centreX = static_cast<float>(AppConstants::LARGEUR_FENETRE) * 0.5f;

    if (m_kitUi != nullptr && m_kitUi->estInitialisee()) {
        const sf::FloatRect zonePanneau(centreX - 585.0f, 44.0f, 1170.0f, 632.0f);
        m_kitUi->dessinerPanneauPierre(fenetre, zonePanneau, 3.0f, true);
        m_kitUi->dessinerOrnementsCoins(fenetre, zonePanneau, 3.0f, 8.0f);

        m_kitUi->dessinerRubanEntete(fenetre, centreX, 24.0f, 780.0f, 3.1f);
        m_kitUi->getPoliceTitre().dessinerTexteCentre(
            fenetre,
            estSolo ? "DUEL SOLO  -  PRÉPARATION" : "DUEL 1C1 LOCAL  -  PRÉPARATION",
            centreX,
            38.0f,
            1.9f,
            sf::Color(255, 232, 130)
        );

        m_kitUi->dessinerSeparateur(fenetre, centreX, 110.0f, 1020.0f, 2.5f);

        std::string texteSousTitre = estSolo
            ? "Configurez votre Héros, l'Arène et vos paramètres avant le combat"
            : ("Héros J1 vs Boss J2 (3 manches)   |   Manette 1 : " +
                std::string(manette.estConnectee() ? "OK" : "Absente") +
                "   |   Manette 2 : " +
                std::string(manetteJ2.estConnectee() ? "OK" : "Absente"));

        m_kitUi->getPoliceReguliere().dessinerTexteCentre(
            fenetre,
            texteSousTitre,
            centreX,
            126.0f,
            1.80f,
            sf::Color(205, 220, 240)
        );

        m_kitUi->dessinerSeparateur(fenetre, centreX, 152.0f, 1020.0f, 2.5f);

        std::string texteMinion = (gameplay.modeMinion == ModeAttributionMinion::Aleatoire)
            ? "Aléatoire (Manche/Boss)"
            : "Fixe (Par Boss)";

        m_zonesClicPreparation.clear();
        const float gaucheContenu = zonePanneau.left + 36.0f;
        const float largeurContenu = 720.0f;
        const float droiteContenu = gaucheContenu + largeurContenu;
        float posY = 166.0f;
        const float hauteurLigne = estSolo ? 41.0f : 37.0f;
        const float espacementLigne = estSolo ? 5.0f : 3.0f;

        // Zone d'aperçu visuel à droite des options
        const sf::FloatRect zoneApercu(droiteContenu + 22.0f, 166.0f, zonePanneau.left + zonePanneau.width - 36.0f - (droiteContenu + 22.0f), 344.0f);
        ProtocoleReseau::TypeCombattantReseau typeHeroPreview = ProtocoleReseau::encoderHeros(gameplay.choixHeros);
        std::string libelleHeroComplet = MenuPause::getLibelleChoixHeros(gameplay.choixHeros);
        std::size_t posParHero = libelleHeroComplet.find(" (");
        std::string nomHeroCourt = (posParHero != std::string::npos) ? libelleHeroComplet.substr(0, posParHero) : libelleHeroComplet;

        if (estSolo) {
            m_apercuCombattant.dessinerCombattantUnique(
                fenetre,
                m_kitUi,
                zoneApercu,
                typeHeroPreview,
                "APERÇU DU HÉROS",
                nomHeroCourt,
                ApercuCombattant::getStatsCourtesCombattant(typeHeroPreview),
                true
            );
        }
        else {
            bool bossAleatoire = (gameplay.choixBoss1v1 == ChoixBoss1v1::Aleatoire);
            ProtocoleReseau::TypeCombattantReseau typeBossPreview = ApercuCombattant::convertirChoixBoss(gameplay.choixBoss1v1);
            std::string nomBossCourt = bossAleatoire ? "Aléatoire" : MenuPause::getLibelleChoixBoss(gameplay.choixBoss1v1);

            m_apercuCombattant.dessinerFaceAFace(
                fenetre,
                m_kitUi,
                zoneApercu,
                typeHeroPreview,
                "JOUEUR 1",
                nomHeroCourt,
                typeBossPreview,
                bossAleatoire,
                "JOUEUR 2",
                nomBossCourt
            );
        }

        auto dessinerOptionCyclique = [&](std::size_t idx, const std::string& libelle, const std::string& valeur) {
            bool estSel = (idx == m_indexSelectionPreparation);
            bool estSurvol = (static_cast<int>(idx) == m_indexSurvolPreparation);
            sf::FloatRect zoneLigne(gaucheContenu, posY, largeurContenu, hauteurLigne);

            m_kitUi->dessinerLigneOption(fenetre, zoneLigne, estSel, estSurvol, 2.0f);

            float posYTexte = posY + (hauteurLigne - 14.0f * 1.85f) * 0.5f;
            m_kitUi->getPoliceReguliere().dessinerTexte(
                fenetre,
                (estSel ? "> " : "  ") + libelle,
                gaucheContenu + 16.0f,
                posYTexte,
                1.85f,
                estSel ? sf::Color(255, 240, 165) : sf::Color(220, 226, 240)
            );

            m_kitUi->getPoliceReguliere().dessinerTexteDroite(
                fenetre,
                "< " + valeur + " >",
                droiteContenu - 18.0f,
                posYTexte,
                1.85f,
                estSel ? sf::Color(150, 235, 255) : sf::Color(190, 205, 230)
            );

            m_zonesClicPreparation.push_back(zoneLigne);
            posY += hauteurLigne + espacementLigne;
            };

        auto dessinerOptionToggle = [&](std::size_t idx, const std::string& libelle, bool etatActif) {
            bool estSel = (idx == m_indexSelectionPreparation);
            bool estSurvol = (static_cast<int>(idx) == m_indexSurvolPreparation);
            sf::FloatRect zoneLigne(gaucheContenu, posY, largeurContenu, hauteurLigne);

            m_kitUi->dessinerLigneOption(fenetre, zoneLigne, estSel, estSurvol, 2.0f);

            float posYTexte = posY + (hauteurLigne - 14.0f * 1.85f) * 0.5f;
            m_kitUi->getPoliceReguliere().dessinerTexte(
                fenetre,
                (estSel ? "> " : "  ") + libelle,
                gaucheContenu + 16.0f,
                posYTexte,
                1.85f,
                estSel ? sf::Color(255, 240, 165) : sf::Color(220, 226, 240)
            );

            sf::FloatRect zoneToggle = m_kitUi->dessinerToggle(
                fenetre,
                droiteContenu - 18.0f,
                posY + hauteurLigne * 0.5f,
                etatActif,
                estSurvol || estSel,
                false,
                2.3f
            );

            m_kitUi->getPoliceReguliere().dessinerTexteDroite(
                fenetre,
                etatActif ? "ACTIVÉE" : "DÉSACTIVÉE",
                zoneToggle.left - 14.0f,
                posYTexte,
                1.80f,
                etatActif ? sf::Color(145, 245, 185) : sf::Color(175, 180, 195)
            );

            m_zonesClicPreparation.push_back(zoneLigne);
            posY += hauteurLigne + espacementLigne;
            };

        auto dessinerOptionStepper = [&](std::size_t idx, const std::string& libelle, int valeur, int valMin, int valMax, ZonesClicStepper& outZones) {
            bool estSel = (idx == m_indexSelectionPreparation);
            bool estSurvol = (static_cast<int>(idx) == m_indexSurvolPreparation);
            sf::FloatRect zoneLigne(gaucheContenu, posY, largeurContenu, hauteurLigne);

            m_kitUi->dessinerLigneOption(fenetre, zoneLigne, estSel, estSurvol, 2.0f);

            float posYTexte = posY + (hauteurLigne - 14.0f * 1.85f) * 0.5f;
            m_kitUi->getPoliceReguliere().dessinerTexte(
                fenetre,
                (estSel ? "> " : "  ") + libelle,
                gaucheContenu + 16.0f,
                posYTexte,
                1.85f,
                estSel ? sf::Color(255, 240, 165) : sf::Color(220, 226, 240)
            );

            bool survolMoins = estSurvol && outZones.zoneMoins.contains(m_posSourisPreparation);
            bool survolPlus = estSurvol && outZones.zonePlus.contains(m_posSourisPreparation);

            outZones = m_kitUi->dessinerStepper(
                fenetre,
                droiteContenu - 18.0f,
                posY + hauteurLigne * 0.5f,
                valeur,
                valMin,
                valMax,
                survolMoins,
                survolPlus,
                m_clicMaintenuPreparation && survolMoins,
                m_clicMaintenuPreparation && survolPlus,
                2.1f
            );

            m_zonesClicPreparation.push_back(zoneLigne);
            posY += hauteurLigne + espacementLigne;
            };

        std::size_t idxValider = estSolo ? 6 : 7;
        std::size_t idxRetour = estSolo ? 7 : 8;

        if (estSolo) {
            dessinerOptionCyclique(0, "Héros Joueur 1", MenuPause::getLibelleChoixHeros(gameplay.choixHeros));
            dessinerOptionCyclique(1, "Arène du Duel", MenuPause::getLibelleChoixArene(gameplay.choixArene));
            dessinerOptionToggle(2, "IA de l'Ennemi", gameplay.iaEnnemiActive);
            dessinerOptionCyclique(3, "Attribution Minions", texteMinion);
            dessinerOptionStepper(4, "Max Minions à l'écran", gameplay.maxMinionsEcran, AppConstants::MIN_MINIONS_SIMULTANES, AppConstants::MAX_MINIONS_SIMULTANES_CONFIG, m_zonesStepperMaxEcran);
            dessinerOptionStepper(5, "Max Minions / manche", gameplay.maxInvocationsManche, AppConstants::MIN_INVOCATIONS_MANCHE, AppConstants::MAX_INVOCATIONS_MANCHE, m_zonesStepperMaxManche);
        }
        else {
            std::string labelControles1v1 = (manette.estConnectee() && manetteJ2.estConnectee())
                ? MenuPause::getLibelleModeJeu(gameplay.modeJeu)
                : (MenuPause::getLibelleModeJeu(gameplay.modeJeu) + " (1 manette)");

            dessinerOptionCyclique(0, "Héros Joueur 1", MenuPause::getLibelleChoixHeros(gameplay.choixHeros));
            dessinerOptionCyclique(1, "Contrôles J1 / J2", labelControles1v1);
            dessinerOptionCyclique(2, "Boss 1c1 (3 manches)", MenuPause::getLibelleChoixBoss(gameplay.choixBoss1v1));
            dessinerOptionCyclique(3, "Arène du Duel", MenuPause::getLibelleChoixArene(gameplay.choixArene));
            dessinerOptionCyclique(4, "Attribution Minions", texteMinion);
            dessinerOptionStepper(5, "Max Minions à l'écran", gameplay.maxMinionsEcran, AppConstants::MIN_MINIONS_SIMULTANES, AppConstants::MAX_MINIONS_SIMULTANES_CONFIG, m_zonesStepperMaxEcran);
            dessinerOptionStepper(6, "Max Minions / manche", gameplay.maxInvocationsManche, AppConstants::MIN_INVOCATIONS_MANCHE, AppConstants::MAX_INVOCATIONS_MANCHE, m_zonesStepperMaxManche);
        }

        posY = std::max(posY + 4.0f, 522.0f);

        {
            bool estSel = (idxValider == m_indexSelectionPreparation);
            bool estSurvol = (static_cast<int>(idxValider) == m_indexSurvolPreparation);
            sf::FloatRect zoneBtnValider(centreX - 280.0f, posY, 560.0f, 42.0f);

            EtatBoutonPierre etatBtn = EtatBoutonPierre::Normal;
            if (estSel && m_clicMaintenuPreparation && estSurvol) etatBtn = EtatBoutonPierre::Pressed;
            else if (estSurvol && !estSel) etatBtn = EtatBoutonPierre::Hover;
            else if (estSel) etatBtn = EtatBoutonPierre::Focused;

            std::string libelleLancer = estSolo ? "VALIDER ET LANCER LE DUEL" : "VALIDER ET LANCER LE DUEL 1C1";
            if (estSel) libelleLancer = "> " + libelleLancer + " <";
            m_kitUi->dessinerBoutonLarge(fenetre, zoneBtnValider, libelleLancer, etatBtn, 3.0f, 1.32f, sf::Color(185, 255, 205));
            m_zonesClicPreparation.push_back(zoneBtnValider);
            posY += 46.0f;
        }

        {
            bool estSel = (idxRetour == m_indexSelectionPreparation);
            bool estSurvol = (static_cast<int>(idxRetour) == m_indexSurvolPreparation);
            sf::FloatRect zoneBtnRetour(centreX - 230.0f, posY, 460.0f, 36.0f);

            EtatBoutonPierre etatBtn = EtatBoutonPierre::Normal;
            if (estSel && m_clicMaintenuPreparation && estSurvol) etatBtn = EtatBoutonPierre::Pressed;
            else if (estSurvol && !estSel) etatBtn = EtatBoutonPierre::Hover;
            else if (estSel) etatBtn = EtatBoutonPierre::Focused;

            std::string libelleRetour = estSel ? "> RETOUR À L'ÉCRAN D'ACCUEIL <" : "RETOUR À L'ÉCRAN D'ACCUEIL";
            m_kitUi->dessinerBoutonLarge(fenetre, zoneBtnRetour, libelleRetour, etatBtn, 2.5f, 1.12f);
            m_zonesClicPreparation.push_back(zoneBtnRetour);
        }

        const sf::FloatRect zonePied(centreX - 380.0f, 622.0f, 760.0f, 34.0f);
        m_kitUi->dessinerPanneauEncastre(fenetre, zonePied, 2.0f);
        m_kitUi->getPolicePetite().dessinerTexteCentre(
            fenetre,
            "Haut/Bas : Choisir  |  Gauche/Droite : Modifier  |  Entrée/Croix : Valider  |  Échap/Rond : Accueil",
            centreX,
            633.0f,
            1.85f,
            sf::Color(180, 195, 220)
        );
    }
}