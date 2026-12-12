#include "SplashScreen.h"
#include "AppConstants.h"
#include <algorithm>
#include <cmath>

SplashScreen::SplashScreen()
    : m_actif(false)
    , m_tempsEcoule(0.0f)
    , m_dureeApproche(2.65f)
    , m_timerParticulesAmbiantes(0.0f)
    , m_etincellesFaceAFaceEmises(false)
    , m_enTransitionSortie(false)
    , m_tempsTransitionSortie(0.0f)
    , m_dureeFonduNoir(1.15f)
    , m_generateur(std::random_device{}())
    , m_kitUi(nullptr)
{
}

void SplashScreen::calculerPivotsGrille(
    const std::string& cheminFichier,
    int colonnes,
    int lignes,
    int ligneCible,
    int nbPlansLigne,
    std::vector<float>& outPivotsX,
    std::vector<float>& outBasPiedsY)
{
    outPivotsX.clear();
    outBasPiedsY.clear();

    sf::Image img;
    if (!img.loadFromFile(cheminFichier) || colonnes <= 0 || lignes <= 0 || nbPlansLigne <= 0) {
        return;
    }

    unsigned int largeurCase = img.getSize().x / static_cast<unsigned int>(colonnes);
    unsigned int hauteurCase = img.getSize().y / static_cast<unsigned int>(lignes);
    unsigned int debutY = static_cast<unsigned int>(ligneCible) * hauteurCase;
    unsigned int finY = debutY + hauteurCase;

    std::vector<float> pivotsMesuresX;
    std::vector<float> basMesuresY;
    pivotsMesuresX.reserve(static_cast<std::size_t>(nbPlansLigne));
    basMesuresY.reserve(static_cast<std::size_t>(nbPlansLigne));

    for (int col = 0; col < nbPlansLigne; ++col) {
        unsigned int debutX = static_cast<unsigned int>(col) * largeurCase;
        unsigned int finX = debutX + largeurCase;

        unsigned int minY = finY;
        unsigned int maxY = debutY;
        bool pixelTrouve = false;

        for (unsigned int y = debutY; y < finY; ++y) {
            for (unsigned int x = debutX; x < finX; ++x) {
                if (img.getPixel(x, y).a > 15) {
                    if (y < minY) minY = y;
                    if (y > maxY) maxY = y;
                    pixelTrouve = true;
                }
            }
        }

        if (!pixelTrouve) {
            continue;
        }

        float basLocalY = static_cast<float>((maxY - debutY) + 1);
        unsigned int hauteurVisible = (maxY >= minY) ? (maxY - minY + 1) : 1;
        unsigned int debutBandeBasseY = (maxY > debutY + static_cast<unsigned int>(hauteurVisible * 0.40f))
            ? (maxY - static_cast<unsigned int>(hauteurVisible * 0.40f))
            : minY;

        unsigned int minBandeX = finX;
        unsigned int maxBandeX = debutX;
        bool pixelBandeTrouve = false;

        for (unsigned int y = debutBandeBasseY; y <= maxY; ++y) {
            for (unsigned int x = debutX; x < finX; ++x) {
                if (img.getPixel(x, y).a > 15) {
                    if (x < minBandeX) minBandeX = x;
                    if (x > maxBandeX) maxBandeX = x;
                    pixelBandeTrouve = true;
                }
            }
        }

        if (pixelBandeTrouve) {
            float minLocalX = static_cast<float>(minBandeX - debutX);
            float maxLocalX = static_cast<float>(maxBandeX - debutX);
            pivotsMesuresX.push_back((minLocalX + maxLocalX) * 0.5f);
        }
        basMesuresY.push_back(basLocalY);
    }

    float pivotFixeX = static_cast<float>(largeurCase) * 0.5f;
    if (!pivotsMesuresX.empty()) {
        std::sort(pivotsMesuresX.begin(), pivotsMesuresX.end());
        pivotFixeX = pivotsMesuresX[pivotsMesuresX.size() / 2];
    }

    float basFixeY = static_cast<float>(hauteurCase) * 0.72f;
    if (!basMesuresY.empty()) {
        basFixeY = *std::max_element(basMesuresY.begin(), basMesuresY.end());
    }

    outPivotsX.assign(static_cast<std::size_t>(nbPlansLigne), pivotFixeX);
    outBasPiedsY.assign(static_cast<std::size_t>(nbPlansLigne), basFixeY);
}

