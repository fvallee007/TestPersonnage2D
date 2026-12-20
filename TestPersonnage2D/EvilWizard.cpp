#include "EvilWizard.h"
#include "AppConstants.h"
#include <algorithm>
#include <cmath>
#include <string>

EvilWizard::EvilWizard()
    : Ennemi(AppConstants::PV_MAX_WIZARD, AppConstants::OFFSET_BARRE_VIE_WIZARD_Y, sf::Color(175, 85, 245))
    , m_etat(EtatWizard::Idle)
    , m_estAuSol(true)
    , m_surPlateforme(false)
    , m_hautMaintenuPrecedent(false)
    , m_flammeDejaTouchee(false)
    , m_enMouvementVerticalPrecedent(false)
    , m_impulsionLevitationEnAttente(false)
    , m_timerCooldownAttaqueIa(0.95f)
    , m_timerCooldownMagnetique(2.20f)
    , m_timerCooldownSonLevitation(0.0f)
    , m_timerChampMagnetiqueActif(0.0f)
    , m_hauteurCibleLevitation(AppConstants::POSITION_SOL_Y)
{
    m_position = sf::Vector2f(AppConstants::POSITION_DEPART_WIZARD_X, AppConstants::POSITION_SOL_Y);
}

void EvilWizard::calculerPivotsVisibles(const std::string& cheminFichier, int nbPlans, bool ignorerJetFlammeAvant, std::vector<float>& outPivotsX) {
    outPivotsX.clear();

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

        unsigned int minX = finX;
        unsigned int maxX = debutX;
        bool pixelTrouve = false;

        for (unsigned int y = 0; y < hauteurTotale; ++y) {
            for (unsigned int x = debutX; x < finX; ++x) {
                if (img.getPixel(x, y).a > 15) {
                    if (x < minX) minX = x;
                    if (x > maxX) maxX = x;
                    pixelTrouve = true;
                }
            }
        }

        if (!pixelTrouve) {
            outPivotsX.push_back(static_cast<float>(largeurCase) / 2.0f);
            continue;
        }

        float minLocalX = static_cast<float>(minX - debutX);
        float maxLocalX = static_cast<float>(maxX - debutX);

        if (ignorerJetFlammeAvant) {
            float largeurSilhouette = std::min(maxLocalX - minLocalX, 48.0f);
            outPivotsX.push_back(minLocalX + largeurSilhouette * 0.52f);
        }
        else {
            outPivotsX.push_back((minLocalX + maxLocalX) / 2.0f);
        }
    }
}

float EvilWizard::getCentreCorpsX() const {
    if (m_etat == EtatWizard::Attack) {
        float direction = m_regardeADroite ? 1.0f : -1.0f;
        return m_position.x - direction * 30.0f;
    }
    return m_position.x;
}

bool EvilWizard::initialiser(const sf::Font& police) {
    initialiserHudEnnemi(police);

    if (!m_animIdle.chargerPlanche(
        AppConstants::CHEMIN_WIZARD_IDLE, AppConstants::NB_PLANS_WIZARD_IDLE, AppConstants::DUREE_PLAN_WIZARD_IDLE, true)) {
        return false;
    }

    if (!m_animMove.chargerPlanche(
        AppConstants::CHEMIN_WIZARD_MOVE, AppConstants::NB_PLANS_WIZARD_MOVE, AppConstants::DUREE_PLAN_WIZARD_MOVE, true)) {
        return false;
    }

    if (!m_animAttack.chargerPlanche(
        AppConstants::CHEMIN_WIZARD_ATTACK, AppConstants::NB_PLANS_WIZARD_ATTACK, AppConstants::DUREE_PLAN_WIZARD_ATTACK, false)) {
        return false;
    }

    if (!m_animTakeHit.chargerPlanche(
        AppConstants::CHEMIN_WIZARD_TAKE_HIT, AppConstants::NB_PLANS_WIZARD_TAKE_HIT, AppConstants::DUREE_PLAN_WIZARD_TAKE_HIT, false)) {
        return false;
    }

    if (!m_animDeath.chargerPlanche(
        AppConstants::CHEMIN_WIZARD_DEATH, AppConstants::NB_PLANS_WIZARD_DEATH, AppConstants::DUREE_PLAN_WIZARD_DEATH, false)) {
        return false;
    }

    calculerPivotsVisibles(AppConstants::CHEMIN_WIZARD_IDLE, AppConstants::NB_PLANS_WIZARD_IDLE, false, m_pivotsIdleX);
    calculerPivotsVisibles(AppConstants::CHEMIN_WIZARD_MOVE, AppConstants::NB_PLANS_WIZARD_MOVE, false, m_pivotsMoveX);
    calculerPivotsVisibles(AppConstants::CHEMIN_WIZARD_ATTACK, AppConstants::NB_PLANS_WIZARD_ATTACK, true, m_pivotsAttackX);
    calculerPivotsVisibles(AppConstants::CHEMIN_WIZARD_TAKE_HIT, AppConstants::NB_PLANS_WIZARD_TAKE_HIT, false, m_pivotsTakeHitX);
    calculerPivotsVisibles(AppConstants::CHEMIN_WIZARD_DEATH, AppConstants::NB_PLANS_WIZARD_DEATH, false, m_pivotsDeathX);

    mettreAJourSprite();
    return true;
}

