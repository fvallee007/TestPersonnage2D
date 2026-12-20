#include "MenuSalonEnLigne.h"
#include "AppConstants.h"
#include <algorithm>

MenuSalonEnLigne::MenuSalonEnLigne()
    : m_indexSelection(0)
    , m_indexSurvol(-1)
    , m_clicMaintenu(false)
    , m_saisieIpActive(false)
    , m_posSouris(0.0f, 0.0f)
{
}

void MenuSalonEnLigne::reinitialiserOuverture(const std::string& messageNotification) {
    (void)messageNotification;
    m_indexSelection = 0;
    m_indexSurvol = -1;
    m_clicMaintenu = false;
    m_saisieIpActive = false;
}

ActionMenuSalonEnLigne MenuSalonEnLigne::validerOption(bool estClient, int& outDirection) {
    m_clicMaintenu = false;
    outDirection = 1;

    if (m_indexSelection == 0) {
        return ActionMenuSalonEnLigne::DemarrerHote;
    }
    if (m_indexSelection == 1) {
        return ActionMenuSalonEnLigne::ConnecterClient;
    }
    if (m_indexSelection == 2) {
        return ActionMenuSalonEnLigne::CyclerCombattant;
    }
    if (m_indexSelection == 3) {
        return estClient ? ActionMenuSalonEnLigne::Aucune : ActionMenuSalonEnLigne::TirerMinionsDistincts;
    }
    if (m_indexSelection == 4) {
        return estClient ? ActionMenuSalonEnLigne::Aucune : ActionMenuSalonEnLigne::ModifierMaxMinionsEcran;
    }
    if (m_indexSelection == 5) {
        return estClient ? ActionMenuSalonEnLigne::Aucune : ActionMenuSalonEnLigne::ModifierMaxInvocationsManche;
    }
    if (m_indexSelection == 6) {
        return ActionMenuSalonEnLigne::LancerMatchEnLigne;
    }
    return ActionMenuSalonEnLigne::FermerEtRetourTitre;
}

