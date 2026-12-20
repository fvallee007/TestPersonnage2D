#include "Sorciere.h"
#include "AppConstants.h"
#include <algorithm>
#include <cmath>
#include <string>

Sorciere::Sorciere()
    : Ennemi(AppConstants::PV_MAX_SORCIERE, AppConstants::OFFSET_BARRE_VIE_SORCIERE_Y, sf::Color(115, 155, 255))
    , m_etat(EtatSorciere::Idle)
    , m_vfxCastActif(false)
    , m_zoneFoudreActive(false)
    , m_degatsZoneFoudreDeclenches(false)
    , m_centreZoneFoudre(0.0f, AppConstants::POSITION_SOL_Y)
    , m_estAuSol(true)
    , m_surPlateforme(false)
    , m_tirDejaEffectue(false)
    , m_cibleMemorisee(AppConstants::POSITION_DEPART_HERO_X, AppConstants::POSITION_SOL_Y - 48.0f)
    , m_timerCooldownTirIa(0.85f)
    , m_timerCooldownZoneFoudre(2.40f)
    , m_timerCooldownSautIa(1.50f)
{
    m_position = sf::Vector2f(AppConstants::POSITION_DEPART_SORCIERE_X, AppConstants::POSITION_SOL_Y);
}

void Sorciere::calculerPivotsVisibles(
    const std::string& cheminFichier,
    int nbPlans,
    bool ancrerSurCorpsAvantProjection,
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

        unsigned int minX = finX;
        unsigned int maxX = debutX;
        unsigned int maxY = 0;
        bool pixelTrouve = false;

        for (unsigned int y = 0; y < hauteurTotale; ++y) {
            for (unsigned int x = debutX; x < finX; ++x) {
                if (img.getPixel(x, y).a > 15) {
                    if (x < minX) minX = x;
                    if (x > maxX) maxX = x;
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

        float minLocalX = static_cast<float>(minX - debutX);
        float maxLocalX = static_cast<float>(maxX - debutX);
        float basLocalY = static_cast<float>(maxY + 1);

        if (ancrerSurCorpsAvantProjection) {
            float largeurCorps = std::min(maxLocalX - minLocalX, 36.0f);
            outPivotsX.push_back(minLocalX + largeurCorps * 0.50f);
        }
        else {
            outPivotsX.push_back((minLocalX + maxLocalX) / 2.0f);
        }

        outBasPiedsY.push_back(basLocalY);
    }
}

bool Sorciere::initialiser(const sf::Font& police) {
    initialiserHudEnnemi(police);

    if (!m_animIdle.chargerPlanche(
        AppConstants::CHEMIN_SORCIERE_IDLE, AppConstants::NB_PLANS_SORCIERE_IDLE, AppConstants::DUREE_PLAN_SORCIERE_IDLE, true)) {
        return false;
    }

    if (!m_animWalk.chargerPlanche(
        AppConstants::CHEMIN_SORCIERE_WALK, AppConstants::NB_PLANS_SORCIERE_WALK, AppConstants::DUREE_PLAN_SORCIERE_WALK, true)) {
        return false;
    }

    if (!m_animRun.chargerPlanche(
        AppConstants::CHEMIN_SORCIERE_RUN, AppConstants::NB_PLANS_SORCIERE_RUN, AppConstants::DUREE_PLAN_SORCIERE_RUN, true)) {
        return false;
    }

    if (!m_animJump.chargerPlanche(
        AppConstants::CHEMIN_SORCIERE_JUMP, AppConstants::NB_PLANS_SORCIERE_JUMP, AppConstants::DUREE_PLAN_SORCIERE_JUMP, false)) {
        return false;
    }

    if (!m_animAttack.chargerPlanche(
        AppConstants::CHEMIN_SORCIERE_ATTACK, AppConstants::NB_PLANS_SORCIERE_ATTACK, AppConstants::DUREE_PLAN_SORCIERE_ATTACK, false)) {
        return false;
    }

    if (!m_animGetHit.chargerPlanche(
        AppConstants::CHEMIN_SORCIERE_GET_HIT, AppConstants::NB_PLANS_SORCIERE_GET_HIT, AppConstants::DUREE_PLAN_SORCIERE_GET_HIT, false)) {
        return false;
    }

    if (!m_animDeath.chargerPlanche(
        AppConstants::CHEMIN_SORCIERE_DEATH, AppConstants::NB_PLANS_SORCIERE_DEATH, AppConstants::DUREE_PLAN_SORCIERE_DEATH, false)) {
        return false;
    }

    if (!m_animVfxCast.chargerGrille(
        AppConstants::CHEMIN_VFX_ARCANE_CAST,
        AppConstants::COLONNES_VFX_ARCANE_CAST,
        AppConstants::LIGNES_VFX_ARCANE_CAST,
        AppConstants::NB_PLANS_VFX_ARCANE_CAST,
        AppConstants::DUREE_PLAN_VFX_ARCANE_CAST,
        false)) {
        return false;
    }

    if (!m_animVfxRain.chargerGrille(
        AppConstants::CHEMIN_VFX_ARCANE_RAIN,
        AppConstants::COLONNES_VFX_ARCANE_RAIN,
        AppConstants::LIGNES_VFX_ARCANE_RAIN,
        AppConstants::NB_PLANS_VFX_ARCANE_RAIN,
        AppConstants::DUREE_PLAN_VFX_ARCANE_RAIN,
        false)) {
        return false;
    }

    calculerPivotsVisibles(AppConstants::CHEMIN_SORCIERE_IDLE, AppConstants::NB_PLANS_SORCIERE_IDLE, false, m_pivotsIdleX, m_basIdleY);
    calculerPivotsVisibles(AppConstants::CHEMIN_SORCIERE_WALK, AppConstants::NB_PLANS_SORCIERE_WALK, false, m_pivotsWalkX, m_basWalkY);
    calculerPivotsVisibles(AppConstants::CHEMIN_SORCIERE_RUN, AppConstants::NB_PLANS_SORCIERE_RUN, false, m_pivotsRunX, m_basRunY);
    calculerPivotsVisibles(AppConstants::CHEMIN_SORCIERE_JUMP, AppConstants::NB_PLANS_SORCIERE_JUMP, false, m_pivotsJumpX, m_basJumpY);
    calculerPivotsVisibles(AppConstants::CHEMIN_SORCIERE_ATTACK, AppConstants::NB_PLANS_SORCIERE_ATTACK, true, m_pivotsAttackX, m_basAttackY);
    calculerPivotsVisibles(AppConstants::CHEMIN_SORCIERE_GET_HIT, AppConstants::NB_PLANS_SORCIERE_GET_HIT, false, m_pivotsGetHitX, m_basGetHitY);
    calculerPivotsVisibles(AppConstants::CHEMIN_SORCIERE_DEATH, AppConstants::NB_PLANS_SORCIERE_DEATH, false, m_pivotsDeathX, m_basDeathY);

    mettreAJourSprite();
    mettreAJourVfx(0.0f);
    return true;
}

void Sorciere::reinitialiserCombat() {
    reinitialiserHudEnnemi();
    m_timerCooldownTirIa = 0.85f;
    m_timerCooldownZoneFoudre = 2.40f;
    m_timerCooldownSautIa = 1.50f;
    m_position = sf::Vector2f(AppConstants::POSITION_DEPART_SORCIERE_X, AppConstants::POSITION_SOL_Y);
    m_velocite = sf::Vector2f(0.0f, 0.0f);
    m_estAuSol = true;
    m_surPlateforme = false;
    m_tirDejaEffectue = false;
    m_vfxCastActif = false;
    m_zoneFoudreActive = false;
    m_degatsZoneFoudreDeclenches = false;
    changerEtat(EtatSorciere::Idle);
    mettreAJourSprite();
}

void Sorciere::changerEtat(EtatSorciere nouvelEtat) {
    if (m_etat == nouvelEtat) {
        return;
    }

    m_etat = nouvelEtat;

    switch (m_etat) {
    case EtatSorciere::Idle:   m_animIdle.reinitialiser();   break;
    case EtatSorciere::Walk:   m_animWalk.reinitialiser();   break;
    case EtatSorciere::Run:    m_animRun.reinitialiser();    break;
    case EtatSorciere::Jump:   m_animJump.reinitialiser();   break;
    case EtatSorciere::Attack: m_animAttack.reinitialiser(); break;
    case EtatSorciere::GetHit: m_animGetHit.reinitialiser(); break;
    case EtatSorciere::Death:  m_animDeath.reinitialiser();  break;
    }
}

void Sorciere::declencherVfxIncantation() {
    m_vfxCastActif = true;
    m_animVfxCast.reinitialiser();
    mettreAJourVfx(0.0f);
}

void Sorciere::mettreAJourVfx(float dt) {
    if (m_vfxCastActif) {
        if (dt > 0.0f) {
            m_animVfxCast.mettreAJour(dt);
        }
        if (m_animVfxCast.estTerminee()) {
            m_vfxCastActif = false;
        }
        else {
            m_spriteVfxCast.setTexture(m_animVfxCast.getTextureActuelle(), true);
            m_spriteVfxCast.setTextureRect(m_animVfxCast.getRectActuel());
            m_spriteVfxCast.setOrigin(AppConstants::PIVOT_VFX_ARCANE_CAST_X, AppConstants::PIVOT_VFX_ARCANE_CAST_Y);

            float signe = m_regardeADroite ? 1.0f : -1.0f;
            float echelleX = m_regardeADroite ? AppConstants::ECHELLE_VFX_ARCANE_CAST : -AppConstants::ECHELLE_VFX_ARCANE_CAST;
            m_spriteVfxCast.setScale(echelleX, AppConstants::ECHELLE_VFX_ARCANE_CAST);
            m_spriteVfxCast.setPosition(
                m_position.x + signe * AppConstants::DECALAGE_STAFF_CRANE_SORCIERE_X,
                m_position.y + AppConstants::DECALAGE_STAFF_CRANE_SORCIERE_Y
            );
        }
    }

    if (m_zoneFoudreActive) {
        if (dt > 0.0f) {
            m_animVfxRain.mettreAJour(dt);
        }
        if (m_animVfxRain.estTerminee()) {
            m_zoneFoudreActive = false;
        }
        else {
            m_spriteVfxRain.setTexture(m_animVfxRain.getTextureActuelle(), true);
            m_spriteVfxRain.setTextureRect(m_animVfxRain.getRectActuel());
            m_spriteVfxRain.setOrigin(AppConstants::PIVOT_VFX_ARCANE_RAIN_X, AppConstants::PIVOT_VFX_ARCANE_RAIN_Y);
            m_spriteVfxRain.setScale(AppConstants::ECHELLE_VFX_ARCANE_RAIN, AppConstants::ECHELLE_VFX_ARCANE_RAIN);
            m_spriteVfxRain.setPosition(m_centreZoneFoudre.x, m_centreZoneFoudre.y);
        }
    }
}

bool Sorciere::sauter() {
    if (m_etat == EtatSorciere::Death || m_etat == EtatSorciere::Attack || m_etat == EtatSorciere::GetHit || m_timerStun > 0.0f) {
        return false;
    }

    if (!m_estAuSol) {
        return false;
    }

    m_velocite.y = AppConstants::FORCE_SAUT_SORCIERE;
    m_estAuSol = false;
    m_surPlateforme = false;
    changerEtat(EtatSorciere::Jump);
    return true;
}

bool Sorciere::attaquer() {
    if (m_etat == EtatSorciere::Death || m_etat == EtatSorciere::Attack || m_etat == EtatSorciere::GetHit || m_timerStun > 0.0f) {
        return false;
    }

    m_tirDejaEffectue = false;
    m_velocite.x = 0.0f;
    declencherVfxIncantation();
    afficherNomAttaqueFlottant("ORBE ARCANIQUE", sf::Color(180, 125, 255));
    changerEtat(EtatSorciere::Attack);
    return true;
}

bool Sorciere::invoquerZoneFoudre(float cibleX, float cibleY) {
    if (m_etat == EtatSorciere::Death || m_etat == EtatSorciere::GetHit || m_timerStun > 0.0f) {
        return false;
    }

    if (m_zoneFoudreActive) {
        return false;
    }

    float marge = AppConstants::RAYON_ZONE_FOUDRE_SORCIERE + 24.0f;
    m_centreZoneFoudre.x = std::clamp(cibleX, marge, static_cast<float>(AppConstants::LARGEUR_MONDE) - marge);
    m_centreZoneFoudre.y = AppConstants::POSITION_SOL_Y;

    for (const auto& plat : m_plateformesCourantes) {
        if (cibleY <= plat.top + 8.0f &&
            m_centreZoneFoudre.x >= plat.left &&
            m_centreZoneFoudre.x <= plat.left + plat.width) {
            if (plat.top < m_centreZoneFoudre.y) {
                m_centreZoneFoudre.y = plat.top;
            }
        }
    }

    m_regardeADroite = (m_centreZoneFoudre.x >= m_position.x);
    m_zoneFoudreActive = true;
    m_degatsZoneFoudreDeclenches = false;
    m_animVfxRain.reinitialiser();
    declencherVfxIncantation();
    mettreAJourVfx(0.0f);

    m_timerCooldownZoneFoudre = AppConstants::COOLDOWN_ZONE_FOUDRE_SORCIERE;
    afficherNomAttaqueFlottant("FAILLE ARCANIQUE", sf::Color(125, 215, 255));
    return true;
}

void Sorciere::subirDegat(int degats) {
    if (m_etat == EtatSorciere::Death) {
        return;
    }

    m_timerPauseTrainee = AppConstants::DELAI_PAUSE_TRAINEE_DEGAT;
    m_pointsDeVie = std::max(0, m_pointsDeVie - degats);
    ajouterTexteDegatFlottant(degats);

    if (m_pointsDeVie == 0) {
        m_timerStun = 0.0f;
        m_vfxCastActif = false;
        m_zoneFoudreActive = false;
        m_velocite.x = 0.0f;
        changerEtat(EtatSorciere::Death);
    }
    else if (m_etat != EtatSorciere::Attack) {
        m_velocite.x = 0.0f;
        changerEtat(EtatSorciere::GetHit);
    }
}

bool Sorciere::recevoirImpactRoulade(float dureeStun) {
    if (m_etat == EtatSorciere::Death || m_timerImmuniteStun > 0.0f || m_timerStun > 0.0f) {
        return false;
    }

    m_timerStun = dureeStun;
    m_timerImmuniteStun = AppConstants::DUREE_IMMUNITE_STUN_WORM;
    m_vfxCastActif = false;
    m_velocite.x = 0.0f;
    afficherNomAttaqueFlottant("ETOURDIE !", sf::Color(135, 235, 255));
    changerEtat(EtatSorciere::GetHit);
    return true;
}

void Sorciere::traiterEvenementControle(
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
                audio.jouerSon(IdSon::SautHero, 1.15f);
            }
        }
        else if (action == ActionManette::Attaque1) {
            attaquer();
        }
        else if (action == ActionManette::Attaque2) {
            invoquerZoneFoudre(cible.positionX, cible.positionY);
        }
        else if (action == ActionManette::SubirDegatTest && clavierAutorise) {
            subirDegat(10);
            audio.jouerSon(IdSon::ImpactEpeeChair);
        }
    }
    else if (clavierAutorise && evenement.type == sf::Event::KeyPressed) {
        if (evenement.key.code == sf::Keyboard::Space || evenement.key.code == sf::Keyboard::Up || evenement.key.code == sf::Keyboard::W) {
            if (sauter()) {
                audio.jouerSon(IdSon::SautHero, 1.15f);
            }
        }
        else if (evenement.key.code == sf::Keyboard::J || evenement.key.code == sf::Keyboard::Num1 || evenement.key.code == sf::Keyboard::Numpad1 || evenement.key.code == sf::Keyboard::Enter) {
            attaquer();
        }
        else if (evenement.key.code == sf::Keyboard::K || evenement.key.code == sf::Keyboard::Num2 || evenement.key.code == sf::Keyboard::Numpad2) {
            invoquerZoneFoudre(cible.positionX, cible.positionY);
        }
        else if (evenement.key.code == sf::Keyboard::H || evenement.key.code == sf::Keyboard::Num3 || evenement.key.code == sf::Keyboard::Numpad3) {
            subirDegat(10);
            audio.jouerSon(IdSon::ImpactEpeeChair);
        }
    }
    else if (clavierAutorise && evenement.type == sf::Event::MouseButtonPressed) {
        if (evenement.mouseButton.button == sf::Mouse::Left) {
            attaquer();
        }
        else if (evenement.mouseButton.button == sf::Mouse::Right) {
            invoquerZoneFoudre(cible.positionX, cible.positionY);
        }
    }
}