void EvilWizard::reinitialiserCombat() {
    reinitialiserHudEnnemi();
    m_timerCooldownAttaqueIa = 0.95f;
    m_timerCooldownMagnetique = 2.20f;
    m_timerCooldownSonLevitation = 0.0f;
    m_timerChampMagnetiqueActif = 0.0f;
    m_position = sf::Vector2f(AppConstants::POSITION_DEPART_WIZARD_X, AppConstants::POSITION_SOL_Y);
    m_hauteurCibleLevitation = AppConstants::POSITION_SOL_Y;
    m_velocite = sf::Vector2f(0.0f, 0.0f);
    m_estAuSol = true;
    m_surPlateforme = false;
    m_hautMaintenuPrecedent = false;
    m_regardeADroite = false;
    m_flammeDejaTouchee = false;
    m_enMouvementVerticalPrecedent = false;
    m_impulsionLevitationEnAttente = false;
    changerEtat(EtatWizard::Idle);
    mettreAJourSprite();
}

void EvilWizard::changerEtat(EtatWizard nouvelEtat) {
    if (m_etat == nouvelEtat) {
        return;
    }

    m_etat = nouvelEtat;

    switch (m_etat) {
    case EtatWizard::Idle:    m_animIdle.reinitialiser();    break;
    case EtatWizard::Move:    m_animMove.reinitialiser();    break;
    case EtatWizard::Attack:  m_animAttack.reinitialiser();  break;
    case EtatWizard::TakeHit: m_animTakeHit.reinitialiser(); break;
    case EtatWizard::Death:   m_animDeath.reinitialiser();   break;
    }
}

bool EvilWizard::impulsionLevitation() {
    if (m_etat == EtatWizard::Death || m_etat == EtatWizard::Attack || m_etat == EtatWizard::TakeHit || m_timerStun > 0.0f) {
        return false;
    }

    if (!m_estAuSol) {
        return false;
    }

    m_velocite.y = AppConstants::FORCE_IMPULSION_LEVITATION_WIZARD;
    m_estAuSol = false;
    m_surPlateforme = false;
    m_impulsionLevitationEnAttente = true;
    changerEtat(EtatWizard::Move);
    return true;
}

bool EvilWizard::attaquer() {
    if (m_etat == EtatWizard::Death || m_etat == EtatWizard::Attack || m_etat == EtatWizard::TakeHit || m_timerStun > 0.0f) {
        return false;
    }

    m_flammeDejaTouchee = false;
    afficherNomAttaqueFlottant("TORRENT DE FLAMMES", sf::Color(255, 145, 70));
    changerEtat(EtatWizard::Attack);
    return true;
}

