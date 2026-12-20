#include "EvilWizard2.h"
#include "AppConstants.h"
#include <algorithm>
#include <cmath>
#include <string>

EvilWizard2::EvilWizard2()
    : Ennemi(AppConstants::PV_MAX_WIZARD2, AppConstants::OFFSET_BARRE_VIE_WIZARD2_Y, sf::Color(150, 75, 225))
    , m_etat(EtatWizard2::Idle)
    , m_estAuSol(true)
    , m_surPlateforme(false)
    , m_attaqueDejaTouchee(false)
    , m_timerCooldownAttaqueIa(0.85f)
    , m_timerCooldownSautIa(1.40f)
{
    m_position = sf::Vector2f(AppConstants::POSITION_DEPART_WIZARD2_X, AppConstants::POSITION_SOL_Y);
}

void EvilWizard2::calculerPivotsVisibles(
    const std::string& cheminFichier,
    int nbPlans,
    bool ancrerSurCorpsAvantEffet,
    std::vector<float>& outPivotsX,
    std::vector<float>& outBasPiedsY)
{
    outPivotsX.clear();
    outBasPiedsY.clear();

    sf::Image img;
    if (!img.loadFromFile(cheminFichier) || nbPlans <= 0) {
        return;
    }

    unsigned int largeurTotale = img.getSize().x;
    unsigned int hauteurTotale = img.getSize().y;
    unsigned int largeurCase = largeurTotale / static_cast<unsigned int>(nbPlans);

    for (int i = 0; i < nbPlans; ++i) {
        unsigned int debutX = static_cast<unsigned int>(i) * largeurCase;
        unsigned int finX = debutX + largeurCase;

        unsigned int minY = hauteurTotale;
        unsigned int maxY = 0;
        bool pixelTrouve = false;

        for (unsigned int y = 0; y < hauteurTotale; ++y) {
            for (unsigned int x = debutX; x < finX; ++x) {
                if (img.getPixel(x, y).a > 15) {
                    if (y < minY) minY = y;
                    if (y > maxY) maxY = y;
                    pixelTrouve = true;
                }
            }
        }

        if (!pixelTrouve) {
            outPivotsX.push_back(static_cast<float>(largeurCase) / 2.0f);
            outBasPiedsY.push_back(static_cast<float>(hauteurTotale));
            continue;
        }

        float basLocalY = static_cast<float>(maxY + 1);
        unsigned int hauteurVisible = (maxY >= minY) ? (maxY - minY + 1) : 1;
        // Mesure le centre horizontal sur les 38 % inférieurs de la hauteur visible (jambes et bas de robe),
        // afin d'ignorer la flamme haute du bâton et les arcs d'attaque qui décentraient la hurtbox.
        unsigned int debutBandeBasseY = (maxY > static_cast<unsigned int>(hauteurVisible * 0.38f))
            ? (maxY - static_cast<unsigned int>(hauteurVisible * 0.38f))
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

        if (!pixelBandeTrouve) {
            outPivotsX.push_back(static_cast<float>(largeurCase) / 2.0f);
            outBasPiedsY.push_back(basLocalY);
            continue;
        }

        float minLocalX = static_cast<float>(minBandeX - debutX);
        float maxLocalX = static_cast<float>(maxBandeX - debutX);

        if (ancrerSurCorpsAvantEffet) {
            // Sur Attack2, l'arc inférieur descend jusqu'aux pieds à droite : on borne à la largeur de la robe (~26 px)
            float largeurRobe = std::min(maxLocalX - minLocalX, 26.0f);
            outPivotsX.push_back(minLocalX + largeurRobe * 0.50f);
        }
        else {
            outPivotsX.push_back((minLocalX + maxLocalX) / 2.0f);
        }

        outBasPiedsY.push_back(basLocalY);
    }
}

