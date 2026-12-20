#include "Necromancien.h"
#include "AppConstants.h"
#include <algorithm>
#include <cmath>

Necromancien::Necromancien()
    : Ennemi(AppConstants::PV_MAX_NECROMANCIEN, AppConstants::OFFSET_BARRE_VIE_NECROMANCIEN_Y, sf::Color(215, 55, 85))
    , m_etat(EtatNecromancien::Idle)
    , m_estAuSol(true)
    , m_surPlateforme(false)
    , m_projectileDejaTire(false)
    , m_projectilePret(false)
    , m_thunderstrikeActif(false)
    , m_zoneMaledictionPrete(false)
    , m_zoneMaledictionDeclenchee(false)
    , m_timerPreavisMalediction(0.0f)
    , m_invocationDejaDeclenchee(false)
    , m_invocationPrete(false)
    , m_directionInvocation(false)
    , m_cibleActuelleX(AppConstants::POSITION_DEPART_HERO_X)
    , m_cibleActuelleY(AppConstants::POSITION_SOL_Y)
    , m_timerCooldownTirIa(0.95f)
    , m_timerCooldownInvocationIa(1.80f)
    , m_timerCooldownMaledictionIa(2.80f)
    , m_timerCooldownSautIa(1.50f)
{
    m_position = sf::Vector2f(AppConstants::POSITION_DEPART_NECROMANCIEN_X, AppConstants::POSITION_SOL_Y);
}
void Necromancien::calculerPivotsGrille(
    int ligneCible,
    int nbPlansLigne,
    std::vector<float>& outPivotsX,
    std::vector<float>& outBasPiedsY)
{
    outPivotsX.clear();
    outBasPiedsY.clear();

    sf::Image img;
    if (!img.loadFromFile(AppConstants::CHEMIN_NECROMANCIEN_SHEET) || nbPlansLigne <= 0) {
        return;
    }

    unsigned int largeurTotale = img.getSize().x;
    unsigned int hauteurTotale = img.getSize().y;
    unsigned int largeurCase = largeurTotale / static_cast<unsigned int>(AppConstants::COLONNES_NECROMANCIEN_SHEET);
    unsigned int hauteurCase = hauteurTotale / static_cast<unsigned int>(AppConstants::LIGNES_NECROMANCIEN_SHEET);
    unsigned int debutY = static_cast<unsigned int>(ligneCible) * hauteurCase;
    unsigned int finY = debutY + hauteurCase;

    std::vector<float> pivotsMesuresX;
    std::vector<float> basMesuresY;
    pivotsMesuresX.reserve(nbPlansLigne);
    basMesuresY.reserve(nbPlansLigne);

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

    // Axe horizontal et ligne de base fixes pour toute la séquence afin d'éviter toute oscillation en X/Y
    float pivotFixeX = static_cast<float>(largeurCase) * 0.5f;
    if (!pivotsMesuresX.empty()) {
        std::sort(pivotsMesuresX.begin(), pivotsMesuresX.end());
        pivotFixeX = pivotsMesuresX[pivotsMesuresX.size() / 2];
    }

    float basFixeY = static_cast<float>(hauteurCase) * 0.78f;
    if (!basMesuresY.empty()) {
        basFixeY = *std::max_element(basMesuresY.begin(), basMesuresY.end());
    }

    outPivotsX.assign(nbPlansLigne, pivotFixeX);
    outBasPiedsY.assign(nbPlansLigne, basFixeY);
}