bool EvilWizard::lancerChampMagnetique() {
    if (m_etat == EtatWizard::Death || m_etat == EtatWizard::Attack || m_etat == EtatWizard::TakeHit || m_timerStun > 0.0f) {
        return false;
    }

    if (m_timerChampMagnetiqueActif > 0.0f) {
        return false;
    }

    m_timerChampMagnetiqueActif = AppConstants::DUREE_CHAMP_MAGNETIQUE_WIZARD;
    m_timerCooldownMagnetique = AppConstants::COOLDOWN_MAGNETIQUE_WIZARD;
    afficherNomAttaqueFlottant("ATTRACTION MAGNETIQUE", sf::Color(150, 225, 255));
    changerEtat(EtatWizard::Move);
    return true;
}

void EvilWizard::subirDegat(int degats) {
    if (m_etat == EtatWizard::Death) {
        return;
    }

    m_timerPauseTrainee = AppConstants::DELAI_PAUSE_TRAINEE_DEGAT;
    m_pointsDeVie = std::max(0, m_pointsDeVie - degats);
    ajouterTexteDegatFlottant(degats);

    if (m_pointsDeVie == 0) {
        m_timerStun = 0.0f;
        m_timerChampMagnetiqueActif = 0.0f;
        m_velocite = sf::Vector2f(0.0f, 0.0f);
        changerEtat(EtatWizard::Death);
    }
    else if (m_etat != EtatWizard::Attack) {
        changerEtat(EtatWizard::TakeHit);
    }
}

bool EvilWizard::recevoirImpactRoulade(float dureeStun) {
    if (m_etat == EtatWizard::Death || m_timerImmuniteStun > 0.0f || m_timerStun > 0.0f) {
        return false;
    }

    m_timerStun = dureeStun;
    m_timerImmuniteStun = AppConstants::DUREE_IMMUNITE_STUN_WORM;
    m_timerChampMagnetiqueActif = 0.0f;
    m_velocite = sf::Vector2f(0.0f, 0.0f);
    afficherNomAttaqueFlottant("ETOURDI !", sf::Color(135, 235, 255));
    changerEtat(EtatWizard::TakeHit);
    return true;
}

void EvilWizard::traiterEvenementControle(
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
            if (impulsionLevitation()) {
                audio.jouerSon(IdSon::LevitationWizard);
            }
        }
        else if (action == ActionManette::Attaque1) {
            if (attaquer()) {
                audio.jouerSon(IdSon::TorrentFlammeWizard);
            }
        }
        else if (action == ActionManette::Attaque2) {
            if (lancerChampMagnetique()) {
                audio.jouerSon(IdSon::ChampMagnetiqueWizard);
            }
        }
        else if (action == ActionManette::SubirDegatTest && clavierAutorise) {
            subirDegat(10);
            audio.jouerSon(IdSon::ImpactEpeeChair);
        }
    }
    else if (clavierAutorise && evenement.type == sf::Event::KeyPressed) {
        if (evenement.key.code == sf::Keyboard::Space || evenement.key.code == sf::Keyboard::Up || evenement.key.code == sf::Keyboard::W) {
            if (impulsionLevitation()) {
                audio.jouerSon(IdSon::LevitationWizard);
            }
        }
        else if (evenement.key.code == sf::Keyboard::J || evenement.key.code == sf::Keyboard::Num1 || evenement.key.code == sf::Keyboard::Numpad1 || evenement.key.code == sf::Keyboard::Enter) {
            if (attaquer()) {
                audio.jouerSon(IdSon::TorrentFlammeWizard);
            }
        }
        else if (evenement.key.code == sf::Keyboard::K || evenement.key.code == sf::Keyboard::Num2 || evenement.key.code == sf::Keyboard::Numpad2) {
            if (lancerChampMagnetique()) {
                audio.jouerSon(IdSon::ChampMagnetiqueWizard);
            }
        }
        else if (evenement.key.code == sf::Keyboard::H || evenement.key.code == sf::Keyboard::Num3 || evenement.key.code == sf::Keyboard::Numpad3) {
            subirDegat(10);
            audio.jouerSon(IdSon::ImpactEpeeChair);
        }
    }
    else if (clavierAutorise && evenement.type == sf::Event::MouseButtonPressed) {
        if (evenement.mouseButton.button == sf::Mouse::Left) {
            if (attaquer()) {
                audio.jouerSon(IdSon::TorrentFlammeWizard);
            }
        }
        else if (evenement.mouseButton.button == sf::Mouse::Right) {
            if (lancerChampMagnetique()) {
                audio.jouerSon(IdSon::ChampMagnetiqueWizard);
            }
        }
    }
}