bool SplashScreen::initialiser(const sf::Font& police, const InterfacePixel* kitUi) {
    m_police = police;
    m_kitUi = kitUi;

    // Cadence posée pour la course d'approche sur le splash screen
    if (!m_animHeroRun.charger(
        AppConstants::CHEMIN_RUN, AppConstants::NB_PLANS_RUN, AppConstants::DUREE_PLAN_MARCHE, true)) {
        return false;
    }
    if (!m_animHeroIdle.charger(
        AppConstants::CHEMIN_IDLE, AppConstants::NB_PLANS_IDLE, AppConstants::DUREE_PLAN_IDLE, true)) {
        return false;
    }
    if (!m_animGolemMove.chargerLigneGrille(
        AppConstants::CHEMIN_GOLEM_SHEET, AppConstants::COLONNES_GOLEM_SHEET, AppConstants::LIGNES_GOLEM_SHEET,
        AppConstants::LIGNE_GOLEM_MOVE, AppConstants::NB_PLANS_GOLEM_MOVE, AppConstants::DUREE_PLAN_GOLEM_MOVE * 1.25f, true)) {
        return false;
    }
    if (!m_animGolemIdle.chargerLigneGrille(
        AppConstants::CHEMIN_GOLEM_SHEET, AppConstants::COLONNES_GOLEM_SHEET, AppConstants::LIGNES_GOLEM_SHEET,
        AppConstants::LIGNE_GOLEM_IDLE, AppConstants::NB_PLANS_GOLEM_IDLE, AppConstants::DUREE_PLAN_GOLEM_IDLE * 1.15f, true)) {
        return false;
    }

    calculerPivotsGrille(
        AppConstants::CHEMIN_GOLEM_SHEET, AppConstants::COLONNES_GOLEM_SHEET, AppConstants::LIGNES_GOLEM_SHEET,
        AppConstants::LIGNE_GOLEM_MOVE, AppConstants::NB_PLANS_GOLEM_MOVE, m_pivotsGolemMoveX, m_basGolemMoveY
    );
    calculerPivotsGrille(
        AppConstants::CHEMIN_GOLEM_SHEET, AppConstants::COLONNES_GOLEM_SHEET, AppConstants::LIGNES_GOLEM_SHEET,
        AppConstants::LIGNE_GOLEM_IDLE, AppConstants::NB_PLANS_GOLEM_IDLE, m_pivotsGolemIdleX, m_basGolemIdleY
    );

    const float largeurFenetre = static_cast<float>(AppConstants::LARGEUR_FENETRE);
    const float hauteurFenetre = static_cast<float>(AppConstants::HAUTEUR_FENETRE);

    m_voileFond.setSize(sf::Vector2f(largeurFenetre, hauteurFenetre));
    m_voileFond.setFillColor(sf::Color(8, 10, 18, 175));

    m_voileTransition.setSize(sf::Vector2f(largeurFenetre, hauteurFenetre));
    m_voileTransition.setFillColor(sf::Color(0, 0, 0, 255));

    m_titreSecours.setFont(m_police);
    m_titreSecours.setCharacterSize(38);
    m_titreSecours.setStyle(sf::Text::Bold);
    m_titreSecours.setFillColor(sf::Color(255, 232, 130));
    m_titreSecours.setString("HERO KNIGHT  -  DEFI DE L'ARENE");
    sf::FloatRect bTitre = m_titreSecours.getLocalBounds();
    m_titreSecours.setPosition((largeurFenetre - bTitre.width) * 0.5f, 150.0f);

    m_sousTitreSecours.setFont(m_police);
    m_sousTitreSecours.setCharacterSize(18);
    m_sousTitreSecours.setFillColor(sf::Color(155, 225, 255));
    m_sousTitreSecours.setString("DUELS DE L'ARENE  -  SOLO  |  1C1 LOCAL  |  JCJ EN LIGNE");
    sf::FloatRect bSous = m_sousTitreSecours.getLocalBounds();
    m_sousTitreSecours.setPosition((largeurFenetre - bSous.width) * 0.5f, 206.0f);

    m_inviteSecours.setFont(m_police);
    m_inviteSecours.setCharacterSize(15);
    m_inviteSecours.setFillColor(sf::Color(220, 225, 240));
    m_inviteSecours.setString("Appuyez sur Entree, Espace ou Croix pour continuer");
    sf::FloatRect bInv = m_inviteSecours.getLocalBounds();
    m_inviteSecours.setPosition((largeurFenetre - bInv.width) * 0.5f, 615.0f);

    return true;
}

