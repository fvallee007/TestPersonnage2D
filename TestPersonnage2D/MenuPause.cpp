#include "MenuPause.h"
#include "AppConstants.h"
#include <algorithm>
#include <cmath>
#include <sstream>
#include <iomanip>

MenuPause::MenuPause()
    : m_ouvert(false)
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

    m_panneauPrincipal.setSize(sf::Vector2f(760.0f, 540.0f));
    m_panneauPrincipal.setPosition(
        (static_cast<float>(AppConstants::LARGEUR_FENETRE) - 760.0f) / 2.0f,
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
    m_enAttenteRemappage = false;
    m_cooldownNavigationManette = 0.20f;
    changerPage(PageMenu::Principal);
}

void MenuPause::fermer() {
    m_ouvert = false;
    m_enAttenteRemappage = false;
}

bool MenuPause::estOuvert() const {
    return m_ouvert;
}

void MenuPause::changerPage(PageMenu nouvellePage) {
    m_pageActuelle = nouvellePage;
    m_indexSelection = 0;
    m_enAttenteRemappage = false;
}

std::size_t MenuPause::getNombreOptionsPage() const {
    switch (m_pageActuelle) {
    case PageMenu::Principal:
        // Reprendre, Recommencer match, Mode Minions, Trophees & Reussites, Reglages Audio, Reglages Manette, Ecran Titre, Quitter
        return 8;
    case PageMenu::Trophees:
        // Retour au menu Pause
        return 1;
    case PageMenu::ReglagesAudio:
        // Volume Musique, Volume SFX Global, Selection Son Equalizer, Balance Son, Retour
        return 5;
    case PageMenu::ReglagesManette:
        // Les 7 actions remappables + Reinitialiser par defaut + Retour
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

void MenuPause::ajusterValeurHorizontale(int direction, GestionnaireAudio& audio, ModeAttributionMinion& modeMinion) {
    if (m_pageActuelle == PageMenu::Principal && m_indexSelection == 2) {
        modeMinion = (modeMinion == ModeAttributionMinion::Fixe)
            ? ModeAttributionMinion::Aleatoire
            : ModeAttributionMinion::Fixe;
        audio.jouerSon(IdSon::ParadeBouclier);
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

ResultatMenuPause MenuPause::validerSelection(GestionnaireAudio& audio, GestionnaireManette& manette, ModeAttributionMinion& modeMinion) {
    if (m_pageActuelle == PageMenu::Principal) {
        switch (m_indexSelection) {
        case 0:
            fermer();
            return ResultatMenuPause::ReprendreDuel;
        case 1:
            fermer();
            return ResultatMenuPause::RecommencerDuel;
        case 2:
            modeMinion = (modeMinion == ModeAttributionMinion::Fixe)
                ? ModeAttributionMinion::Aleatoire
                : ModeAttributionMinion::Fixe;
            audio.jouerSon(IdSon::ParadeBouclier);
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
    else if (m_pageActuelle == PageMenu::Trophees) {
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

ResultatMenuPause MenuPause::traiterEvenement(const sf::Event& evenement, GestionnaireAudio& audio, GestionnaireManette& manette, ModeAttributionMinion& modeMinion) {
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

    if (evenement.type == sf::Event::KeyPressed) {
        if (evenement.key.code == sf::Keyboard::Escape || evenement.key.code == sf::Keyboard::P) {
            if (m_pageActuelle == PageMenu::Principal) {
                fermer();
                return ResultatMenuPause::ReprendreDuel;
            }
            else {
                changerPage(PageMenu::Principal);
                return ResultatMenuPause::Rien;
            }
        }
        else if (evenement.key.code == sf::Keyboard::Up || evenement.key.code == sf::Keyboard::W) {
            deplacerSelection(-1);
        }
        else if (evenement.key.code == sf::Keyboard::Down || evenement.key.code == sf::Keyboard::S) {
            deplacerSelection(1);
        }
        else if (evenement.key.code == sf::Keyboard::Left || evenement.key.code == sf::Keyboard::A) {
            ajusterValeurHorizontale(-1, audio, modeMinion);
        }
        else if (evenement.key.code == sf::Keyboard::Right || evenement.key.code == sf::Keyboard::D) {
            ajusterValeurHorizontale(1, audio, modeMinion);
        }
        else if (evenement.key.code == sf::Keyboard::Enter || evenement.key.code == sf::Keyboard::Space) {
            return validerSelection(audio, manette, modeMinion);
        }
    }
    else if (evenement.type == sf::Event::JoystickButtonPressed) {
        unsigned int bouton = evenement.joystickButton.button;
        if (bouton == manette.getBoutonPourAction(ActionManette::Pause)) {
            fermer();
            return ResultatMenuPause::ReprendreDuel;
        }
        else if (bouton == AppConstants::PS4_BOUTON_CROIX) {
            return validerSelection(audio, manette, modeMinion);
        }
        else if (bouton == AppConstants::PS4_BOUTON_ROND) {
            if (m_pageActuelle == PageMenu::Principal) {
                fermer();
                return ResultatMenuPause::ReprendreDuel;
            }
            else {
                changerPage(PageMenu::Principal);
                return ResultatMenuPause::Rien;
            }
        }
    }
    else if (evenement.type == sf::Event::MouseButtonPressed && evenement.mouseButton.button == sf::Mouse::Left) {
        ResultatMenuPause res = ResultatMenuPause::Rien;
        gererClicSouris(
            sf::Vector2f(static_cast<float>(evenement.mouseButton.x), static_cast<float>(evenement.mouseButton.y)),
            audio,
            manette,
            modeMinion,
            res
        );
        return res;
    }

    return ResultatMenuPause::Rien;
}

void MenuPause::gererClicSouris(const sf::Vector2f& posSouris, GestionnaireAudio& audio, GestionnaireManette& manette, ModeAttributionMinion& modeMinion, ResultatMenuPause& outResultat) {
    for (std::size_t i = 0; i < m_zonesClicOptions.size(); ++i) {
        if (m_zonesClicOptions[i].contains(posSouris)) {
            m_indexSelection = i;
            if (m_pageActuelle == PageMenu::ReglagesAudio && (i == 0 || i == 1 || i == 3)) {
                float milieuX = m_zonesClicOptions[i].left + m_zonesClicOptions[i].width * 0.65f;
                ajusterValeurHorizontale(posSouris.x < milieuX ? -1 : 1, audio, modeMinion);
            }
            else {
                outResultat = validerSelection(audio, manette, modeMinion);
            }
            return;
        }
    }
}

void MenuPause::mettreAJour(float dt, GestionnaireAudio& audio, const GestionnaireManette& manette, ModeAttributionMinion& modeMinion) {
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
        ajusterValeurHorizontale(-1, audio, modeMinion);
        m_cooldownNavigationManette = 0.16f;
    }
    else if (manette.estDroiteMaintenu()) {
        ajusterValeurHorizontale(1, audio, modeMinion);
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

void MenuPause::dessiner(sf::RenderWindow& fenetre, const GestionnaireAudio& audio, const GestionnaireManette& manette, const GestionnaireTrophees& trophees, ModeAttributionMinion modeMinion) const {
    if (!m_ouvert) {
        return;
    }

    fenetre.draw(m_voileFond);
    fenetre.draw(m_panneauPrincipal);

    sf::FloatRect boundsPanneau = m_panneauPrincipal.getGlobalBounds();
    float gaucheContenu = boundsPanneau.left + 48.0f;
    float largeurContenu = boundsPanneau.width - 96.0f;

    sf::Text titre = m_titreMenu;
    sf::Text sousTitre = m_sousTitreMenu;

    if (m_pageActuelle == PageMenu::Principal) {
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
        txtRetour.setString("> < Retour au menu Pause");
        txtRetour.setPosition(gaucheContenu + 14.0f, posY + 12.0f);
        fenetre.draw(txtRetour);

        m_zonesClicOptions.push_back(fondRetour.getGlobalBounds());

        sf::Text aide = m_aideNavigation;
        aide.setString("Entree / Croix / Echap / Rond : Retour au menu Pause");
        aide.setPosition(gaucheContenu, boundsPanneau.top + boundsPanneau.height - 30.0f);
        fenetre.draw(aide);
        return;
    }

    std::vector<std::string> lignes;
    if (m_pageActuelle == PageMenu::Principal) {
        std::string labelMode = (modeMinion == ModeAttributionMinion::Aleatoire)
            ? "< Aleatoire (Manche/Boss) >"
            : "< Fixe (Par Boss) >";

        lignes = {
            "Reprendre",
            "Recommencer le match (Best of 3)",
            "Attribution Minions : " + labelMode,
            "Trophees & Reussites  >",
            "Reglages Audio  >",
            "Reglages Manette  >",
            "Retour a l'ecran titre",
            "Quitter le jeu"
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
        lignes.push_back("< Retour au menu Pause");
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
        lignes.push_back("< Retour au menu Pause");
    }

    m_zonesClicOptions.clear();
    float posY = boundsPanneau.top + 98.0f;
    float hauteurLigne = (m_pageActuelle == PageMenu::ReglagesManette) ? 36.0f : 42.0f;
    unsigned int taillePoliceLigne = (m_pageActuelle == PageMenu::ReglagesManette) ? 16 : 17;

    for (std::size_t i = 0; i < lignes.size(); ++i) {
        bool estSelectionnee = (i == m_indexSelection);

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
        texteLigne.setFillColor(estSelectionnee ? sf::Color(255, 240, 165) : sf::Color(220, 225, 235));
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
    else {
        aide.setString("Haut/Bas : Choisir | Gauche/Droite/Entree : Mode Minions | Echap / P / Options : Reprendre");
    }
    aide.setPosition(gaucheContenu, boundsPanneau.top + boundsPanneau.height - 30.0f);
    fenetre.draw(aide);
}