void Sorciere::mettreAJourIa(float dt, const ContexteCibleEnnemi& cible, const std::vector<sf::FloatRect>& plateformes) {
    if (cible.estMort) {
        m_velocite.x = 0.0f;
        return;
    }

    if (m_timerCooldownTirIa > 0.0f) {
        m_timerCooldownTirIa = std::max(0.0f, m_timerCooldownTirIa - dt);
    }
    if (m_timerCooldownZoneFoudre > 0.0f) {
        m_timerCooldownZoneFoudre = std::max(0.0f, m_timerCooldownZoneFoudre - dt);
    }
    if (m_timerCooldownSautIa > 0.0f) {
        m_timerCooldownSautIa = std::max(0.0f, m_timerCooldownSautIa - dt);
    }

    if (m_etat == EtatSorciere::Attack || m_etat == EtatSorciere::GetHit) {
        m_velocite.x = 0.0f;
        return;
    }

    float dx = cible.positionX - m_position.x;
    float distanceX = std::abs(dx);
    float largeurFenetre = static_cast<float>(AppConstants::LARGEUR_MONDE);

    if (m_timerCooldownZoneFoudre <= 0.0f && !m_zoneFoudreActive && distanceX >= 170.0f) {
        invoquerZoneFoudre(cible.positionX, cible.positionY);
    }

    if (distanceX < AppConstants::DISTANCE_FUITE_SORCIERE) {
        bool peutFuirDroite = (m_position.x < largeurFenetre - 165.0f);
        bool peutFuirGauche = (m_position.x > 165.0f);

        if (dx <= 0.0f && peutFuirDroite) {
            m_regardeADroite = true;
            m_velocite.x = AppConstants::VITESSE_COURSE_SORCIERE;
            return;
        }
        else if (dx > 0.0f && peutFuirGauche) {
            m_regardeADroite = false;
            m_velocite.x = -AppConstants::VITESSE_COURSE_SORCIERE;
            return;
        }
        else if (m_estAuSol && m_timerCooldownSautIa <= 0.0f) {
            m_regardeADroite = (m_position.x < largeurFenetre * 0.5f);
            m_velocite.x = (m_regardeADroite ? 1.0f : -1.0f) * AppConstants::VITESSE_COURSE_SORCIERE;
            m_timerCooldownSautIa = 2.40f;
            sauter();
            return;
        }
    }

    if (!cible.estSurPlateforme && !m_surPlateforme && m_estAuSol && m_timerCooldownSautIa <= 0.0f && distanceX < 340.0f) {
        for (const auto& plat : plateformes) {
            if (m_position.x >= plat.left - 35.0f && m_position.x <= plat.left + plat.width + 35.0f) {
                m_timerCooldownSautIa = 3.20f;
                sauter();
                break;
            }
        }
    }

    if (distanceX > AppConstants::DISTANCE_OPTIMALE_SORCIERE + 150.0f) {
        m_regardeADroite = (dx >= 0.0f);
        m_velocite.x = (m_regardeADroite ? 1.0f : -1.0f) * AppConstants::VITESSE_MARCHE_SORCIERE;
        return;
    }

    m_velocite.x = 0.0f;
    m_regardeADroite = (dx >= 0.0f);

    if (m_estAuSol && m_timerCooldownTirIa <= 0.0f) {
        m_timerCooldownTirIa = AppConstants::COOLDOWN_TIR_SORCIERE;
        attaquer();
    }
}

