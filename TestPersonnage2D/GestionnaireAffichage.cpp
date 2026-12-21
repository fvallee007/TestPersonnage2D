#include "GestionnaireAffichage.h"
#include "AppConstants.h"
#include <algorithm>
#include <cmath>
#include <iostream>

namespace {
    constexpr float VITESSE_LISSAGE_CAMERA = 9.0f;
}

GestionnaireAffichage::GestionnaireAffichage()
    : m_vueLogique(sf::FloatRect(
        0.0f,
        0.0f,
        static_cast<float>(AppConstants::LARGEUR_FENETRE),
        static_cast<float>(AppConstants::HAUTEUR_FENETRE)
    ))
    , m_vueMonde(sf::FloatRect(
        static_cast<float>(AppConstants::LARGEUR_MONDE - AppConstants::LARGEUR_FENETRE) * 0.5f,
        0.0f,
        static_cast<float>(AppConstants::LARGEUR_FENETRE),
        static_cast<float>(AppConstants::HAUTEUR_FENETRE)
    ))
    , m_cameraCentreX(static_cast<float>(AppConstants::LARGEUR_MONDE) * 0.5f)
{
}

bool GestionnaireAffichage::initialiser() {
    if (!m_policeHud.loadFromFile(AppConstants::POLICE_WINDOWS_PRINCIPALE)) {
        if (!m_policeHud.loadFromFile(AppConstants::POLICE_WINDOWS_SECOURS)) {
            std::cerr << "[Avertissement] Impossible de charger une police Windows pour le HUD." << std::endl;
            return false;
        }
    }

    m_texteHud.setFont(m_policeHud);
    m_texteHud.setCharacterSize(13);
    m_texteHud.setFillColor(sf::Color(195, 205, 225));
    m_texteHud.setString("[Echap / P / Options] Pause");

    m_fondHud.setSize(sf::Vector2f(0.0f, 0.0f));
    m_fondHud.setFillColor(sf::Color::Transparent);

    m_texteScoreMatch.setFont(m_policeHud);
    m_texteScoreMatch.setCharacterSize(17);
    m_texteScoreMatch.setStyle(sf::Text::Bold);
    m_texteScoreMatch.setFillColor(sf::Color(250, 235, 165));

    m_fondScoreMatch.setFillColor(sf::Color(15, 16, 24, 210));
    m_fondScoreMatch.setOutlineThickness(1.5f);
    m_fondScoreMatch.setOutlineColor(sf::Color(195, 160, 75));

    m_voileFonduFinMatch.setSize(sf::Vector2f(
        static_cast<float>(AppConstants::LARGEUR_FENETRE),
        static_cast<float>(AppConstants::HAUTEUR_FENETRE)
    ));
    m_voileFonduFinMatch.setFillColor(sf::Color(6, 8, 14, 0));

    return true;
}

void GestionnaireAffichage::mettreAJourVueFenetre(sf::RenderWindow& fenetre, unsigned int largeurFenetre, unsigned int hauteurFenetre) {
    if (largeurFenetre == 0 || hauteurFenetre == 0) {
        return;
    }

    const float ratioCible = static_cast<float>(AppConstants::LARGEUR_FENETRE) / static_cast<float>(AppConstants::HAUTEUR_FENETRE);
    const float ratioFenetre = static_cast<float>(largeurFenetre) / static_cast<float>(hauteurFenetre);

    float viewportX = 0.0f;
    float viewportY = 0.0f;
    float viewportLarg = 1.0f;
    float viewportHaut = 1.0f;

    if (ratioFenetre > ratioCible) {
        viewportLarg = ratioCible / ratioFenetre;
        viewportX = (1.0f - viewportLarg) * 0.5f;
    }
    else if (ratioFenetre < ratioCible) {
        viewportHaut = ratioFenetre / ratioCible;
        viewportY = (1.0f - viewportHaut) * 0.5f;
    }

    sf::FloatRect viewport(viewportX, viewportY, viewportLarg, viewportHaut);

    m_vueLogique.setSize(
        static_cast<float>(AppConstants::LARGEUR_FENETRE),
        static_cast<float>(AppConstants::HAUTEUR_FENETRE)
    );
    m_vueLogique.setCenter(
        static_cast<float>(AppConstants::LARGEUR_FENETRE) * 0.5f,
        static_cast<float>(AppConstants::HAUTEUR_FENETRE) * 0.5f
    );
    m_vueLogique.setViewport(viewport);

    m_vueMonde.setSize(
        static_cast<float>(AppConstants::LARGEUR_FENETRE),
        static_cast<float>(AppConstants::HAUTEUR_FENETRE)
    );
    m_vueMonde.setCenter(
        m_cameraCentreX,
        static_cast<float>(AppConstants::HAUTEUR_FENETRE) * 0.5f
    );
    m_vueMonde.setViewport(viewport);

    fenetre.setView(m_vueLogique);
}