void EvilWizard::mettreAJourIa(float dt, const ContexteCibleEnnemi& cible, const std::vector<sf::FloatRect>& plateformes) {
    if (cible.estMort) {
        m_velocite = sf::Vector2f(0.0f, 0.0f);
        m_hauteurCibleLevitation = AppConstants::POSITION_SOL_Y;
        return;
    }

    if (m_etat != EtatWizard::Attack && m_etat != EtatWizard::TakeHit) {
        m_regardeADroite = (cible.positionX >= m_position.x);
    }

    if (cible.estSurPlateforme) {
        float hauteurPlat = AppConstants::PLATEFORME_REPLI_Y;
        float meilleurEcartY = 9999.0f;
        for (const auto& plat : plateformes) {
            float ecart = std::abs(cible.positionY - plat.top);
            if (ecart < meilleurEcartY) {
                meilleurEcartY = ecart;
                hauteurPlat = plat.top;
            }
        }
        m_hauteurCibleLevitation = hauteurPlat;
    }
    else {
        m_hauteurCibleLevitation = AppConstants::POSITION_SOL_Y;
    }

    float dyHauteur = m_hauteurCibleLevitation - m_position.y;
    if (std::abs(dyHauteur) > 4.0f) {
        m_velocite.y = (dyHauteur > 0.0f ? 1.0f : -1.0f) * AppConstants::VITESSE_WIZARD_LEVITATION_Y;
    }
    else {
        m_position.y = m_hauteurCibleLevitation;
        m_velocite.y = 0.0f;
    }

    float dx = cible.positionX - m_position.x;
    float distanceX = std::abs(dx);
    float distanceY = std::abs(cible.positionY - m_position.y);

    if (m_timerCooldownAttaqueIa > 0.0f) {
        m_timerCooldownAttaqueIa = std::max(0.0f, m_timerCooldownAttaqueIa - dt);
    }
    if (m_timerCooldownMagnetique > 0.0f) {
        m_timerCooldownMagnetique = std::max(0.0f, m_timerCooldownMagnetique - dt);
    }

    if (m_etat == EtatWizard::Idle &&
        m_timerCooldownMagnetique <= 0.0f &&
        distanceX > 185.0f && distanceX <= AppConstants::RAYON_CHAMP_MAGNETIQUE_WIZARD) {
        m_velocite.x = 0.0f;
        lancerChampMagnetique();
        return;
    }

    if (m_timerChampMagnetiqueActif > 0.0f) {
        m_velocite.x = 0.0f;
        if (distanceX <= 125.0f && distanceY <= 55.0f && m_timerCooldownAttaqueIa <= 0.0f) {
            m_timerChampMagnetiqueActif = 0.0f;
            m_timerCooldownAttaqueIa = AppConstants::COOLDOWN_ATTAQUE_WIZARD;
            attaquer();
        }
        return;
    }

    if (m_etat == EtatWizard::Idle) {
        if (distanceX > AppConstants::DISTANCE_ATTAQUE_WIZARD - 20.0f) {
            float dir = (dx >= 0.0f) ? 1.0f : -1.0f;
            m_velocite.x = dir * AppConstants::VITESSE_WIZARD_X;
        }
        else {
            m_velocite.x = 0.0f;
            if (distanceY <= 60.0f && m_timerCooldownAttaqueIa <= 0.0f) {
                m_timerCooldownAttaqueIa = AppConstants::COOLDOWN_ATTAQUE_WIZARD;
                attaquer();
            }
        }
    }
    else {
        m_velocite.x = 0.0f;
    }
}