bool EvilWizard2::initialiser(const sf::Font& police) {
    initialiserHudEnnemi(police);

    if (!m_animIdle.chargerPlanche(
        AppConstants::CHEMIN_WIZARD2_IDLE, AppConstants::NB_PLANS_WIZARD2_IDLE, AppConstants::DUREE_PLAN_WIZARD2_IDLE, true)) {
        return false;
    }

    if (!m_animRun.chargerPlanche(
        AppConstants::CHEMIN_WIZARD2_RUN, AppConstants::NB_PLANS_WIZARD2_RUN, AppConstants::DUREE_PLAN_WIZARD2_RUN, true)) {
        return false;
    }

    if (!m_animJump.chargerPlanche(
        AppConstants::CHEMIN_WIZARD2_JUMP, AppConstants::NB_PLANS_WIZARD2_JUMP, AppConstants::DUREE_PLAN_WIZARD2_JUMP, false)) {
        return false;
    }

    if (!m_animFall.chargerPlanche(
        AppConstants::CHEMIN_WIZARD2_FALL, AppConstants::NB_PLANS_WIZARD2_FALL, AppConstants::DUREE_PLAN_WIZARD2_FALL, true)) {
        return false;
    }

    if (!m_animAttack1.chargerPlanche(
        AppConstants::CHEMIN_WIZARD2_ATTACK1, AppConstants::NB_PLANS_WIZARD2_ATTACK1, AppConstants::DUREE_PLAN_WIZARD2_ATTACK1, false)) {
        return false;
    }

    if (!m_animAttack2.chargerPlanche(
        AppConstants::CHEMIN_WIZARD2_ATTACK2, AppConstants::NB_PLANS_WIZARD2_ATTACK2, AppConstants::DUREE_PLAN_WIZARD2_ATTACK2, false)) {
        return false;
    }

    if (!m_animTakeHit.chargerPlanche(
        AppConstants::CHEMIN_WIZARD2_TAKE_HIT, AppConstants::NB_PLANS_WIZARD2_TAKE_HIT, AppConstants::DUREE_PLAN_WIZARD2_TAKE_HIT, false)) {
        return false;
    }

    if (!m_animDeath.chargerPlanche(
        AppConstants::CHEMIN_WIZARD2_DEATH, AppConstants::NB_PLANS_WIZARD2_DEATH, AppConstants::DUREE_PLAN_WIZARD2_DEATH, false)) {
        return false;
    }

    calculerPivotsVisibles(AppConstants::CHEMIN_WIZARD2_IDLE, AppConstants::NB_PLANS_WIZARD2_IDLE, false, m_pivotsIdleX, m_basIdleY);
    calculerPivotsVisibles(AppConstants::CHEMIN_WIZARD2_RUN, AppConstants::NB_PLANS_WIZARD2_RUN, false, m_pivotsRunX, m_basRunY);
    calculerPivotsVisibles(AppConstants::CHEMIN_WIZARD2_JUMP, AppConstants::NB_PLANS_WIZARD2_JUMP, false, m_pivotsJumpX, m_basJumpY);
    calculerPivotsVisibles(AppConstants::CHEMIN_WIZARD2_FALL, AppConstants::NB_PLANS_WIZARD2_FALL, false, m_pivotsFallX, m_basFallY);
    calculerPivotsVisibles(AppConstants::CHEMIN_WIZARD2_ATTACK1, AppConstants::NB_PLANS_WIZARD2_ATTACK1, true, m_pivotsAttack1X, m_basAttack1Y);
    calculerPivotsVisibles(AppConstants::CHEMIN_WIZARD2_ATTACK2, AppConstants::NB_PLANS_WIZARD2_ATTACK2, true, m_pivotsAttack2X, m_basAttack2Y);
    calculerPivotsVisibles(AppConstants::CHEMIN_WIZARD2_TAKE_HIT, AppConstants::NB_PLANS_WIZARD2_TAKE_HIT, false, m_pivotsTakeHitX, m_basTakeHitY);
    calculerPivotsVisibles(AppConstants::CHEMIN_WIZARD2_DEATH, AppConstants::NB_PLANS_WIZARD2_DEATH, false, m_pivotsDeathX, m_basDeathY);

    mettreAJourSprite();
    return true;
}