sf::Vector2f GestionnaireAffichage::convertirSourisVersLogique(const sf::RenderWindow& fenetre, int pixelX, int pixelY) const {
    return fenetre.mapPixelToCoords(sf::Vector2i(pixelX, pixelY), m_vueLogique);
}

void GestionnaireAffichage::mettreAJourCameraMonde(float dt, bool centrerSurCombattants, float posHeroX, float posAdversaireX) {
    const float demiVueX = static_cast<float>(AppConstants::LARGEUR_FENETRE) * 0.5f;
    const float minCamX = demiVueX;
    const float maxCamX = static_cast<float>(AppConstants::LARGEUR_MONDE) - demiVueX;

    float cibleX = static_cast<float>(AppConstants::LARGEUR_MONDE) * 0.5f;
    if (centrerSurCombattants) {
        cibleX = (posHeroX + posAdversaireX) * 0.5f;
    }

    cibleX = std::clamp(cibleX, minCamX, maxCamX);

    if (dt <= 0.0f) {
        m_cameraCentreX = cibleX;
    }
    else {
        float facteur = std::clamp(1.0f - std::exp(-VITESSE_LISSAGE_CAMERA * dt), 0.0f, 1.0f);
        m_cameraCentreX += (cibleX - m_cameraCentreX) * facteur;
        m_cameraCentreX = std::clamp(m_cameraCentreX, minCamX, maxCamX);
    }

    m_vueMonde.setCenter(
        std::round(m_cameraCentreX),
        static_cast<float>(AppConstants::HAUTEUR_FENETRE) * 0.5f
    );
}

void GestionnaireAffichage::mettreAJourTexteHud(bool estEnLigne, bool estHote, bool manetteConnectee) {
    if (estEnLigne) {
        m_texteHud.setString(estHote ? "[Echap / P] Pause" : "Hôte contrôle la pause");
    }
    else if (manetteConnectee) {
        m_texteHud.setString("[Echap / P / Options] Pause");
    }
    else {
        m_texteHud.setString("[Echap / P] Pause");
    }
}

void GestionnaireAffichage::mettreAJourScoreHud(const std::string& texteScore) {
    m_texteScoreMatch.setString(texteScore);

    float largeurFenetre = static_cast<float>(AppConstants::LARGEUR_FENETRE);
    float margeX = 14.0f;
    float largeurBandeau = largeurFenetre - margeX * 2.0f;
    float hauteurBandeau = 74.0f;

    m_fondScoreMatch.setSize(sf::Vector2f(largeurBandeau, hauteurBandeau));
    m_fondScoreMatch.setPosition(margeX, 10.0f);

    sf::FloatRect bounds = m_texteScoreMatch.getLocalBounds();
    m_texteScoreMatch.setPosition(
        margeX + (largeurBandeau - bounds.width) * 0.5f - bounds.left,
        10.0f + (hauteurBandeau - bounds.height) * 0.42f - bounds.top
    );
}

void GestionnaireAffichage::reinitialiserVoileFonduFinMatch() {
    m_voileFonduFinMatch.setFillColor(sf::Color(6, 8, 14, 0));
}

void GestionnaireAffichage::setAlphaVoileFonduFinMatch(sf::Uint8 alpha) {
    m_voileFonduFinMatch.setFillColor(sf::Color(6, 8, 14, alpha));
}

void GestionnaireAffichage::dessinerEncadreMinion(
    sf::RenderWindow& fenetre,
    const InterfacePixel& kitUi,
    const sf::FloatRect& zoneCadre,
    int restants,
    int maximum,
    const std::function<void(sf::RenderWindow&, const sf::FloatRect&, bool)>& callbackPortrait,
    bool regarderADroite) const
{
    const float centreX = zoneCadre.left + zoneCadre.width * 0.5f;
    const bool epuise = (restants <= 0);

    sf::Color teinteBordure = epuise ? sf::Color(110, 115, 130, 190) : sf::Color(195, 175, 115, 240);
    kitUi.dessinerPanneauEncastre(fenetre, zoneCadre, 2.0f, teinteBordure);
    kitUi.dessinerOrnementsCoins(fenetre, zoneCadre, 1.8f, 5.0f);

    if (callbackPortrait) {
        callbackPortrait(fenetre, zoneCadre, regarderADroite);
    }

    if (epuise) {
        sf::RectangleShape voileEpuise(sf::Vector2f(zoneCadre.width - 4.0f, zoneCadre.height - 4.0f));
        voileEpuise.setPosition(zoneCadre.left + 2.0f, zoneCadre.top + 2.0f);
        voileEpuise.setFillColor(sf::Color(12, 14, 22, 145));
        fenetre.draw(voileEpuise);
    }

    // Compteur d'invocations restantes juste sous l'encadré
    const sf::FloatRect zoneCompteur(zoneCadre.left, zoneCadre.top + zoneCadre.height + 2.0f, zoneCadre.width, 22.0f);
    kitUi.dessinerPanneauPierre(fenetre, zoneCompteur, 1.6f, false);

    std::string texteCompteur = std::to_string(std::max(0, restants)) + "/" + std::to_string(std::max(0, maximum));
    sf::Color couleurTexte = epuise ? sf::Color(150, 155, 170) : sf::Color(255, 232, 135);

    kitUi.getPolicePetite().dessinerTexteCentre(
        fenetre,
        texteCompteur,
        centreX,
        zoneCompteur.top + 4.0f,
        1.55f,
        couleurTexte
    );
}

