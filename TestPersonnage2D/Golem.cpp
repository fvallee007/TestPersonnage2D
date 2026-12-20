#include "Golem.h"
#include "AppConstants.h"
#include <algorithm>
#include <cmath>

Golem::Golem()
    : Ennemi(AppConstants::PV_MAX_GOLEM, AppConstants::OFFSET_BARRE_VIE_GOLEM_Y, sf::Color(85, 215, 245))
    , m_etat(EtatGolem::Idle)
    , m_laserActif(false)
    , m_origineLaserX(48.0f)
    , m_origineLaserY(50.0f)
    , m_estAuSol(true)
    , m_surPlateforme(false)
    , m_meleeDejaTouchee(false)
    , m_projectileDejaTire(false)
    , m_projectilePret(false)
    , m_timerMaintienForteresse(0.0f)
    , m_timerFlashBlindage(0.0f)
    , m_cibleActuelleX(AppConstants::POSITION_DEPART_HERO_X)
    , m_cibleActuelleY(AppConstants::POSITION_SOL_Y)
    , m_timerCooldownMeleeIa(0.85f)
    , m_timerCooldownBrasIa(1.50f)
    , m_timerCooldownLaserIa(2.60f)
    , m_timerCooldownForteresseIa(4.50f)
    , m_timerCooldownSautIa(1.80f)
{
    m_position = sf::Vector2f(AppConstants::POSITION_DEPART_GOLEM_X, AppConstants::POSITION_SOL_Y);
}

