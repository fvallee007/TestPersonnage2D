#include "MenuPause.h"
#include "AppConstants.h"
#include <algorithm>
#include <cmath>
#include <sstream>
#include <iomanip>

MenuPause::MenuPause()
    : m_ouvert(false)
    , m_modeParametresTitre(false)
    , m_accesDirectTropheesTitre(false)
    , m_pageActuelle(PageMenu::Principal)
    , m_indexSelection(0)
    , m_indexSurvol(-1)
    , m_clicMaintenu(false)
    , m_indexSliderEnGlissement(-1)
    , m_posSouris(-1.0f, -1.0f)
    , m_indexSonEqualizer(0)
    , m_enAttenteRemappage(false)
    , m_cooldownNavigationManette(0.0f)
    , m_scrollTrophees(0.0f)
    , m_scrollTropheesMax(0.0f)
    , m_kitUi(nullptr)
{
    m_apercuArenesCharges.fill(false);
    m_actionsRemappables = {
        ActionManette::Sauter,
        ActionManette::Roulade,
        ActionManette::Attaque1,
        ActionManette::Attaque2,
        ActionManette::Attaque3,
        ActionManette::SubirDegatTest,
        ActionManette::ChangerPersonnage
    };
}

void MenuPause::initialiser(const sf::Font& police, const InterfacePixel* kitUi) {
    m_police = police;
    m_kitUi = kitUi;
    m_apercuCombattant.initialiser();

    // Pré-rendu complet des 6 arènes via DecorArene (ciel, couches parallaxe, sol, plateformes et éclairages)
    const std::array<TypeArene, AppConstants::NB_ARENES> typesArenes = {
        TypeArene::RempartsCite,
        TypeArene::CrypteDonjon,
        TypeArene::CimesRocheuses,
        TypeArene::ForetSombre,
        TypeArene::GouffreRocheux,
        TypeArene::CaverneFantastique
    };

    DecorArene decorApercu;
    for (std::size_t i = 0; i < typesArenes.size(); ++i) {
        if (m_texturesApercuArenes[i].create(AppConstants::LARGEUR_FENETRE, AppConstants::HAUTEUR_FENETRE) &&
            decorApercu.chargerArene(typesArenes[i]))
        {
            decorApercu.mettreAJour(0.25f);
            m_texturesApercuArenes[i].clear(sf::Color(12, 14, 24));
            decorApercu.dessiner(m_texturesApercuArenes[i], false);
            m_texturesApercuArenes[i].display();
            m_texturesApercuArenes[i].setSmooth(true);
            m_apercuArenesCharges[i] = true;
        }
        else {
            m_apercuArenesCharges[i] = false;
        }
    }

    m_voileFond.setSize(sf::Vector2f(
        static_cast<float>(AppConstants::LARGEUR_FENETRE),
        static_cast<float>(AppConstants::HAUTEUR_FENETRE)
    ));
    m_voileFond.setFillColor(sf::Color(8, 10, 18, 195));

    m_panneauPrincipal.setSize(sf::Vector2f(780.0f, 540.0f));
    m_panneauPrincipal.setPosition(
        (static_cast<float>(AppConstants::LARGEUR_FENETRE) - 780.0f) / 2.0f,
        (static_cast<float>(AppConstants::HAUTEUR_FENETRE) - 540.0f) / 2.0f
    );
    m_panneauPrincipal.setFillColor(sf::Color(18, 20, 30, 245));
    m_panneauPrincipal.setOutlineThickness(2.0f);
    m_panneauPrincipal.setOutlineColor(sf::Color(215, 180, 85));

    m_titreMenu.setFont(m_police);
    m_titreMenu.setCharacterSize(30);
    m_titreMenu.setStyle(sf::Text::Bold);
    m_titreMenu.setFillColor(sf::Color(255, 232, 135));

    m_sousTitreMenu.setFont(m_police);
    m_sousTitreMenu.setCharacterSize(15);
    m_sousTitreMenu.setFillColor(sf::Color(175, 185, 205));

    m_aideNavigation.setFont(m_police);
    m_aideNavigation.setCharacterSize(14);
    m_aideNavigation.setFillColor(sf::Color(165, 175, 195));
}


void MenuPause::ouvrir() {
    m_ouvert = true;
    m_modeParametresTitre = false;
    m_accesDirectTropheesTitre = false;
    m_enAttenteRemappage = false;
    m_clicMaintenu = false;
    m_indexSliderEnGlissement = -1;
    m_cooldownNavigationManette = 0.20f;
    changerPage(PageMenu::Principal);
}

void MenuPause::ouvrirParametresTitre() {
    m_ouvert = true;
    m_modeParametresTitre = true;
    m_accesDirectTropheesTitre = false;
    m_enAttenteRemappage = false;
    m_clicMaintenu = false;
    m_indexSliderEnGlissement = -1;
    m_cooldownNavigationManette = 0.20f;
    changerPage(PageMenu::Principal);
}

void MenuPause::ouvrirTropheesTitre() {
    m_ouvert = true;
    m_modeParametresTitre = true;
    m_accesDirectTropheesTitre = true;
    m_enAttenteRemappage = false;
    m_clicMaintenu = false;
    m_indexSliderEnGlissement = -1;
    m_cooldownNavigationManette = 0.20f;
    changerPage(PageMenu::Trophees);
}

void MenuPause::fermer() {
    m_ouvert = false;
    m_accesDirectTropheesTitre = false;
    m_enAttenteRemappage = false;
    m_clicMaintenu = false;
    m_indexSliderEnGlissement = -1;
}

bool MenuPause::estOuvert() const {
    return m_ouvert;
}

bool MenuPause::estModeParametresTitre() const {
    return m_modeParametresTitre;
}

void MenuPause::changerPage(PageMenu nouvellePage) {
    m_pageActuelle = nouvellePage;
    m_indexSelection = 0;
    m_indexSurvol = -1;
    m_clicMaintenu = false;
    m_indexSliderEnGlissement = -1;
    m_enAttenteRemappage = false;
    m_scrollTrophees = 0.0f;
    m_scrollTropheesMax = 0.0f;
}

std::string MenuPause::getLibelleModeJeu(ModeJeu mode) {
    switch (mode) {
    case ModeJeu::UnContreUnClavierManette:
        return "1v1 Local (Clavier + Manette)";
    case ModeJeu::UnContreUnDeuxManettes:
        return "1v1 Local (Manette + Manette)";
    case ModeJeu::EnLigneJcJ:
        return "En Ligne JcJ (IP Directe)";
    case ModeJeu::Solo:
    default:
        return "Solo (vs IA)";
    }
}

std::string MenuPause::getLibelleChoixBoss(ChoixBoss1v1 choix) {
    switch (choix) {
    case ChoixBoss1v1::FireWorm:
        return "Fire Worm";
    case ChoixBoss1v1::EvilWizard:
        return "Evil Wizard";
    case ChoixBoss1v1::Sorciere:
        return "Sorcière";
    case ChoixBoss1v1::EvilWizard2:
        return "Sorcier d'Ombre";
    case ChoixBoss1v1::Necromancien:
        return "Nécromancien";
    case ChoixBoss1v1::Golem:
        return "Golem de Pierre";
    case ChoixBoss1v1::Aleatoire:
    default:
        return "Aléatoire (Match)";
    }
}
std::string MenuPause::getLibelleChoixHeros(TypeHeros heros) {
    switch (heros) {
    case TypeHeros::Guerrier:
        return "Guerrier (Lance & Épée)";
    case TypeHeros::Duelliste:
        return "Duelliste (Lame Cyan)";
    case TypeHeros::LeafRanger:
        return "Leaf Ranger (Arc & Dague)";
    case TypeHeros::WaterPriestess:
        return "Water Priestess (Magie d'Eau)";
    case TypeHeros::HeroKnight:
    default:
        return "Chevalier (Hero Knight)";
    }
}


std::string MenuPause::getLibelleChoixArene(ChoixArene arene) {
    switch (arene) {
    case ChoixArene::Aleatoire:
        return "Aléatoire (Par manche)";
    case ChoixArene::RempartsCite:
        return "Remparts de la Cité";
    case ChoixArene::CrypteDonjon:
        return "Crypte du Donjon";
    case ChoixArene::CimesRocheuses:
        return "Cimes Rocheuses";
    case ChoixArene::ForetSombre:
        return "Forêt Sombre";
    case ChoixArene::GouffreRocheux:
        return "Gouffre Rocheux";
    case ChoixArene::CaverneFantastique:
        return "Caverne Fantastique";
    case ChoixArene::ProgressionManche:
    default:
        return "M1 Cité -> M2 Crypte -> M3 Cimes";
    }
}



std::size_t MenuPause::getNombreOptionsPage() const {
    switch (m_pageActuelle) {
    case PageMenu::Principal:
        return m_modeParametresTitre ? 6 : 9;
    case PageMenu::GameplayHub:
        return 5;
    case PageMenu::GameplayHeros:
        return 3;
    case PageMenu::GameplayEnnemi:
        return 3;
    case PageMenu::GameplayMinions:
        return 4;
    case PageMenu::Trophees:
        return 1;
    case PageMenu::ReglagesAudio:
        return 5;
    case PageMenu::ReglagesManette:
        return m_actionsRemappables.size() + 2;
    default:
        return 1;
    }
}


void MenuPause::deplacerSelection(int delta) {
    std::size_t nb = getNombreOptionsPage();
    if (nb == 0) {
        return;
    }
    int nouvelIndex = (static_cast<int>(m_indexSelection) + delta) % static_cast<int>(nb);
    if (nouvelIndex < 0) {
        nouvelIndex += static_cast<int>(nb);
    }
    m_indexSelection = static_cast<std::size_t>(nouvelIndex);
    m_indexSurvol = -1;
}

void MenuPause::cyclerModeJeuDisponible(
    int direction,
    GestionnaireAudio& audio,
    const GestionnaireManette& manette,
    const GestionnaireManette& manetteJ2,
    ParametresGameplay& gameplay)
{
    if (!m_modeParametresTitre) {
        return;
    }

    auto estModeDisponible = [&](ModeJeu candidat) -> bool {
        if (candidat == ModeJeu::Solo) {
            return true;
        }
        if (candidat == ModeJeu::UnContreUnClavierManette) {
            return manette.estConnectee();
        }
        if (candidat == ModeJeu::UnContreUnDeuxManettes) {
            return manette.estConnectee() && manetteJ2.estConnectee();
        }
        return false;
        };

    int courant = static_cast<int>(gameplay.modeJeu);
    if (courant >= 3) {
        courant = 0;
    }
    for (int step = 1; step <= 3; ++step) {
        int suivant = (courant + direction * step) % 3;
        if (suivant < 0) {
            suivant += 3;
        }
        ModeJeu candidat = static_cast<ModeJeu>(suivant);
        if (estModeDisponible(candidat)) {
            if (candidat != gameplay.modeJeu) {
                gameplay.modeJeu = candidat;
                audio.jouerSon(IdSon::ParadeBouclier);
            }
            return;
        }
    }
}


