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
    , m_indexSonEqualizer(0)
    , m_enAttenteRemappage(false)
    , m_cooldownNavigationManette(0.0f)
{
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

void MenuPause::initialiser(const sf::Font& police) {
    m_police = police;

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
    m_cooldownNavigationManette = 0.20f;
    changerPage(PageMenu::Principal);
}

void MenuPause::ouvrirParametresTitre() {
    m_ouvert = true;
    m_modeParametresTitre = true;
    m_accesDirectTropheesTitre = false;
    m_enAttenteRemappage = false;
    m_cooldownNavigationManette = 0.20f;
    changerPage(PageMenu::Principal);
}

void MenuPause::ouvrirTropheesTitre() {
    m_ouvert = true;
    m_modeParametresTitre = true;
    m_accesDirectTropheesTitre = true;
    m_enAttenteRemappage = false;
    m_cooldownNavigationManette = 0.20f;
    changerPage(PageMenu::Trophees);
}

void MenuPause::fermer() {
    m_ouvert = false;
    m_accesDirectTropheesTitre = false;
    m_enAttenteRemappage = false;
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
    m_enAttenteRemappage = false;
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
        return "Sorciere";
    case ChoixBoss1v1::EvilWizard2:
        return "Sorcier d'Ombre";
    case ChoixBoss1v1::Aleatoire:
    default:
        return "Aleatoire (Match)";
    }
}

std::string MenuPause::getLibelleChoixHeros(TypeHeros heros) {
    switch (heros) {
    case TypeHeros::Guerrier:
        return "Guerrier (Lance & Epee)";
    case TypeHeros::Duelliste:
        return "Duelliste (Lame Cyan)";
    case TypeHeros::HeroKnight:
    default:
        return "Chevalier (Hero Knight)";
    }
}