void Golem::calculerPivotsSegments(
    const std::vector<std::pair<int, int>>& segments,
    std::vector<float>& outPivotsX,
    std::vector<float>& outBasPiedsY)
{
    outPivotsX.clear();
    outBasPiedsY.clear();

    sf::Image img;
    if (!img.loadFromFile(AppConstants::CHEMIN_GOLEM_SHEET) || segments.empty()) {
        return;
    }

    unsigned int largeurCase = img.getSize().x / static_cast<unsigned int>(AppConstants::COLONNES_GOLEM_SHEET);
    unsigned int hauteurCase = img.getSize().y / static_cast<unsigned int>(AppConstants::LIGNES_GOLEM_SHEET);

    std::vector<float> pivotsMesuresX;
    std::vector<float> basMesuresY;
    int totalPlans = 0;

    for (const auto& seg : segments) {
        int ligneCible = seg.first;
        int nbPlansLigne = seg.second;
        if (ligneCible < 0 || ligneCible >= AppConstants::LIGNES_GOLEM_SHEET || nbPlansLigne <= 0) {
            continue;
        }

        unsigned int debutY = static_cast<unsigned int>(ligneCible) * hauteurCase;
        unsigned int finY = debutY + hauteurCase;
        int nbCols = std::min(nbPlansLigne, AppConstants::COLONNES_GOLEM_SHEET);

        for (int col = 0; col < nbCols; ++col) {
            totalPlans++;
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

    outPivotsX.assign(static_cast<std::size_t>(std::max(1, totalPlans)), pivotFixeX);
    outBasPiedsY.assign(static_cast<std::size_t>(std::max(1, totalPlans)), basFixeY);
}

bool Golem::initialiser(const sf::Font& police) {
    initialiserHudEnnemi(police);

    const std::string& sheet = AppConstants::CHEMIN_GOLEM_SHEET;
    const int cols = AppConstants::COLONNES_GOLEM_SHEET;
    const int ligs = AppConstants::LIGNES_GOLEM_SHEET;

    const std::vector<std::pair<int, int>> segIdle = {
        { AppConstants::LIGNE_GOLEM_IDLE, AppConstants::NB_PLANS_GOLEM_IDLE }
    };
    const std::vector<std::pair<int, int>> segMove = {
        { AppConstants::LIGNE_GOLEM_MOVE, AppConstants::NB_PLANS_GOLEM_MOVE }
    };
    const std::vector<std::pair<int, int>> segAttack1 = {
        { AppConstants::LIGNE_GOLEM_MELEE, AppConstants::NB_PLANS_GOLEM_MELEE }
    };
    // Ligne 1 (charge runique) jumelée à Ligne 2 (tir bras-roquette)
    const std::vector<std::pair<int, int>> segAttack2 = {
        { AppConstants::LIGNE_GOLEM_GLOW, AppConstants::NB_PLANS_GOLEM_GLOW },
        { AppConstants::LIGNE_GOLEM_SHOOT_ARM, AppConstants::NB_PLANS_GOLEM_SHOOT_ARM }
    };
    // Ligne 1 (charge runique) jumelée à Ligne 5 (rayon laser)
    const std::vector<std::pair<int, int>> segAttack3 = {
        { AppConstants::LIGNE_GOLEM_GLOW, AppConstants::NB_PLANS_GOLEM_GLOW },
        { AppConstants::LIGNE_GOLEM_LASER_POSE, AppConstants::NB_PLANS_GOLEM_LASER_POSE }
    };
    // Ligne 1 (charge runique) jumelée à Ligne 3 (forteresse invincible)
    const std::vector<std::pair<int, int>> segForteresse = {
        { AppConstants::LIGNE_GOLEM_GLOW, AppConstants::NB_PLANS_GOLEM_GLOW },
        { AppConstants::LIGNE_GOLEM_BLOCK, AppConstants::NB_PLANS_GOLEM_BLOCK }
    };
    // Ligne 7 (10 plans) + Ligne 8 (4 plans) pour la dislocation complète
    const std::vector<std::pair<int, int>> segDeath = {
        { AppConstants::LIGNE_GOLEM_DEATH_1, AppConstants::NB_PLANS_GOLEM_DEATH_1 },
        { AppConstants::LIGNE_GOLEM_DEATH_2, AppConstants::NB_PLANS_GOLEM_DEATH_2 }
    };

    if (!m_animIdle.chargerSegmentsGrille(sheet, cols, ligs, segIdle, AppConstants::DUREE_PLAN_GOLEM_IDLE, true)) {
        return false;
    }
    if (!m_animMove.chargerSegmentsGrille(sheet, cols, ligs, segMove, AppConstants::DUREE_PLAN_GOLEM_MOVE, true)) {
        return false;
    }
    if (!m_animAttack1.chargerSegmentsGrille(sheet, cols, ligs, segAttack1, AppConstants::DUREE_PLAN_GOLEM_MELEE, false)) {
        return false;
    }
    if (!m_animAttack2.chargerSegmentsGrille(sheet, cols, ligs, segAttack2, AppConstants::DUREE_PLAN_GOLEM_SHOOT_ARM, false)) {
        return false;
    }
    if (!m_animAttack3.chargerSegmentsGrille(sheet, cols, ligs, segAttack3, AppConstants::DUREE_PLAN_GOLEM_LASER_POSE, false)) {
        return false;
    }
    if (!m_animForteresse.chargerSegmentsGrille(sheet, cols, ligs, segForteresse, AppConstants::DUREE_PLAN_GOLEM_BLOCK, false)) {
        return false;
    }
    if (!m_animDeath.chargerSegmentsGrille(sheet, cols, ligs, segDeath, AppConstants::DUREE_PLAN_GOLEM_DEATH, false)) {
        return false;
    }

    // Laser_sheet.png fait 1 colonne x 15 lignes (la ligne 0 est une marge vide) :
    // Lignes 1..8 : amorce de l'orbe | Lignes 9..14 : rayon laser + modulation pulsante
    const std::vector<std::pair<int, int>> segmentsLaserModulation = {
        { 1, 1 },{ 2, 1 },{ 3, 1 },{ 4, 1 },{ 5, 1 },{ 6, 1 },{ 7, 1 },{ 8, 1 },
        { 9, 1 },{ 10, 1 },{ 11, 1 },{ 12, 1 },{ 13, 1 },{ 14, 1 },
        { 13, 1 },{ 12, 1 },{ 11, 1 },{ 10, 1 },
        { 11, 1 },{ 12, 1 },{ 13, 1 },{ 14, 1 },
        { 13, 1 },{ 12, 1 },{ 11, 1 },{ 10, 1 },{ 9, 1 }
    };

    if (!m_animLaser.chargerSegmentsGrille(
        AppConstants::CHEMIN_GOLEM_LASER_SHEET,
        AppConstants::COLONNES_GOLEM_LASER_SHEET,
        AppConstants::LIGNES_GOLEM_LASER_SHEET,
        segmentsLaserModulation,
        0.048f,
        false)) {
        return false;
    }

    // Calibre le pivot fixe unique sur le cœur du faisceau (ligne 10 de la grille 1x15)
    sf::Image imgLaser;
    if (imgLaser.loadFromFile(AppConstants::CHEMIN_GOLEM_LASER_SHEET)) {
        unsigned int caseW = imgLaser.getSize().x;
        unsigned int caseH = imgLaser.getSize().y / static_cast<unsigned int>(AppConstants::LIGNES_GOLEM_LASER_SHEET);
        unsigned int debY = 10 * caseH;
        unsigned int finY = debY + caseH;
        unsigned int minX = caseW;
        unsigned int minY = finY;
        unsigned int maxY = debY;
        bool trouve = false;

        for (unsigned int y = debY; y < finY; ++y) {
            for (unsigned int x = 0; x < caseW; ++x) {
                if (imgLaser.getPixel(x, y).a > 15) {
                    if (x < minX) minX = x;
                    if (y < minY) minY = y;
                    if (y > maxY) maxY = y;
                    trouve = true;
                }
            }
        }
        if (trouve) {
            m_origineLaserX = static_cast<float>(minX) + 8.0f;
            m_origineLaserY = (static_cast<float>(minY - debY) + static_cast<float>(maxY - debY)) * 0.5f;
        }
    }

    calculerPivotsSegments(segIdle, m_pivotsIdleX, m_basIdleY);
    calculerPivotsSegments(segMove, m_pivotsMoveX, m_basMoveY);
    calculerPivotsSegments(segAttack1, m_pivotsAttack1X, m_basAttack1Y);
    calculerPivotsSegments(segAttack2, m_pivotsAttack2X, m_basAttack2Y);
    calculerPivotsSegments(segAttack3, m_pivotsAttack3X, m_basAttack3Y);
    calculerPivotsSegments(segForteresse, m_pivotsForteresseX, m_basForteresseY);
    calculerPivotsSegments(segDeath, m_pivotsDeathX, m_basDeathY);

    mettreAJourSprite();
    return true;
}


void Golem::reinitialiserCombat() {
    reinitialiserHudEnnemi();
    m_timerCooldownMeleeIa = 0.85f;
    m_timerCooldownBrasIa = 1.50f;
    m_timerCooldownLaserIa = 2.60f;
    m_timerCooldownForteresseIa = 4.50f;
    m_timerCooldownSautIa = 1.80f;
    m_position = sf::Vector2f(AppConstants::POSITION_DEPART_GOLEM_X, AppConstants::POSITION_SOL_Y);
    m_velocite = sf::Vector2f(0.0f, 0.0f);
    m_estAuSol = true;
    m_surPlateforme = false;
    m_regardeADroite = false;
    m_meleeDejaTouchee = false;
    m_projectileDejaTire = false;
    m_projectilePret = false;
    m_laserActif = false;
    m_animLaser.reinitialiser();
    m_timerMaintienForteresse = 0.0f;
    m_timerFlashBlindage = 0.0f;
    changerEtat(EtatGolem::Idle);
    mettreAJourSprite();
}

void Golem::changerEtat(EtatGolem nouvelEtat) {
    if (m_etat == nouvelEtat) {
        return;
    }

    m_etat = nouvelEtat;

    switch (m_etat) {
    case EtatGolem::Idle:                  m_animIdle.reinitialiser();       break;
    case EtatGolem::Move:                  m_animMove.reinitialiser();       break;
    case EtatGolem::Attack1Frappe:         m_animAttack1.reinitialiser();    break;
    case EtatGolem::Attack2BrasProjectile: m_animAttack2.reinitialiser();    break;
    case EtatGolem::Attack3Laser:          m_animAttack3.reinitialiser();    break;
    case EtatGolem::ForteresseRunique:     m_animForteresse.reinitialiser(); break;
    case EtatGolem::Death:                 m_animDeath.reinitialiser();      break;
    }
}

bool Golem::estEnActionVerrouillee() const {
    return m_etat == EtatGolem::Attack1Frappe ||
        m_etat == EtatGolem::Attack2BrasProjectile ||
        m_etat == EtatGolem::Attack3Laser ||
        m_etat == EtatGolem::ForteresseRunique;
}

bool Golem::estInvincibleForteresse() const {
    return m_etat == EtatGolem::ForteresseRunique &&
        m_animForteresse.getIndexActuel() >= static_cast<std::size_t>(AppConstants::NB_PLANS_GOLEM_GLOW);
}

bool Golem::sauter() {
    if (m_etat == EtatGolem::Death || estEnActionVerrouillee() || m_timerStun > 0.0f) {
        return false;
    }

    if (!m_estAuSol) {
        return false;
    }

    m_velocite.y = AppConstants::FORCE_SAUT_GOLEM;
    m_estAuSol = false;
    m_surPlateforme = false;
    return true;
}

bool Golem::lancerFrappeMelee() {
    if (m_etat == EtatGolem::Death || estEnActionVerrouillee() || m_timerStun > 0.0f) {
        return false;
    }

    m_meleeDejaTouchee = false;
    m_velocite.x = 0.0f;
    afficherNomAttaqueFlottant("POING SISMIQUE", sf::Color(215, 225, 245));
    changerEtat(EtatGolem::Attack1Frappe);
    return true;
}

bool Golem::lancerBrasProjectile(float cibleX, float cibleY) {
    if (m_etat == EtatGolem::Death || estEnActionVerrouillee() || m_timerStun > 0.0f) {
        return false;
    }

    m_cibleActuelleX = cibleX;
    m_cibleActuelleY = cibleY;
    m_regardeADroite = (cibleX >= m_position.x);
    m_projectileDejaTire = false;
    m_projectilePret = false;
    m_velocite.x = 0.0f;
    afficherNomAttaqueFlottant("BRAS-FUSEE RUNIQUE", sf::Color(115, 235, 255));
    changerEtat(EtatGolem::Attack2BrasProjectile);
    return true;
}

bool Golem::lancerRayonLaser(float cibleX) {
    if (m_etat == EtatGolem::Death || estEnActionVerrouillee() || m_timerStun > 0.0f) {
        return false;
    }

    m_regardeADroite = (cibleX >= m_position.x);
    m_meleeDejaTouchee = false;
    m_laserActif = false;
    m_animLaser.reinitialiser();
    m_velocite.x = 0.0f;
    afficherNomAttaqueFlottant("RAYON RUNIQUE !", sf::Color(95, 245, 255));
    changerEtat(EtatGolem::Attack3Laser);
    return true;
}

bool Golem::activerForteresseRunique() {
    if (m_etat == EtatGolem::Death || estEnActionVerrouillee() || m_timerStun > 0.0f) {
        return false;
    }

    m_timerMaintienForteresse = AppConstants::DUREE_INVINCIBILITE_GOLEM;
    m_timerFlashBlindage = 0.0f;
    m_velocite.x = 0.0f;
    afficherNomAttaqueFlottant("FORTERESSE RUNIQUE (INVINCIBLE)", sf::Color(135, 245, 255));
    changerEtat(EtatGolem::ForteresseRunique);
    return true;
}

void Golem::subirDegat(int degats) {
    if (m_etat == EtatGolem::Death) {
        return;
    }

    if (estInvincibleForteresse()) {
        m_timerFlashBlindage = 0.16f;
        afficherNomAttaqueFlottant("INVINCIBLE !", sf::Color(130, 240, 255));
        return;
    }

    m_timerPauseTrainee = AppConstants::DELAI_PAUSE_TRAINEE_DEGAT;
    m_pointsDeVie = std::max(0, m_pointsDeVie - degats);
    ajouterTexteDegatFlottant(degats);

    if (m_pointsDeVie == 0) {
        m_timerStun = 0.0f;
        m_laserActif = false;
        m_velocite.x = 0.0f;
        changerEtat(EtatGolem::Death);
    }
}

bool Golem::recevoirImpactRoulade(float dureeStun) {
    if (m_etat == EtatGolem::Death || estInvincibleForteresse() || m_timerImmuniteStun > 0.0f || m_timerStun > 0.0f) {
        return false;
    }

    m_timerStun = dureeStun * 0.75f;
    m_timerImmuniteStun = AppConstants::DUREE_IMMUNITE_STUN_WORM;
    m_laserActif = false;
    m_velocite.x = 0.0f;
    afficherNomAttaqueFlottant("ETOURDI !", sf::Color(135, 235, 255));
    changerEtat(EtatGolem::Idle);
    return true;
}

void Golem::traiterEvenementControle(
    const sf::Event& evenement,
    const ContexteCibleEnnemi& cible,
    const GestionnaireManette& manette,
    GestionnaireAudio& audio,
    SourceControle source)
{
    bool clavierAutorise = (source != SourceControle::ManetteUniquement);
    bool manetteAutorisee = (source != SourceControle::ClavierUniquement);

    if (manetteAutorisee && evenement.type == sf::Event::JoystickButtonPressed) {
        ActionManette action = manette.traduireBoutonPresse(evenement);
        if (action == ActionManette::Sauter) {
            if (sauter()) {
                audio.jouerSon(IdSon::SautHero, 0.85f);
            }
        }
        else if (action == ActionManette::Roulade) {
            if (activerForteresseRunique()) {
                audio.jouerSon(IdSon::ParadeBouclier, 0.85f);
            }
        }
        else if (action == ActionManette::Attaque1) {
            if (lancerFrappeMelee()) {
                audio.jouerSon(IdSon::EpeeAttaque2, 0.80f);
            }
        }
        else if (action == ActionManette::Attaque2) {
            if (lancerBrasProjectile(cible.positionX, cible.positionY)) {
                audio.jouerSon(IdSon::OrbeArcaniqueSorciere, 0.90f);
            }
        }
        else if (action == ActionManette::Attaque3) {
            if (lancerRayonLaser(cible.positionX)) {
                audio.jouerSon(IdSon::TorrentFlammeWizard, 1.10f);
            }
        }
        else if (action == ActionManette::SubirDegatTest && clavierAutorise) {
            subirDegat(10);
            audio.jouerSon(IdSon::ImpactEpeeChair);
        }
    }
    else if (clavierAutorise && evenement.type == sf::Event::KeyPressed) {
        if (evenement.key.code == sf::Keyboard::Space || evenement.key.code == sf::Keyboard::Up || evenement.key.code == sf::Keyboard::W) {
            if (sauter()) {
                audio.jouerSon(IdSon::SautHero, 0.85f);
            }
        }
        else if (evenement.key.code == sf::Keyboard::E || evenement.key.code == sf::Keyboard::LControl || evenement.key.code == sf::Keyboard::C) {
            if (activerForteresseRunique()) {
                audio.jouerSon(IdSon::ParadeBouclier, 0.85f);
            }
        }
        else if (evenement.key.code == sf::Keyboard::J || evenement.key.code == sf::Keyboard::Num1 || evenement.key.code == sf::Keyboard::Numpad1 || evenement.key.code == sf::Keyboard::Enter) {
            if (lancerFrappeMelee()) {
                audio.jouerSon(IdSon::EpeeAttaque2, 0.80f);
            }
        }
        else if (evenement.key.code == sf::Keyboard::K || evenement.key.code == sf::Keyboard::Num2 || evenement.key.code == sf::Keyboard::Numpad2) {
            if (lancerBrasProjectile(cible.positionX, cible.positionY)) {
                audio.jouerSon(IdSon::OrbeArcaniqueSorciere, 0.90f);
            }
        }
        else if (evenement.key.code == sf::Keyboard::L || evenement.key.code == sf::Keyboard::Num3 || evenement.key.code == sf::Keyboard::Numpad3) {
            if (lancerRayonLaser(cible.positionX)) {
                audio.jouerSon(IdSon::TorrentFlammeWizard, 1.10f);
            }
        }
        else if (evenement.key.code == sf::Keyboard::H) {
            subirDegat(10);
            audio.jouerSon(IdSon::ImpactEpeeChair);
        }
    }
    else if (clavierAutorise && evenement.type == sf::Event::MouseButtonPressed) {
        if (evenement.mouseButton.button == sf::Mouse::Left) {
            if (lancerFrappeMelee()) {
                audio.jouerSon(IdSon::EpeeAttaque2, 0.80f);
            }
        }
        else if (evenement.mouseButton.button == sf::Mouse::Right) {
            if (lancerBrasProjectile(cible.positionX, cible.positionY)) {
                audio.jouerSon(IdSon::OrbeArcaniqueSorciere, 0.90f);
            }
        }
    }
}

void Golem::mettreAJourIa(float dt, const ContexteCibleEnnemi& cible, const std::vector<sf::FloatRect>& plateformes) {
    if (cible.estMort) {
        m_velocite.x = 0.0f;
        return;
    }

    if (m_timerCooldownMeleeIa > 0.0f) m_timerCooldownMeleeIa = std::max(0.0f, m_timerCooldownMeleeIa - dt);
    if (m_timerCooldownBrasIa > 0.0f) m_timerCooldownBrasIa = std::max(0.0f, m_timerCooldownBrasIa - dt);
    if (m_timerCooldownLaserIa > 0.0f) m_timerCooldownLaserIa = std::max(0.0f, m_timerCooldownLaserIa - dt);
    if (m_timerCooldownForteresseIa > 0.0f) m_timerCooldownForteresseIa = std::max(0.0f, m_timerCooldownForteresseIa - dt);
    if (m_timerCooldownSautIa > 0.0f) m_timerCooldownSautIa = std::max(0.0f, m_timerCooldownSautIa - dt);

    if (estEnActionVerrouillee()) {
        m_velocite.x = 0.0f;
        return;
    }

    float dx = cible.positionX - m_position.x;
    float distanceX = std::abs(dx);
    float distanceY = std::abs(cible.positionY - m_position.y);
    m_regardeADroite = (dx >= 0.0f);

    if (cible.positionY < m_position.y - 30.0f && m_estAuSol && m_timerCooldownSautIa <= 0.0f) {
        for (const auto& plat : plateformes) {
            if (plat.top < m_position.y - 20.0f && plat.top >= m_position.y - 165.0f) {
                float centrePlatX = plat.left + plat.width * 0.5f;
                if (std::abs(m_position.x - centrePlatX) <= 190.0f) {
                    m_timerCooldownSautIa = 2.20f;
                    sauter();
                    return;
                }
            }
        }
    }

    if (!cible.estSurPlateforme && m_surPlateforme) {
        m_surPlateforme = false;
        m_estAuSol = false;
        m_position.y += 4.0f;
    }

    // 1. Forteresse Runique (invincible 2s) quand le Héros presse le Golem au corps-à-corps ou sous 60 % PV
    if (m_timerCooldownForteresseIa <= 0.0f && distanceX <= 170.0f && m_pointsDeVie < m_pointsDeVieMax) {
        m_timerCooldownForteresseIa = AppConstants::COOLDOWN_FORTERESSE_GOLEM;
        activerForteresseRunique();
        return;
    }

    // 2. Poing Sismique à courte portée
    if (m_timerCooldownMeleeIa <= 0.0f && distanceX <= AppConstants::DISTANCE_MELEE_GOLEM && distanceY <= 85.0f) {
        m_timerCooldownMeleeIa = AppConstants::COOLDOWN_MELEE_GOLEM;
        lancerFrappeMelee();
        return;
    }

    // 3. Rayon Laser horizontal à moyenne portée quand aligné verticalement
    if (m_timerCooldownLaserIa <= 0.0f && distanceX >= 170.0f && distanceX <= 540.0f && distanceY <= 70.0f) {
        m_timerCooldownLaserIa = AppConstants::COOLDOWN_LASER_GOLEM;
        lancerRayonLaser(cible.positionX);
        return;
    }

    // 4. Tir du bras-roquette à distance
    if (m_timerCooldownBrasIa <= 0.0f && distanceX >= 210.0f) {
        m_timerCooldownBrasIa = AppConstants::COOLDOWN_TIR_BRAS_GOLEM;
        lancerBrasProjectile(cible.positionX, cible.positionY);
        return;
    }

    // 5. Marche lourde vers la cible
    if (distanceX > AppConstants::DISTANCE_MELEE_GOLEM - 15.0f) {
        float dirAvance = m_regardeADroite ? 1.0f : -1.0f;
        m_velocite.x = dirAvance * AppConstants::VITESSE_MARCHE_GOLEM;
    }
    else {
        m_velocite.x = 0.0f;
    }
}

void Golem::mettreAJour(
    float dt,
    bool estControle,
    const ContexteCibleEnnemi& cible,
    bool iaActive,
    const std::vector<sf::FloatRect>& plateformes,
    const GestionnaireManette& manette,
    GestionnaireAudio& audio,
    SourceControle source)
{
    mettreAJourHudEnnemi(dt);

    m_cibleActuelleX = cible.positionX;
    m_cibleActuelleY = cible.positionY;

    EtatGolem etatAvant = m_etat;

    if (m_timerStun > 0.0f) {
        m_timerStun = std::max(0.0f, m_timerStun - dt);
    }
    if (m_timerImmuniteStun > 0.0f) {
        m_timerImmuniteStun = std::max(0.0f, m_timerImmuniteStun - dt);
    }
    if (m_timerFlashBlindage > 0.0f) {
        m_timerFlashBlindage = std::max(0.0f, m_timerFlashBlindage - dt);
    }

    if (m_etat == EtatGolem::Death) {
        if (!m_estAuSol) {
            m_velocite.y += AppConstants::GRAVITE * dt;
            m_position.y += m_velocite.y * dt;
            if (m_position.y >= AppConstants::POSITION_SOL_Y) {
                m_position.y = AppConstants::POSITION_SOL_Y;
                m_velocite.y = 0.0f;
                m_estAuSol = true;
            }
        }
        m_velocite.x = 0.0f;
        m_animDeath.mettreAJour(dt);
        mettreAJourSprite();
        return;
    }

    if (m_timerStun > 0.0f) {
        m_velocite.x = 0.0f;
        m_animIdle.mettreAJour(dt);
        mettreAJourSprite();
        return;
    }

    if (estControle) {
        bool clavierAutorise = (source != SourceControle::ManetteUniquement);
        bool manetteAutorisee = (source != SourceControle::ClavierUniquement);

        bool veutGauche = (clavierAutorise && (sf::Keyboard::isKeyPressed(sf::Keyboard::Left) || sf::Keyboard::isKeyPressed(sf::Keyboard::A)))
            || (manetteAutorisee && manette.estGaucheMaintenu());
        bool veutDroite = (clavierAutorise && (sf::Keyboard::isKeyPressed(sf::Keyboard::Right) || sf::Keyboard::isKeyPressed(sf::Keyboard::D)))
            || (manetteAutorisee && manette.estDroiteMaintenu());
        bool veutDescendrePlateforme = (clavierAutorise && (sf::Keyboard::isKeyPressed(sf::Keyboard::Down) || sf::Keyboard::isKeyPressed(sf::Keyboard::S)))
            || (manetteAutorisee && manette.estBasMaintenu());

        if (veutDescendrePlateforme && m_surPlateforme) {
            m_surPlateforme = false;
            m_estAuSol = false;
            m_position.y += 4.0f;
        }

        if (!estEnActionVerrouillee()) {
            if (veutGauche && !veutDroite) {
                m_regardeADroite = false;
                m_velocite.x = -AppConstants::VITESSE_MARCHE_GOLEM;
            }
            else if (veutDroite && !veutGauche) {
                m_regardeADroite = true;
                m_velocite.x = AppConstants::VITESSE_MARCHE_GOLEM;
            }
            else {
                m_velocite.x = 0.0f;
            }
        }
        else {
            m_velocite.x = 0.0f;
        }
    }
    else if (iaActive) {
        mettreAJourIa(dt, cible, plateformes);
        if (etatAvant != EtatGolem::Attack1Frappe && m_etat == EtatGolem::Attack1Frappe) {
            audio.jouerSon(IdSon::EpeeAttaque2, 0.80f);
        }
        else if (etatAvant != EtatGolem::Attack2BrasProjectile && m_etat == EtatGolem::Attack2BrasProjectile) {
            audio.jouerSon(IdSon::OrbeArcaniqueSorciere, 0.90f);
        }
        else if (etatAvant != EtatGolem::Attack3Laser && m_etat == EtatGolem::Attack3Laser) {
            audio.jouerSon(IdSon::TorrentFlammeWizard, 1.10f);
        }
        else if (etatAvant != EtatGolem::ForteresseRunique && m_etat == EtatGolem::ForteresseRunique) {
            audio.jouerSon(IdSon::ParadeBouclier, 0.85f);
        }
        else if (!m_estAuSol && m_velocite.y < -650.0f) {
            audio.jouerSon(IdSon::SautHero, 0.85f);
        }
    }
    else {
        m_velocite.x = 0.0f;
    }

    float ancienY = m_position.y;
    m_velocite.y += AppConstants::GRAVITE * dt;
    m_position += m_velocite * dt;

    float margeBord = 78.0f;
    m_position.x = std::clamp(m_position.x, margeBord, static_cast<float>(AppConstants::LARGEUR_MONDE) - margeBord);
    m_surPlateforme = false;
    for (const auto& plat : plateformes) {
        if (m_velocite.y >= 0.0f &&
            ancienY <= plat.top + 6.0f &&
            m_position.y >= plat.top &&
            m_position.x >= plat.left &&
            m_position.x <= plat.left + plat.width) {
            m_position.y = plat.top;
            m_velocite.y = 0.0f;
            m_estAuSol = true;
            m_surPlateforme = true;
            break;
        }
    }

    if (!m_surPlateforme) {
        if (m_position.y >= AppConstants::POSITION_SOL_Y) {
            m_position.y = AppConstants::POSITION_SOL_Y;
            m_velocite.y = 0.0f;
            m_estAuSol = true;
        }
        else {
            m_estAuSol = false;
        }
    }

    if (m_etat == EtatGolem::Attack1Frappe) {
        m_animAttack1.mettreAJour(dt);
        if (m_animAttack1.estTerminee()) {
            changerEtat(EtatGolem::Idle);
        }
    }
    else if (m_etat == EtatGolem::Attack2BrasProjectile) {
        m_animAttack2.mettreAJour(dt);
        // 8 plans de charge (ligne 1) + 9 plans de tir (ligne 2) -> détachement du bras au plan 15
        if (!m_projectileDejaTire && m_animAttack2.getIndexActuel() >= AppConstants::PLAN_TIR_BRAS_GOLEM) {
            m_projectileDejaTire = true;
            float dirX = m_regardeADroite ? 1.0f : -1.0f;
            sf::Vector2f depart(
                m_position.x + dirX * AppConstants::DECALAGE_TIR_BRAS_GOLEM_X,
                m_position.y + AppConstants::DECALAGE_TIR_BRAS_GOLEM_Y
            );
            float cibleViserY = (cible.centreHurtboxY > 10.0f) ? cible.centreHurtboxY : (m_cibleActuelleY - 46.0f);
            sf::Vector2f vecteurCible(m_cibleActuelleX - depart.x, cibleViserY - depart.y);
            float len = std::sqrt(vecteurCible.x * vecteurCible.x + vecteurCible.y * vecteurCible.y);
            if (len > 0.001f) {
                vecteurCible /= len;
            }
            else {
                vecteurCible = sf::Vector2f(dirX, 0.0f);
            }

            m_prochainProjectile.positionDepart = depart;
            m_prochainProjectile.directionNormalisee = vecteurCible;
            m_prochainProjectile.estOrbeSorciere = false;
            m_prochainProjectile.estOrbeNecromancien = false;
            m_prochainProjectile.estBrasGolem = true;
            m_prochainProjectile.sonTir = IdSon::ExplosionBouleDeFeu;
            m_projectilePret = true;
        }
        if (m_animAttack2.estTerminee()) {
            changerEtat(EtatGolem::Idle);
        }
    }
    else if (m_etat == EtatGolem::Attack3Laser) {
        m_animAttack3.mettreAJour(dt);
        std::size_t idxPose = m_animAttack3.getIndexActuel();

        // Déclenche le rayon laser dès la fin de la charge runique (plan 8)
        if (!m_laserActif && idxPose >= static_cast<std::size_t>(AppConstants::NB_PLANS_GOLEM_GLOW)) {
            m_laserActif = true;
            m_animLaser.reinitialiser();
            m_meleeDejaTouchee = false;
        }

        if (m_laserActif) {
            m_animLaser.mettreAJour(dt);
            if (m_animLaser.estTerminee() && m_animAttack3.estTerminee()) {
                m_laserActif = false;
                changerEtat(EtatGolem::Idle);
            }
        }
        else if (m_animAttack3.estTerminee()) {
            changerEtat(EtatGolem::Idle);
        }
    }
    else if (m_etat == EtatGolem::ForteresseRunique) {
        m_animForteresse.mettreAJour(dt);
        // Une fois la posture repliée (ligne 3) atteinte, il reste immobile et invincible pendant 2.0s
        if (m_animForteresse.estTerminee()) {
            m_timerMaintienForteresse -= dt;
            if (m_timerMaintienForteresse <= 0.0f) {
                changerEtat(EtatGolem::Idle);
            }
        }
    }
    else if (std::abs(m_velocite.x) > 5.0f) {
        changerEtat(EtatGolem::Move);
        m_animMove.mettreAJour(dt);
    }
    else {
        changerEtat(EtatGolem::Idle);
        m_animIdle.mettreAJour(dt);
    }

    mettreAJourSprite();
}

bool Golem::verifierEtRecupererProjectile(EmissionProjectileEnnemi& outEmission) {
    if (!m_projectilePret) {
        return false;
    }
    outEmission = m_prochainProjectile;
    m_projectilePret = false;
    return true;
}

bool Golem::aUneAttaqueMeleeActive() const {
    if (m_meleeDejaTouchee) {
        return false;
    }

    if (m_etat == EtatGolem::Attack1Frappe) {
        std::size_t plan = m_animAttack1.getIndexActuel();
        return plan >= 3 && plan <= 6;
    }

    if (m_etat == EtatGolem::Attack3Laser && m_laserActif) {
        std::size_t planLaser = m_animLaser.getIndexActuel();
        return planLaser >= 8 && planLaser <= 26;
    }

    return false;
}


sf::FloatRect Golem::getHitboxMelee() const {
    float dir = m_regardeADroite ? 1.0f : -1.0f;

    if (m_etat == EtatGolem::Attack3Laser && m_laserActif) {
        float longueurLaser = 560.0f;
        float hauteurLaser = 44.0f;
        float departX = m_position.x + dir * 48.0f;
        float gauche = m_regardeADroite ? departX : (departX - longueurLaser);
        return sf::FloatRect(
            gauche,
            m_position.y - 98.0f,
            longueurLaser,
            hauteurLaser
        );
    }

    float largeur = 115.0f;
    float hauteur = 96.0f;
    float centreX = m_position.x + dir * 72.0f;
    return sf::FloatRect(
        centreX - largeur * 0.5f,
        m_position.y - hauteur,
        largeur,
        hauteur
    );
}

int Golem::getDegatsMelee() const {
    if (m_etat == EtatGolem::Attack3Laser) {
        return AppConstants::DEGATS_LASER_GOLEM;
    }
    if (m_etat == EtatGolem::Attack1Frappe) {
        return AppConstants::DEGATS_MELEE_GOLEM;
    }
    return 0;
}

void Golem::marquerMeleeDejaTouchee() {
    m_meleeDejaTouchee = true;
}

void Golem::mettreAJourSprite() {
    const Animation* animCourante = &m_animIdle;
    const std::vector<float>* pivotsCourants = &m_pivotsIdleX;
    const std::vector<float>* basCourants = &m_basIdleY;

    switch (m_etat) {
    case EtatGolem::Idle:
        animCourante = &m_animIdle;
        pivotsCourants = &m_pivotsIdleX;
        basCourants = &m_basIdleY;
        break;
    case EtatGolem::Move:
        animCourante = &m_animMove;
        pivotsCourants = &m_pivotsMoveX;
        basCourants = &m_basMoveY;
        break;
    case EtatGolem::Attack1Frappe:
        animCourante = &m_animAttack1;
        pivotsCourants = &m_pivotsAttack1X;
        basCourants = &m_basAttack1Y;
        break;
    case EtatGolem::Attack2BrasProjectile:
        animCourante = &m_animAttack2;
        pivotsCourants = &m_pivotsAttack2X;
        basCourants = &m_basAttack2Y;
        break;
    case EtatGolem::Attack3Laser:
        animCourante = &m_animAttack3;
        pivotsCourants = &m_pivotsAttack3X;
        basCourants = &m_basAttack3Y;
        break;
    case EtatGolem::ForteresseRunique:
        animCourante = &m_animForteresse;
        pivotsCourants = &m_pivotsForteresseX;
        basCourants = &m_basForteresseY;
        break;
    case EtatGolem::Death:
        animCourante = &m_animDeath;
        pivotsCourants = &m_pivotsDeathX;
        basCourants = &m_basDeathY;
        break;
    }

    m_sprite.setTexture(animCourante->getTextureActuelle(), true);
    m_sprite.setTextureRect(animCourante->getRectActuel());

    sf::FloatRect limites = m_sprite.getLocalBounds();
    std::size_t idx = animCourante->getIndexActuel();

    float origineX = (idx < pivotsCourants->size()) ? (*pivotsCourants)[idx] : (limites.width * 0.5f);
    float origineY = (idx < basCourants->size()) ? (*basCourants)[idx] : (limites.height * 0.72f);

    m_sprite.setOrigin(origineX, origineY);

    float echelleX = m_regardeADroite ? AppConstants::ECHELLE_GOLEM : -AppConstants::ECHELLE_GOLEM;
    m_sprite.setScale(echelleX, AppConstants::ECHELLE_GOLEM);
    m_sprite.setPosition(m_position.x, m_position.y);

    if (m_timerStun > 0.0f && m_etat != EtatGolem::Death) {
        float pulsation = 0.5f + 0.5f * std::sin(m_timerStun * 16.0f);
        sf::Uint8 canalBleu = static_cast<sf::Uint8>(215 + 40 * pulsation);
        m_sprite.setColor(sf::Color(145, 225, canalBleu));
    }
    else if (estInvincibleForteresse()) {
        if (m_timerFlashBlindage > 0.0f) {
            m_sprite.setColor(sf::Color(180, 255, 255));
        }
        else {
            m_sprite.setColor(sf::Color(135, 225, 255));
        }
    }
    else {
        m_sprite.setColor(sf::Color::White);
    }

    if (m_laserActif) {
        m_spriteLaser.setTexture(m_animLaser.getTextureActuelle(), true);
        m_spriteLaser.setTextureRect(m_animLaser.getRectActuel());
        m_spriteLaser.setOrigin(m_origineLaserX, m_origineLaserY);
        float dir = m_regardeADroite ? 1.0f : -1.0f;
        m_spriteLaser.setScale(dir * AppConstants::ECHELLE_GOLEM, AppConstants::ECHELLE_GOLEM);
        m_spriteLaser.setPosition(m_position.x + dir * 48.0f, m_position.y - 76.0f);
    }
}


void Golem::dessiner(sf::RenderWindow& fenetre, bool afficherHitboxes) const {
    fenetre.draw(m_sprite);

    if (m_laserActif) {
        fenetre.draw(m_spriteLaser);
    }

    dessinerBarreVieEnnemi(fenetre);

    if (afficherHitboxes) {
        sf::FloatRect hurt = getHurtbox();
        sf::RectangleShape rectHurt(sf::Vector2f(hurt.width, hurt.height));
        rectHurt.setPosition(hurt.left, hurt.top);
        rectHurt.setFillColor(estInvincibleForteresse() ? sf::Color(80, 220, 255, 75) : sf::Color(0, 220, 100, 55));
        rectHurt.setOutlineThickness(1.5f);
        rectHurt.setOutlineColor(estInvincibleForteresse() ? sf::Color::Cyan : sf::Color::Green);
        fenetre.draw(rectHurt);

        if (aUneAttaqueMeleeActive()) {
            sf::FloatRect hit = getHitboxMelee();
            sf::RectangleShape rectHit(sf::Vector2f(hit.width, hit.height));
            rectHit.setPosition(hit.left, hit.top);
            rectHit.setFillColor(sf::Color(255, 50, 50, 75));
            rectHit.setOutlineThickness(1.5f);
            rectHit.setOutlineColor(sf::Color::Red);
            fenetre.draw(rectHit);
        }
    }
}

bool Golem::estMort() const {
    return m_etat == EtatGolem::Death;
}

std::vector<sf::FloatRect> Golem::getHurtboxes() const {
    return { getHurtbox() };
}

sf::FloatRect Golem::getHurtbox() const {
    return sf::FloatRect(
        m_position.x - AppConstants::HURTBOX_GOLEM_LARGEUR / 2.0f,
        m_position.y - AppConstants::HURTBOX_GOLEM_HAUTEUR,
        AppConstants::HURTBOX_GOLEM_LARGEUR,
        AppConstants::HURTBOX_GOLEM_HAUTEUR
    );
}

void Golem::attaquer(int numeroAttaque) {
    if (numeroAttaque == 1) {
        lancerFrappeMelee();
    }
    else if (numeroAttaque == 2) {
        lancerBrasProjectile(m_cibleCombatX, m_cibleCombatY);
    }
    else {
        lancerRayonLaser(m_cibleCombatX);
    }
}