void MenuPause::ajusterValeurHorizontale(
    int direction,
    GestionnaireAudio& audio,
    const GestionnaireManette& manette,
    const GestionnaireManette& manetteJ2,
    ParametresGameplay& gameplay)
{
    if (m_pageActuelle == PageMenu::Principal && m_modeParametresTitre && m_indexSelection == 0) {
        cyclerModeJeuDisponible(direction, audio, manette, manetteJ2, gameplay);
        return;
    }

    if (m_pageActuelle == PageMenu::GameplayHub && m_indexSelection == 3 && m_modeParametresTitre) {
        int val = (static_cast<int>(gameplay.choixArene) + direction) % AppConstants::NB_CHOIX_ARENE;
        if (val < 0) {
            val += AppConstants::NB_CHOIX_ARENE;
        }
        gameplay.choixArene = static_cast<ChoixArene>(val);
        audio.jouerSon(IdSon::ParadeBouclier);
        return;
    }

    if (m_pageActuelle == PageMenu::GameplayHeros) {
        if (m_indexSelection == 0 && m_modeParametresTitre) {
            int val = (static_cast<int>(gameplay.choixHeros) + direction) % AppConstants::NB_HEROS_JOUABLES;
            if (val < 0) {
                val += AppConstants::NB_HEROS_JOUABLES;
            }
            gameplay.choixHeros = static_cast<TypeHeros>(val);
            audio.jouerSon(IdSon::ParadeBouclier);
        }
        else if (m_indexSelection == 1 && m_modeParametresTitre) {
            cyclerModeJeuDisponible(direction, audio, manette, manetteJ2, gameplay);
        }
        return;
    }

    if (m_pageActuelle == PageMenu::GameplayEnnemi) {
        if (m_indexSelection == 0 && m_modeParametresTitre) {
            int val = (static_cast<int>(gameplay.choixBoss1v1) + direction) % AppConstants::NB_CHOIX_BOSS_1V1;
            if (val < 0) {
                val += AppConstants::NB_CHOIX_BOSS_1V1;
            }
            gameplay.choixBoss1v1 = static_cast<ChoixBoss1v1>(val);
            audio.jouerSon(IdSon::ParadeBouclier);
        }
        else if (m_indexSelection == 1 && gameplay.modeJeu == ModeJeu::Solo) {
            gameplay.iaEnnemiActive = !gameplay.iaEnnemiActive;
            audio.jouerSon(IdSon::ParadeBouclier);
        }
        return;
    }

    if (m_pageActuelle == PageMenu::GameplayMinions) {
        if (m_indexSelection == 0 && m_modeParametresTitre) {
            gameplay.modeMinion = (gameplay.modeMinion == ModeAttributionMinion::Fixe)
                ? ModeAttributionMinion::Aleatoire
                : ModeAttributionMinion::Fixe;
            audio.jouerSon(IdSon::ParadeBouclier);
        }
        else if (m_indexSelection == 1) {
            gameplay.maxMinionsEcran = std::clamp(
                gameplay.maxMinionsEcran + direction,
                AppConstants::MIN_MINIONS_SIMULTANES,
                AppConstants::MAX_MINIONS_SIMULTANES_CONFIG
            );
            audio.jouerSon(IdSon::ParadeBouclier);
        }
        else if (m_indexSelection == 2) {
            gameplay.maxInvocationsManche = std::clamp(
                gameplay.maxInvocationsManche + direction,
                AppConstants::MIN_INVOCATIONS_MANCHE,
                AppConstants::MAX_INVOCATIONS_MANCHE
            );
            audio.jouerSon(IdSon::ParadeBouclier);
        }
        return;
    }

    if (m_pageActuelle != PageMenu::ReglagesAudio) {
        return;
    }

    const float pasVolume = 5.0f;
    const float pasBalance = 0.05f;
    constexpr std::size_t nbSons = static_cast<std::size_t>(IdSon::NombreSons);

    if (m_indexSelection == 0) {
        audio.setVolumeMusique(audio.getVolumeMusique() + direction * pasVolume);
    }
    else if (m_indexSelection == 1) {
        audio.setVolumeSfxGlobal(audio.getVolumeSfxGlobal() + direction * pasVolume);
        audio.jouerSon(static_cast<IdSon>(m_indexSonEqualizer));
    }
    else if (m_indexSelection == 2) {
        int idx = (static_cast<int>(m_indexSonEqualizer) + direction) % static_cast<int>(nbSons);
        if (idx < 0) {
            idx += static_cast<int>(nbSons);
        }
        m_indexSonEqualizer = static_cast<std::size_t>(idx);
        audio.jouerSon(static_cast<IdSon>(m_indexSonEqualizer));
    }
    else if (m_indexSelection == 3) {
        IdSon idSon = static_cast<IdSon>(m_indexSonEqualizer);
        float nouvelleBalance = audio.getBalanceSon(idSon) + direction * pasBalance;
        audio.setBalanceSon(idSon, nouvelleBalance);
        audio.jouerSon(idSon);
    }
}



void MenuPause::appliquerGlissementSliderAudio(
    float sourisX,
    GestionnaireAudio& audio,
    bool jouerApercuSon)
{
    auto calculerRatio = [](const sf::FloatRect& piste, float x) -> float {
        if (piste.width <= 1.0f) {
            return 0.0f;
        }
        return std::clamp((x - piste.left) / piste.width, 0.0f, 1.0f);
        };

    if (m_indexSliderEnGlissement == 0 && m_zoneSliderMusique.width > 0.0f) {
        float r = calculerRatio(m_zoneSliderMusique, sourisX);
        float vol = std::round((r * 100.0f) / 5.0f) * 5.0f;
        audio.setVolumeMusique(vol);
    }
    else if (m_indexSliderEnGlissement == 1 && m_zoneSliderSfx.width > 0.0f) {
        float r = calculerRatio(m_zoneSliderSfx, sourisX);
        float vol = std::round((r * 100.0f) / 5.0f) * 5.0f;
        audio.setVolumeSfxGlobal(vol);
        if (jouerApercuSon) {
            audio.jouerSon(static_cast<IdSon>(m_indexSonEqualizer));
        }
    }
    else if (m_indexSliderEnGlissement == 3 && m_zoneSliderBalance.width > 0.0f) {
        float r = calculerRatio(m_zoneSliderBalance, sourisX);
        float bal = std::round((r * 1.5f) / 0.05f) * 0.05f;
        IdSon idSon = static_cast<IdSon>(m_indexSonEqualizer);
        audio.setBalanceSon(idSon, bal);
        if (jouerApercuSon) {
            audio.jouerSon(idSon);
        }
    }
}