void EvilWizard2::reinitialiserCombat() {
    reinitialiserHudEnnemi();
    m_timerCooldownAttaqueIa = 0.85f;
    m_timerCooldownSautIa = 1.40f;
    m_position = sf::Vector2f(AppConstants::POSITION_DEPART_WIZARD2_X, AppConstants::POSITION_SOL_Y);
    m_velocite = sf::Vector2f(0.0f, 0.0f);
    m_estAuSol = true;
    m_surPlateforme = false;
    m_regardeADroite = false;
    m_attaqueDejaTouchee = false;
    changerEtat(EtatWizard2::Idle);
    mettreAJourSprite();
}

void EvilWizard2::changerEtat(EtatWizard2 nouvelEtat) {
    if (m_etat == nouvelEtat) {
        return;
    }

    m_etat = nouvelEtat;

    switch (m_etat) {
    case EtatWizard2::Idle:    m_animIdle.reinitialiser();    break;
    case EtatWizard2::Run:     m_animRun.reinitialiser();     break;
    case EtatWizard2::Jump:    m_animJump.reinitialiser();    break;
    case EtatWizard2::Fall:    m_animFall.reinitialiser();    break;
    case EtatWizard2::Attack1: m_animAttack1.reinitialiser(); break;
    case EtatWizard2::Attack2: m_animAttack2.reinitialiser(); break;
    case EtatWizard2::TakeHit: m_animTakeHit.reinitialiser(); break;
    case EtatWizard2::Death:   m_animDeath.reinitialiser();   break;
    }
}

bool EvilWizard2::sauter() {
    if (m_etat == EtatWizard2::Death || m_etat == EtatWizard2::Attack1 || m_etat == EtatWizard2::Attack2 ||
        m_etat == EtatWizard2::TakeHit || m_timerStun > 0.0f) {
        return false;
    }

    if (!m_estAuSol) {
        return false;
    }

    m_velocite.y = AppConstants::FORCE_SAUT_WIZARD2;
    m_estAuSol = false;
    m_surPlateforme = false;
    changerEtat(EtatWizard2::Jump);
    return true;
}

bool EvilWizard2::attaquerSpectre() {
    if (m_etat == EtatWizard2::Death || m_etat == EtatWizard2::Attack1 || m_etat == EtatWizard2::Attack2 ||
        m_etat == EtatWizard2::TakeHit || m_timerStun > 0.0f) {
        return false;
    }

    m_attaqueDejaTouchee = false;
    m_velocite.x = 0.0f;
    afficherNomAttaqueFlottant("SPECTRE D'OMBRE", sf::Color(200, 120, 255));
    changerEtat(EtatWizard2::Attack1);
    return true;
}

bool EvilWizard2::attaquerFaucheuse() {
    if (m_etat == EtatWizard2::Death || m_etat == EtatWizard2::Attack1 || m_etat == EtatWizard2::Attack2 ||
        m_etat == EtatWizard2::TakeHit || m_timerStun > 0.0f) {
        return false;
    }

    m_attaqueDejaTouchee = false;
    m_velocite.x = 0.0f;
    afficherNomAttaqueFlottant("FAUCHEUSE D'OMBRE", sf::Color(255, 95, 165));
    changerEtat(EtatWizard2::Attack2);
    return true;
}

void EvilWizard2::subirDegat(int degats) {
    if (m_etat == EtatWizard2::Death) {
        return;
    }

    m_timerPauseTrainee = AppConstants::DELAI_PAUSE_TRAINEE_DEGAT;
    m_pointsDeVie = std::max(0, m_pointsDeVie - degats);
    ajouterTexteDegatFlottant(degats);

    if (m_pointsDeVie == 0) {
        m_timerStun = 0.0f;
        m_velocite.x = 0.0f;
        changerEtat(EtatWizard2::Death);
    }
    else if (m_etat != EtatWizard2::Attack1 && m_etat != EtatWizard2::Attack2) {
        m_velocite.x = 0.0f;
        changerEtat(EtatWizard2::TakeHit);
    }
}