std::size_t MenuPause::getNombreOptionsPage() const {
    switch (m_pageActuelle) {
    case PageMenu::Principal:
        if (m_modeParametresTitre) {
            return 5;
        }
        return 8;
    case PageMenu::GameplayHub:
        return 4;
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

    if (m_pageActuelle == PageMenu::GameplayHeros) {
        if (m_indexSelection == 0 && m_modeParametresTitre) {
            int val = (static_cast<int>(gameplay.choixHeros) + direction) % 3;
            if (val < 0) {
                val += 3;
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
            int val = (static_cast<int>(gameplay.choixBoss1v1) + direction) % 5;
            if (val < 0) {
                val += 5;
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
                changerPage(PageMenu::GameplayHub);
                return ResultatMenuPause::Rien;
            case 2:
                changerPage(PageMenu::ReglagesAudio);
                return ResultatMenuPause::Rien;
            case 3:
                changerPage(PageMenu::ReglagesManette);
                return ResultatMenuPause::Rien;
            case 4:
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
                changerPage(PageMenu::GameplayHub);
                return ResultatMenuPause::Rien;
            case 3:
                changerPage(PageMenu::Trophees);
                return ResultatMenuPause::Rien;
            case 4:
                changerPage(PageMenu::ReglagesAudio);
                return ResultatMenuPause::Rien;
            case 5:
                changerPage(PageMenu::ReglagesManette);
                return ResultatMenuPause::Rien;
            case 6:
                fermer();
                return ResultatMenuPause::RetourEcranTitre;
            case 7:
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
    ParametresGameplay& gameplay)
{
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

    if (evenement.type == sf::Event::KeyPressed) {
        if (evenement.key.code == sf::Keyboard::Escape || evenement.key.code == sf::Keyboard::P) {
            return revenirEnArriere();
        }
        else if (evenement.key.code == sf::Keyboard::Up || evenement.key.code == sf::Keyboard::W) {
            deplacerSelection(-1);
        }
        else if (evenement.key.code == sf::Keyboard::Down || evenement.key.code == sf::Keyboard::S) {
            deplacerSelection(1);
        }
        else if (evenement.key.code == sf::Keyboard::Left || evenement.key.code == sf::Keyboard::A) {
            ajusterValeurHorizontale(-1, audio, manette, manetteJ2, gameplay);
        }
        else if (evenement.key.code == sf::Keyboard::Right || evenement.key.code == sf::Keyboard::D) {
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
    else if (evenement.type == sf::Event::MouseButtonPressed && evenement.mouseButton.button == sf::Mouse::Left) {
        ResultatMenuPause res = ResultatMenuPause::Rien;
        gererClicSouris(
            sf::Vector2f(static_cast<float>(evenement.mouseButton.x), static_cast<float>(evenement.mouseButton.y)),
            audio,
            manette,
            manetteJ2,
            gameplay,
            res
        );
        return res;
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
            if (m_pageActuelle == PageMenu::ReglagesAudio && (i == 0 || i == 1 || i == 3)) {
                float milieuX = m_zonesClicOptions[i].left + m_zonesClicOptions[i].width * 0.65f;
                ajusterValeurHorizontale(posSouris.x < milieuX ? -1 : 1, audio, manette, manetteJ2, gameplay);
            }
            else {
                outResultat = validerSelection(audio, manette, manetteJ2, gameplay);
            }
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
    if (!m_ouvert || m_enAttenteRemappage) {
        return;
    }

    if (m_cooldownNavigationManette > 0.0f) {
        m_cooldownNavigationManette = std::max(0.0f, m_cooldownNavigationManette - dt);
        return;
    }

    if (!manette.estConnectee()) {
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
    const ParametresGameplay& gameplay) const
{
    if (!m_ouvert) {
        return;
    }

    fenetre.draw(m_voileFond);
    fenetre.draw(m_panneauPrincipal);

    sf::FloatRect boundsPanneau = m_panneauPrincipal.getGlobalBounds();
    float gaucheContenu = boundsPanneau.left + 44.0f;
    float largeurContenu = boundsPanneau.width - 88.0f;

    sf::Text titre = m_titreMenu;
    sf::Text sousTitre = m_sousTitreMenu;

    std::string libelleRetourPrincipal = m_modeParametresTitre ? "< Retour aux Parametres" : "< Retour au menu Pause";
    std::string etatManettes = "Manette 1 : " + std::string(manette.estConnectee() ? "OK" : "Absente") +
        "  |  Manette 2 : " + std::string(manetteJ2.estConnectee() ? "OK" : "Absente");

    if (m_pageActuelle == PageMenu::Principal) {
        if (m_modeParametresTitre) {
            titre.setString("PARAMETRES DU JEU");
            std::string infoDispo1v1 = !manette.estConnectee()
                ? "  (1v1 verrouille : aucune manette)"
                : (!manetteJ2.estConnectee() ? "  (1v1 Clavier+Manette dispo)" : "  (Tous modes 1v1 dispo)");
            sousTitre.setString(etatManettes + infoDispo1v1);
        }
        else {
            titre.setString("JEU EN PAUSE");
            const Trophee* tGlobal = trophees.getTrophee(CategorieTrophee::MinionsGlobal);
            if (tGlobal != nullptr) {
                int prochain = tGlobal->getProchainPalier();
                std::string resume = "Minions elimines (Global) : " + std::to_string(tGlobal->getCompteur());
                if (prochain > 0) {
                    resume += " / " + std::to_string(prochain);
                }
                resume += "  [Rang : " + tGlobal->getNomNiveauActuel() + "]";
                sousTitre.setString(resume);
                if (tGlobal->getPalierActuel() > 0) {
                    sousTitre.setFillColor(tGlobal->getCouleurNiveauActuel());
                }
            }
            else {
                sousTitre.setString("Consultez vos trophees ou ajustez vos reglages");
            }
        }
    }
    else if (m_pageActuelle == PageMenu::GameplayHub) {
        titre.setString("REGLAGES GAMEPLAY");
        sousTitre.setString("Choisissez la categorie a configurer : Heros, Ennemi ou Minions");
    }
    else if (m_pageActuelle == PageMenu::GameplayHeros) {
        titre.setString("GAMEPLAY  -  REGLAGES HEROS");
        sousTitre.setString(m_modeParametresTitre
            ? ("Selection du Heros Joueur 1 et mode des joueurs  (" + etatManettes + ")")
            : "En partie : le Heros actif et le mode sont verrouilles");
    }
    else if (m_pageActuelle == PageMenu::GameplayEnnemi) {
        titre.setString("GAMEPLAY  -  REGLAGES ENNEMI");
        sousTitre.setString(m_modeParametresTitre
            ? "Selection du Boss en 1v1 (conserve sur 3 manches) et comportement IA"
            : "En partie : le Boss actif est verrouille jusqu'a la fin du match");
    }
    else if (m_pageActuelle == PageMenu::GameplayMinions) {
        titre.setString("GAMEPLAY  -  REGLAGES MINIONS");
        sousTitre.setString(m_modeParametresTitre
            ? "Mode d'attribution et quotas d'invocation des minions allies"
            : "En partie : quotas modifiables (Attribution verrouillee en match)");
    }
    else if (m_pageActuelle == PageMenu::Trophees) {
        titre.setString("TROPHEES & REUSSITES");
        sousTitre.setString("Progression par espece de minion, trophee global et exploits d'arene");
    }
    else if (m_pageActuelle == PageMenu::ReglagesAudio) {
        titre.setString("REGLAGES AUDIO & EGALISEUR");
        sousTitre.setString("Ajustez les volumes globaux et l'equilibre individuel de chaque son");
    }
    else {
        titre.setString("REGLAGES MANETTE PS4");
        std::string statutManette = manette.estConnectee() ? "Manette PS4 connectee" : "Aucune manette detectee (branchez votre PS4)";
        sousTitre.setString(statutManette + " - Validez une action pour la remapper");
    }

    titre.setPosition(gaucheContenu, boundsPanneau.top + 22.0f);
    sousTitre.setPosition(gaucheContenu, boundsPanneau.top + 60.0f);
    fenetre.draw(titre);
    fenetre.draw(sousTitre);

    if (m_pageActuelle == PageMenu::Trophees) {
        m_zonesClicOptions.clear();
        float posY = boundsPanneau.top + 96.0f;
        const auto& listeTrophees = trophees.getTrophees();
        float hauteurCarte = (listeTrophees.size() > 4) ? 58.0f : 74.0f;
        float espacementCarte = (listeTrophees.size() > 4) ? 64.0f : 82.0f;

        for (const auto& t : listeTrophees) {
            sf::RectangleShape carte(sf::Vector2f(largeurContenu, hauteurCarte));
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

            posY += espacementCarte;
        }

        std::string libelleRetourTrophees = m_accesDirectTropheesTitre
            ? "< Retour a l'ecran titre"
            : libelleRetourPrincipal;

        sf::RectangleShape fondRetour(sf::Vector2f(largeurContenu, 42.0f));
        fondRetour.setPosition(gaucheContenu, posY + 4.0f);
        fondRetour.setFillColor(sf::Color(55, 75, 115, 210));
        fondRetour.setOutlineThickness(1.5f);
        fondRetour.setOutlineColor(sf::Color(245, 210, 105));
        fenetre.draw(fondRetour);

        sf::Text txtRetour;
        txtRetour.setFont(m_police);
        txtRetour.setCharacterSize(17);
        txtRetour.setFillColor(sf::Color(255, 240, 165));
        txtRetour.setString("> " + libelleRetourTrophees);
        txtRetour.setPosition(gaucheContenu + 14.0f, posY + 12.0f);
        fenetre.draw(txtRetour);

        m_zonesClicOptions.push_back(fondRetour.getGlobalBounds());

        sf::Text aide = m_aideNavigation;
        aide.setString("Entree / Croix / Echap / Rond : Retour");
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
                "Reglages Gameplay (Heros / Ennemi / Minions)  >",
                "Reglages Audio  >",
                "Reglages Manette  >",
                "< Retour a l'ecran titre"
            };
            lignesVerrouillees = { !manette.estConnectee(), false, false, false, false };
        }
        else {
            lignes = {
                "Reprendre",
                "Recommencer le match (Best of 3)",
                "Reglages Gameplay (Heros / Ennemi / Minions)  >",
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
        lignes = {
            "Reglages Heros    (" + getLibelleChoixHeros(gameplay.choixHeros) + ")  >",
            "Reglages Ennemi   (Boss 1v1 : " + getLibelleChoixBoss(gameplay.choixBoss1v1) + ")  >",
            "Reglages Minions  (Max " + std::to_string(gameplay.maxMinionsEcran) + " ecran / " + std::to_string(gameplay.maxInvocationsManche) + " manche)  >",
            libelleRetourPrincipal
        };
        lignesVerrouillees.assign(lignes.size(), false);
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

        std::string labelMaxEcran = "< " + std::to_string(gameplay.maxMinionsEcran) + " simultane(s) >";
        std::string labelMaxManche = "< " + std::to_string(gameplay.maxInvocationsManche) + " par manche >";

        lignes = {
            "Attribution Minions  : " + labelMinion,
            "Max Minions a l'ecran: " + labelMaxEcran,
            "Max Minions / manche : " + labelMaxManche,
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
    if (m_pageActuelle == PageMenu::ReglagesAudio) {
        aide.setString("Haut/Bas : Choisir | Gauche/Droite : Regler / Changer son | Entree/Croix : Ecouter | Echap/Rond : Retour");
    }
    else if (m_pageActuelle == PageMenu::ReglagesManette) {
        aide.setString("Haut/Bas : Choisir | Entree/Croix : Remapper le bouton | Echap/Rond : Retour");
    }
    else if (m_pageActuelle == PageMenu::GameplayHeros ||
        m_pageActuelle == PageMenu::GameplayEnnemi ||
        m_pageActuelle == PageMenu::GameplayMinions) {
        aide.setString("Haut/Bas : Choisir | Gauche/Droite/Entree : Ajuster | Echap/Rond : Retour");
    }
    else if (m_pageActuelle == PageMenu::GameplayHub) {
        aide.setString("Haut/Bas : Choisir categorie | Entree/Croix : Ouvrir | Echap/Rond : Retour");
    }
    else if (m_modeParametresTitre) {
        aide.setString("Haut/Bas : Choisir | Gauche/Droite : Mode de jeu | Entree/Croix : Valider | Echap/Rond : Retour");
    }
    else {
        aide.setString("Haut/Bas : Choisir | Entree/Croix : Valider | Echap / P / Options : Reprendre");
    }
    aide.setPosition(gaucheContenu, boundsPanneau.top + boundsPanneau.height - 30.0f);
    fenetre.draw(aide);
}