void EvilWizard::mettreAJour(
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

    bool etaitChampActif = estChampMagnetiqueActif();
    bool etaitAttaqueActive = aUneAttaqueMeleeActive();

    if (m_timerStun > 0.0f) {
        m_timerStun = std::max(0.0f, m_timerStun - dt);
    }
    if (m_timerImmuniteStun > 0.0f) {
        m_timerImmuniteStun = std::max(0.0f, m_timerImmuniteStun - dt);
    }
    if (m_timerCooldownSonLevitation > 0.0f) {
        m_timerCooldownSonLevitation = std::max(0.0f, m_timerCooldownSonLevitation - dt);
    }

    if (m_etat == EtatWizard::Death) {
        if (m_position.y < AppConstants::POSITION_SOL_Y) {
            m_position.y = std::min(AppConstants::POSITION_SOL_Y, m_position.y + AppConstants::VITESSE_WIZARD_LEVITATION_Y * dt);
        }
        m_velocite = sf::Vector2f(0.0f, 0.0f);
        m_enMouvementVerticalPrecedent = false;
        m_animDeath.mettreAJour(dt);
        mettreAJourSprite();
        return;
    }

    if (m_timerStun > 0.0f) {
        m_velocite = sf::Vector2f(0.0f, 0.0f);
        m_enMouvementVerticalPrecedent = false;
        m_animTakeHit.mettreAJour(dt);
        mettreAJourSprite();
        return;
    }

    if (m_timerChampMagnetiqueActif > 0.0f) {
        m_timerChampMagnetiqueActif = std::max(0.0f, m_timerChampMagnetiqueActif - dt);
        if (m_timerChampMagnetiqueActif <= 0.0f && m_etat == EtatWizard::Move && m_estAuSol) {
            changerEtat(EtatWizard::Idle);
        }
    }

    if (estControle) {
        bool clavierAutorise = (source != SourceControle::ManetteUniquement);
        bool manetteAutorisee = (source != SourceControle::ClavierUniquement);

        bool veutGauche = (clavierAutorise && (sf::Keyboard::isKeyPressed(sf::Keyboard::Left) || sf::Keyboard::isKeyPressed(sf::Keyboard::A)))
            || (manetteAutorisee && manette.estGaucheMaintenu());
        bool veutDroite = (clavierAutorise && (sf::Keyboard::isKeyPressed(sf::Keyboard::Right) || sf::Keyboard::isKeyPressed(sf::Keyboard::D)))
            || (manetteAutorisee && manette.estDroiteMaintenu());

        // Front montant sur Haut (stick/croix manette) : impulsion unique de lévitation (sans double saut)
        bool hautMaintenu = (manetteAutorisee && manette.estHautMaintenu());
        if (hautMaintenu && !m_hautMaintenuPrecedent) {
            if (impulsionLevitation()) {
                audio.jouerSon(IdSon::LevitationWizard);
            }
        }
        m_hautMaintenuPrecedent = hautMaintenu;

        // Descendre volontairement d'une plateforme avec Bas
        bool veutDescendrePlateforme = (clavierAutorise && (sf::Keyboard::isKeyPressed(sf::Keyboard::Down) || sf::Keyboard::isKeyPressed(sf::Keyboard::S)))
            || (manetteAutorisee && manette.estBasMaintenu());
        if (veutDescendrePlateforme && m_surPlateforme) {
            m_surPlateforme = false;
            m_estAuSol = false;
            m_position.y += 4.0f;
        }

        if (m_etat != EtatWizard::Attack && m_etat != EtatWizard::TakeHit) {
            if (veutGauche && !veutDroite) {
                m_regardeADroite = false;
                m_velocite.x = -AppConstants::VITESSE_WIZARD_X;
            }
            else if (veutDroite && !veutGauche) {
                m_regardeADroite = true;
                m_velocite.x = AppConstants::VITESSE_WIZARD_X;
            }
            else {
                m_velocite.x = 0.0f;
            }
        }
        else {
            m_velocite.x = 0.0f;
        }

        // Gravité naturelle jusqu'au sol ou au plancher d'une plateforme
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
    }
    else if (iaActive) {
        m_hautMaintenuPrecedent = false;
        mettreAJourIa(dt, cible, plateformes);
        if (!etaitAttaqueActive && aUneAttaqueMeleeActive()) {
            audio.jouerSon(IdSon::TorrentFlammeWizard);
        }
        if (!etaitChampActif && estChampMagnetiqueActif()) {
            audio.jouerSon(IdSon::ChampMagnetiqueWizard);
        }

        float plafondMinY = AppConstants::PLATEFORME_REPLI_Y - 15.0f;
        for (const auto& plat : plateformes) {
            plafondMinY = std::min(plafondMinY, plat.top - 15.0f);
        }

        m_position += m_velocite * dt;
        float margeBord = 75.0f;
        m_position.x = std::clamp(m_position.x, margeBord, static_cast<float>(AppConstants::LARGEUR_MONDE) - margeBord);        m_position.y = std::clamp(m_position.y, plafondMinY, AppConstants::POSITION_SOL_Y);
        m_estAuSol = (m_position.y >= AppConstants::POSITION_SOL_Y - 0.5f);
        m_surPlateforme = false;

        bool mouvementVerticalActif = estEnDeplacementVertical();
        if (mouvementVerticalActif && !m_enMouvementVerticalPrecedent && m_timerCooldownSonLevitation <= 0.0f) {
            m_impulsionLevitationEnAttente = true;
            m_timerCooldownSonLevitation = 0.65f;
            audio.jouerSon(IdSon::LevitationWizard);
        }
        m_enMouvementVerticalPrecedent = mouvementVerticalActif;
    }
    else {
        m_hautMaintenuPrecedent = false;
        m_velocite.x = 0.0f;
        m_velocite.y += AppConstants::GRAVITE * dt;
        m_position.y += m_velocite.y * dt;
        if (m_position.y >= AppConstants::POSITION_SOL_Y) {
            m_position.y = AppConstants::POSITION_SOL_Y;
            m_velocite.y = 0.0f;
            m_estAuSol = true;
        }
    }

    if (m_etat == EtatWizard::Attack) {
        m_animAttack.mettreAJour(dt);
        if (m_animAttack.estTerminee()) {
            changerEtat(m_estAuSol ? EtatWizard::Idle : EtatWizard::Move);
        }
    }
    else if (m_etat == EtatWizard::TakeHit) {
        m_animTakeHit.mettreAJour(dt);
        if (m_animTakeHit.estTerminee()) {
            changerEtat(m_estAuSol ? EtatWizard::Idle : EtatWizard::Move);
        }
    }
    else if (!m_estAuSol || m_timerChampMagnetiqueActif > 0.0f) {
        changerEtat(EtatWizard::Move);
        m_animMove.mettreAJour(dt);
    }
    else {
        changerEtat(EtatWizard::Idle);
        m_animIdle.mettreAJour(dt);
    }

    mettreAJourSprite();
}