ResultatMenuPause MenuPause::validerSelection(
    GestionnaireAudio& audio,
    GestionnaireManette& manette,
    const GestionnaireManette& manetteJ2,
    ParametresGameplay& gameplay)
{
    if (m_pageActuelle == PageMenu::Principal) {
        if (m_modeParametresTitre) {
            switch (m_indexSelection) {
            case 0:
                ajusterValeurHorizontale(1, audio, manette, manetteJ2, gameplay);
                return ResultatMenuPause::Rien;
            case 1:
                return ResultatMenuPause::BasculerPleinEcran;
            case 2:
                changerPage(PageMenu::GameplayHub);
                return ResultatMenuPause::Rien;
            case 3:
                changerPage(PageMenu::ReglagesAudio);
                return ResultatMenuPause::Rien;
            case 4:
                changerPage(PageMenu::ReglagesManette);
                return ResultatMenuPause::Rien;
            case 5:
                fermer();
                return ResultatMenuPause::RetourEcranTitre;
            default:
                return ResultatMenuPause::Rien;
            }
        }
        else {
            switch (m_indexSelection) {
            case 0:
                fermer();
                return ResultatMenuPause::ReprendreDuel;
            case 1:
                fermer();
                return ResultatMenuPause::RecommencerDuel;
            case 2:
                return ResultatMenuPause::BasculerPleinEcran;
            case 3:
                changerPage(PageMenu::GameplayHub);
                return ResultatMenuPause::Rien;
            case 4:
                changerPage(PageMenu::Trophees);
                return ResultatMenuPause::Rien;
            case 5:
                changerPage(PageMenu::ReglagesAudio);
                return ResultatMenuPause::Rien;
            case 6:
                changerPage(PageMenu::ReglagesManette);
                return ResultatMenuPause::Rien;
            case 7:
                fermer();
                return ResultatMenuPause::RetourEcranTitre;
            case 8:
                return ResultatMenuPause::QuitterJeu;
            default:
                return ResultatMenuPause::Rien;
            }
        }
    }
    else if (m_pageActuelle == PageMenu::GameplayHub) {
        switch (m_indexSelection) {
        case 0:
            changerPage(PageMenu::GameplayHeros);
            return ResultatMenuPause::Rien;
        case 1:
            changerPage(PageMenu::GameplayEnnemi);
            return ResultatMenuPause::Rien;
        case 2:
            changerPage(PageMenu::GameplayMinions);
            return ResultatMenuPause::Rien;
        case 3:
            ajusterValeurHorizontale(1, audio, manette, manetteJ2, gameplay);
            return ResultatMenuPause::Rien;
        default:
            changerPage(PageMenu::Principal);
            return ResultatMenuPause::Rien;
        }
    }
    else if (m_pageActuelle == PageMenu::GameplayHeros) {
        if (m_indexSelection <= 1) {
            ajusterValeurHorizontale(1, audio, manette, manetteJ2, gameplay);
        }
        else {
            changerPage(PageMenu::GameplayHub);
        }
        return ResultatMenuPause::Rien;
    }
    else if (m_pageActuelle == PageMenu::GameplayEnnemi) {
        if (m_indexSelection <= 1) {
            ajusterValeurHorizontale(1, audio, manette, manetteJ2, gameplay);
        }
        else {
            changerPage(PageMenu::GameplayHub);
        }
        return ResultatMenuPause::Rien;
    }
    else if (m_pageActuelle == PageMenu::GameplayMinions) {
        if (m_indexSelection <= 2) {
            ajusterValeurHorizontale(1, audio, manette, manetteJ2, gameplay);
        }
        else {
            changerPage(PageMenu::GameplayHub);
        }
        return ResultatMenuPause::Rien;
    }
    else if (m_pageActuelle == PageMenu::Trophees) {
        if (m_accesDirectTropheesTitre) {
            fermer();
            return ResultatMenuPause::RetourEcranTitre;
        }
        changerPage(PageMenu::Principal);
        return ResultatMenuPause::Rien;
    }
    else if (m_pageActuelle == PageMenu::ReglagesAudio) {
        if (m_indexSelection == 2 || m_indexSelection == 3) {
            audio.jouerSon(static_cast<IdSon>(m_indexSonEqualizer));
        }
        else if (m_indexSelection == 4) {
            changerPage(PageMenu::Principal);
        }
        return ResultatMenuPause::Rien;
    }
    else if (m_pageActuelle == PageMenu::ReglagesManette) {
        std::size_t nbActions = m_actionsRemappables.size();
        if (m_indexSelection < nbActions) {
            m_enAttenteRemappage = true;
        }
        else if (m_indexSelection == nbActions) {
            manette.reinitialiserBindingsParDefaut();
            audio.jouerSon(IdSon::ParadeBouclier);
        }
        else {
            changerPage(PageMenu::Principal);
        }
        return ResultatMenuPause::Rien;
    }

    return ResultatMenuPause::Rien;
}
ResultatMenuPause MenuPause::traiterEvenement(
    const sf::Event& evenement,
    GestionnaireAudio& audio,
    GestionnaireManette& manette,
    const GestionnaireManette& manetteJ2,
    ParametresGameplay& gameplay,
    const sf::Vector2f& posSourisLogique,
    bool pleinEcranActif)
{
    (void)pleinEcranActif;
    if (!m_ouvert) {
        return ResultatMenuPause::Rien;
    }

    if (m_enAttenteRemappage) {
        if (evenement.type == sf::Event::JoystickButtonPressed) {
            unsigned int boutonPresse = evenement.joystickButton.button;
            if (boutonPresse != manette.getBoutonPourAction(ActionManette::Pause)) {
                ActionManette actionCible = m_actionsRemappables[m_indexSelection];
                manette.assignerBoutonAction(actionCible, boutonPresse);
                audio.jouerSon(IdSon::ParadeBouclier);
            }
            m_enAttenteRemappage = false;
            return ResultatMenuPause::Rien;
        }
        else if (evenement.type == sf::Event::KeyPressed && evenement.key.code == sf::Keyboard::Escape) {
            m_enAttenteRemappage = false;
            return ResultatMenuPause::Rien;
        }
        return ResultatMenuPause::Rien;
    }

    auto revenirEnArriere = [&]() -> ResultatMenuPause {
        if (m_pageActuelle == PageMenu::Principal) {
            fermer();
            return m_modeParametresTitre ? ResultatMenuPause::RetourEcranTitre : ResultatMenuPause::ReprendreDuel;
        }
        if (m_pageActuelle == PageMenu::Trophees && m_accesDirectTropheesTitre) {
            fermer();
            return ResultatMenuPause::RetourEcranTitre;
        }
        if (m_pageActuelle == PageMenu::GameplayHeros ||
            m_pageActuelle == PageMenu::GameplayEnnemi ||
            m_pageActuelle == PageMenu::GameplayMinions) {
            changerPage(PageMenu::GameplayHub);
            return ResultatMenuPause::Rien;
        }
        changerPage(PageMenu::Principal);
        return ResultatMenuPause::Rien;
        };

    if (evenement.type == sf::Event::MouseWheelScrolled && m_pageActuelle == PageMenu::Trophees) {
        if (evenement.mouseWheelScroll.wheel == sf::Mouse::VerticalWheel) {
            constexpr float pasMolette = 48.0f;
            m_scrollTrophees = std::clamp(
                m_scrollTrophees - evenement.mouseWheelScroll.delta * pasMolette,
                0.0f,
                m_scrollTropheesMax
            );
            return ResultatMenuPause::Rien;
        }
    }

    if (evenement.type == sf::Event::KeyPressed) {
        if (evenement.key.code == sf::Keyboard::Escape || evenement.key.code == sf::Keyboard::P) {
            return revenirEnArriere();
        }
        else if (evenement.key.code == sf::Keyboard::Up || evenement.key.code == sf::Keyboard::W) {
            if (m_pageActuelle == PageMenu::Trophees) {
                m_scrollTrophees = std::clamp(m_scrollTrophees - 48.0f, 0.0f, m_scrollTropheesMax);
                return ResultatMenuPause::Rien;
            }
            deplacerSelection(-1);
        }
        else if (evenement.key.code == sf::Keyboard::Down || evenement.key.code == sf::Keyboard::S) {
            if (m_pageActuelle == PageMenu::Trophees) {
                m_scrollTrophees = std::clamp(m_scrollTrophees + 48.0f, 0.0f, m_scrollTropheesMax);
                return ResultatMenuPause::Rien;
            }
            deplacerSelection(1);
        }
        else if (evenement.key.code == sf::Keyboard::Left || evenement.key.code == sf::Keyboard::A) {
            if (m_pageActuelle == PageMenu::Principal &&
                ((m_modeParametresTitre && m_indexSelection == 1) || (!m_modeParametresTitre && m_indexSelection == 2))) {
                return ResultatMenuPause::BasculerPleinEcran;
            }
            ajusterValeurHorizontale(-1, audio, manette, manetteJ2, gameplay);
        }
        else if (evenement.key.code == sf::Keyboard::Right || evenement.key.code == sf::Keyboard::D) {
            if (m_pageActuelle == PageMenu::Principal &&
                ((m_modeParametresTitre && m_indexSelection == 1) || (!m_modeParametresTitre && m_indexSelection == 2))) {
                return ResultatMenuPause::BasculerPleinEcran;
            }
            ajusterValeurHorizontale(1, audio, manette, manetteJ2, gameplay);
        }
        else if (evenement.key.code == sf::Keyboard::Enter || evenement.key.code == sf::Keyboard::Space) {
            return validerSelection(audio, manette, manetteJ2, gameplay);
        }
    }
    else if (evenement.type == sf::Event::JoystickButtonPressed) {
        unsigned int bouton = evenement.joystickButton.button;
        if (bouton == manette.getBoutonPourAction(ActionManette::Pause)) {
            fermer();
            return m_modeParametresTitre ? ResultatMenuPause::RetourEcranTitre : ResultatMenuPause::ReprendreDuel;
        }
        else if (bouton == AppConstants::PS4_BOUTON_CROIX) {
            return validerSelection(audio, manette, manetteJ2, gameplay);
        }
        else if (bouton == AppConstants::PS4_BOUTON_ROND) {
            return revenirEnArriere();
        }
    }
    else if (evenement.type == sf::Event::MouseMoved) {
        m_posSouris = (posSourisLogique.x >= 0.0f || posSourisLogique.y >= 0.0f)
            ? posSourisLogique
            : sf::Vector2f(static_cast<float>(evenement.mouseMove.x), static_cast<float>(evenement.mouseMove.y));
        if (m_indexSliderEnGlissement >= 0 && m_pageActuelle == PageMenu::ReglagesAudio) {
            appliquerGlissementSliderAudio(m_posSouris.x, audio, false);
            return ResultatMenuPause::Rien;
        }

        m_indexSurvol = -1;
        for (std::size_t i = 0; i < m_zonesClicOptions.size(); ++i) {
            if (m_zonesClicOptions[i].contains(m_posSouris)) {
                m_indexSurvol = static_cast<int>(i);
                m_indexSelection = i;
                break;
            }
        }
    }
    else if (evenement.type == sf::Event::MouseButtonPressed && evenement.mouseButton.button == sf::Mouse::Left) {
        sf::Vector2f posSouris = (posSourisLogique.x >= 0.0f || posSourisLogique.y >= 0.0f)
            ? posSourisLogique
            : sf::Vector2f(static_cast<float>(evenement.mouseButton.x), static_cast<float>(evenement.mouseButton.y));
        m_posSouris = posSouris;
        m_clicMaintenu = true;
        ResultatMenuPause res = ResultatMenuPause::Rien;
        gererClicSouris(posSouris, audio, manette, manetteJ2, gameplay, res);
        return res;
    }
    else if (evenement.type == sf::Event::MouseButtonReleased && evenement.mouseButton.button == sf::Mouse::Left) {
        sf::Vector2f posSouris = (posSourisLogique.x >= 0.0f || posSourisLogique.y >= 0.0f)
            ? posSourisLogique
            : sf::Vector2f(static_cast<float>(evenement.mouseButton.x), static_cast<float>(evenement.mouseButton.y));
        if (m_indexSliderEnGlissement >= 0 && m_pageActuelle == PageMenu::ReglagesAudio) {
            appliquerGlissementSliderAudio(posSouris.x, audio, true);
        }
        m_clicMaintenu = false;
        m_indexSliderEnGlissement = -1;
    }

    return ResultatMenuPause::Rien;
}
void MenuPause::gererClicSouris(
    const sf::Vector2f& posSouris,
    GestionnaireAudio& audio,
    GestionnaireManette& manette,
    const GestionnaireManette& manetteJ2,
    ParametresGameplay& gameplay,
    ResultatMenuPause& outResultat)
{
    for (std::size_t i = 0; i < m_zonesClicOptions.size(); ++i) {
        if (m_zonesClicOptions[i].contains(posSouris)) {
            m_indexSelection = i;
            m_indexSurvol = static_cast<int>(i);

            if (m_pageActuelle == PageMenu::GameplayMinions && (i == 1 || i == 2)) {
                const ZonesClicStepper& zonesStp = (i == 1) ? m_zonesStepperMaxEcran : m_zonesStepperMaxManche;
                if (zonesStp.zoneMoins.contains(posSouris)) {
                    ajusterValeurHorizontale(-1, audio, manette, manetteJ2, gameplay);
                }
                else if (zonesStp.zonePlus.contains(posSouris)) {
                    ajusterValeurHorizontale(1, audio, manette, manetteJ2, gameplay);
                }
                else {
                    float milieuX = m_zonesClicOptions[i].left + m_zonesClicOptions[i].width * 0.65f;
                    ajusterValeurHorizontale(posSouris.x < milieuX ? -1 : 1, audio, manette, manetteJ2, gameplay);
                }
                return;
            }

            if (m_pageActuelle == PageMenu::ReglagesAudio && (i == 0 || i == 1 || i == 3)) {
                const sf::FloatRect& piste = (i == 0)
                    ? m_zoneSliderMusique
                    : ((i == 1) ? m_zoneSliderSfx : m_zoneSliderBalance);

                if (piste.width > 0.0f && posSouris.x >= piste.left - 12.0f && posSouris.x <= piste.left + piste.width + 12.0f) {
                    m_indexSliderEnGlissement = static_cast<int>(i);
                    appliquerGlissementSliderAudio(posSouris.x, audio, true);
                }
                else {
                    float milieuX = m_zonesClicOptions[i].left + m_zonesClicOptions[i].width * 0.65f;
                    ajusterValeurHorizontale(posSouris.x < milieuX ? -1 : 1, audio, manette, manetteJ2, gameplay);
                }
                return;
            }

            outResultat = validerSelection(audio, manette, manetteJ2, gameplay);
            return;
        }
    }
}

void MenuPause::mettreAJour(
    float dt,
    GestionnaireAudio& audio,
    const GestionnaireManette& manette,
    const GestionnaireManette& manetteJ2,
    ParametresGameplay& gameplay)
{
    if (!m_ouvert) {
        return;
    }

    if (m_pageActuelle == PageMenu::GameplayHub ||
        m_pageActuelle == PageMenu::GameplayHeros ||
        m_pageActuelle == PageMenu::GameplayEnnemi) {
        m_apercuCombattant.mettreAJour(dt);
    }

    if (m_enAttenteRemappage) {
        return;
    }

    if (m_cooldownNavigationManette > 0.0f) {
        m_cooldownNavigationManette = std::max(0.0f, m_cooldownNavigationManette - dt);
        return;
    }

    if (!manette.estConnectee()) {
        return;
    }

    if (m_pageActuelle == PageMenu::Trophees) {
        if (manette.estHautMaintenu()) {
            m_scrollTrophees = std::clamp(m_scrollTrophees - 48.0f, 0.0f, m_scrollTropheesMax);
            m_cooldownNavigationManette = 0.10f;
        }
        else if (manette.estBasMaintenu()) {
            m_scrollTrophees = std::clamp(m_scrollTrophees + 48.0f, 0.0f, m_scrollTropheesMax);
            m_cooldownNavigationManette = 0.10f;
        }
        return;
    }

    if (manette.estHautMaintenu()) {
        deplacerSelection(-1);
        m_cooldownNavigationManette = 0.17f;
    }
    else if (manette.estBasMaintenu()) {
        deplacerSelection(1);
        m_cooldownNavigationManette = 0.17f;
    }
    else if (manette.estGaucheMaintenu()) {
        ajusterValeurHorizontale(-1, audio, manette, manetteJ2, gameplay);
        m_cooldownNavigationManette = 0.16f;
    }
    else if (manette.estDroiteMaintenu()) {
        ajusterValeurHorizontale(1, audio, manette, manetteJ2, gameplay);
        m_cooldownNavigationManette = 0.16f;
    }
}