void SplashScreen::demarrer() {
    m_actif = true;
    m_tempsEcoule = 0.0f;
    m_dureeApproche = 2.65f;
    m_timerParticulesAmbiantes = 0.0f;
    m_etincellesFaceAFaceEmises = false;

    m_enTransitionSortie = false;
    m_tempsTransitionSortie = 0.0f;
    m_dureeFonduNoir = 1.15f;

    m_particules.clear();

    m_animHeroRun.reinitialiser();
    m_animHeroIdle.reinitialiser();
    m_animGolemMove.reinitialiser();
    m_animGolemIdle.reinitialiser();

    mettreAJourSprites();
}

bool SplashScreen::traiterEvenement(const sf::Event& evenement, const GestionnaireManette& manette) {
    if (!m_actif || m_enTransitionSortie) {
        return false;
    }

    bool toucheValidee = false;

    if (evenement.type == sf::Event::KeyPressed) {
        if (evenement.key.code == sf::Keyboard::Enter ||
            evenement.key.code == sf::Keyboard::Space ||
            evenement.key.code == sf::Keyboard::Escape) {
            toucheValidee = true;
        }
    }
    else if (evenement.type == sf::Event::MouseButtonPressed && evenement.mouseButton.button == sf::Mouse::Left) {
        toucheValidee = true;
    }
    else if (evenement.type == sf::Event::JoystickButtonPressed) {
        unsigned int bouton = evenement.joystickButton.button;
        if (bouton == AppConstants::PS4_BOUTON_CROIX ||
            bouton == AppConstants::PS4_BOUTON_OPTIONS ||
            bouton == manette.getBoutonPourAction(ActionManette::Pause)) {
            toucheValidee = true;
        }
    }

    if (toucheValidee) {
        m_enTransitionSortie = true;
        m_tempsTransitionSortie = 0.0f;
        return true;
    }

    return false;
}

void SplashScreen::emettreEtincelles(const sf::Vector2f& centre, int nombre, bool teinteCyan) {
    std::uniform_real_distribution<float> distAngle(0.0f, 6.283185f);
    std::uniform_real_distribution<float> distVitesse(40.0f, 185.0f);
    std::uniform_real_distribution<float> distTaille(3.5f, 7.0f);
    std::uniform_real_distribution<float> distVie(0.55f, 1.25f);

    for (int i = 0; i < nombre; ++i) {
        float angle = distAngle(m_generateur);
        float vit = distVitesse(m_generateur);
        ParticuleSplash p;
        p.position = centre;
        p.velocite = sf::Vector2f(std::cos(angle) * vit, std::sin(angle) * vit - 40.0f);
        p.taille = distTaille(m_generateur);
        p.vieMax = distVie(m_generateur);
        p.vie = p.vieMax;
        p.couleur = teinteCyan
            ? sf::Color(115, 235, 255, 235)
            : sf::Color(255, 220, 110, 235);
        m_particules.push_back(p);
    }
}