void EvilWizard::mettreAJourSprite() {
    const Animation* animCourante = &m_animIdle;
    const std::vector<float>* pivotsCourants = &m_pivotsIdleX;

    switch (m_etat) {
    case EtatWizard::Idle:
        animCourante = &m_animIdle;
        pivotsCourants = &m_pivotsIdleX;
        break;
    case EtatWizard::Move:
        animCourante = &m_animMove;
        pivotsCourants = &m_pivotsMoveX;
        break;
    case EtatWizard::Attack:
        animCourante = &m_animAttack;
        pivotsCourants = &m_pivotsAttackX;
        break;
    case EtatWizard::TakeHit:
        animCourante = &m_animTakeHit;
        pivotsCourants = &m_pivotsTakeHitX;
        break;
    case EtatWizard::Death:
        animCourante = &m_animDeath;
        pivotsCourants = &m_pivotsDeathX;
        break;
    }

    m_sprite.setTexture(animCourante->getTextureActuelle(), true);
    m_sprite.setTextureRect(animCourante->getRectActuel());

    sf::FloatRect limites = m_sprite.getLocalBounds();
    std::size_t idx = animCourante->getIndexActuel();
    float origineX = (idx < pivotsCourants->size())
        ? (*pivotsCourants)[idx]
        : (limites.width / 2.0f);

    m_sprite.setOrigin(origineX, limites.height);

    float echelleX = m_regardeADroite ? AppConstants::ECHELLE_WIZARD : -AppConstants::ECHELLE_WIZARD;
    m_sprite.setScale(echelleX, AppConstants::ECHELLE_WIZARD);
    m_sprite.setPosition(m_position.x, m_position.y + AppConstants::OFFSET_SOL_WIZARD_Y);

    if (m_timerStun > 0.0f && m_etat != EtatWizard::Death) {
        float pulsation = 0.5f + 0.5f * std::sin(m_timerStun * 16.0f);
        sf::Uint8 canalBleu = static_cast<sf::Uint8>(215 + 40 * pulsation);
        m_sprite.setColor(sf::Color(145, 225, canalBleu));
    }
    else if (m_timerChampMagnetiqueActif > 0.0f) {
        m_sprite.setColor(sf::Color(200, 235, 255));
    }
    else {
        m_sprite.setColor(sf::Color::White);
    }
}