bool Necromancien::initialiser(const sf::Font& police) {
    initialiserHudEnnemi(police);

    const int cols = AppConstants::COLONNES_NECROMANCIEN_SHEET;
    const int ligs = AppConstants::LIGNES_NECROMANCIEN_SHEET;
    const std::string& sheet = AppConstants::CHEMIN_NECROMANCIEN_SHEET;

    if (!m_animIdle.chargerLigneGrille(sheet, cols, ligs, AppConstants::LIGNE_NECROMANCIEN_IDLE, AppConstants::NB_PLANS_NECROMANCIEN_IDLE, AppConstants::DUREE_PLAN_NECROMANCIEN_IDLE, true)) {
        return false;
    }
    if (!m_animMove.chargerLigneGrille(sheet, cols, ligs, AppConstants::LIGNE_NECROMANCIEN_MOVE, AppConstants::NB_PLANS_NECROMANCIEN_MOVE, AppConstants::DUREE_PLAN_NECROMANCIEN_MOVE, true)) {
        return false;
    }
    if (!m_animAttack1.chargerLigneGrille(sheet, cols, ligs, AppConstants::LIGNE_NECROMANCIEN_ATTACK1, AppConstants::NB_PLANS_NECROMANCIEN_ATTACK1, AppConstants::DUREE_PLAN_NECROMANCIEN_ATTACK1, false)) {
        return false;
    }
    if (!m_animAttack2.chargerLigneGrille(sheet, cols, ligs, AppConstants::LIGNE_NECROMANCIEN_ATTACK2, AppConstants::NB_PLANS_NECROMANCIEN_ATTACK2, AppConstants::DUREE_PLAN_NECROMANCIEN_ATTACK2, false)) {
        return false;
    }
    if (!m_animAttack3.chargerLigneGrille(sheet, cols, ligs, AppConstants::LIGNE_NECROMANCIEN_ATTACK3, AppConstants::NB_PLANS_NECROMANCIEN_ATTACK3, AppConstants::DUREE_PLAN_NECROMANCIEN_ATTACK3, false)) {
        return false;
    }
    if (!m_animTakeHit.chargerLigneGrille(sheet, cols, ligs, AppConstants::LIGNE_NECROMANCIEN_TAKE_HIT, AppConstants::NB_PLANS_NECROMANCIEN_TAKE_HIT, AppConstants::DUREE_PLAN_NECROMANCIEN_TAKE_HIT, false)) {
        return false;
    }
    if (!m_animDeath.chargerLigneGrille(sheet, cols, ligs, AppConstants::LIGNE_NECROMANCIEN_DEATH, AppConstants::NB_PLANS_NECROMANCIEN_DEATH, AppConstants::DUREE_PLAN_NECROMANCIEN_DEATH, false)) {
        return false;
    }
    if (!m_animThunderstrike.chargerPlanche(
        AppConstants::CHEMIN_VFX_THUNDERSTRIKE_NECROMANCIEN,
        AppConstants::NB_PLANS_VFX_THUNDERSTRIKE,
        AppConstants::DUREE_PLAN_VFX_THUNDERSTRIKE,
        false)) {
        return false;
    }

    calculerPivotsGrille(AppConstants::LIGNE_NECROMANCIEN_IDLE, AppConstants::NB_PLANS_NECROMANCIEN_IDLE, m_pivotsIdleX, m_basIdleY);
    calculerPivotsGrille(AppConstants::LIGNE_NECROMANCIEN_MOVE, AppConstants::NB_PLANS_NECROMANCIEN_MOVE, m_pivotsMoveX, m_basMoveY);
    calculerPivotsGrille(AppConstants::LIGNE_NECROMANCIEN_ATTACK1, AppConstants::NB_PLANS_NECROMANCIEN_ATTACK1, m_pivotsAttack1X, m_basAttack1Y);
    calculerPivotsGrille(AppConstants::LIGNE_NECROMANCIEN_ATTACK2, AppConstants::NB_PLANS_NECROMANCIEN_ATTACK2, m_pivotsAttack2X, m_basAttack2Y);
    calculerPivotsGrille(AppConstants::LIGNE_NECROMANCIEN_ATTACK3, AppConstants::NB_PLANS_NECROMANCIEN_ATTACK3, m_pivotsAttack3X, m_basAttack3Y);
    calculerPivotsGrille(AppConstants::LIGNE_NECROMANCIEN_TAKE_HIT, AppConstants::NB_PLANS_NECROMANCIEN_TAKE_HIT, m_pivotsTakeHitX, m_basTakeHitY);
    calculerPivotsGrille(AppConstants::LIGNE_NECROMANCIEN_DEATH, AppConstants::NB_PLANS_NECROMANCIEN_DEATH, m_pivotsDeathX, m_basDeathY);

    mettreAJourSprite();
    return true;
}