void SplashScreen::mettreAJourParticules(float dt) {
    for (auto& p : m_particules) {
        p.vie -= dt;
        p.velocite.y += 110.0f * dt;
        p.position += p.velocite * dt;
    }
    m_particules.erase(
        std::remove_if(m_particules.begin(), m_particules.end(),
            [](const ParticuleSplash& p) { return p.vie <= 0.0f; }),
        m_particules.end()
    );
}

bool SplashScreen::mettreAJour(float dt) {
    if (!m_actif) {
        return false;
    }

    m_tempsEcoule += dt;

    // 1. Approche posée pendant m_dureeApproche, puis attente infinie en Idle
    if (m_tempsEcoule < m_dureeApproche) {
        m_animHeroRun.mettreAJour(dt);
        m_animGolemMove.mettreAJour(dt);
    }
    else {
        if (!m_etincellesFaceAFaceEmises) {
            m_etincellesFaceAFaceEmises = true;
            const float centreX = static_cast<float>(AppConstants::LARGEUR_FENETRE) * 0.5f;
            emettreEtincelles(sf::Vector2f(centreX, 455.0f), 26, false);
            emettreEtincelles(sf::Vector2f(centreX + 85.0f, 440.0f), 18, true);
        }

        // Petites braises ambiantes régulières tant que le joueur admire l'écran titre
        m_timerParticulesAmbiantes += dt;
        if (m_timerParticulesAmbiantes >= 0.35f) {
            m_timerParticulesAmbiantes = 0.0f;
            const float centreX = static_cast<float>(AppConstants::LARGEUR_FENETRE) * 0.5f;
            emettreEtincelles(sf::Vector2f(centreX - 135.0f, 465.0f), 2, false);
            emettreEtincelles(sf::Vector2f(centreX + 145.0f, 450.0f), 2, true);
        }

        m_animHeroIdle.mettreAJour(dt);
        m_animGolemIdle.mettreAJour(dt);
    }

    mettreAJourParticules(dt);
    mettreAJourSprites();

    // 2. Gestion du voile d'ouverture puis du fondu au noir lent déclenché par le joueur
    if (m_enTransitionSortie) {
        m_tempsTransitionSortie += dt;
        float ratioNoir = std::clamp(m_tempsTransitionSortie / m_dureeFonduNoir, 0.0f, 1.0f);
        // Courbe douce (smoothstep) pour un fondu au noir élégant
        float courbe = ratioNoir * ratioNoir * (3.0f - 2.0f * ratioNoir);
        sf::Uint8 alphaNoir = static_cast<sf::Uint8>(255.0f * courbe);
        m_voileTransition.setFillColor(sf::Color(0, 0, 0, alphaNoir));

        if (m_tempsTransitionSortie >= m_dureeFonduNoir) {
            m_actif = false;
            m_enTransitionSortie = false;
            return true;
        }
    }
    else {
        const float dureeOuverture = 0.75f;
        if (m_tempsEcoule < dureeOuverture) {
            float t = 1.0f - (m_tempsEcoule / dureeOuverture);
            m_voileTransition.setFillColor(sf::Color(4, 6, 12, static_cast<sf::Uint8>(255.0f * t)));
        }
        else {
            m_voileTransition.setFillColor(sf::Color(0, 0, 0, 0));
        }
    }

    return false;
}