void EvilWizard::dessiner(sf::RenderWindow& fenetre, bool afficherHitboxes) const {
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
            rectHit.setFillColor(sf::Color(255, 80, 30, 80));
            rectHit.setOutlineThickness(1.5f);
            rectHit.setOutlineColor(sf::Color::Red);
            fenetre.draw(rectHit);
        }
    }
}

bool EvilWizard::estEnDeplacementVertical() const {
    return std::abs(m_velocite.y) > 1.0f;
}

bool EvilWizard::estEnLevitationActive() const {
    return !m_estAuSol && m_etat != EtatWizard::Death;
}

bool EvilWizard::verifierEtConsommerImpulsionLevitation() {
    if (!m_impulsionLevitationEnAttente) {
        return false;
    }
    m_impulsionLevitationEnAttente = false;
    return true;
}

bool EvilWizard::estChampMagnetiqueActif() const {
    return m_timerChampMagnetiqueActif > 0.0f && m_etat != EtatWizard::Death;
}

float EvilWizard::getRayonChampMagnetique() const {
    return AppConstants::RAYON_CHAMP_MAGNETIQUE_WIZARD;
}

float EvilWizard::getForceChampMagnetique() const {
    return AppConstants::FORCE_ATTRACTION_MAGNETIQUE_WIZARD;
}

bool EvilWizard::estMort() const {
    return m_etat == EtatWizard::Death;
}

bool EvilWizard::aUneAttaqueMeleeActive() const {
    if (m_etat != EtatWizard::Attack || m_flammeDejaTouchee) {
        return false;
    }
    std::size_t plan = m_animAttack.getIndexActuel();
    return plan >= 2 && plan <= 6;
}

sf::FloatRect EvilWizard::getHitboxMelee() const {
    float largeur = AppConstants::PORTEE_HITBOX_FLAMME_WIZARD;
    float hauteur = AppConstants::HAUTEUR_HITBOX_FLAMME_WIZARD;
    float centreCorpsX = getCentreCorpsX();
    float gauche = m_regardeADroite ? (centreCorpsX + 16.0f) : (centreCorpsX - 16.0f - largeur);
    float haut = m_position.y - hauteur - 14.0f;
    return sf::FloatRect(gauche, haut, largeur, hauteur);
}

int EvilWizard::getDegatsMelee() const {
    return AppConstants::DEGATS_FLAMME_WIZARD;
}

void EvilWizard::marquerMeleeDejaTouchee() {
    m_flammeDejaTouchee = true;
}

std::vector<sf::FloatRect> EvilWizard::getHurtboxes() const {
    return { getHurtbox() };
}

sf::FloatRect EvilWizard::getHurtbox() const {
    return sf::FloatRect(
        getCentreCorpsX() - AppConstants::HURTBOX_WIZARD_LARGEUR / 2.0f,
        m_position.y - AppConstants::HURTBOX_WIZARD_HAUTEUR,
        AppConstants::HURTBOX_WIZARD_LARGEUR,
        AppConstants::HURTBOX_WIZARD_HAUTEUR
    );
}

void EvilWizard::attaquer(int numeroAttaque) {
    if (numeroAttaque == 1) {
        attaquer();
    }
    else if (numeroAttaque == 2) {
        lancerChampMagnetique();
    }
}