void Necromancien::reinitialiserCombat() {
    reinitialiserHudEnnemi();
    m_timerCooldownTirIa = 0.95f;
    m_timerCooldownInvocationIa = 1.80f;
    m_timerCooldownMaledictionIa = 2.80f;
    m_timerCooldownSautIa = 1.50f;
    m_position = sf::Vector2f(AppConstants::POSITION_DEPART_NECROMANCIEN_X, AppConstants::POSITION_SOL_Y);
    m_velocite = sf::Vector2f(0.0f, 0.0f);
    m_estAuSol = true;
    m_surPlateforme = false;
    m_regardeADroite = false;
    m_projectileDejaTire = false;
    m_projectilePret = false;
    m_thunderstrikeActif = false;
    m_animThunderstrike.reinitialiser();
    m_zoneMaledictionPrete = false;
    m_zoneMaledictionDeclenchee = false;
    m_timerPreavisMalediction = 0.0f;
    m_invocationDejaDeclenchee = false;
    m_invocationPrete = false;
    changerEtat(EtatNecromancien::Idle);
    mettreAJourSprite();
}
void Necromancien::changerEtat(EtatNecromancien nouvelEtat) {
    if (m_etat == nouvelEtat) {
        return;
    }

    m_etat = nouvelEtat;

    switch (m_etat) {
    case EtatNecromancien::Idle:               m_animIdle.reinitialiser();    break;
    case EtatNecromancien::Move:               m_animMove.reinitialiser();    break;
    case EtatNecromancien::Attack1Malediction: m_animAttack1.reinitialiser(); break;
    case EtatNecromancien::Attack2Invocation:  m_animAttack2.reinitialiser(); break;
    case EtatNecromancien::Attack3Projectile:  m_animAttack3.reinitialiser(); break;
    case EtatNecromancien::TakeHit:            m_animTakeHit.reinitialiser(); break;
    case EtatNecromancien::Death:              m_animDeath.reinitialiser();   break;
    }
}

bool Necromancien::estEnActionVerrouillee() const {
    return m_etat == EtatNecromancien::Attack1Malediction ||
        m_etat == EtatNecromancien::Attack2Invocation ||
        m_etat == EtatNecromancien::Attack3Projectile ||
        m_etat == EtatNecromancien::TakeHit;
}

bool Necromancien::sauter() {
    if (m_etat == EtatNecromancien::Death ||
        m_etat == EtatNecromancien::Attack1Malediction ||
        m_etat == EtatNecromancien::Attack2Invocation ||
        m_etat == EtatNecromancien::Attack3Projectile ||
        m_etat == EtatNecromancien::TakeHit ||
        m_timerStun > 0.0f) {
        return false;
    }

    if (!m_estAuSol) {
        return false;
    }

    m_velocite.y = AppConstants::FORCE_SAUT_NECROMANCIEN;
    m_estAuSol = false;
    m_surPlateforme = false;
    return true;
}

bool Necromancien::lancerProjectileCramoisi(float cibleX, float cibleY) {
    if (m_etat == EtatNecromancien::Death ||
        m_etat == EtatNecromancien::Attack1Malediction ||
        m_etat == EtatNecromancien::Attack2Invocation ||
        m_etat == EtatNecromancien::Attack3Projectile ||
        m_etat == EtatNecromancien::TakeHit ||
        m_timerStun > 0.0f) {
        return false;
    }

    m_cibleActuelleX = cibleX;
    m_cibleActuelleY = cibleY;
    m_regardeADroite = (cibleX >= m_position.x);
    m_projectileDejaTire = false;
    m_projectilePret = false;
    m_velocite.x = 0.0f;
    afficherNomAttaqueFlottant("ORBE NECROTIQUE", sf::Color(255, 85, 115));
    changerEtat(EtatNecromancien::Attack3Projectile);
    return true;
}

bool Necromancien::lancerInvocationSquelette() {
    if (m_etat == EtatNecromancien::Death ||
        m_etat == EtatNecromancien::Attack1Malediction ||
        m_etat == EtatNecromancien::Attack2Invocation ||
        m_etat == EtatNecromancien::Attack3Projectile ||
        m_etat == EtatNecromancien::TakeHit ||
        m_timerStun > 0.0f) {
        return false;
    }

    m_invocationDejaDeclenchee = false;
    m_invocationPrete = false;
    m_velocite.x = 0.0f;
    afficherNomAttaqueFlottant("EVEIL DES OS", sf::Color(235, 215, 165));
    changerEtat(EtatNecromancien::Attack2Invocation);
    return true;
}