void SplashScreen::mettreAJourSprites() {
    float tEntree = std::clamp(m_tempsEcoule / m_dureeApproche, 0.0f, 1.0f);
    // Courbe d'amortissement fluide (ease-out cubic)
    float ease = 1.0f - std::pow(1.0f - tEntree, 3.0f);

    const float centreX = static_cast<float>(AppConstants::LARGEUR_FENETRE) * 0.5f;
    const float solSceneY = 515.0f;

    float heroX = 240.0f + (centreX - 145.0f - 240.0f) * ease;
    float golemX = 1040.0f + (centreX + 155.0f - 1040.0f) * ease;

    bool enApproche = (m_tempsEcoule < m_dureeApproche);

    // 1. Sprite Hero Knight
    const Animation& animHero = enApproche ? m_animHeroRun : m_animHeroIdle;
    m_spriteHero.setTexture(animHero.getTextureActuelle(), true);
    m_spriteHero.setTextureRect(animHero.getRectActuel());
    sf::FloatRect bHero = m_spriteHero.getLocalBounds();
    m_spriteHero.setOrigin(bHero.width * 0.5f, bHero.height);
    m_spriteHero.setScale(AppConstants::ECHELLE_SPRITE * 1.12f, AppConstants::ECHELLE_SPRITE * 1.12f);
    m_spriteHero.setPosition(heroX, solSceneY);

    // 2. Sprite Golem de Pierre
    const Animation& animGolem = enApproche ? m_animGolemMove : m_animGolemIdle;
    const std::vector<float>& pivotsGolemX = enApproche ? m_pivotsGolemMoveX : m_pivotsGolemIdleX;
    const std::vector<float>& basGolemY = enApproche ? m_basGolemMoveY : m_basGolemIdleY;

    m_spriteGolem.setTexture(animGolem.getTextureActuelle(), true);
    m_spriteGolem.setTextureRect(animGolem.getRectActuel());
    sf::FloatRect bGolem = m_spriteGolem.getLocalBounds();
    std::size_t idxGolem = animGolem.getIndexActuel();

    float origGolemX = (idxGolem < pivotsGolemX.size()) ? pivotsGolemX[idxGolem] : (bGolem.width * 0.5f);
    float origGolemY = (idxGolem < basGolemY.size()) ? basGolemY[idxGolem] : (bGolem.height * 0.72f);

    m_spriteGolem.setOrigin(origGolemX, origGolemY);
    m_spriteGolem.setScale(-AppConstants::ECHELLE_GOLEM * 1.08f, AppConstants::ECHELLE_GOLEM * 1.08f);
    m_spriteGolem.setPosition(golemX, solSceneY);
}