void Sorciere::mettreAJour(
    float dt,
    bool estControle,
    const ContexteCibleEnnemi& cible,
    bool iaActive,
    const std::vector<sf::FloatRect>& plateformes,
    const GestionnaireManette& manette,
    GestionnaireAudio& audio,
    SourceControle source)
{
    (void)audio;
    m_plateformesCourantes = plateformes;
    mettreAJourHudEnnemi(dt);
    m_cibleMemorisee = sf::Vector2f(cible.positionX, cible.centreHurtboxY);

    if (m_timerStun > 0.0f) {
        m_timerStun = std::max(0.0f, m_timerStun - dt);
    }
    if (m_timerImmuniteStun > 0.0f) {
        m_timerImmuniteStun = std::max(0.0f, m_timerImmuniteStun - dt);
    }

    mettreAJourVfx(dt);

    if (m_etat == EtatSorciere::Death) {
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
        m_animGetHit.mettreAJour(dt);
        mettreAJourSprite();
        return;
    }

    bool courtActif = false;

    if (estControle) {
        bool clavierAutorise = (source != SourceControle::ManetteUniquement);
        bool manetteAutorisee = (source != SourceControle::ClavierUniquement);

        bool veutGauche = (clavierAutorise && (sf::Keyboard::isKeyPressed(sf::Keyboard::Left) || sf::Keyboard::isKeyPressed(sf::Keyboard::A)))
            || (manetteAutorisee && manette.estGaucheMaintenu());
        bool veutDroite = (clavierAutorise && (sf::Keyboard::isKeyPressed(sf::Keyboard::Right) || sf::Keyboard::isKeyPressed(sf::Keyboard::D)))
            || (manetteAutorisee && manette.estDroiteMaintenu());
        bool veutCourir = (clavierAutorise && (sf::Keyboard::isKeyPressed(sf::Keyboard::LShift) || sf::Keyboard::isKeyPressed(sf::Keyboard::RShift)))
            || (manetteAutorisee && manette.estCourseMaintenue());
        bool veutDescendrePlateforme = (clavierAutorise && (sf::Keyboard::isKeyPressed(sf::Keyboard::Down) || sf::Keyboard::isKeyPressed(sf::Keyboard::S)))
            || (manetteAutorisee && manette.estBasMaintenu());

        if (veutDescendrePlateforme && m_surPlateforme) {
            m_surPlateforme = false;
            m_estAuSol = false;
            m_position.y += 4.0f;
        }

        if (m_etat != EtatSorciere::Attack && m_etat != EtatSorciere::GetHit) {
            float vitesse = veutCourir ? AppConstants::VITESSE_COURSE_SORCIERE : AppConstants::VITESSE_MARCHE_SORCIERE;
            if (veutGauche && !veutDroite) {
                m_regardeADroite = false;
                m_velocite.x = -vitesse;
                courtActif = veutCourir;
            }
            else if (veutDroite && !veutGauche) {
                m_regardeADroite = true;
                m_velocite.x = vitesse;
                courtActif = veutCourir;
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
        courtActif = (std::abs(m_velocite.x) > AppConstants::VITESSE_MARCHE_SORCIERE + 15.0f);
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

    if (m_etat == EtatSorciere::Attack) {
        m_animAttack.mettreAJour(dt);
        if (m_animAttack.estTerminee()) {
            changerEtat(EtatSorciere::Idle);
        }
    }
    else if (m_etat == EtatSorciere::GetHit) {
        m_animGetHit.mettreAJour(dt);
        if (m_animGetHit.estTerminee()) {
            changerEtat(EtatSorciere::Idle);
        }
    }
    else if (!m_estAuSol) {
        changerEtat(EtatSorciere::Jump);
        m_animJump.mettreAJour(dt);
    }
    else if (std::abs(m_velocite.x) > 5.0f) {
        if (courtActif) {
            changerEtat(EtatSorciere::Run);
            m_animRun.mettreAJour(dt);
        }
        else {
            changerEtat(EtatSorciere::Walk);
            m_animWalk.mettreAJour(dt);
        }
    }
    else {
        changerEtat(EtatSorciere::Idle);
        m_animIdle.mettreAJour(dt);
        if (m_animIdle.getIndexActuel() >= 9) {
            m_animIdle.reinitialiser();
        }
    }

    mettreAJourSprite();
    mettreAJourVfx(0.0f);
}

bool Sorciere::verifierEtRecupererProjectile(EmissionProjectileEnnemi& outEmission) {
    if (m_etat != EtatSorciere::Attack || m_tirDejaEffectue) {
        return false;
    }

    if (m_animAttack.getIndexActuel() != AppConstants::PLAN_TIR_SORCIERE) {
        return false;
    }

    m_tirDejaEffectue = true;

    float signe = m_regardeADroite ? 1.0f : -1.0f;
    outEmission.positionDepart = sf::Vector2f(
        m_position.x + signe * AppConstants::DECALAGE_TIR_SORCIERE_X,
        m_position.y + AppConstants::DECALAGE_TIR_SORCIERE_Y
    );
    outEmission.estOrbeSorciere = true;
    outEmission.sonTir = IdSon::OrbeArcaniqueSorciere;

    sf::Vector2f vecteurCible = m_cibleMemorisee - outEmission.positionDepart;
    if ((m_regardeADroite && vecteurCible.x < 40.0f) || (!m_regardeADroite && vecteurCible.x > -40.0f)) {
        outEmission.directionNormalisee = sf::Vector2f(signe, 0.0f);
        return true;
    }

    float longueur = std::sqrt(vecteurCible.x * vecteurCible.x + vecteurCible.y * vecteurCible.y);
    if (longueur > 0.001f) {
        outEmission.directionNormalisee = sf::Vector2f(vecteurCible.x / longueur, vecteurCible.y / longueur);
    }
    else {
        outEmission.directionNormalisee = sf::Vector2f(signe, 0.0f);
    }

    return true;
}

bool Sorciere::verifierEtRecupererZone(EmissionZoneEnnemi& outZone) {
    if (!m_zoneFoudreActive || m_degatsZoneFoudreDeclenches) {
        return false;
    }

    if (m_animVfxRain.getIndexActuel() < AppConstants::PLAN_IMPACT_VFX_ARCANE_RAIN) {
        return false;
    }

    m_degatsZoneFoudreDeclenches = true;
    outZone.centre = m_centreZoneFoudre;
    outZone.rayon = AppConstants::RAYON_ZONE_FOUDRE_SORCIERE;
    outZone.degats = AppConstants::DEGATS_ZONE_FOUDRE_SORCIERE;
    outZone.dureeStun = 0.0f;
    outZone.estOndePsychiqueWorm = false;
    outZone.sonExplosion = IdSon::ZoneFoudreSorciere;
    return true;
}

void Sorciere::mettreAJourSprite() {
    const Animation* animCourante = &m_animIdle;
    const std::vector<float>* pivotsCourants = &m_pivotsIdleX;
    const std::vector<float>* basCourants = &m_basIdleY;

    switch (m_etat) {
    case EtatSorciere::Idle:
        animCourante = &m_animIdle;
        pivotsCourants = &m_pivotsIdleX;
        basCourants = &m_basIdleY;
        break;
    case EtatSorciere::Walk:
        animCourante = &m_animWalk;
        pivotsCourants = &m_pivotsWalkX;
        basCourants = &m_basWalkY;
        break;
    case EtatSorciere::Run:
        animCourante = &m_animRun;
        pivotsCourants = &m_pivotsRunX;
        basCourants = &m_basRunY;
        break;
    case EtatSorciere::Jump:
        animCourante = &m_animJump;
        pivotsCourants = &m_pivotsJumpX;
        basCourants = &m_basJumpY;
        break;
    case EtatSorciere::Attack:
        animCourante = &m_animAttack;
        pivotsCourants = &m_pivotsAttackX;
        basCourants = &m_basAttackY;
        break;
    case EtatSorciere::GetHit:
        animCourante = &m_animGetHit;
        pivotsCourants = &m_pivotsGetHitX;
        basCourants = &m_basGetHitY;
        break;
    case EtatSorciere::Death:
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

    float echelleX = m_regardeADroite ? AppConstants::ECHELLE_SORCIERE : -AppConstants::ECHELLE_SORCIERE;
    m_sprite.setScale(echelleX, AppConstants::ECHELLE_SORCIERE);
    m_sprite.setPosition(m_position.x, m_position.y);

    if (m_timerStun > 0.0f && m_etat != EtatSorciere::Death) {
        float pulsation = 0.5f + 0.5f * std::sin(m_timerStun * 16.0f);
        sf::Uint8 canalBleu = static_cast<sf::Uint8>(215 + 40 * pulsation);
        m_sprite.setColor(sf::Color(145, 225, canalBleu));
    }
    else {
        m_sprite.setColor(sf::Color::White);
    }
}

void Sorciere::dessiner(sf::RenderWindow& fenetre, bool afficherHitboxes) const {
    fenetre.draw(m_sprite);

    if (m_vfxCastActif) {
        fenetre.draw(m_spriteVfxCast);
    }

    if (m_zoneFoudreActive) {
        fenetre.draw(m_spriteVfxRain);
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

bool Sorciere::estMort() const {
    return m_etat == EtatSorciere::Death;
}

bool Sorciere::aUneZoneFoudreEnPreparation() const {
    return m_zoneFoudreActive && !m_degatsZoneFoudreDeclenches;
}

std::vector<sf::FloatRect> Sorciere::getHurtboxes() const {
    return { getHurtbox() };
}

sf::FloatRect Sorciere::getHurtbox() const {
    return sf::FloatRect(
        m_position.x - AppConstants::HURTBOX_SORCIERE_LARGEUR / 2.0f,
        m_position.y - AppConstants::HURTBOX_SORCIERE_HAUTEUR,
        AppConstants::HURTBOX_SORCIERE_LARGEUR,
        AppConstants::HURTBOX_SORCIERE_HAUTEUR
    );
}

void Sorciere::attaquer(int numeroAttaque) {
    if (numeroAttaque == 1) {
        attaquer();
    }
    else if (numeroAttaque == 2) {
        invoquerZoneFoudre(m_cibleCombatX, m_cibleCombatY);
    }
}