bool Necromancien::lancerMalediction(float cibleX, float cibleY) {
    if (m_etat == EtatNecromancien::Death ||
        m_etat == EtatNecromancien::Attack1Malediction ||
        m_etat == EtatNecromancien::Attack2Invocation ||
        m_etat == EtatNecromancien::Attack3Projectile ||
        m_etat == EtatNecromancien::TakeHit ||
        m_timerStun > 0.0f) {
        return false;
    }

    m_regardeADroite = (cibleX >= m_position.x);
    m_cibleMalediction = sf::Vector2f(cibleX, cibleY);
    m_timerPreavisMalediction = AppConstants::DUREE_PLAN_VFX_THUNDERSTRIKE *
        static_cast<float>(AppConstants::PLAN_IMPACT_VFX_THUNDERSTRIKE);
    m_zoneMaledictionDeclenchee = false;
    m_zoneMaledictionPrete = false;
    m_thunderstrikeActif = true;
    m_animThunderstrike.reinitialiser();
    m_velocite.x = 0.0f;
    afficherNomAttaqueFlottant("FOUDRE NECROTIQUE", sf::Color(255, 225, 115));
    changerEtat(EtatNecromancien::Attack1Malediction);
    return true;
}
void Necromancien::subirDegat(int degats) {
    if (m_etat == EtatNecromancien::Death) {
        return;
    }

    m_timerPauseTrainee = AppConstants::DELAI_PAUSE_TRAINEE_DEGAT;
    m_pointsDeVie = std::max(0, m_pointsDeVie - degats);
    ajouterTexteDegatFlottant(degats);

    if (m_pointsDeVie == 0) {
        m_timerStun = 0.0f;
        m_velocite.x = 0.0f;
        changerEtat(EtatNecromancien::Death);
    }
    else if (m_etat != EtatNecromancien::Attack1Malediction &&
        m_etat != EtatNecromancien::Attack2Invocation &&
        m_etat != EtatNecromancien::Attack3Projectile) {
        m_velocite.x = 0.0f;
        changerEtat(EtatNecromancien::TakeHit);
    }
}

bool Necromancien::recevoirImpactRoulade(float dureeStun) {
    if (m_etat == EtatNecromancien::Death || m_timerImmuniteStun > 0.0f || m_timerStun > 0.0f) {
        return false;
    }

    m_timerStun = dureeStun;
    m_timerImmuniteStun = AppConstants::DUREE_IMMUNITE_STUN_WORM;
    m_velocite.x = 0.0f;
    afficherNomAttaqueFlottant("ETOURDI !", sf::Color(135, 235, 255));
    changerEtat(EtatNecromancien::TakeHit);
    return true;
}

void Necromancien::traiterEvenementControle(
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
                audio.jouerSon(IdSon::SautHero, 1.05f);
            }
        }
        else if (action == ActionManette::Attaque1) {
            if (lancerProjectileCramoisi(cible.positionX, cible.positionY)) {
                audio.jouerSon(IdSon::OrbeArcaniqueSorciere, 0.85f);
            }
        }
        else if (action == ActionManette::Attaque2) {
            if (lancerInvocationSquelette()) {
                audio.jouerSon(IdSon::OndePsychiqueExplosion, 1.15f);
            }
        }
        else if (action == ActionManette::Attaque3) {
            if (lancerMalediction(cible.positionX, cible.positionY)) {
                audio.jouerSon(IdSon::TorrentFlammeWizard, 0.90f);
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
                audio.jouerSon(IdSon::SautHero, 1.05f);
            }
        }
        else if (evenement.key.code == sf::Keyboard::J || evenement.key.code == sf::Keyboard::Num1 || evenement.key.code == sf::Keyboard::Numpad1 || evenement.key.code == sf::Keyboard::Enter) {
            if (lancerProjectileCramoisi(cible.positionX, cible.positionY)) {
                audio.jouerSon(IdSon::OrbeArcaniqueSorciere, 0.85f);
            }
        }
        else if (evenement.key.code == sf::Keyboard::K || evenement.key.code == sf::Keyboard::Num2 || evenement.key.code == sf::Keyboard::Numpad2) {
            if (lancerInvocationSquelette()) {
                audio.jouerSon(IdSon::OndePsychiqueExplosion, 1.15f);
            }
        }
        else if (evenement.key.code == sf::Keyboard::L || evenement.key.code == sf::Keyboard::Num3 || evenement.key.code == sf::Keyboard::Numpad3) {
            if (lancerMalediction(cible.positionX, cible.positionY)) {
                audio.jouerSon(IdSon::TorrentFlammeWizard, 0.90f);
            }
        }
        else if (evenement.key.code == sf::Keyboard::H) {
            subirDegat(10);
            audio.jouerSon(IdSon::ImpactEpeeChair);
        }
    }
    else if (clavierAutorise && evenement.type == sf::Event::MouseButtonPressed) {
        if (evenement.mouseButton.button == sf::Mouse::Left) {
            if (lancerProjectileCramoisi(cible.positionX, cible.positionY)) {
                audio.jouerSon(IdSon::OrbeArcaniqueSorciere, 0.85f);
            }
        }
        else if (evenement.mouseButton.button == sf::Mouse::Right) {
            if (lancerInvocationSquelette()) {
                audio.jouerSon(IdSon::OndePsychiqueExplosion, 1.15f);
            }
        }
    }
}