void SplashScreen::dessiner(sf::RenderWindow& fenetre) const {
    if (!m_actif) {
        return;
    }

    fenetre.draw(m_voileFond);

    const float centreX = static_cast<float>(AppConstants::LARGEUR_FENETRE) * 0.5f;
    float progressionApproche = std::clamp(m_tempsEcoule / m_dureeApproche, 0.0f, 1.0f);

    if (m_kitUi != nullptr && m_kitUi->estInitialisee()) {
        const sf::FloatRect zonePanneau(centreX - 450.0f, 84.0f, 900.0f, 556.0f);
        m_kitUi->dessinerPanneauPierre(fenetre, zonePanneau, 3.0f, true);
        m_kitUi->dessinerOrnementsCoins(fenetre, zonePanneau, 3.0f, 8.0f);

        // Cadre titre royal en haut du panneau
        m_kitUi->dessinerCadreTitrePierre(fenetre, centreX, 46.0f, 760.0f, 82.0f);
        m_kitUi->getPoliceTitre().dessinerTexteCentre(
            fenetre,
            "HERO KNIGHT  -  DÉFI DE L'ARÈNE",
            centreX,
            74.0f,
            2.05f,
            sf::Color(255, 232, 130)
        );

        m_kitUi->getPoliceReguliere().dessinerTexteCentre(
            fenetre,
            "5 HÉROS   •   6 BOSS   •   6 ARÈNES   •   SOLO, 1C1 & EN LIGNE",
            centreX,
            154.0f,
            1.75f,
            sf::Color(165, 225, 255)
        );

        m_kitUi->dessinerSeparateur(fenetre, centreX, 184.0f, 740.0f, 2.5f);

        // Cartouche encastré pour la scène de confrontation
        const sf::FloatRect zoneScene(centreX - 360.0f, 206.0f, 720.0f, 326.0f);
        m_kitUi->dessinerPanneauEncastre(fenetre, zoneScene, 2.5f, sf::Color(175, 190, 225, 235));
        m_kitUi->dessinerOrnementsCoins(fenetre, zoneScene, 2.2f, 6.0f);

        // Socles lumineux sous les combattants
        sf::CircleShape socleHero(48.0f);
        socleHero.setOrigin(48.0f, 48.0f);
        socleHero.setScale(1.45f, 0.28f);
        socleHero.setPosition(m_spriteHero.getPosition().x, 513.0f);
        socleHero.setFillColor(sf::Color(110, 235, 175, 55));
        socleHero.setOutlineThickness(1.5f);
        socleHero.setOutlineColor(sf::Color(145, 245, 195, 120));
        fenetre.draw(socleHero);

        sf::CircleShape socleGolem(52.0f);
        socleGolem.setOrigin(52.0f, 52.0f);
        socleGolem.setScale(1.45f, 0.28f);
        socleGolem.setPosition(m_spriteGolem.getPosition().x, 513.0f);
        socleGolem.setFillColor(sf::Color(95, 215, 255, 55));
        socleGolem.setOutlineThickness(1.5f);
        socleGolem.setOutlineColor(sf::Color(125, 235, 255, 120));
        fenetre.draw(socleGolem);

        fenetre.draw(m_spriteHero);
        fenetre.draw(m_spriteGolem);

        if (m_tempsEcoule >= m_dureeApproche) {
            float pulseVs = 0.75f + 0.25f * std::sin(m_tempsEcoule * 5.0f);
            m_kitUi->getPoliceTitre().dessinerTexteCentre(
                fenetre,
                "VS",
                centreX,
                412.0f,
                2.0f,
                sf::Color(255, 220, 105, static_cast<sf::Uint8>(255 * pulseVs))
            );
        }

        // Particules d'étincelles
        for (const auto& p : m_particules) {
            float ratioVie = std::clamp(p.vie / p.vieMax, 0.0f, 1.0f);
            sf::RectangleShape rectP(sf::Vector2f(p.taille, p.taille));
            rectP.setOrigin(p.taille * 0.5f, p.taille * 0.5f);
            rectP.setPosition(p.position);
            sf::Color c = p.couleur;
            c.a = static_cast<sf::Uint8>(c.a * ratioVie);
            rectP.setFillColor(c);
            fenetre.draw(rectP);
        }

        // Jauge Stone qui se remplit pendant l'approche puis reste pleine en attente
        m_kitUi->dessinerSlider(
            fenetre,
            centreX + 270.0f,
            560.0f,
            540.0f,
            progressionApproche,
            false,
            false,
            false,
            2.3f
        );

        m_kitUi->dessinerInviteClignotanteTitre(
            fenetre,
            centreX,
            596.0f,
            m_tempsEcoule,
            true,
            1.95f
        );

        m_kitUi->getPolicePetite().dessinerTexteCentre(
            fenetre,
            m_enTransitionSortie
            ? "Entrée dans l'arène..."
            : "Appuyez sur Entrée, Espace ou Croix pour accéder au menu",
            centreX,
            618.0f,
            1.65f,
            sf::Color(175, 185, 210)
        );
    }
    else {
        fenetre.draw(m_spriteHero);
        fenetre.draw(m_spriteGolem);
        fenetre.draw(m_titreSecours);
        fenetre.draw(m_sousTitreSecours);
        fenetre.draw(m_inviteSecours);
    }

    if (m_voileTransition.getFillColor().a > 0) {
        fenetre.draw(m_voileTransition);
    }
}