void MenuPause::dessinerApercuArene(
    sf::RenderWindow& fenetre,
    const sf::FloatRect& zoneCadre,
    ChoixArene choixArene,
    const std::string& etiquetteHaut) const
{
    if (m_kitUi == nullptr || !m_kitUi->estInitialisee()) {
        return;
    }

    const float centreX = zoneCadre.left + zoneCadre.width * 0.5f;

    m_kitUi->dessinerPanneauEncastre(fenetre, zoneCadre, 2.0f, sf::Color(175, 185, 215, 235));
    m_kitUi->dessinerOrnementsCoins(fenetre, zoneCadre, 1.8f, 5.0f);

    m_kitUi->getPolicePetite().dessinerTexteCentre(
        fenetre,
        etiquetteHaut,
        centreX,
        zoneCadre.top + 8.0f,
        1.55f,
        sf::Color(255, 222, 130)
    );

    m_kitUi->dessinerSeparateur(fenetre, centreX, zoneCadre.top + 28.0f, zoneCadre.width - 26.0f, 1.8f);

    const sf::FloatRect zoneVignette(
        zoneCadre.left + 16.0f,
        zoneCadre.top + 36.0f,
        zoneCadre.width - 32.0f,
        zoneCadre.height - 86.0f
    );

    int indexTexture = -1;
    std::string nomCourt = "Arène";

    switch (choixArene) {
    case ChoixArene::RempartsCite:
        indexTexture = 0;
        nomCourt = "Remparts Cité";
        break;
    case ChoixArene::CrypteDonjon:
        indexTexture = 1;
        nomCourt = "Crypte Donjon";
        break;
    case ChoixArene::CimesRocheuses:
        indexTexture = 2;
        nomCourt = "Cimes Rocheuses";
        break;
    case ChoixArene::ForetSombre:
        indexTexture = 3;
        nomCourt = "Forêt Sombre";
        break;
    case ChoixArene::GouffreRocheux:
        indexTexture = 4;
        nomCourt = "Gouffre Rocheux";
        break;
    case ChoixArene::CaverneFantastique:
        indexTexture = 5;
        nomCourt = "Caverne Fant.";
        break;
    case ChoixArene::Aleatoire:
        nomCourt = "Aléatoire";
        break;
    case ChoixArene::ProgressionManche:
    default:
        nomCourt = "M1 -> M2 -> M3";
        break;
    }

    // Fond encadré de la miniature
    sf::RectangleShape cadreVignette(sf::Vector2f(zoneVignette.width, zoneVignette.height));
    cadreVignette.setPosition(zoneVignette.left, zoneVignette.top);
    cadreVignette.setFillColor(sf::Color(14, 18, 28, 240));
    cadreVignette.setOutlineThickness(1.5f);
    cadreVignette.setOutlineColor(sf::Color(125, 145, 185, 190));
    fenetre.draw(cadreVignette);

    if (indexTexture >= 0 &&
        indexTexture < static_cast<int>(m_texturesApercuArenes.size()) &&
        m_apercuArenesCharges[static_cast<std::size_t>(indexTexture)])
    {
        const sf::Texture& tex = m_texturesApercuArenes[static_cast<std::size_t>(indexTexture)].getTexture();
        sf::Sprite sprArene(tex);
        sf::FloatRect b = sprArene.getLocalBounds();
        if (b.width > 1.0f && b.height > 1.0f) {
            sprArene.setScale(zoneVignette.width / b.width, zoneVignette.height / b.height);
            sprArene.setPosition(zoneVignette.left, zoneVignette.top);
            fenetre.draw(sprArene);
        }
    }
    else {
        const float centreVignetteY = zoneVignette.top + zoneVignette.height * 0.5f;
        m_kitUi->getPoliceTitre().dessinerTexteCentre(
            fenetre,
            (choixArene == ChoixArene::Aleatoire) ? "?" : "1-2-3",
            centreX,
            centreVignetteY - 14.0f,
            1.75f,
            sf::Color(255, 225, 125)
        );
    }

    m_kitUi->dessinerSeparateur(fenetre, centreX, zoneCadre.top + zoneCadre.height - 42.0f, zoneCadre.width - 26.0f, 1.8f);

    m_kitUi->getPolicePetite().dessinerTexteCentre(
        fenetre,
        nomCourt,
        centreX,
        zoneCadre.top + zoneCadre.height - 30.0f,
        1.55f,
        sf::Color(235, 242, 255)
    );
}

std::string MenuPause::construireBarreVisuelle(float ratio, int largeurSegments) const {
    float r = std::clamp(ratio, 0.0f, 1.0f);
    int remplis = static_cast<int>(std::round(r * static_cast<float>(largeurSegments)));
    std::string barre = "[";
    for (int i = 0; i < largeurSegments; ++i) {
        barre += (i < remplis) ? "|" : ".";
    }
    barre += "]";
    return barre;
}