void GestionnaireAffichage::dessinerHudCombat(sf::RenderWindow& fenetre, const InterfacePixel& kitUi, const DonneesHudCombat& donnees) const {
    if (kitUi.estInitialisee()) {
        const float largeurFenetre = static_cast<float>(AppConstants::LARGEUR_FENETRE);
        const float margeX = 14.0f;
        const float largScore = largeurFenetre - margeX * 2.0f;
        const float hautScore = 74.0f;
        const sf::FloatRect zoneScore(margeX, 10.0f, largScore, hautScore);
        const float centreScoreX = zoneScore.left + zoneScore.width * 0.5f;

        kitUi.dessinerPanneauPierre(fenetre, zoneScore, 2.2f, true);
        kitUi.dessinerOrnementsCoins(fenetre, zoneScore, 2.0f, 6.0f);

        auto construirePastilles = [](int victoires) {
            std::string pastilles = "[";
            for (int i = 0; i < AppConstants::MANCHES_POUR_VICTOIRE; ++i) {
                if (i > 0) {
                    pastilles += " ";
                }
                pastilles += (i < victoires) ? "*" : "-";
            }
            pastilles += "]";
            return pastilles;
            };

        std::string titreManche = donnees.estEnLigne
            ? ("JCJ EN LIGNE   -   MANCHE " + std::to_string(donnees.mancheActuelle) + " / 3")
            : ("MANCHE " + std::to_string(donnees.mancheActuelle) + " / 3   -   " + donnees.nomArene);

        kitUi.getPoliceReguliere().dessinerTexteCentre(
            fenetre,
            titreManche,
            centreScoreX,
            zoneScore.top + 10.0f,
            1.60f,
            sf::Color(255, 232, 135)
        );

        std::string scoreChiffres = std::to_string(donnees.victoiresHero) + "-" + std::to_string(donnees.victoiresAdversaire);
        kitUi.dessinerChiffresHud(
            fenetre,
            scoreChiffres,
            centreScoreX,
            zoneScore.top + 44.0f,
            CouleurChiffresHud::Or,
            2.15f
        );

        kitUi.getPoliceReguliere().dessinerTexte(
            fenetre,
            donnees.nomGauche + "   " + construirePastilles(donnees.victoiresHero),
            zoneScore.left + 26.0f,
            zoneScore.top + 14.0f,
            1.75f,
            sf::Color(150, 240, 190)
        );
        kitUi.getPolicePetite().dessinerTexte(
            fenetre,
            donnees.etiquetteGauche,
            zoneScore.left + 26.0f,
            zoneScore.top + 43.0f,
            1.55f,
            sf::Color(175, 200, 195)
        );

        // Bandeau de score épuré : uniquement les pastilles et le nom de l'ennemi
        kitUi.getPoliceReguliere().dessinerTexteDroite(
            fenetre,
            construirePastilles(donnees.victoiresAdversaire) + "   " + donnees.nomDroite,
            zoneScore.left + zoneScore.width - 26.0f,
            zoneScore.top + 14.0f,
            1.75f,
            sf::Color(250, 175, 155)
        );
        kitUi.getPolicePetite().dessinerTexteDroite(
            fenetre,
            m_texteHud.getString().toAnsiString(),
            zoneScore.left + zoneScore.width - 26.0f,
            zoneScore.top + 43.0f,
            1.45f,
            sf::Color(175, 185, 205)
        );

        // Encadrés de minions collés sous la limite basse du HUD de score (y = 84 px)
        const float basHudScoreY = zoneScore.top + zoneScore.height;
        const float tailleCadreMinion = 72.0f;

        if (donnees.afficherMinionGauche) {
            sf::FloatRect zoneMinionGauche(zoneScore.left, basHudScoreY, tailleCadreMinion, tailleCadreMinion);
            dessinerEncadreMinion(
                fenetre,
                kitUi,
                zoneMinionGauche,
                donnees.restantsMinionGauche,
                donnees.maxMinionGauche,
                donnees.dessinerPortraitMinionGauche,
                true
            );
        }

        if (donnees.afficherMinionDroite) {
            sf::FloatRect zoneMinionDroite(
                zoneScore.left + zoneScore.width - tailleCadreMinion,
                basHudScoreY,
                tailleCadreMinion,
                tailleCadreMinion
            );
            dessinerEncadreMinion(
                fenetre,
                kitUi,
                zoneMinionDroite,
                donnees.restantsMinionDroite,
                donnees.maxMinionDroite,
                donnees.dessinerPortraitMinionDroite,
                false
            );
        }
    }
    else {
        fenetre.draw(m_fondScoreMatch);
        fenetre.draw(m_texteScoreMatch);
    }
}