ActionMenuSalonEnLigne MenuSalonEnLigne::traiterEvenement(
    const sf::Event& evenement,
    const sf::Vector2f& posSourisLogique,
    bool estClient,
    std::string& ipSaisieInOut,
    int& outDirection)
{
    constexpr std::size_t NB_OPTIONS_SALON = 8;
    outDirection = 0;

    if (evenement.type == sf::Event::TextEntered && m_saisieIpActive) {
        sf::Uint32 u = evenement.text.unicode;
        if (u == 8) {
            if (!ipSaisieInOut.empty()) {
                ipSaisieInOut.pop_back();
            }
        }
        else if ((u >= '0' && u <= '9') || u == '.') {
            if (ipSaisieInOut.size() < 15) {
                ipSaisieInOut.push_back(static_cast<char>(u));
            }
        }
        return ActionMenuSalonEnLigne::Aucune;
    }

    if (evenement.type == sf::Event::KeyPressed) {
        if (m_saisieIpActive) {
            if (evenement.key.code == sf::Keyboard::Enter || evenement.key.code == sf::Keyboard::Escape) {
                m_saisieIpActive = false;
            }
            return ActionMenuSalonEnLigne::Aucune;
        }

        if (evenement.key.code == sf::Keyboard::Up || evenement.key.code == sf::Keyboard::W) {
            m_indexSelection = (m_indexSelection == 0) ? (NB_OPTIONS_SALON - 1) : (m_indexSelection - 1);
            m_indexSurvol = -1;
        }
        else if (evenement.key.code == sf::Keyboard::Down || evenement.key.code == sf::Keyboard::S) {
            m_indexSelection = (m_indexSelection + 1) % NB_OPTIONS_SALON;
            m_indexSurvol = -1;
        }
        else if (evenement.key.code == sf::Keyboard::Left || evenement.key.code == sf::Keyboard::A) {
            outDirection = -1;
            if (m_indexSelection == 2) return ActionMenuSalonEnLigne::CyclerCombattant;
            if (m_indexSelection == 3 && !estClient) return ActionMenuSalonEnLigne::TirerMinionsDistincts;
            if (m_indexSelection == 4 && !estClient) return ActionMenuSalonEnLigne::ModifierMaxMinionsEcran;
            if (m_indexSelection == 5 && !estClient) return ActionMenuSalonEnLigne::ModifierMaxInvocationsManche;
        }
        else if (evenement.key.code == sf::Keyboard::Right || evenement.key.code == sf::Keyboard::D) {
            outDirection = 1;
            if (m_indexSelection == 2) return ActionMenuSalonEnLigne::CyclerCombattant;
            if (m_indexSelection == 3 && !estClient) return ActionMenuSalonEnLigne::TirerMinionsDistincts;
            if (m_indexSelection == 4 && !estClient) return ActionMenuSalonEnLigne::ModifierMaxMinionsEcran;
            if (m_indexSelection == 5 && !estClient) return ActionMenuSalonEnLigne::ModifierMaxInvocationsManche;
        }
        else if (evenement.key.code == sf::Keyboard::Tab && m_indexSelection == 1) {
            m_saisieIpActive = !m_saisieIpActive;
        }
        else if (evenement.key.code == sf::Keyboard::Enter || evenement.key.code == sf::Keyboard::Space) {
            return validerOption(estClient, outDirection);
        }
        else if (evenement.key.code == sf::Keyboard::Escape) {
            return ActionMenuSalonEnLigne::FermerEtRetourTitre;
        }
    }
    else if (evenement.type == sf::Event::JoystickButtonPressed) {
        unsigned int btn = evenement.joystickButton.button;
        if (btn == AppConstants::PS4_BOUTON_CROIX) {
            return validerOption(estClient, outDirection);
        }
        else if (btn == AppConstants::PS4_BOUTON_ROND) {
            return ActionMenuSalonEnLigne::FermerEtRetourTitre;
        }
    }
    else if (evenement.type == sf::Event::MouseMoved) {
        m_posSouris = posSourisLogique;
        m_indexSurvol = -1;
        for (std::size_t i = 0; i < m_zonesClic.size(); ++i) {
            if (m_zonesClic[i].contains(m_posSouris)) {
                m_indexSurvol = static_cast<int>(i);
                if (!m_saisieIpActive) {
                    m_indexSelection = i;
                }
                break;
            }
        }
    }
    else if (evenement.type == sf::Event::MouseButtonPressed && evenement.mouseButton.button == sf::Mouse::Left) {
        sf::Vector2f posSouris = posSourisLogique;
        m_posSouris = posSouris;
        m_saisieIpActive = false;

        for (std::size_t i = 0; i < m_zonesClic.size(); ++i) {
            if (m_zonesClic[i].contains(posSouris)) {
                m_indexSelection = i;
                m_indexSurvol = static_cast<int>(i);
                m_clicMaintenu = true;

                if (i == 1) {
                    if (m_zoneChampIp.contains(posSouris)) {
                        m_saisieIpActive = true;
                        m_clicMaintenu = false;
                    }
                }
                else if (i == 4) {
                    if (m_zonesStepperMaxEcran.zoneMoins.contains(posSouris)) {
                        outDirection = -1;
                    }
                    else if (m_zonesStepperMaxEcran.zonePlus.contains(posSouris)) {
                        outDirection = 1;
                    }
                    else {
                        float milieuX = m_zonesClic[i].left + m_zonesClic[i].width * 0.65f;
                        outDirection = (posSouris.x < milieuX) ? -1 : 1;
                    }
                    return estClient ? ActionMenuSalonEnLigne::Aucune : ActionMenuSalonEnLigne::ModifierMaxMinionsEcran;
                }
                else if (i == 5) {
                    if (m_zonesStepperMaxManche.zoneMoins.contains(posSouris)) {
                        outDirection = -1;
                    }
                    else if (m_zonesStepperMaxManche.zonePlus.contains(posSouris)) {
                        outDirection = 1;
                    }
                    else {
                        float milieuX = m_zonesClic[i].left + m_zonesClic[i].width * 0.65f;
                        outDirection = (posSouris.x < milieuX) ? -1 : 1;
                    }
                    return estClient ? ActionMenuSalonEnLigne::Aucune : ActionMenuSalonEnLigne::ModifierMaxInvocationsManche;
                }
                else if (i == 2 || i == 3) {
                    float milieuX = m_zonesClic[i].left + m_zonesClic[i].width * 0.65f;
                    outDirection = (posSouris.x < milieuX) ? -1 : 1;
                    if (i == 2) return ActionMenuSalonEnLigne::CyclerCombattant;
                    return estClient ? ActionMenuSalonEnLigne::Aucune : ActionMenuSalonEnLigne::TirerMinionsDistincts;
                }
                break;
            }
        }
    }
    else if (evenement.type == sf::Event::MouseButtonReleased && evenement.mouseButton.button == sf::Mouse::Left) {
        bool etaitMaintenu = m_clicMaintenu;
        m_clicMaintenu = false;
        if (etaitMaintenu) {
            sf::Vector2f posSouris = posSourisLogique;
            if ((m_indexSelection == 0 || m_indexSelection == 1 || m_indexSelection >= 6) &&
                m_indexSelection < m_zonesClic.size() &&
                m_zonesClic[m_indexSelection].contains(posSouris)) {
                return validerOption(estClient, outDirection);
            }
        }
    }

    return ActionMenuSalonEnLigne::Aucune;
}