bool EvilWizard2::recevoirImpactRoulade(float dureeStun) {
    if (m_etat == EtatWizard2::Death || m_timerImmuniteStun > 0.0f || m_timerStun > 0.0f) {
        return false;
    }

    m_timerStun = dureeStun;
    m_timerImmuniteStun = AppConstants::DUREE_IMMUNITE_STUN_WORM;
    m_velocite.x = 0.0f;
    afficherNomAttaqueFlottant("ETOURDI !", sf::Color(135, 235, 255));
    changerEtat(EtatWizard2::TakeHit);
    return true;
}

void EvilWizard2::traiterEvenementControle(
    const sf::Event& evenement,
    const ContexteCibleEnnemi& cible,
    const GestionnaireManette& manette,
    GestionnaireAudio& audio,
    SourceControle source)
{
    (void)cible;
    bool clavierAutorise = (source != SourceControle::ManetteUniquement);
    bool manetteAutorisee = (source != SourceControle::ClavierUniquement);

    if (manetteAutorisee && evenement.type == sf::Event::JoystickButtonPressed) {
        ActionManette action = manette.traduireBoutonPresse(evenement);
        if (action == ActionManette::Sauter) {
            if (sauter()) {
                audio.jouerSon(IdSon::SautHero, 1.10f);
            }
        }
        else if (action == ActionManette::Attaque1) {
            if (attaquerSpectre()) {
                audio.jouerSon(IdSon::OrbeArcaniqueSorciere, 0.90f);
            }
        }
        else if (action == ActionManette::Attaque2) {
            if (attaquerFaucheuse()) {
                audio.jouerSon(IdSon::TorrentFlammeWizard, 1.15f);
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
                audio.jouerSon(IdSon::SautHero, 1.10f);
            }
        }
        else if (evenement.key.code == sf::Keyboard::J || evenement.key.code == sf::Keyboard::Num1 || evenement.key.code == sf::Keyboard::Numpad1 || evenement.key.code == sf::Keyboard::Enter) {
            if (attaquerSpectre()) {
                audio.jouerSon(IdSon::OrbeArcaniqueSorciere, 0.90f);
            }
        }
        else if (evenement.key.code == sf::Keyboard::K || evenement.key.code == sf::Keyboard::Num2 || evenement.key.code == sf::Keyboard::Numpad2) {
            if (attaquerFaucheuse()) {
                audio.jouerSon(IdSon::TorrentFlammeWizard, 1.15f);
            }
        }
        else if (evenement.key.code == sf::Keyboard::H || evenement.key.code == sf::Keyboard::Num3 || evenement.key.code == sf::Keyboard::Numpad3) {
            subirDegat(10);
            audio.jouerSon(IdSon::ImpactEpeeChair);
        }
    }
    else if (clavierAutorise && evenement.type == sf::Event::MouseButtonPressed) {
        if (evenement.mouseButton.button == sf::Mouse::Left) {
            if (attaquerSpectre()) {
                audio.jouerSon(IdSon::OrbeArcaniqueSorciere, 0.90f);
            }
        }
        else if (evenement.mouseButton.button == sf::Mouse::Right) {
            if (attaquerFaucheuse()) {
                audio.jouerSon(IdSon::TorrentFlammeWizard, 1.15f);
            }
        }
    }
}