void GestionnaireAffichage::dessinerBandeauPauseReseau(sf::RenderWindow& fenetre, const InterfacePixel& kitUi) const {
    const float centreX = static_cast<float>(AppConstants::LARGEUR_FENETRE) * 0.5f;
    if (kitUi.estInitialisee()) {
        sf::FloatRect bandeauPause(centreX - 280.0f, 315.0f, 560.0f, 82.0f);
        kitUi.dessinerPanneauPierre(fenetre, bandeauPause, 3.0f, true);
        kitUi.dessinerOrnementsCoins(fenetre, bandeauPause, 2.8f, 8.0f);
        kitUi.dessinerBanniereHud(fenetre, TypeBanniereHud::Paused, centreX, 302.0f, 2.1f);
        kitUi.getPoliceTitre().dessinerTexteCentre(
            fenetre,
            "PARTIE MISE EN PAUSE PAR L'HÔTE",
            centreX,
            346.0f,
            1.5f,
            sf::Color(255, 235, 145)
        );
    }
    else {
        sf::RectangleShape bandeauPause(sf::Vector2f(540.0f, 70.0f));
        bandeauPause.setPosition((static_cast<float>(AppConstants::LARGEUR_FENETRE) - 540.0f) / 2.0f, 320.0f);
        bandeauPause.setFillColor(sf::Color(16, 20, 32, 235));
        bandeauPause.setOutlineThickness(2.0f);
        bandeauPause.setOutlineColor(sf::Color(245, 210, 105));
        fenetre.draw(bandeauPause);

        sf::Text txtPause;
        txtPause.setFont(m_policeHud);
        txtPause.setCharacterSize(20);
        txtPause.setStyle(sf::Text::Bold);
        txtPause.setFillColor(sf::Color(255, 235, 145));
        txtPause.setString("PARTIE MISE EN PAUSE PAR L'HOTE");
        sf::FloatRect bp = txtPause.getLocalBounds();
        txtPause.setPosition((static_cast<float>(AppConstants::LARGEUR_FENETRE) - bp.width) / 2.0f, 342.0f);
        fenetre.draw(txtPause);
    }
}

void GestionnaireAffichage::dessinerVoileFonduFinMatch(sf::RenderWindow& fenetre) const {
    fenetre.draw(m_voileFonduFinMatch);
}

void GestionnaireAffichage::dessinerTransitionNoir(sf::RenderWindow& fenetre, float timerTransitionNoir, float dureeTotale, bool enFermeture) const {
    if (timerTransitionNoir <= 0.0f || dureeTotale <= 0.0f) {
        return;
    }

    float progression = std::clamp(timerTransitionNoir / dureeTotale, 0.0f, 1.0f);
    float facteurNoir = enFermeture ? (1.0f - progression) : progression;
    // Courbe smoothstep pour un fondu au noir soyeux à l'entrée comme à la sortie
    float courbeNoir = facteurNoir * facteurNoir * (3.0f - 2.0f * facteurNoir);

    sf::RectangleShape voileNoir(sf::Vector2f(
        static_cast<float>(AppConstants::LARGEUR_FENETRE),
        static_cast<float>(AppConstants::HAUTEUR_FENETRE)
    ));
    voileNoir.setFillColor(sf::Color(0, 0, 0, static_cast<sf::Uint8>(255.0f * courbeNoir)));
    fenetre.draw(voileNoir);
}

void GestionnaireAffichage::dessinerCadreFenetre(sf::RenderWindow& fenetre, bool pleinEcran) const {
    if (pleinEcran) {
        return;
    }

    sf::RectangleShape cadreFenetre(sf::Vector2f(
        static_cast<float>(AppConstants::LARGEUR_FENETRE) - 2.0f,
        static_cast<float>(AppConstants::HAUTEUR_FENETRE) - 2.0f
    ));
    cadreFenetre.setPosition(1.0f, 1.0f);
    cadreFenetre.setFillColor(sf::Color::Transparent);
    cadreFenetre.setOutlineThickness(1.5f);
    cadreFenetre.setOutlineColor(sf::Color(165, 145, 95, 195));
    fenetre.draw(cadreFenetre);
}