void MenuSalonEnLigne::dessiner(sf::RenderWindow& fenetre, const ContexteSalonEnLigne& ctx) const {
    if (ctx.voileFond != nullptr) {
        fenetre.draw(*ctx.voileFond);
    }

    if (ctx.kitUi == nullptr || !ctx.kitUi->estInitialisee() || ctx.reseau == nullptr) {
        return;
    }

    const InterfacePixel& kitUi = *ctx.kitUi;
    const GestionnaireReseau& reseau = *ctx.reseau;
    const float centreX = static_cast<float>(AppConstants::LARGEUR_FENETRE) * 0.5f;

    const sf::FloatRect zonePanneau(centreX - 595.0f, 52.0f, 1190.0f, 616.0f);
    kitUi.dessinerPanneauPierre(fenetre, zonePanneau, 3.0f, true);
    kitUi.dessinerOrnementsCoins(fenetre, zonePanneau, 3.0f, 8.0f);

    if (!reseau.estPairConnecte() || reseau.getRole() == RoleReseauJcj::Client) {
        kitUi.dessinerBanniereHud(fenetre, TypeBanniereHud::Loading, centreX, 16.0f, 1.85f);
    }

    kitUi.dessinerRubanEntete(fenetre, centreX, 32.0f, 820.0f, 3.1f);
    kitUi.getPoliceTitre().dessinerTexteCentre(
        fenetre,
        "SALON EN LIGNE JCJ  -  IP DIRECTE",
        centreX,
        46.0f,
        1.85f,
        sf::Color(145, 225, 255)
    );

    kitUi.dessinerSeparateur(fenetre, centreX, 118.0f, 1040.0f, 2.5f);

    std::string texteStatut = "Statut : " + reseau.getDernierStatut() + "  |  " + ctx.messageNotification;
    kitUi.getPoliceReguliere().dessinerTexteCentre(
        fenetre,
        texteStatut,
        centreX,
        135.0f,
        1.75f,
        reseau.estPairConnecte() ? sf::Color(140, 255, 165) : sf::Color(255, 215, 125)
    );

    kitUi.dessinerSeparateur(fenetre, centreX, 162.0f, 1040.0f, 2.5f);

    bool estClient = (reseau.getRole() == RoleReseauJcj::Client);
    ProtocoleReseau::TypeCombattantReseau monCombattant = estClient ? ctx.combattantClient : ctx.combattantHote;
    ProtocoleReseau::TypeCombattantReseau autreCombattant = estClient ? ctx.combattantHote : ctx.combattantClient;

    m_zonesClic.clear();
    const float gaucheContenu = zonePanneau.left + 36.0f;
    const float largeurContenu = 740.0f;
    const float droiteContenu = gaucheContenu + largeurContenu;
    float posY = 178.0f;
    const float hauteurLigne = 41.0f;
    const float espacementLigne = 4.0f;

    if (ctx.apercu != nullptr) {
        const sf::FloatRect zoneApercu(droiteContenu + 22.0f, 178.0f, zonePanneau.left + zonePanneau.width - 36.0f - (droiteContenu + 22.0f), 320.0f);
        auto raccourcirLibelle = [](const std::string& libelle) -> std::string {
            std::size_t posPar = libelle.find(" (");
            return (posPar != std::string::npos) ? libelle.substr(0, posPar) : libelle;
            };

        ctx.apercu->dessinerFaceAFace(
            fenetre,
            &kitUi,
            zoneApercu,
            monCombattant,
            "MOI",
            raccourcirLibelle(ctx.libelleCombattantMoi),
            autreCombattant,
            false,
            "ADVERSAIRE",
            raccourcirLibelle(ctx.libelleCombattantAutre)
        );
    }

    {
        bool estSel = (m_indexSelection == 0);
        bool estSurvol = (m_indexSurvol == 0);
        sf::FloatRect zoneLigne(gaucheContenu, posY, largeurContenu, hauteurLigne);
        kitUi.dessinerLigneOption(fenetre, zoneLigne, estSel, estSurvol, 2.0f);

        float posYTexte = posY + (hauteurLigne - 14.0f * 1.85f) * 0.5f;
        kitUi.getPoliceReguliere().dessinerTexte(
            fenetre,
            (estSel ? "> " : "  ") + std::string("1. Créer une partie (Hôte)"),
            gaucheContenu + 16.0f,
            posYTexte,
            1.85f,
            estSel ? sf::Color(255, 240, 165) : sf::Color(220, 226, 240)
        );

        std::string ipLocaleStr = "IP Locale : " + GestionnaireReseau::getAdresseLocale() + ":" + std::to_string(ctx.portSaisi);
        kitUi.getPoliceReguliere().dessinerTexteDroite(
            fenetre,
            ipLocaleStr,
            droiteContenu - 18.0f,
            posYTexte,
            1.8f,
            sf::Color(145, 225, 255)
        );

        m_zonesClic.push_back(zoneLigne);
        posY += hauteurLigne + espacementLigne;
    }

    {
        bool estSel = (m_indexSelection == 1);
        bool estSurvol = (m_indexSurvol == 1);
        sf::FloatRect zoneLigne(gaucheContenu, posY, largeurContenu, hauteurLigne);
        kitUi.dessinerLigneOption(fenetre, zoneLigne, estSel, estSurvol, 2.0f);

        float posYTexte = posY + (hauteurLigne - 14.0f * 1.85f) * 0.5f;
        kitUi.getPoliceReguliere().dessinerTexte(
            fenetre,
            (estSel ? "> " : "  ") + std::string("2. Rejoindre une partie"),
            gaucheContenu + 16.0f,
            posYTexte,
            1.85f,
            estSel ? sf::Color(255, 240, 165) : sf::Color(220, 226, 240)
        );

        m_zoneChampIp = kitUi.dessinerChampTexte(
            fenetre,
            droiteContenu - 16.0f,
            posY + hauteurLigne * 0.5f,
            220.0f,
            32.0f,
            ctx.ipSaisie,
            m_saisieIpActive,
            false,
            false,
            ctx.horlogeUiSec,
            2.0f
        );

        kitUi.getPolicePetite().dessinerTexteDroite(
            fenetre,
            m_saisieIpActive ? "Entrée : valider IP" : "IP Hôte :",
            m_zoneChampIp.left - 12.0f,
            posY + (hauteurLigne - 11.0f * 1.75f) * 0.5f,
            1.75f,
            m_saisieIpActive ? sf::Color(150, 240, 255) : sf::Color(175, 190, 215)
        );

        m_zonesClic.push_back(zoneLigne);
        posY += hauteurLigne + espacementLigne;
    }

    {
        bool estSel = (m_indexSelection == 2);
        bool estSurvol = (m_indexSurvol == 2);
        sf::FloatRect zoneLigne(gaucheContenu, posY, largeurContenu, hauteurLigne);
        kitUi.dessinerLigneOption(fenetre, zoneLigne, estSel, estSurvol, 2.0f);

        float posYTexte = posY + (hauteurLigne - 14.0f * 1.85f) * 0.5f;
        kitUi.getPoliceReguliere().dessinerTexte(
            fenetre,
            (estSel ? "> " : "  ") + std::string("3. Mon Combattant"),
            gaucheContenu + 16.0f,
            posYTexte,
            1.85f,
            estSel ? sf::Color(255, 240, 165) : sf::Color(220, 226, 240)
        );

        std::string valeurCombattant = "< " + ctx.libelleCombattantMoi + " >";
        kitUi.getPoliceReguliere().dessinerTexteDroite(
            fenetre,
            valeurCombattant,
            droiteContenu - 18.0f,
            posYTexte,
            1.75f,
            estSel ? sf::Color(150, 235, 255) : sf::Color(190, 205, 230)
        );

        m_zonesClic.push_back(zoneLigne);
        posY += hauteurLigne + espacementLigne;
    }

    {
        bool estSel = (m_indexSelection == 3);
        bool estSurvol = (m_indexSurvol == 3);
        sf::FloatRect zoneLigne(gaucheContenu, posY, largeurContenu, hauteurLigne);
        kitUi.dessinerLigneOption(fenetre, zoneLigne, estSel, estSurvol, 2.0f);

        float posYTexte = posY + (hauteurLigne - 14.0f * 1.85f) * 0.5f;
        kitUi.getPoliceReguliere().dessinerTexte(
            fenetre,
            (estSel ? "> " : "  ") + std::string("4. Minions Aléatoires"),
            gaucheContenu + 16.0f,
            posYTexte,
            1.85f,
            estSel ? sf::Color(255, 240, 165) : sf::Color(220, 226, 240)
        );

        std::string valeurMinions = "Moi [" + ctx.libelleMinionMoi + "]  vs  Adv [" + ctx.libelleMinionAutre + "]";
        kitUi.getPoliceReguliere().dessinerTexteDroite(
            fenetre,
            valeurMinions,
            droiteContenu - 18.0f,
            posYTexte,
            1.8f,
            estSel ? sf::Color(150, 235, 255) : sf::Color(190, 205, 230)
        );

        m_zonesClic.push_back(zoneLigne);
        posY += hauteurLigne + espacementLigne;
    }

    {
        bool estSel = (m_indexSelection == 4);
        bool estSurvol = (m_indexSurvol == 4);
        sf::FloatRect zoneLigne(gaucheContenu, posY, largeurContenu, hauteurLigne);
        kitUi.dessinerLigneOption(fenetre, zoneLigne, estSel, estSurvol, 2.0f);

        float posYTexte = posY + (hauteurLigne - 14.0f * 1.85f) * 0.5f;
        kitUi.getPoliceReguliere().dessinerTexte(
            fenetre,
            (estSel ? "> " : "  ") + std::string("5. Max Minions à l'écran"),
            gaucheContenu + 16.0f,
            posYTexte,
            1.85f,
            estSel ? sf::Color(255, 240, 165) : sf::Color(220, 226, 240)
        );

        bool survolMoins = estSurvol && m_zonesStepperMaxEcran.zoneMoins.contains(m_posSouris);
        bool survolPlus = estSurvol && m_zonesStepperMaxEcran.zonePlus.contains(m_posSouris);

        m_zonesStepperMaxEcran = kitUi.dessinerStepper(
            fenetre,
            droiteContenu - 18.0f,
            posY + hauteurLigne * 0.5f,
            ctx.maxMinionsEcran,
            AppConstants::MIN_MINIONS_SIMULTANES,
            AppConstants::MAX_MINIONS_SIMULTANES_CONFIG,
            survolMoins,
            survolPlus,
            m_clicMaintenu && survolMoins,
            m_clicMaintenu && survolPlus,
            2.2f
        );

        m_zonesClic.push_back(zoneLigne);
        posY += hauteurLigne + espacementLigne;
    }

    {
        bool estSel = (m_indexSelection == 5);
        bool estSurvol = (m_indexSurvol == 5);
        sf::FloatRect zoneLigne(gaucheContenu, posY, largeurContenu, hauteurLigne);
        kitUi.dessinerLigneOption(fenetre, zoneLigne, estSel, estSurvol, 2.0f);

        float posYTexte = posY + (hauteurLigne - 14.0f * 1.85f) * 0.5f;
        kitUi.getPoliceReguliere().dessinerTexte(
            fenetre,
            (estSel ? "> " : "  ") + std::string("6. Max Minions / manche"),
            gaucheContenu + 16.0f,
            posYTexte,
            1.85f,
            estSel ? sf::Color(255, 240, 165) : sf::Color(220, 226, 240)
        );

        bool survolMoins = estSurvol && m_zonesStepperMaxManche.zoneMoins.contains(m_posSouris);
        bool survolPlus = estSurvol && m_zonesStepperMaxManche.zonePlus.contains(m_posSouris);

        m_zonesStepperMaxManche = kitUi.dessinerStepper(
            fenetre,
            droiteContenu - 18.0f,
            posY + hauteurLigne * 0.5f,
            ctx.maxInvocationsManche,
            AppConstants::MIN_INVOCATIONS_MANCHE,
            AppConstants::MAX_INVOCATIONS_MANCHE,
            survolMoins,
            survolPlus,
            m_clicMaintenu && survolMoins,
            m_clicMaintenu && survolPlus,
            2.2f
        );

        m_zonesClic.push_back(zoneLigne);
        posY += hauteurLigne + espacementLigne;
    }

    posY = std::max(posY + 4.0f, 514.0f);

    {
        bool estSel = (m_indexSelection == 6);
        bool estSurvol = (m_indexSurvol == 6);
        bool pret = (reseau.getRole() == RoleReseauJcj::Hote && reseau.estPairConnecte());
        sf::FloatRect zoneBtnLancer(centreX - 310.0f, posY, 620.0f, 44.0f);

        EtatBoutonPierre etatBtn = EtatBoutonPierre::Normal;
        if (!pret && estClient) etatBtn = EtatBoutonPierre::Disabled;
        else if (estSel && m_clicMaintenu && estSurvol) etatBtn = EtatBoutonPierre::Pressed;
        else if (estSurvol && !estSel) etatBtn = EtatBoutonPierre::Hover;
        else if (estSel) etatBtn = EtatBoutonPierre::Focused;

        std::string libelleLancer = estClient
            ? "EN ATTENTE DU LANCEMENT PAR L'HÔTE..."
            : "LANCER LE MATCH JCJ EN LIGNE (BEST OF 3)";
        if (estSel && !estClient) {
            libelleLancer = "> " + libelleLancer + " <";
        }

        kitUi.dessinerBoutonLarge(
            fenetre,
            zoneBtnLancer,
            libelleLancer,
            etatBtn,
            3.0f,
            1.30f,
            pret ? sf::Color(175, 255, 200) : sf::Color::White
        );
        m_zonesClic.push_back(zoneBtnLancer);
        posY += 50.0f;
    }

    {
        bool estSel = (m_indexSelection == 7);
        bool estSurvol = (m_indexSurvol == 7);
        sf::FloatRect zoneBtnRetour(centreX - 240.0f, posY, 480.0f, 38.0f);

        EtatBoutonPierre etatBtn = EtatBoutonPierre::Normal;
        if (estSel && m_clicMaintenu && estSurvol) etatBtn = EtatBoutonPierre::Pressed;
        else if (estSurvol && !estSel) etatBtn = EtatBoutonPierre::Hover;
        else if (estSel) etatBtn = EtatBoutonPierre::Focused;

        std::string libelleRetour = estSel ? "> QUITTER LE SALON ET REVENIR À L'ACCUEIL <" : "QUITTER LE SALON ET REVENIR À L'ACCUEIL";
        kitUi.dessinerBoutonLarge(
            fenetre,
            zoneBtnRetour,
            libelleRetour,
            etatBtn,
            2.5f,
            1.12f
        );
        m_zonesClic.push_back(zoneBtnRetour);
    }

    const sf::FloatRect zonePied(centreX - 390.0f, 616.0f, 780.0f, 36.0f);
    kitUi.dessinerPanneauEncastre(fenetre, zonePied, 2.0f);
    kitUi.getPolicePetite().dessinerTexteCentre(
        fenetre,
        "Haut/Bas : Naviguer | Gauche/Droite : Changer | Tab : Saisir IP | Entrée : Valider | Échap : Accueil",
        centreX,
        628.0f,
        1.85f,
        sf::Color(180, 195, 220)
    );
}