void Necromancien::mettreAJourIa(float dt, const ContexteCibleEnnemi& cible, const std::vector<sf::FloatRect>& plateformes) {
    if (cible.estMort) {
        m_velocite.x = 0.0f;
        return;
    }

    if (m_timerCooldownTirIa > 0.0f) {
        m_timerCooldownTirIa = std::max(0.0f, m_timerCooldownTirIa - dt);
    }
    if (m_timerCooldownInvocationIa > 0.0f) {
        m_timerCooldownInvocationIa = std::max(0.0f, m_timerCooldownInvocationIa - dt);
    }
    if (m_timerCooldownMaledictionIa > 0.0f) {
        m_timerCooldownMaledictionIa = std::max(0.0f, m_timerCooldownMaledictionIa - dt);
    }
    if (m_timerCooldownSautIa > 0.0f) {
        m_timerCooldownSautIa = std::max(0.0f, m_timerCooldownSautIa - dt);
    }

    if (m_etat == EtatNecromancien::Attack1Malediction ||
        m_etat == EtatNecromancien::Attack2Invocation ||
        m_etat == EtatNecromancien::Attack3Projectile ||
        m_etat == EtatNecromancien::TakeHit) {
        m_velocite.x = 0.0f;
        return;
    }

    float dx = cible.positionX - m_position.x;
    float distanceX = std::abs(dx);
    m_regardeADroite = (dx >= 0.0f);

    if (cible.positionY < m_position.y - 30.0f && m_estAuSol && m_timerCooldownSautIa <= 0.0f) {
        for (const auto& plat : plateformes) {
            if (plat.top < m_position.y - 20.0f && plat.top >= m_position.y - 165.0f) {
                float centrePlatX = plat.left + plat.width * 0.5f;
                if (std::abs(m_position.x - centrePlatX) <= 190.0f) {
                    m_timerCooldownSautIa = 2.00f;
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

    // 1. Invocation prioritaire d'un Squelette à hache
    if (m_timerCooldownInvocationIa <= 0.0f && distanceX >= 170.0f) {
        m_timerCooldownInvocationIa = AppConstants::COOLDOWN_INVOCATION_NECROMANCIEN;
        lancerInvocationSquelette();
        return;
    }

    // 2. Malédiction au sol si le Héros est proche ou retranché
    if (m_timerCooldownMaledictionIa <= 0.0f && distanceX <= 360.0f) {
        m_timerCooldownMaledictionIa = 4.50f;
        lancerMalediction(cible.positionX, cible.positionY);
        return;
    }

    // 3. Tir d'orbe nécrotique cramoisi à moyenne/longue portée
    if (m_timerCooldownTirIa <= 0.0f && distanceX >= 180.0f) {
        m_timerCooldownTirIa = AppConstants::COOLDOWN_TIR_NECROMANCIEN;
        lancerProjectileCramoisi(cible.positionX, cible.positionY);
        return;
    }

    // 4. Placement tactique (recule si trop près, avance si trop loin)
    if (distanceX < AppConstants::DISTANCE_FUITE_NECROMANCIEN) {
        float dirRecul = m_regardeADroite ? -1.0f : 1.0f;
        m_velocite.x = dirRecul * AppConstants::VITESSE_COURSE_NECROMANCIEN;
    }
    else if (distanceX > AppConstants::DISTANCE_OPTIMALE_NECROMANCIEN) {
        float dirAvance = m_regardeADroite ? 1.0f : -1.0f;
        m_velocite.x = dirAvance * AppConstants::VITESSE_MARCHE_NECROMANCIEN;
    }
    else {
        m_velocite.x = 0.0f;
    }
}

void Necromancien::mettreAJour(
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

    EtatNecromancien etatAvant = m_etat;

    if (m_timerStun > 0.0f) {
        m_timerStun = std::max(0.0f, m_timerStun - dt);
    }
    if (m_timerImmuniteStun > 0.0f) {
        m_timerImmuniteStun = std::max(0.0f, m_timerImmuniteStun - dt);
    }

    if (m_thunderstrikeActif) {
        m_animThunderstrike.mettreAJour(dt);
        if (!m_zoneMaledictionDeclenchee &&
            m_animThunderstrike.getIndexActuel() >= AppConstants::PLAN_IMPACT_VFX_THUNDERSTRIKE) {
            m_zoneMaledictionDeclenchee = true;
            m_zoneMaledictionPrete = true;
        }
        if (m_animThunderstrike.estTerminee()) {
            m_thunderstrikeActif = false;
        }
    }

    if (m_etat == EtatNecromancien::Death) {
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
        m_animTakeHit.mettreAJour(dt);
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

        if (m_etat != EtatNecromancien::Attack1Malediction &&
            m_etat != EtatNecromancien::Attack2Invocation &&
            m_etat != EtatNecromancien::Attack3Projectile &&
            m_etat != EtatNecromancien::TakeHit) {
            if (veutGauche && !veutDroite) {
                m_regardeADroite = false;
                m_velocite.x = -AppConstants::VITESSE_COURSE_NECROMANCIEN;
            }
            else if (veutDroite && !veutGauche) {
                m_regardeADroite = true;
                m_velocite.x = AppConstants::VITESSE_COURSE_NECROMANCIEN;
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
        if (etatAvant != EtatNecromancien::Attack3Projectile && m_etat == EtatNecromancien::Attack3Projectile) {
            audio.jouerSon(IdSon::OrbeArcaniqueSorciere, 0.85f);
        }
        else if (etatAvant != EtatNecromancien::Attack2Invocation && m_etat == EtatNecromancien::Attack2Invocation) {
            audio.jouerSon(IdSon::OndePsychiqueExplosion, 1.15f);
        }
        else if (etatAvant != EtatNecromancien::Attack1Malediction && m_etat == EtatNecromancien::Attack1Malediction) {
            audio.jouerSon(IdSon::TorrentFlammeWizard, 0.90f);
        }
        else if (!m_estAuSol && m_velocite.y < -650.0f) {
            audio.jouerSon(IdSon::SautHero, 1.05f);
        }
    }
    else {
        m_velocite.x = 0.0f;
    }

    float ancienY = m_position.y;
    m_velocite.y += AppConstants::GRAVITE * dt;
    m_position += m_velocite * dt;

    float margeBord = 75.0f;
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

    if (m_etat == EtatNecromancien::Attack3Projectile) {
        m_animAttack3.mettreAJour(dt);
        if (!m_projectileDejaTire && m_animAttack3.getIndexActuel() >= AppConstants::PLAN_TIR_NECROMANCIEN) {
            m_projectileDejaTire = true;
            float dirX = m_regardeADroite ? 1.0f : -1.0f;
            sf::Vector2f depart(
                m_position.x + dirX * AppConstants::DECALAGE_TIR_NECROMANCIEN_X,
                m_position.y + AppConstants::DECALAGE_TIR_NECROMANCIEN_Y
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
            m_prochainProjectile.estOrbeNecromancien = true;
            m_prochainProjectile.sonTir = IdSon::OrbeArcaniqueSorciere;
            m_projectilePret = true;
        }
        if (m_animAttack3.estTerminee()) {
            changerEtat(EtatNecromancien::Idle);
        }
    }
    else if (m_etat == EtatNecromancien::Attack2Invocation) {
        m_animAttack2.mettreAJour(dt);
        if (!m_invocationDejaDeclenchee && m_animAttack2.getIndexActuel() >= AppConstants::PLAN_INVOCATION_NECROMANCIEN) {
            m_invocationDejaDeclenchee = true;
            bool versDroite = (m_cibleActuelleX >= m_position.x);
            float dir = versDroite ? 1.0f : -1.0f;
            m_positionInvocation = sf::Vector2f(
                std::clamp(m_position.x + dir * 82.0f, 80.0f, static_cast<float>(AppConstants::LARGEUR_MONDE) - 80.0f),
                AppConstants::POSITION_SOL_Y
            );
            m_directionInvocation = versDroite;
            m_invocationPrete = true;
        }
        if (m_animAttack2.estTerminee()) {
            changerEtat(EtatNecromancien::Idle);
        }
    }
    else if (m_etat == EtatNecromancien::Attack1Malediction) {
        m_animAttack1.mettreAJour(dt);
        if (m_timerPreavisMalediction > 0.0f) {
            m_timerPreavisMalediction = std::max(0.0f, m_timerPreavisMalediction - dt);
        }
        if (!m_zoneMaledictionDeclenchee && m_animAttack1.getIndexActuel() >= 8) {
            m_zoneMaledictionDeclenchee = true;
            m_zoneMaledictionPrete = true;
        }
        if (m_animAttack1.estTerminee()) {
            changerEtat(EtatNecromancien::Idle);
        }
    }
    else if (m_etat == EtatNecromancien::TakeHit) {
        m_animTakeHit.mettreAJour(dt);
        if (m_animTakeHit.estTerminee()) {
            changerEtat(EtatNecromancien::Idle);
        }
    }
    else if (std::abs(m_velocite.x) > 5.0f) {
        changerEtat(EtatNecromancien::Move);
        m_animMove.mettreAJour(dt);
    }
    else {
        changerEtat(EtatNecromancien::Idle);
        m_animIdle.mettreAJour(dt);
    }

    mettreAJourSprite();
}
bool Necromancien::verifierEtRecupererProjectile(EmissionProjectileEnnemi& outEmission) {
    if (!m_projectilePret) {
        return false;
    }
    outEmission = m_prochainProjectile;
    m_projectilePret = false;
    return true;
}

bool Necromancien::verifierEtRecupererZone(EmissionZoneEnnemi& outZone) {
    if (!m_zoneMaledictionPrete) {
        return false;
    }
    outZone.centre = m_cibleMalediction;
    outZone.rayon = 86.0f;
    outZone.degats = AppConstants::DEGATS_MALEDICTION_NECROMANCIEN;
    outZone.dureeStun = 0.0f;
    outZone.estOndePsychiqueWorm = false;
    outZone.sonExplosion = IdSon::ExplosionBouleDeFeu;
    m_zoneMaledictionPrete = false;
    return true;
}

bool Necromancien::verifierEtRecupererInvocationSquelette(sf::Vector2f& outPositionSol, bool& outRegardeADroite) {
    if (!m_invocationPrete) {
        return false;
    }
    outPositionSol = m_positionInvocation;
    outRegardeADroite = m_directionInvocation;
    m_invocationPrete = false;
    return true;
}

void Necromancien::mettreAJourSprite() {
    const Animation* animCourante = &m_animIdle;
    const std::vector<float>* pivotsCourants = &m_pivotsIdleX;
    const std::vector<float>* basCourants = &m_basIdleY;

    switch (m_etat) {
    case EtatNecromancien::Idle:
        animCourante = &m_animIdle;
        pivotsCourants = &m_pivotsIdleX;
        basCourants = &m_basIdleY;
        break;
    case EtatNecromancien::Move:
        animCourante = &m_animMove;
        pivotsCourants = &m_pivotsMoveX;
        basCourants = &m_basMoveY;
        break;
    case EtatNecromancien::Attack1Malediction:
        animCourante = &m_animAttack1;
        pivotsCourants = &m_pivotsAttack1X;
        basCourants = &m_basAttack1Y;
        break;
    case EtatNecromancien::Attack2Invocation:
        animCourante = &m_animAttack2;
        pivotsCourants = &m_pivotsAttack2X;
        basCourants = &m_basAttack2Y;
        break;
    case EtatNecromancien::Attack3Projectile:
        animCourante = &m_animAttack3;
        pivotsCourants = &m_pivotsAttack3X;
        basCourants = &m_basAttack3Y;
        break;
    case EtatNecromancien::TakeHit:
        animCourante = &m_animTakeHit;
        pivotsCourants = &m_pivotsTakeHitX;
        basCourants = &m_basTakeHitY;
        break;
    case EtatNecromancien::Death:
        animCourante = &m_animDeath;
        pivotsCourants = &m_pivotsDeathX;
        basCourants = &m_basDeathY;
        break;
    }

    m_sprite.setTexture(animCourante->getTextureActuelle(), true);
    m_sprite.setTextureRect(animCourante->getRectActuel());

    sf::FloatRect limites = m_sprite.getLocalBounds();
    std::size_t idx = animCourante->getIndexActuel();

    float origineX = (idx < pivotsCourants->size())
        ? (*pivotsCourants)[idx]
        : (limites.width * 0.5f);
    float origineY = (idx < basCourants->size())
        ? (*basCourants)[idx]
        : (limites.height * 0.78f);

    m_sprite.setOrigin(origineX, origineY);

    float echelleX = m_regardeADroite ? AppConstants::ECHELLE_NECROMANCIEN : -AppConstants::ECHELLE_NECROMANCIEN;
    m_sprite.setScale(echelleX, AppConstants::ECHELLE_NECROMANCIEN);
    m_sprite.setPosition(m_position.x, m_position.y);

    if (m_timerStun > 0.0f && m_etat != EtatNecromancien::Death) {
        float pulsation = 0.5f + 0.5f * std::sin(m_timerStun * 16.0f);
        sf::Uint8 canalBleu = static_cast<sf::Uint8>(215 + 40 * pulsation);
        m_sprite.setColor(sf::Color(145, 225, canalBleu));
    }
    else {
        m_sprite.setColor(sf::Color::White);
    }

    if (m_thunderstrikeActif) {
        m_spriteThunderstrike.setTexture(m_animThunderstrike.getTextureActuelle(), true);
        m_spriteThunderstrike.setTextureRect(m_animThunderstrike.getRectActuel());
        sf::FloatRect bThunder = m_spriteThunderstrike.getLocalBounds();
        m_spriteThunderstrike.setOrigin(bThunder.width * 0.5f, bThunder.height);
        m_spriteThunderstrike.setScale(AppConstants::ECHELLE_VFX_THUNDERSTRIKE, AppConstants::ECHELLE_VFX_THUNDERSTRIKE);
        m_spriteThunderstrike.setPosition(m_cibleMalediction.x, m_cibleMalediction.y + 4.0f);
        m_spriteThunderstrike.setColor(sf::Color(255,0,0));
    }
}
void Necromancien::dessiner(sf::RenderWindow& fenetre, bool afficherHitboxes) const {
    fenetre.draw(m_sprite);

    if (m_thunderstrikeActif) {
        fenetre.draw(m_spriteThunderstrike);
    }

    dessinerBarreVieEnnemi(fenetre);

    if (afficherHitboxes) {
        sf::FloatRect hurt = getHurtbox();
        sf::RectangleShape rectHurt(sf::Vector2f(hurt.width, hurt.height));
        rectHurt.setPosition(hurt.left, hurt.top);
        rectHurt.setFillColor(sf::Color(0, 220, 100, 55));
        rectHurt.setOutlineThickness(1.5f);
        rectHurt.setOutlineColor(sf::Color::Green);
        fenetre.draw(rectHurt);
    }
}
bool Necromancien::estMort() const {
    return m_etat == EtatNecromancien::Death;
}

std::vector<sf::FloatRect> Necromancien::getHurtboxes() const {
    return { getHurtbox() };
}

sf::FloatRect Necromancien::getHurtbox() const {
    return sf::FloatRect(
        m_position.x - AppConstants::HURTBOX_NECROMANCIEN_LARGEUR / 2.0f,
        m_position.y - AppConstants::HURTBOX_NECROMANCIEN_HAUTEUR,
        AppConstants::HURTBOX_NECROMANCIEN_LARGEUR,
        AppConstants::HURTBOX_NECROMANCIEN_HAUTEUR
    );
}


void Necromancien::attaquer(int numeroAttaque) {
    if (numeroAttaque == 1) {
        lancerProjectileCramoisi(m_cibleCombatX, m_cibleCombatY);
    }
    else if (numeroAttaque == 2) {
        lancerInvocationSquelette();
    }
    else {
        lancerMalediction(m_cibleCombatX, m_cibleCombatY);
    }
}