void MenuPause::dessiner(
    sf::RenderWindow& fenetre,
    const GestionnaireAudio& audio,
    const GestionnaireManette& manette,
    const GestionnaireManette& manetteJ2,
    const GestionnaireTrophees& trophees,
    const ParametresGameplay& gameplay,
    bool pleinEcranActif) const
{
    if (!m_ouvert) {
        return;
    }

    fenetre.draw(m_voileFond);

    std::string titreStr;
    std::string sousTitreStr;
    sf::Color couleurSousTitre(205, 220, 240);

    std::string libelleRetourPrincipal = m_modeParametresTitre ? "RETOUR AUX PARAMÈTRES" : "RETOUR AU MENU PAUSE";
    std::string etatManettes = "Manette 1 : " + std::string(manette.estConnectee() ? "OK" : "Absente") +
        "  |  Manette 2 : " + std::string(manetteJ2.estConnectee() ? "OK" : "Absente");

    if (m_pageActuelle == PageMenu::Principal) {
        if (m_modeParametresTitre) {
            titreStr = "PARAMÈTRES DU JEU";
            std::string infoDispo1v1 = !manette.estConnectee()
                ? "  (1v1 verrouillé : aucune manette)"
                : (!manetteJ2.estConnectee() ? "  (1v1 Clavier+Manette dispo)" : "  (Tous modes 1v1 dispo)");
            sousTitreStr = etatManettes + infoDispo1v1;
        }
        else {
            titreStr = "JEU EN PAUSE";
            const Trophee* tGlobal = trophees.getTrophee(CategorieTrophee::MinionsGlobal);
            if (tGlobal != nullptr) {
                int prochain = tGlobal->getProchainPalier();
                std::string resume = "Minions éliminés (Global) : " + std::to_string(tGlobal->getCompteur());
                if (prochain > 0) {
                    resume += " / " + std::to_string(prochain);
                }
                resume += "  [Rang : " + tGlobal->getNomNiveauActuel() + "]";
                sousTitreStr = resume;
                if (tGlobal->getPalierActuel() > 0) {
                    couleurSousTitre = tGlobal->getCouleurNiveauActuel();
                }
            }
            else {
                sousTitreStr = "Consultez vos trophées ou ajustez vos réglages";
            }
        }
    }
    else if (m_pageActuelle == PageMenu::GameplayHub) {
        titreStr = "RÉGLAGES GAMEPLAY";
        sousTitreStr = "Choisissez la catégorie : Héros, Ennemi, Minions ou Arène";
    }
    else if (m_pageActuelle == PageMenu::GameplayHeros) {
        titreStr = "GAMEPLAY  -  RÉGLAGES HÉROS";
        sousTitreStr = m_modeParametresTitre
            ? ("Sélection du Héros Joueur 1 et mode des joueurs  (" + etatManettes + ")")
            : "En partie : le Héros actif et le mode sont verrouillés";
    }
    else if (m_pageActuelle == PageMenu::GameplayEnnemi) {
        titreStr = "GAMEPLAY  -  RÉGLAGES ENNEMI";
        sousTitreStr = m_modeParametresTitre
            ? "Sélection du Boss en 1v1 (conservé sur 3 manches) et comportement IA"
            : "En partie : le Boss actif est verrouillé jusqu'à la fin du match";
    }
    else if (m_pageActuelle == PageMenu::GameplayMinions) {
        titreStr = "GAMEPLAY  -  RÉGLAGES MINIONS";
        sousTitreStr = m_modeParametresTitre
            ? "Mode d'attribution et quotas d'invocation des minions alliés"
            : "En partie : quotas modifiables (Attribution verrouillée en match)";
    }
    else if (m_pageActuelle == PageMenu::Trophees) {
        titreStr = "TROPHÉES & RÉUSSITES";
        sousTitreStr = "Progression par espèce de minion, trophée global et exploits d'arène";
    }
    else if (m_pageActuelle == PageMenu::ReglagesAudio) {
        titreStr = "RÉGLAGES AUDIO & ÉGALISEUR";
        sousTitreStr = "Ajustez les volumes globaux et l'équilibre individuel de chaque son";
    }
    else {
        titreStr = "RÉGLAGES MANETTE PS4";
        std::string statutManette = manette.estConnectee() ? "Manette PS4 connectée" : "Aucune manette détectée (branchez votre PS4)";
        sousTitreStr = statutManette + " - Validez une action pour la remapper";
    }

    std::string texteAideStr;
    if (m_pageActuelle == PageMenu::Trophees) {
        texteAideStr = "Haut/Bas/Molette : Défiler | Entrée / Croix / Échap / Rond : Retour";
    }
    else if (m_pageActuelle == PageMenu::ReglagesAudio) {
        texteAideStr = "Haut/Bas : Choisir | Gauche/Droite/Glisser : Régler | Entrée/Croix : Écouter | Échap/Rond : Retour";
    }
    else if (m_pageActuelle == PageMenu::ReglagesManette) {
        texteAideStr = "Haut/Bas : Choisir | Entrée/Croix : Remapper le bouton | Échap/Rond : Retour";
    }
    else if (m_pageActuelle == PageMenu::GameplayHeros ||
        m_pageActuelle == PageMenu::GameplayEnnemi ||
        m_pageActuelle == PageMenu::GameplayMinions) {
        texteAideStr = "Haut/Bas : Choisir | Gauche/Droite/Entrée : Ajuster | Échap/Rond : Retour";
    }
    else if (m_pageActuelle == PageMenu::GameplayHub) {
        texteAideStr = "Haut/Bas : Choisir | Gauche/Droite : Arène | Entrée/Croix : Ouvrir | Échap/Rond : Retour";
    }
    else if (m_modeParametresTitre) {
        texteAideStr = "Haut/Bas : Choisir | Gauche/Droite : Ajuster | F11 : Plein Écran | Échap/Rond : Retour";
    }
    else {
        texteAideStr = "Haut/Bas : Choisir | Entrée/Croix : Valider | F11 : Plein Écran | Échap/P : Reprendre";
    }

    std::string badgeAffichage = pleinEcranActif ? "< Plein Écran >" : "< Fenêtré sans bordure >";

    if (m_kitUi != nullptr && m_kitUi->estInitialisee()) {
        const float centreX = static_cast<float>(AppConstants::LARGEUR_FENETRE) * 0.5f;
        const sf::FloatRect zonePanneau(centreX - 430.0f, 52.0f, 860.0f, 616.0f);

        m_kitUi->dessinerPanneauPierre(fenetre, zonePanneau, 3.0f, true);
        m_kitUi->dessinerOrnementsCoins(fenetre, zonePanneau, 3.0f, 8.0f);

        m_kitUi->dessinerRubanEntete(fenetre, centreX, 32.0f, 760.0f, 3.1f);
        m_kitUi->getPoliceTitre().dessinerTexteCentre(
            fenetre,
            titreStr,
            centreX,
            46.0f,
            1.85f,
            sf::Color(255, 232, 135)
        );

        m_kitUi->dessinerSeparateur(fenetre, centreX, 118.0f, 700.0f, 2.5f);
        m_kitUi->getPoliceReguliere().dessinerTexteCentre(
            fenetre,
            sousTitreStr,
            centreX,
            135.0f,
            1.78f,
            couleurSousTitre
        );
        m_kitUi->dessinerSeparateur(fenetre, centreX, 162.0f, 700.0f, 2.5f);

        const float gaucheContenu = zonePanneau.left + 42.0f;
        const float largeurContenu = zonePanneau.width - 84.0f;
        const float droiteContenu = gaucheContenu + largeurContenu;

        if (m_pageActuelle == PageMenu::Trophees) {
            m_zonesClicOptions.clear();
            const auto& listeTrophees = trophees.getTrophees();
            const float hauteurCarte = (listeTrophees.size() > 4) ? 55.0f : 70.0f;
            const float espacementCarte = (listeTrophees.size() > 4) ? 4.0f : 6.0f;

            const sf::FloatRect zoneListe(gaucheContenu, 174.0f, largeurContenu, 376.0f);
            float hauteurTotale = 0.0f;
            if (!listeTrophees.empty()) {
                hauteurTotale = static_cast<float>(listeTrophees.size()) * (hauteurCarte + espacementCarte) - espacementCarte;
            }
            m_scrollTropheesMax = std::max(0.0f, hauteurTotale - zoneListe.height);
            m_scrollTrophees = std::clamp(m_scrollTrophees, 0.0f, m_scrollTropheesMax);

            const float largeurBarreScroll = (m_scrollTropheesMax > 0.0f) ? 14.0f : 0.0f;
            const float largeurCarte = largeurContenu - largeurBarreScroll;
            const float droiteCarte = gaucheContenu + largeurCarte;

            sf::View vueOriginale = fenetre.getView();
            const sf::Vector2f tailleVue = vueOriginale.getSize();
            const sf::FloatRect vpOriginal = vueOriginale.getViewport();

            sf::View vueClip(zoneListe);
            vueClip.setViewport(sf::FloatRect(
                vpOriginal.left + (zoneListe.left / tailleVue.x) * vpOriginal.width,
                vpOriginal.top + (zoneListe.top / tailleVue.y) * vpOriginal.height,
                (zoneListe.width / tailleVue.x) * vpOriginal.width,
                (zoneListe.height / tailleVue.y) * vpOriginal.height
            ));
            fenetre.setView(vueClip);

            float posY = zoneListe.top - m_scrollTrophees;
            for (const auto& t : listeTrophees) {
                if (posY + hauteurCarte >= zoneListe.top && posY <= zoneListe.top + zoneListe.height) {
                    sf::FloatRect zoneCarte(gaucheContenu, posY, largeurCarte, hauteurCarte);
                    bool debloque = (t.getPalierActuel() > 0);
                    sf::Color colPalier = t.getCouleurNiveauActuel();

                    sf::Color teinteCarte = debloque
                        ? sf::Color(235, 240, 255, 248)
                        : sf::Color(185, 190, 210, 215);
                    m_kitUi->dessinerPanneauEncastre(fenetre, zoneCarte, 2.0f, teinteCarte);

                    if (debloque) {
                        sf::RectangleShape bordPalier(sf::Vector2f(largeurCarte - 4.0f, hauteurCarte - 4.0f));
                        bordPalier.setPosition(gaucheContenu + 2.0f, posY + 2.0f);
                        bordPalier.setFillColor(sf::Color(colPalier.r, colPalier.g, colPalier.b, 18));
                        bordPalier.setOutlineThickness(1.4f);
                        bordPalier.setOutlineColor(sf::Color(colPalier.r, colPalier.g, colPalier.b, 200));
                        fenetre.draw(bordPalier);
                    }

                    m_kitUi->dessinerIconeTrophee(
                        fenetre,
                        gaucheContenu + 28.0f,
                        posY + hauteurCarte * 0.5f,
                        colPalier,
                        debloque,
                        2.6f
                    );

                    int compteur = t.getCompteur();
                    int prochain = t.getProchainPalier();
                    std::string progStr = std::to_string(compteur) + (prochain > 0 ? (" / " + std::to_string(prochain)) : " (MAX)");

                    float texteX = gaucheContenu + 54.0f;
                    m_kitUi->getPoliceReguliere().dessinerTexte(
                        fenetre,
                        t.getTitre(),
                        texteX,
                        posY + 7.0f,
                        1.85f,
                        debloque ? colPalier : sf::Color(200, 208, 225)
                    );

                    m_kitUi->getPoliceReguliere().dessinerTexteDroite(
                        fenetre,
                        "[" + t.getNomNiveauActuel() + "]  " + progStr,
                        droiteCarte - 16.0f,
                        posY + 7.0f,
                        1.75f,
                        debloque ? colPalier : sf::Color(155, 165, 185)
                    );

                    m_kitUi->getPolicePetite().dessinerTexte(
                        fenetre,
                        t.getDescription(),
                        texteX,
                        posY + 32.0f,
                        1.75f,
                        sf::Color(195, 205, 225)
                    );
                }

                posY += hauteurCarte + espacementCarte;
            }

            fenetre.setView(vueOriginale);

            if (m_scrollTropheesMax > 0.0f) {
                float railX = droiteContenu - 8.0f;
                sf::RectangleShape rail(sf::Vector2f(6.0f, zoneListe.height));
                rail.setPosition(railX, zoneListe.top);
                rail.setFillColor(sf::Color(28, 32, 46, 210));
                fenetre.draw(rail);

                float ratioVisible = std::clamp(zoneListe.height / hauteurTotale, 0.1f, 1.0f);
                float hauteurPouce = std::max(28.0f, zoneListe.height * ratioVisible);
                float ratioScroll = m_scrollTrophees / m_scrollTropheesMax;
                float pouceY = zoneListe.top + (zoneListe.height - hauteurPouce) * ratioScroll;

                sf::RectangleShape pouce(sf::Vector2f(6.0f, hauteurPouce));
                pouce.setPosition(railX, pouceY);
                pouce.setFillColor(sf::Color(245, 210, 105, 225));
                fenetre.draw(pouce);
            }

            std::string libelleRetourTrophees = m_accesDirectTropheesTitre
                ? "RETOUR À L'ÉCRAN TITRE"
                : libelleRetourPrincipal;

            sf::FloatRect zoneBtnRetour(centreX - 240.0f, 560.0f, 480.0f, 42.0f);
            bool estSurvol = (m_indexSurvol == 0);
            EtatBoutonPierre etatBtn = (m_clicMaintenu && estSurvol)
                ? EtatBoutonPierre::Pressed
                : EtatBoutonPierre::Focused;

            m_kitUi->dessinerBoutonLarge(
                fenetre,
                zoneBtnRetour,
                "> " + libelleRetourTrophees + " <",
                etatBtn,
                2.8f,
                1.20f
            );
            m_zonesClicOptions.push_back(zoneBtnRetour);

            const sf::FloatRect zonePied(centreX - 380.0f, 616.0f, 760.0f, 36.0f);
            m_kitUi->dessinerPanneauEncastre(fenetre, zonePied, 2.0f);
            m_kitUi->getPolicePetite().dessinerTexteCentre(
                fenetre,
                texteAideStr,
                centreX,
                628.0f,
                1.85f,
                sf::Color(180, 195, 220)
            );
            return;
        }

        m_zonesClicOptions.clear();
        float posY = 178.0f;

        auto raccourcirNom = [](const std::string& libelle) -> std::string {
            std::size_t posPar = libelle.find(" (");
            return (posPar != std::string::npos) ? libelle.substr(0, posPar) : libelle;
            };

        bool estPrincipalEnMatch = (m_pageActuelle == PageMenu::Principal && !m_modeParametresTitre);

        auto dessinerCarteAction = [&](std::size_t idx, const std::string& libelle, const std::string& badgeDroite = "", bool verrouillee = false, sf::Color teinteSpeciale = sf::Color::White) {
            bool estSel = (idx == m_indexSelection);
            bool estSurvol = (static_cast<int>(idx) == m_indexSurvol);
            float hLigne = (m_pageActuelle == PageMenu::ReglagesManette || estPrincipalEnMatch) ? 35.0f : 41.0f;
            sf::FloatRect zoneLigne(gaucheContenu, posY, largeurContenu, hLigne);

            m_kitUi->dessinerLigneOption(fenetre, zoneLigne, estSel, estSurvol, 2.0f, teinteSpeciale);

            float echelleTxt = (m_pageActuelle == PageMenu::ReglagesManette || estPrincipalEnMatch) ? 1.75f : 1.85f;
            float posYTexte = posY + (hLigne - 14.0f * echelleTxt) * 0.5f;

            sf::Color colGauche = verrouillee
                ? (estSel ? sf::Color(175, 170, 150) : sf::Color(135, 142, 160))
                : (estSel ? sf::Color(255, 240, 165) : sf::Color(220, 226, 240));

            m_kitUi->getPoliceReguliere().dessinerTexte(
                fenetre,
                (estSel ? "> " : "  ") + libelle,
                gaucheContenu + 16.0f,
                posYTexte,
                echelleTxt,
                colGauche
            );

            if (!badgeDroite.empty()) {
                sf::Color colDroite = verrouillee
                    ? sf::Color(135, 142, 160)
                    : (estSel ? sf::Color(150, 235, 255) : sf::Color(190, 205, 230));
                m_kitUi->getPoliceReguliere().dessinerTexteDroite(
                    fenetre,
                    badgeDroite,
                    droiteContenu - 18.0f,
                    posYTexte,
                    echelleTxt,
                    colDroite
                );
            }

            m_zonesClicOptions.push_back(zoneLigne);
            posY += hLigne + ((m_pageActuelle == PageMenu::ReglagesManette || estPrincipalEnMatch) ? 3.0f : 4.0f);
            };

        auto dessinerBoutonRetourBas = [&](std::size_t idxRetour, const std::string& libelleRetour) {
            bool estSel = (idxRetour == m_indexSelection);
            bool estSurvol = (static_cast<int>(idxRetour) == m_indexSurvol);
            sf::FloatRect zoneBtn(centreX - 250.0f, 558.0f, 500.0f, 42.0f);

            EtatBoutonPierre etatBtn = EtatBoutonPierre::Normal;
            if (estSel && m_clicMaintenu && estSurvol) etatBtn = EtatBoutonPierre::Pressed;
            else if (estSurvol && !estSel) etatBtn = EtatBoutonPierre::Hover;
            else if (estSel) etatBtn = EtatBoutonPierre::Focused;

            std::string texteBtn = estSel ? ("> " + libelleRetour + " <") : libelleRetour;
            m_kitUi->dessinerBoutonLarge(fenetre, zoneBtn, texteBtn, etatBtn, 2.8f, 1.15f);
            m_zonesClicOptions.push_back(zoneBtn);
            };

        if (m_pageActuelle == PageMenu::Principal) {
            if (m_modeParametresTitre) {
                std::string suffixeMode = !manette.estConnectee() ? " [Manette requise]" : "";
                dessinerCarteAction(0, "Mode de Jeu", "< " + getLibelleModeJeu(gameplay.modeJeu) + " >" + suffixeMode, !manette.estConnectee());
                dessinerCarteAction(1, "Affichage (F11)", badgeAffichage);
                dessinerCarteAction(2, "Réglages Gameplay (Héros / Ennemi / Minions / Arène)", ">");
                dessinerCarteAction(3, "Réglages Audio & Égaliseur", ">");
                dessinerCarteAction(4, "Réglages Manette PS4", ">");
                dessinerBoutonRetourBas(5, "RETOUR À L'ÉCRAN TITRE");
            }
            else {
                dessinerCarteAction(0, "Reprendre le duel", "", false, sf::Color(200, 255, 215, 240));
                dessinerCarteAction(1, "Recommencer le match (Best of 3)");
                dessinerCarteAction(2, "Affichage (F11)", badgeAffichage);
                dessinerCarteAction(3, "Réglages Gameplay (Héros / Ennemi / Minions / Arène)", ">");
                dessinerCarteAction(4, "Trophées & Réussites", ">");
                dessinerCarteAction(5, "Réglages Audio & Égaliseur", ">");
                dessinerCarteAction(6, "Réglages Manette PS4", ">");
                dessinerCarteAction(7, "Retour à l'écran titre");
                dessinerCarteAction(8, "Quitter le jeu", "", false, sf::Color(255, 195, 195, 235));
            }
        }
        else if (m_pageActuelle == PageMenu::GameplayHub) {
            std::string labelArene = m_modeParametresTitre
                ? ("< " + getLibelleChoixArene(gameplay.choixArene) + " >")
                : ("[" + getLibelleChoixArene(gameplay.choixArene) + "] (Verrouillé)");
            dessinerCarteAction(0, "Réglages Héros", getLibelleChoixHeros(gameplay.choixHeros) + "  >");
            dessinerCarteAction(1, "Réglages Ennemi", "Boss 1v1 : " + getLibelleChoixBoss(gameplay.choixBoss1v1) + "  >");
            dessinerCarteAction(2, "Réglages Minions", "Max " + std::to_string(gameplay.maxMinionsEcran) + " écran / " + std::to_string(gameplay.maxInvocationsManche) + " manche  >");
            dessinerCarteAction(3, "Arène du Duel", labelArene, !m_modeParametresTitre);

            // 3 cartouches côte à côte dans l'espace libre (Y = 362..546) : Héros | Boss 1v1 | Arène
            const float espacementCartes = 16.0f;
            const float largCarte = (largeurContenu - espacementCartes * 2.0f) / 3.0f;
            const float hautCarte = 184.0f;
            const float topCartes = 362.0f;

            ProtocoleReseau::TypeCombattantReseau typeHeroPreview = ProtocoleReseau::encoderHeros(gameplay.choixHeros);
            std::string nomHeroCourt = raccourcirNom(getLibelleChoixHeros(gameplay.choixHeros));
            m_apercuCombattant.dessinerCombattantUnique(
                fenetre,
                m_kitUi,
                sf::FloatRect(gaucheContenu, topCartes, largCarte, hautCarte),
                typeHeroPreview,
                "HÉROS",
                nomHeroCourt,
                ApercuCombattant::getStatsCourtesCombattant(typeHeroPreview),
                true
            );

            bool bossAleatoire = (gameplay.choixBoss1v1 == ChoixBoss1v1::Aleatoire);
            ProtocoleReseau::TypeCombattantReseau typeBossPreview = ApercuCombattant::convertirChoixBoss(gameplay.choixBoss1v1);
            std::string nomBossCourt = bossAleatoire ? "Aléatoire" : getLibelleChoixBoss(gameplay.choixBoss1v1);
            m_apercuCombattant.dessinerCombattantUnique(
                fenetre,
                m_kitUi,
                sf::FloatRect(gaucheContenu + largCarte + espacementCartes, topCartes, largCarte, hautCarte),
                typeBossPreview,
                "BOSS 1V1",
                nomBossCourt,
                ApercuCombattant::getStatsCourtesCombattant(typeBossPreview),
                false
            );

            dessinerApercuArene(
                fenetre,
                sf::FloatRect(gaucheContenu + (largCarte + espacementCartes) * 2.0f, topCartes, largCarte, hautCarte),
                gameplay.choixArene,
                "ARÈNE"
            );

            dessinerBoutonRetourBas(4, libelleRetourPrincipal);
        }
        else if (m_pageActuelle == PageMenu::GameplayHeros) {
            std::string labelHeros = m_modeParametresTitre
                ? ("< " + getLibelleChoixHeros(gameplay.choixHeros) + " >")
                : ("[" + getLibelleChoixHeros(gameplay.choixHeros) + "] (Verrouillé)");
            std::string labelMode = m_modeParametresTitre
                ? ("< " + getLibelleModeJeu(gameplay.modeJeu) + " >")
                : ("[" + getLibelleModeJeu(gameplay.modeJeu) + "] (Verrouillé)");

            dessinerCarteAction(0, "Héros Joueur 1", labelHeros, !m_modeParametresTitre);
            dessinerCarteAction(1, "Mode de Jeu (J1 / 1v1)", labelMode, !m_modeParametresTitre || !manette.estConnectee());

            // Grand aperçu centré du Héros sélectionné dans l'espace libre (Y = 276..546)
            ProtocoleReseau::TypeCombattantReseau typeHeroPreview = ProtocoleReseau::encoderHeros(gameplay.choixHeros);
            std::string nomHeroCourt = raccourcirNom(getLibelleChoixHeros(gameplay.choixHeros));
            m_apercuCombattant.dessinerCombattantUnique(
                fenetre,
                m_kitUi,
                sf::FloatRect(centreX - 180.0f, 276.0f, 360.0f, 270.0f),
                typeHeroPreview,
                "APERÇU DU HÉROS",
                nomHeroCourt,
                ApercuCombattant::getStatsCourtesCombattant(typeHeroPreview),
                true
            );

            dessinerBoutonRetourBas(2, "RETOUR AUX RÉGLAGES GAMEPLAY");
        }
        else if (m_pageActuelle == PageMenu::GameplayEnnemi) {
            std::string labelBoss = m_modeParametresTitre
                ? ("< " + getLibelleChoixBoss(gameplay.choixBoss1v1) + " >")
                : ("[" + getLibelleChoixBoss(gameplay.choixBoss1v1) + "] (Verrouillé en match)");
            dessinerCarteAction(0, "Boss 1v1 (3 manches)", labelBoss, !m_modeParametresTitre);

            bool estSel = (m_indexSelection == 1);
            bool estSurvol = (m_indexSurvol == 1);
            bool verrouilleIa = (gameplay.modeJeu != ModeJeu::Solo);
            sf::FloatRect zoneLigne(gaucheContenu, posY, largeurContenu, 41.0f);
            m_kitUi->dessinerLigneOption(fenetre, zoneLigne, estSel, estSurvol, 2.0f);

            float posYTexte = posY + (41.0f - 14.0f * 1.85f) * 0.5f;
            m_kitUi->getPoliceReguliere().dessinerTexte(
                fenetre,
                (estSel ? "> " : "  ") + std::string("IA Ennemi (Solo)"),
                gaucheContenu + 16.0f,
                posYTexte,
                1.85f,
                verrouilleIa ? sf::Color(135, 142, 160) : (estSel ? sf::Color(255, 240, 165) : sf::Color(220, 226, 240))
            );

            sf::FloatRect zoneToggle = m_kitUi->dessinerToggle(
                fenetre,
                droiteContenu - 18.0f,
                posY + 20.5f,
                gameplay.iaEnnemiActive && !verrouilleIa,
                estSurvol || estSel,
                verrouilleIa,
                2.4f
            );

            std::string etatIaTxt = verrouilleIa ? "DÉSACTIVÉE EN 1V1" : (gameplay.iaEnnemiActive ? "ACTIVÉE" : "DÉSACTIVÉE");
            m_kitUi->getPoliceReguliere().dessinerTexteDroite(
                fenetre,
                etatIaTxt,
                zoneToggle.left - 14.0f,
                posYTexte,
                1.8f,
                verrouilleIa ? sf::Color(135, 142, 160) : (gameplay.iaEnnemiActive ? sf::Color(145, 245, 185) : sf::Color(175, 180, 195))
            );
            m_zonesClicOptions.push_back(zoneLigne);
            posY += 45.0f;

            // Grand aperçu centré du Boss sélectionné dans l'espace libre (Y = 276..546)
            bool bossAleatoire = (gameplay.choixBoss1v1 == ChoixBoss1v1::Aleatoire);
            ProtocoleReseau::TypeCombattantReseau typeBossPreview = ApercuCombattant::convertirChoixBoss(gameplay.choixBoss1v1);
            std::string nomBossCourt = bossAleatoire ? "Aléatoire" : getLibelleChoixBoss(gameplay.choixBoss1v1);
            m_apercuCombattant.dessinerCombattantUnique(
                fenetre,
                m_kitUi,
                sf::FloatRect(centreX - 180.0f, 276.0f, 360.0f, 270.0f),
                typeBossPreview,
                "APERÇU DU BOSS",
                nomBossCourt,
                ApercuCombattant::getStatsCourtesCombattant(typeBossPreview),
                false
            );

            dessinerBoutonRetourBas(2, "RETOUR AUX RÉGLAGES GAMEPLAY");
        }
        else if (m_pageActuelle == PageMenu::GameplayMinions) {
            std::string texteMinion = (gameplay.modeMinion == ModeAttributionMinion::Aleatoire)
                ? "Aléatoire (Manche/Boss)"
                : "Fixe (Par Boss)";
            std::string labelMinion = m_modeParametresTitre
                ? ("< " + texteMinion + " >")
                : ("[" + texteMinion + "] (Verrouillé en match)");
            dessinerCarteAction(0, "Attribution Minions", labelMinion, !m_modeParametresTitre);

            {
                bool estSel = (m_indexSelection == 1);
                bool estSurvol = (m_indexSurvol == 1);
                sf::FloatRect zoneLigne(gaucheContenu, posY, largeurContenu, 41.0f);
                m_kitUi->dessinerLigneOption(fenetre, zoneLigne, estSel, estSurvol, 2.0f);

                float posYTexte = posY + (41.0f - 14.0f * 1.85f) * 0.5f;
                m_kitUi->getPoliceReguliere().dessinerTexte(
                    fenetre,
                    (estSel ? "> " : "  ") + std::string("Max Minions à l'écran"),
                    gaucheContenu + 16.0f,
                    posYTexte,
                    1.85f,
                    estSel ? sf::Color(255, 240, 165) : sf::Color(220, 226, 240)
                );

                bool survolMoins = estSurvol && m_zonesStepperMaxEcran.zoneMoins.contains(m_posSouris);
                bool survolPlus = estSurvol && m_zonesStepperMaxEcran.zonePlus.contains(m_posSouris);

                m_zonesStepperMaxEcran = m_kitUi->dessinerStepper(
                    fenetre,
                    droiteContenu - 18.0f,
                    posY + 20.5f,
                    gameplay.maxMinionsEcran,
                    AppConstants::MIN_MINIONS_SIMULTANES,
                    AppConstants::MAX_MINIONS_SIMULTANES_CONFIG,
                    survolMoins,
                    survolPlus,
                    m_clicMaintenu && survolMoins,
                    m_clicMaintenu && survolPlus,
                    2.2f
                );

                m_zonesClicOptions.push_back(zoneLigne);
                posY += 45.0f;
            }

            {
                bool estSel = (m_indexSelection == 2);
                bool estSurvol = (m_indexSurvol == 2);
                sf::FloatRect zoneLigne(gaucheContenu, posY, largeurContenu, 41.0f);
                m_kitUi->dessinerLigneOption(fenetre, zoneLigne, estSel, estSurvol, 2.0f);

                float posYTexte = posY + (41.0f - 14.0f * 1.85f) * 0.5f;
                m_kitUi->getPoliceReguliere().dessinerTexte(
                    fenetre,
                    (estSel ? "> " : "  ") + std::string("Max Minions / manche"),
                    gaucheContenu + 16.0f,
                    posYTexte,
                    1.85f,
                    estSel ? sf::Color(255, 240, 165) : sf::Color(220, 226, 240)
                );

                bool survolMoins = estSurvol && m_zonesStepperMaxManche.zoneMoins.contains(m_posSouris);
                bool survolPlus = estSurvol && m_zonesStepperMaxManche.zonePlus.contains(m_posSouris);

                m_zonesStepperMaxManche = m_kitUi->dessinerStepper(
                    fenetre,
                    droiteContenu - 18.0f,
                    posY + 20.5f,
                    gameplay.maxInvocationsManche,
                    AppConstants::MIN_INVOCATIONS_MANCHE,
                    AppConstants::MAX_INVOCATIONS_MANCHE,
                    survolMoins,
                    survolPlus,
                    m_clicMaintenu && survolMoins,
                    m_clicMaintenu && survolPlus,
                    2.2f
                );

                m_zonesClicOptions.push_back(zoneLigne);
                posY += 45.0f;
            }

            dessinerBoutonRetourBas(3, "RETOUR AUX RÉGLAGES GAMEPLAY");
        }
        else if (m_pageActuelle == PageMenu::ReglagesAudio) {
            int volMus = static_cast<int>(std::round(audio.getVolumeMusique()));
            int volSfx = static_cast<int>(std::round(audio.getVolumeSfxGlobal()));
            IdSon sonSel = static_cast<IdSon>(m_indexSonEqualizer);
            float bal = audio.getBalanceSon(sonSel);
            int balPct = static_cast<int>(std::round(bal * 100.0f));

            auto dessinerLigneSlider = [&](std::size_t idx, const std::string& libelle, float ratio, const std::string& valeurTxt, sf::FloatRect& outPiste) {
                bool estSel = (m_indexSelection == idx);
                bool estSurvol = (m_indexSurvol == static_cast<int>(idx));
                bool enGlissement = (m_indexSliderEnGlissement == static_cast<int>(idx));
                sf::FloatRect zoneLigne(gaucheContenu, posY, largeurContenu, 44.0f);
                m_kitUi->dessinerLigneOption(fenetre, zoneLigne, estSel, estSurvol, 2.0f);

                float posYTexte = posY + (44.0f - 14.0f * 1.85f) * 0.5f;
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
                    valeurTxt,
                    droiteContenu - 16.0f,
                    posYTexte,
                    1.85f,
                    estSel ? sf::Color(150, 235, 255) : sf::Color(200, 212, 235)
                );

                outPiste = m_kitUi->dessinerSlider(
                    fenetre,
                    droiteContenu - 86.0f,
                    posY + 22.0f,
                    250.0f,
                    ratio,
                    estSurvol || estSel,
                    enGlissement,
                    false,
                    2.4f
                );

                m_zonesClicOptions.push_back(zoneLigne);
                posY += 49.0f;
                };

            dessinerLigneSlider(0, "Volume Musique", volMus / 100.0f, std::to_string(volMus) + "%", m_zoneSliderMusique);
            dessinerLigneSlider(1, "Volume SFX Global", volSfx / 100.0f, std::to_string(volSfx) + "%", m_zoneSliderSfx);
            dessinerCarteAction(2, "Effet Sonore", "< " + GestionnaireAudio::getNomSon(sonSel) + " >");
            dessinerLigneSlider(3, "Balance Equalizer", bal / 1.5f, std::to_string(balPct) + "%", m_zoneSliderBalance);
            dessinerBoutonRetourBas(4, libelleRetourPrincipal);
        }
        else {
            for (std::size_t i = 0; i < m_actionsRemappables.size(); ++i) {
                ActionManette act = m_actionsRemappables[i];
                std::string nomAction = GestionnaireManette::getNomAction(act);
                bool estSel = (i == m_indexSelection);
                bool estSurvol = (static_cast<int>(i) == m_indexSurvol);
                const float hLigne = 35.0f;
                sf::FloatRect zoneLigne(gaucheContenu, posY, largeurContenu, hLigne);

                sf::Color teinteLigne = (m_enAttenteRemappage && estSel)
                    ? sf::Color(235, 175, 255, 255)
                    : sf::Color::White;
                m_kitUi->dessinerLigneOption(fenetre, zoneLigne, estSel, estSurvol, 2.0f, teinteLigne);

                const float echelleTxt = 1.75f;
                float posYTexte = posY + (hLigne - 14.0f * echelleTxt) * 0.5f;
                sf::Color colGauche = estSel ? sf::Color(255, 240, 165) : sf::Color(220, 226, 240);

                m_kitUi->getPoliceReguliere().dessinerTexte(
                    fenetre,
                    (estSel ? "> " : "  ") + nomAction,
                    gaucheContenu + 16.0f,
                    posYTexte,
                    echelleTxt,
                    colGauche
                );

                if (m_enAttenteRemappage && estSel) {
                    m_kitUi->getPoliceReguliere().dessinerTexteDroite(
                        fenetre,
                        "[ Appuyez sur un bouton PS4... ]",
                        droiteContenu - 18.0f,
                        posYTexte,
                        echelleTxt,
                        sf::Color(245, 195, 255)
                    );
                }
                else {
                    unsigned int btn = manette.getBoutonPourAction(act);
                    if (!m_kitUi->dessinerIconeBoutonPS4(fenetre, droiteContenu - 20.0f, posY + hLigne * 0.5f, btn, 1.85f)) {
                        m_kitUi->getPoliceReguliere().dessinerTexteDroite(
                            fenetre,
                            "[ " + GestionnaireManette::getNomBoutonPS4(btn) + " ]",
                            droiteContenu - 18.0f,
                            posYTexte,
                            echelleTxt,
                            estSel ? sf::Color(150, 235, 255) : sf::Color(190, 205, 230)
                        );
                    }
                }

                m_zonesClicOptions.push_back(zoneLigne);
                posY += hLigne + 3.0f;
            }
            std::size_t idxReset = m_actionsRemappables.size();
            dessinerCarteAction(idxReset, "Réinitialiser les boutons PS4 par défaut");
            dessinerBoutonRetourBas(idxReset + 1, libelleRetourPrincipal);
        }

        const sf::FloatRect zonePied(centreX - 380.0f, 616.0f, 760.0f, 36.0f);
        m_kitUi->dessinerPanneauEncastre(fenetre, zonePied, 2.0f);
        m_kitUi->getPolicePetite().dessinerTexteCentre(
            fenetre,
            texteAideStr,
            centreX,
            628.0f,
            1.8f,
            sf::Color(180, 195, 220)
        );
        return;
    }

    fenetre.draw(m_panneauPrincipal);

    sf::FloatRect boundsPanneau = m_panneauPrincipal.getGlobalBounds();
    float gaucheContenu = boundsPanneau.left + 44.0f;
    float largeurContenu = boundsPanneau.width - 88.0f;

    sf::Text titre = m_titreMenu;
    sf::Text sousTitre = m_sousTitreMenu;
    titre.setString(titreStr);
    sousTitre.setString(sousTitreStr);
    sousTitre.setFillColor(couleurSousTitre);
    titre.setPosition(gaucheContenu, boundsPanneau.top + 22.0f);
    sousTitre.setPosition(gaucheContenu, boundsPanneau.top + 60.0f);
    fenetre.draw(titre);
    fenetre.draw(sousTitre);

    if (m_pageActuelle == PageMenu::Trophees) {
        m_zonesClicOptions.clear();
        const auto& listeTrophees = trophees.getTrophees();
        float hauteurCarte = (listeTrophees.size() > 4) ? 58.0f : 74.0f;
        float espacementCarte = (listeTrophees.size() > 4) ? 6.0f : 8.0f;

        const float topListe = boundsPanneau.top + 96.0f;
        const float bottomListe = boundsPanneau.top + boundsPanneau.height - 96.0f;
        const sf::FloatRect zoneListe(gaucheContenu, topListe, largeurContenu, bottomListe - topListe);

        float hauteurTotale = 0.0f;
        if (!listeTrophees.empty()) {
            hauteurTotale = static_cast<float>(listeTrophees.size()) * (hauteurCarte + espacementCarte) - espacementCarte;
        }
        m_scrollTropheesMax = std::max(0.0f, hauteurTotale - zoneListe.height);
        m_scrollTrophees = std::clamp(m_scrollTrophees, 0.0f, m_scrollTropheesMax);

        const float largeurBarreScroll = (m_scrollTropheesMax > 0.0f) ? 14.0f : 0.0f;
        const float largeurCarte = largeurContenu - largeurBarreScroll;

        sf::View vueOriginale = fenetre.getView();
        const sf::Vector2f tailleVue = vueOriginale.getSize();
        const sf::FloatRect vpOriginal = vueOriginale.getViewport();

        sf::View vueClip(zoneListe);
        vueClip.setViewport(sf::FloatRect(
            vpOriginal.left + (zoneListe.left / tailleVue.x) * vpOriginal.width,
            vpOriginal.top + (zoneListe.top / tailleVue.y) * vpOriginal.height,
            (zoneListe.width / tailleVue.x) * vpOriginal.width,
            (zoneListe.height / tailleVue.y) * vpOriginal.height
        ));
        fenetre.setView(vueClip);

        float posY = zoneListe.top - m_scrollTrophees;
        for (const auto& t : listeTrophees) {
            if (posY + hauteurCarte >= zoneListe.top && posY <= zoneListe.top + zoneListe.height) {
                sf::RectangleShape carte(sf::Vector2f(largeurCarte, hauteurCarte));
                carte.setPosition(gaucheContenu, posY);
                carte.setFillColor(sf::Color(26, 30, 44, 195));
                carte.setOutlineThickness(1.2f);
                carte.setOutlineColor(t.getPalierActuel() > 0 ? t.getCouleurNiveauActuel() : sf::Color(75, 82, 105));
                fenetre.draw(carte);

                int compteur = t.getCompteur();
                int prochain = t.getProchainPalier();
                std::string progStr = std::to_string(compteur) + (prochain > 0 ? (" / " + std::to_string(prochain)) : " (MAX)");

                sf::Text txtTitre;
                txtTitre.setFont(m_police);
                txtTitre.setCharacterSize(15);
                txtTitre.setStyle(sf::Text::Bold);
                txtTitre.setFillColor(t.getCouleurNiveauActuel());
                txtTitre.setString(t.getTitre() + "  [" + t.getNomNiveauActuel() + "]");
                txtTitre.setPosition(gaucheContenu + 14.0f, posY + 7.0f);
                fenetre.draw(txtTitre);

                sf::Text txtDesc;
                txtDesc.setFont(m_police);
                txtDesc.setCharacterSize(13);
                txtDesc.setFillColor(sf::Color(205, 212, 228));
                txtDesc.setString(t.getDescription() + " : " + progStr);
                txtDesc.setPosition(gaucheContenu + 14.0f, posY + 31.0f);
                fenetre.draw(txtDesc);
            }

            posY += hauteurCarte + espacementCarte;
        }

        fenetre.setView(vueOriginale);

        if (m_scrollTropheesMax > 0.0f) {
            float railX = gaucheContenu + largeurContenu - 8.0f;
            sf::RectangleShape rail(sf::Vector2f(6.0f, zoneListe.height));
            rail.setPosition(railX, zoneListe.top);
            rail.setFillColor(sf::Color(28, 32, 46, 210));
            fenetre.draw(rail);

            float ratioVisible = std::clamp(zoneListe.height / hauteurTotale, 0.1f, 1.0f);
            float hauteurPouce = std::max(28.0f, zoneListe.height * ratioVisible);
            float ratioScroll = m_scrollTrophees / m_scrollTropheesMax;
            float pouceY = zoneListe.top + (zoneListe.height - hauteurPouce) * ratioScroll;

            sf::RectangleShape pouce(sf::Vector2f(6.0f, hauteurPouce));
            pouce.setPosition(railX, pouceY);
            pouce.setFillColor(sf::Color(245, 210, 105, 225));
            fenetre.draw(pouce);
        }

        std::string libelleRetourTrophees = m_accesDirectTropheesTitre
            ? "< Retour a l'ecran titre"
            : libelleRetourPrincipal;

        const float posRetourY = bottomListe + 12.0f;
        sf::RectangleShape fondRetour(sf::Vector2f(largeurContenu, 42.0f));
        fondRetour.setPosition(gaucheContenu, posRetourY);
        fondRetour.setFillColor(sf::Color(55, 75, 115, 210));
        fondRetour.setOutlineThickness(1.5f);
        fondRetour.setOutlineColor(sf::Color(245, 210, 105));
        fenetre.draw(fondRetour);

        sf::Text txtRetour;
        txtRetour.setFont(m_police);
        txtRetour.setCharacterSize(17);
        txtRetour.setFillColor(sf::Color(255, 240, 165));
        txtRetour.setString("> " + libelleRetourTrophees);
        txtRetour.setPosition(gaucheContenu + 14.0f, posRetourY + 8.0f);
        fenetre.draw(txtRetour);

        m_zonesClicOptions.push_back(fondRetour.getGlobalBounds());

        sf::Text aide = m_aideNavigation;
        aide.setString(texteAideStr);
        aide.setPosition(gaucheContenu, boundsPanneau.top + boundsPanneau.height - 30.0f);
        fenetre.draw(aide);
        return;
    }

    std::vector<std::string> lignes;
    std::vector<bool> lignesVerrouillees;

    if (m_pageActuelle == PageMenu::Principal) {
        if (m_modeParametresTitre) {
            std::string suffixeMode = !manette.estConnectee() ? " [Manette requise]" : "";
            lignes = {
                "Mode de Jeu : < " + getLibelleModeJeu(gameplay.modeJeu) + " >" + suffixeMode,
                "Affichage (F11) : " + badgeAffichage,
                "Reglages Gameplay (Heros / Ennemi / Minions / Arene)  >",
                "Reglages Audio  >",
                "Reglages Manette  >",
                "< Retour a l'ecran titre"
            };
            lignesVerrouillees = { !manette.estConnectee(), false, false, false, false, false };
        }
        else {
            lignes = {
                "Reprendre",
                "Recommencer le match (Best of 3)",
                "Affichage (F11) : " + badgeAffichage,
                "Reglages Gameplay (Heros / Ennemi / Minions / Arene)  >",
                "Trophees & Reussites  >",
                "Reglages Audio  >",
                "Reglages Manette  >",
                "Retour a l'ecran titre",
                "Quitter le jeu"
            };
            lignesVerrouillees.assign(lignes.size(), false);
        }
    }
    else if (m_pageActuelle == PageMenu::GameplayHub) {
        std::string labelArene = m_modeParametresTitre
            ? ("< " + getLibelleChoixArene(gameplay.choixArene) + " >")
            : ("[" + getLibelleChoixArene(gameplay.choixArene) + "] (Verrouille)");
        lignes = {
            "Reglages Heros    (" + getLibelleChoixHeros(gameplay.choixHeros) + ")  >",
            "Reglages Ennemi   (Boss 1v1 : " + getLibelleChoixBoss(gameplay.choixBoss1v1) + ")  >",
            "Reglages Minions  (Max " + std::to_string(gameplay.maxMinionsEcran) + " ecran / " + std::to_string(gameplay.maxInvocationsManche) + " manche)  >",
            "Arene du Duel     : " + labelArene,
            libelleRetourPrincipal
        };
        lignesVerrouillees = { false, false, false, !m_modeParametresTitre, false };
    }
    else if (m_pageActuelle == PageMenu::GameplayHeros) {
        std::string labelHeros = m_modeParametresTitre
            ? ("< " + getLibelleChoixHeros(gameplay.choixHeros) + " >")
            : ("[" + getLibelleChoixHeros(gameplay.choixHeros) + "] (Verrouille)");

        std::string labelMode = m_modeParametresTitre
            ? ("< " + getLibelleModeJeu(gameplay.modeJeu) + " >")
            : ("[" + getLibelleModeJeu(gameplay.modeJeu) + "] (Verrouille)");

        lignes = {
            "Heros Joueur 1         : " + labelHeros,
            "Mode de Jeu (J1 / 1v1) : " + labelMode,
            "< Retour aux Reglages Gameplay"
        };
        lignesVerrouillees = {
            !m_modeParametresTitre,
            !m_modeParametresTitre || !manette.estConnectee(),
            false
        };
    }
    else if (m_pageActuelle == PageMenu::GameplayEnnemi) {
        std::string labelBoss = m_modeParametresTitre
            ? ("< " + getLibelleChoixBoss(gameplay.choixBoss1v1) + " >")
            : ("[" + getLibelleChoixBoss(gameplay.choixBoss1v1) + "] (Verrouille en match)");

        std::string labelIa = (gameplay.modeJeu != ModeJeu::Solo)
            ? "[Desactivee en 1v1]"
            : (gameplay.iaEnnemiActive ? "< Activee (ON) >" : "< Desactivee (OFF) >");

        lignes = {
            "Boss 1v1 (3 manches) : " + labelBoss,
            "IA Ennemi (Solo)     : " + labelIa,
            "< Retour aux Reglages Gameplay"
        };
        lignesVerrouillees = {
            !m_modeParametresTitre,
            gameplay.modeJeu != ModeJeu::Solo,
            false
        };
    }
    else if (m_pageActuelle == PageMenu::GameplayMinions) {
        std::string texteMinion = (gameplay.modeMinion == ModeAttributionMinion::Aleatoire)
            ? "Aleatoire (Manche/Boss)"
            : "Fixe (Par Boss)";
        std::string labelMinion = m_modeParametresTitre
            ? ("< " + texteMinion + " >")
            : ("[" + texteMinion + "] (Verrouille en match)");

        lignes = {
            "Attribution Minions  : " + labelMinion,
            "Max Minions a l'ecran: < " + std::to_string(gameplay.maxMinionsEcran) + " simultane(s) >",
            "Max Minions / manche : < " + std::to_string(gameplay.maxInvocationsManche) + " par manche >",
            "< Retour aux Reglages Gameplay"
        };
        lignesVerrouillees = {
            !m_modeParametresTitre,
            false,
            false,
            false
        };
    }
    else if (m_pageActuelle == PageMenu::ReglagesAudio) {
        int volMus = static_cast<int>(std::round(audio.getVolumeMusique()));
        int volSfx = static_cast<int>(std::round(audio.getVolumeSfxGlobal()));
        IdSon sonSel = static_cast<IdSon>(m_indexSonEqualizer);
        float bal = audio.getBalanceSon(sonSel);
        int balPct = static_cast<int>(std::round(bal * 100.0f));

        lignes.push_back("Volume Musique     : " + construireBarreVisuelle(volMus / 100.0f) + " " + std::to_string(volMus) + "%");
        lignes.push_back("Volume SFX Global  : " + construireBarreVisuelle(volSfx / 100.0f) + " " + std::to_string(volSfx) + "%");
        lignes.push_back("Effet Sonore       : < " + GestionnaireAudio::getNomSon(sonSel) + " >");
        lignes.push_back("Balance Equalizer  : " + construireBarreVisuelle(bal / 1.5f) + " " + std::to_string(balPct) + "%");
        lignes.push_back(libelleRetourPrincipal);
        lignesVerrouillees.assign(lignes.size(), false);
    }
    else {
        for (std::size_t i = 0; i < m_actionsRemappables.size(); ++i) {
            ActionManette act = m_actionsRemappables[i];
            std::string nomAction = GestionnaireManette::getNomAction(act);
            while (nomAction.size() < 24) {
                nomAction += ' ';
            }

            if (m_enAttenteRemappage && m_indexSelection == i) {
                lignes.push_back(nomAction + ": [ Appuyez sur un bouton PS4... ]");
            }
            else {
                unsigned int btn = manette.getBoutonPourAction(act);
                lignes.push_back(nomAction + ": [ " + GestionnaireManette::getNomBoutonPS4(btn) + " ]");
            }
        }
        lignes.push_back("Reinitialiser les boutons PS4 par defaut");
        lignes.push_back(libelleRetourPrincipal);
        lignesVerrouillees.assign(lignes.size(), false);
    }

    m_zonesClicOptions.clear();
    float posY = boundsPanneau.top + 98.0f;
    float hauteurLigne = (m_pageActuelle == PageMenu::ReglagesManette) ? 36.0f : 42.0f;
    unsigned int taillePoliceLigne = (m_pageActuelle == PageMenu::ReglagesManette) ? 16 : 17;

    for (std::size_t i = 0; i < lignes.size(); ++i) {
        bool estSelectionnee = (i == m_indexSelection);
        bool estVerrouillee = (i < lignesVerrouillees.size()) && lignesVerrouillees[i];

        sf::RectangleShape fondLigne(sf::Vector2f(largeurContenu, hauteurLigne - 4.0f));
        fondLigne.setPosition(gaucheContenu, posY);
        if (estSelectionnee) {
            fondLigne.setFillColor(m_enAttenteRemappage ? sf::Color(115, 55, 145, 210) : sf::Color(55, 75, 115, 210));
            fondLigne.setOutlineThickness(1.5f);
            fondLigne.setOutlineColor(sf::Color(245, 210, 105));
        }
        else {
            fondLigne.setFillColor(sf::Color(26, 30, 44, 160));
        }
        fenetre.draw(fondLigne);

        sf::Text texteLigne;
        texteLigne.setFont(m_police);
        texteLigne.setCharacterSize(taillePoliceLigne);
        if (estVerrouillee) {
            texteLigne.setFillColor(estSelectionnee ? sf::Color(180, 175, 155) : sf::Color(135, 140, 155));
        }
        else {
            texteLigne.setFillColor(estSelectionnee ? sf::Color(255, 240, 165) : sf::Color(220, 225, 235));
        }
        std::string prefixe = estSelectionnee ? "> " : "  ";
        texteLigne.setString(prefixe + lignes[i]);
        texteLigne.setPosition(gaucheContenu + 14.0f, posY + (hauteurLigne - static_cast<float>(taillePoliceLigne)) * 0.35f);
        fenetre.draw(texteLigne);

        m_zonesClicOptions.push_back(fondLigne.getGlobalBounds());
        posY += hauteurLigne;
    }

    sf::Text aide = m_aideNavigation;
    aide.setString(texteAideStr);
    aide.setPosition(gaucheContenu, boundsPanneau.top + boundsPanneau.height - 30.0f);
    fenetre.draw(aide);
}