void EvilWizard2::mettreAJourIa(float dt, const ContexteCibleEnnemi& cible, const std::vector<sf::FloatRect>& plateformes) {
    if (cible.estMort) {
        m_velocite.x = 0.0f;
        return;
    }

    if (m_timerCooldownAttaqueIa > 0.0f) {
        m_timerCooldownAttaqueIa = std::max(0.0f, m_timerCooldownAttaqueIa - dt);
    }
    if (m_timerCooldownSautIa > 0.0f) {
        m_timerCooldownSautIa = std::max(0.0f, m_timerCooldownSautIa - dt);
    }

    if (m_etat == EtatWizard2::Attack1 || m_etat == EtatWizard2::Attack2 || m_etat == EtatWizard2::TakeHit) {
        m_velocite.x = 0.0f;
        return;
    }

    float dx = cible.positionX - m_position.x;
    float distanceX = std::abs(dx);
    float distanceY = std::abs(cible.positionY - m_position.y);
    m_regardeADroite = (dx >= 0.0f);

    if (cible.positionY < m_position.y - 25.0f && m_estAuSol && m_timerCooldownSautIa <= 0.0f) {
        for (const auto& plat : plateformes) {
            // Cible une plateforme située au-dessus de lui à portée de saut
            if (plat.top < m_position.y - 20.0f && plat.top >= m_position.y - 165.0f) {
                float centrePlatX = plat.left + plat.width * 0.5f;
                if (std::abs(m_position.x - centrePlatX) <= 190.0f) {
                    m_timerCooldownSautIa = 1.85f;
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

    // 1. Corps-à-corps : Faucheuse d'Ombre (grand balayage circulaire devant lui)
    if (distanceX <= AppConstants::DISTANCE_FAUCHEUSE_WIZARD2 && distanceY <= 72.0f) {
        m_velocite.x = 0.0f;
        if (m_timerCooldownAttaqueIa <= 0.0f) {
            m_timerCooldownAttaqueIa = AppConstants::COOLDOWN_ATTAQUE_WIZARD2;
            attaquerFaucheuse();
        }
        return;
    }

    // 2. Mi-distance : Spectre d'Ombre projeté devant lui
    if (distanceX <= AppConstants::DISTANCE_SPECTRE_WIZARD2 && distanceY <= 78.0f && m_timerCooldownAttaqueIa <= 0.0f) {
        m_velocite.x = 0.0f;
        m_timerCooldownAttaqueIa = AppConstants::COOLDOWN_ATTAQUE_WIZARD2;
        attaquerSpectre();
        return;
    }

    // 3. Poursuite rapide en Run vers le Chevalier
    m_velocite.x = (m_regardeADroite ? 1.0f : -1.0f) * AppConstants::VITESSE_COURSE_WIZARD2;
}

void EvilWizard2::mettreAJour(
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

    EtatWizard2 etatAvant = m_etat;

    if (m_timerStun > 0.0f) {
        m_timerStun = std::max(0.0f, m_timerStun - dt);
    }
    if (m_timerImmuniteStun > 0.0f) {
        m_timerImmuniteStun = std::max(0.0f, m_timerImmuniteStun - dt);
    }

    if (m_etat == EtatWizard2::Death) {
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

        if (m_etat != EtatWizard2::Attack1 && m_etat != EtatWizard2::Attack2 && m_etat != EtatWizard2::TakeHit) {
            if (veutGauche && !veutDroite) {
                m_regardeADroite = false;
                m_velocite.x = -AppConstants::VITESSE_COURSE_WIZARD2;
            }
            else if (veutDroite && !veutGauche) {
                m_regardeADroite = true;
                m_velocite.x = AppConstants::VITESSE_COURSE_WIZARD2;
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
        if (etatAvant != EtatWizard2::Attack1 && m_etat == EtatWizard2::Attack1) {
            audio.jouerSon(IdSon::OrbeArcaniqueSorciere, 0.90f);
        }
        else if (etatAvant != EtatWizard2::Attack2 && m_etat == EtatWizard2::Attack2) {
            audio.jouerSon(IdSon::TorrentFlammeWizard, 1.15f);
        }
        else if (etatAvant != EtatWizard2::Jump && m_etat == EtatWizard2::Jump) {
            audio.jouerSon(IdSon::SautHero, 1.10f);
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

    if (m_etat == EtatWizard2::Attack1) {
        m_animAttack1.mettreAJour(dt);
        if (m_animAttack1.estTerminee()) {
            changerEtat(EtatWizard2::Idle);
        }
    }
    else if (m_etat == EtatWizard2::Attack2) {
        m_animAttack2.mettreAJour(dt);
        if (m_animAttack2.estTerminee()) {
            changerEtat(EtatWizard2::Idle);
        }
    }
    else if (m_etat == EtatWizard2::TakeHit) {
        m_animTakeHit.mettreAJour(dt);
        if (m_animTakeHit.estTerminee()) {
            changerEtat(EtatWizard2::Idle);
        }
    }
    else if (!m_estAuSol) {
        if (m_velocite.y < 0.0f) {
            changerEtat(EtatWizard2::Jump);
            m_animJump.mettreAJour(dt);
        }
        else {
            changerEtat(EtatWizard2::Fall);
            m_animFall.mettreAJour(dt);
        }
    }
    else if (std::abs(m_velocite.x) > 5.0f) {
        changerEtat(EtatWizard2::Run);
        m_animRun.mettreAJour(dt);
    }
    else {
        changerEtat(EtatWizard2::Idle);
        m_animIdle.mettreAJour(dt);
    }

    mettreAJourSprite();
}

void EvilWizard2::mettreAJourSprite() {
    const Animation* animCourante = &m_animIdle;
    const std::vector<float>* pivotsCourants = &m_pivotsIdleX;
    const std::vector<float>* basCourants = &m_basIdleY;

    switch (m_etat) {
    case EtatWizard2::Idle:
        animCourante = &m_animIdle;
        pivotsCourants = &m_pivotsIdleX;
        basCourants = &m_basIdleY;
        break;
    case EtatWizard2::Run:
        animCourante = &m_animRun;
        pivotsCourants = &m_pivotsRunX;
        basCourants = &m_basRunY;
        break;
    case EtatWizard2::Jump:
        animCourante = &m_animJump;
        pivotsCourants = &m_pivotsJumpX;
        basCourants = &m_basJumpY;
        break;
    case EtatWizard2::Fall:
        animCourante = &m_animFall;
        pivotsCourants = &m_pivotsFallX;
        basCourants = &m_basFallY;
        break;
    case EtatWizard2::Attack1:
        animCourante = &m_animAttack1;
        pivotsCourants = &m_pivotsAttack1X;
        basCourants = &m_basAttack1Y;
        break;
    case EtatWizard2::Attack2:
        animCourante = &m_animAttack2;
        pivotsCourants = &m_pivotsAttack2X;
        basCourants = &m_basAttack2Y;
        break;
    case EtatWizard2::TakeHit:
        animCourante = &m_animTakeHit;
        pivotsCourants = &m_pivotsTakeHitX;
        basCourants = &m_basTakeHitY;
        break;
    case EtatWizard2::Death:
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
        : (limites.width / 2.0f);
    float origineY = (idx < basCourants->size())
        ? (*basCourants)[idx]
        : limites.height;

    m_sprite.setOrigin(origineX, origineY);

    float echelleX = m_regardeADroite ? AppConstants::ECHELLE_WIZARD2 : -AppConstants::ECHELLE_WIZARD2;
    m_sprite.setScale(echelleX, AppConstants::ECHELLE_WIZARD2);
    m_sprite.setPosition(m_position.x, m_position.y);

    if (m_timerStun > 0.0f && m_etat != EtatWizard2::Death) {
        float pulsation = 0.5f + 0.5f * std::sin(m_timerStun * 16.0f);
        sf::Uint8 canalBleu = static_cast<sf::Uint8>(215 + 40 * pulsation);
        m_sprite.setColor(sf::Color(145, 225, canalBleu));
    }
    else {
        m_sprite.setColor(sf::Color::White);
    }
}

void EvilWizard2::dessiner(sf::RenderWindow& fenetre, bool afficherHitboxes) const {
    fenetre.draw(m_sprite);
    dessinerBarreVieEnnemi(fenetre);

    if (afficherHitboxes) {
        sf::FloatRect hurt = getHurtbox();
        sf::RectangleShape rectHurt(sf::Vector2f(hurt.width, hurt.height));
        rectHurt.setPosition(hurt.left, hurt.top);
        rectHurt.setFillColor(sf::Color(0, 220, 100, 55));
        rectHurt.setOutlineThickness(1.5f);
        rectHurt.setOutlineColor(sf::Color::Green);
        fenetre.draw(rectHurt);

        if (aUneAttaqueMeleeActive()) {
            sf::FloatRect hit = getHitboxMelee();
            sf::RectangleShape rectHit(sf::Vector2f(hit.width, hit.height));
            rectHit.setPosition(hit.left, hit.top);
            rectHit.setFillColor(sf::Color(195, 65, 255, 80));
            rectHit.setOutlineThickness(1.5f);
            rectHit.setOutlineColor(sf::Color::Red);
            fenetre.draw(rectHit);
        }
    }
}

bool EvilWizard2::estMort() const {
    return m_etat == EtatWizard2::Death;
}

bool EvilWizard2::aUneAttaqueMeleeActive() const {
    if (m_attaqueDejaTouchee) {
        return false;
    }

    if (m_etat == EtatWizard2::Attack1) {
        std::size_t plan = m_animAttack1.getIndexActuel();
        return plan >= 3 && plan <= 6;
    }
    if (m_etat == EtatWizard2::Attack2) {
        std::size_t plan = m_animAttack2.getIndexActuel();
        return plan >= 4 && plan <= 6;
    }

    return false;
}

sf::FloatRect EvilWizard2::getHitboxMelee() const {
    if (m_etat == EtatWizard2::Attack2) {
        // Recouvre le grand croissant violet de la Faucheuse devant le Sorcier d'Ombre
        float largeur = AppConstants::PORTEE_HITBOX_FAUCHEUSE_WIZARD2;
        float hauteur = AppConstants::HAUTEUR_HITBOX_FAUCHEUSE_WIZARD2;
        float gauche = m_regardeADroite ? (m_position.x + 28.0f) : (m_position.x - 28.0f - largeur);
        float haut = m_position.y - hauteur - 4.0f;
        return sf::FloatRect(gauche, haut, largeur, hauteur);
    }

    // Recouvre le Spectre d'Ombre projeté devant lui
    float largeur = AppConstants::PORTEE_HITBOX_SPECTRE_WIZARD2;
    float hauteur = AppConstants::HAUTEUR_HITBOX_SPECTRE_WIZARD2;
    float gauche = m_regardeADroite ? (m_position.x + 56.0f) : (m_position.x - 56.0f - largeur);
    float haut = m_position.y - hauteur - 24.0f;
    return sf::FloatRect(gauche, haut, largeur, hauteur);
}

int EvilWizard2::getDegatsMelee() const {
    return (m_etat == EtatWizard2::Attack2)
        ? AppConstants::DEGATS_FAUCHEUSE_WIZARD2
        : AppConstants::DEGATS_SPECTRE_WIZARD2;
}

void EvilWizard2::marquerMeleeDejaTouchee() {
    m_attaqueDejaTouchee = true;
}

std::vector<sf::FloatRect> EvilWizard2::getHurtboxes() const {
    return { getHurtbox() };
}

sf::FloatRect EvilWizard2::getHurtbox() const {
    return sf::FloatRect(
        m_position.x - AppConstants::HURTBOX_WIZARD2_LARGEUR / 2.0f,
        m_position.y - AppConstants::HURTBOX_WIZARD2_HAUTEUR,
        AppConstants::HURTBOX_WIZARD2_LARGEUR,
        AppConstants::HURTBOX_WIZARD2_HAUTEUR
    );
}

void EvilWizard2::attaquer(int numeroAttaque) {
    if (numeroAttaque == 1) {
        attaquerSpectre();
    }
    else if (numeroAttaque == 2) {
        attaquerFaucheuse();
    }
}