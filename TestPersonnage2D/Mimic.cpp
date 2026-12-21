#include "Mimic.h"
#include "AppConstants.h"
#include "GestionnaireSprites.h"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <string>

#ifdef _WIN32
#include <windows.h>
#endif

namespace {
    constexpr float DUREE_ETAT_COFFRE_FERME_MAX = 0.45f;

    void journaliserDebugMimic(const std::string& message) {
        std::cerr << message << std::endl;
#ifdef _WIN32
        std::string ligne = message + "\n";
        OutputDebugStringA(ligne.c_str());
#endif
    }
}

Mimic::Mimic()
    : Minion(
        AppConstants::PV_MAX_MIMIC,
        AppConstants::OFFSET_BARRE_VIE_MIMIC_Y,
        AppConstants::BARRE_VIE_MIMIC_LARGEUR,
        AppConstants::BARRE_VIE_MIMIC_HAUTEUR,
        sf::Color(235, 175, 75),
        sf::Color(225, 195, 120, 220)
    )
    , m_etat(EtatMimic::Termine)
    , m_cooldownAttaque(0.0f)
    , m_timerCadavre(0.0f)
    , m_attaqueDejaTouchee(false)
    , m_utiliseAttaque2(false)
{
    m_position = sf::Vector2f(AppConstants::POSITION_DEPART_MIMIC_X, AppConstants::POSITION_SOL_Y);
}

void Mimic::calculerBasPixelsVisibles(const std::string& cheminFichier, int nbPlans, std::vector<float>& outBasY) {
    outBasY.clear();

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

        unsigned int maxY = 0;
        bool pixelTrouve = false;

        for (unsigned int y = 0; y < hauteurTotale; ++y) {
            for (unsigned int x = debutX; x < finX; ++x) {
                if (img.getPixel(x, y).a > 15) {
                    if (y > maxY) {
                        maxY = y;
                    }
                    pixelTrouve = true;
                }
            }
        }

        if (pixelTrouve) {
            outBasY.push_back(static_cast<float>(maxY + 1));
        }
        else {
            outBasY.push_back(static_cast<float>(hauteurTotale));
        }
    }
}

bool Mimic::initialiser(const sf::Font* police) {
    initialiserBase(police);

    auto chargerAvecLog = [](Animation& anim, const std::string& chemin, int nbPlans, float dureePlan, bool boucle) {
        if (!anim.chargerPlanche(chemin, nbPlans, dureePlan, boucle)) {
            journaliserDebugMimic("[Mimic::initialiser] ECHEC du chargement de la planche : " + chemin);
            return false;
        }
        return true;
        };

    const DefinitionSpriteIdleMinion defIdle = GestionnaireSprites::getDefinitionIdleMinion(TypeMinionAssignation::Mimic);
    if (!GestionnaireSprites::chargerAnimationIdleMinion(m_animIdleTransformed, TypeMinionAssignation::Mimic)) {
        journaliserDebugMimic("[Mimic::initialiser] ECHEC du chargement de l'animation IdleTransformed via GestionnaireSprites : " + defIdle.chemin);
        return false;
    }

    if (!chargerAvecLog(m_animIdleClosed, AppConstants::CHEMIN_MIMIC_IDLE_CLOSED, AppConstants::NB_PLANS_MIMIC_IDLE_CLOSED, AppConstants::DUREE_PLAN_MIMIC_IDLE_CLOSED, true) ||
        !chargerAvecLog(m_animOpening, AppConstants::CHEMIN_MIMIC_OPENING, AppConstants::NB_PLANS_MIMIC_OPENING, AppConstants::DUREE_PLAN_MIMIC_OPENING, false) ||
        !chargerAvecLog(m_animIdleOpen, AppConstants::CHEMIN_MIMIC_IDLE_OPEN, AppConstants::NB_PLANS_MIMIC_IDLE_OPEN, AppConstants::DUREE_PLAN_MIMIC_IDLE_OPEN, true) ||
        !chargerAvecLog(m_animTransform, AppConstants::CHEMIN_MIMIC_TRANSFORM, AppConstants::NB_PLANS_MIMIC_TRANSFORM, AppConstants::DUREE_PLAN_MIMIC_TRANSFORM, false) ||
        !chargerAvecLog(m_animWalk, AppConstants::CHEMIN_MIMIC_WALK, AppConstants::NB_PLANS_MIMIC_WALK, AppConstants::DUREE_PLAN_MIMIC_WALK, true) ||
        !chargerAvecLog(m_animAttack1, AppConstants::CHEMIN_MIMIC_ATTACK1, AppConstants::NB_PLANS_MIMIC_ATTACK1, AppConstants::DUREE_PLAN_MIMIC_ATTACK1, false) ||
        !chargerAvecLog(m_animAttack2, AppConstants::CHEMIN_MIMIC_ATTACK2, AppConstants::NB_PLANS_MIMIC_ATTACK2, AppConstants::DUREE_PLAN_MIMIC_ATTACK2, false) ||
        !chargerAvecLog(m_animHurt, AppConstants::CHEMIN_MIMIC_HURT, AppConstants::NB_PLANS_MIMIC_HURT, AppConstants::DUREE_PLAN_MIMIC_HURT, false) ||
        !chargerAvecLog(m_animDeath, AppConstants::CHEMIN_MIMIC_DEATH, AppConstants::NB_PLANS_MIMIC_DEATH, AppConstants::DUREE_PLAN_MIMIC_DEATH, false)) {
        return false;
    }

    calculerBasPixelsVisibles(AppConstants::CHEMIN_MIMIC_IDLE_CLOSED, AppConstants::NB_PLANS_MIMIC_IDLE_CLOSED, m_basIdleClosedY);
    calculerBasPixelsVisibles(AppConstants::CHEMIN_MIMIC_OPENING, AppConstants::NB_PLANS_MIMIC_OPENING, m_basOpeningY);
    calculerBasPixelsVisibles(AppConstants::CHEMIN_MIMIC_IDLE_OPEN, AppConstants::NB_PLANS_MIMIC_IDLE_OPEN, m_basIdleOpenY);
    calculerBasPixelsVisibles(AppConstants::CHEMIN_MIMIC_TRANSFORM, AppConstants::NB_PLANS_MIMIC_TRANSFORM, m_basTransformY);
    calculerBasPixelsVisibles(defIdle.chemin, defIdle.nbPlans, m_basIdleTransformedY);
    calculerBasPixelsVisibles(AppConstants::CHEMIN_MIMIC_WALK, AppConstants::NB_PLANS_MIMIC_WALK, m_basWalkY);
    calculerBasPixelsVisibles(AppConstants::CHEMIN_MIMIC_ATTACK1, AppConstants::NB_PLANS_MIMIC_ATTACK1, m_basAttack1Y);
    calculerBasPixelsVisibles(AppConstants::CHEMIN_MIMIC_ATTACK2, AppConstants::NB_PLANS_MIMIC_ATTACK2, m_basAttack2Y);
    calculerBasPixelsVisibles(AppConstants::CHEMIN_MIMIC_HURT, AppConstants::NB_PLANS_MIMIC_HURT, m_basHurtY);
    calculerBasPixelsVisibles(AppConstants::CHEMIN_MIMIC_DEATH, AppConstants::NB_PLANS_MIMIC_DEATH, m_basDeathY);

    mettreAJourSprite();
    return true;
}

void Mimic::faireApparaitreA(sf::Vector2f positionSol, bool regardeADroite) {
    float demiLargeur = AppConstants::HURTBOX_MIMIC_LARGEUR / 2.0f;
    float minX = demiLargeur + 20.0f;
    float maxX = static_cast<float>(AppConstants::LARGEUR_MONDE) - demiLargeur - 20.0f;

    m_position = sf::Vector2f(std::clamp(positionSol.x, minX, maxX), std::min(positionSol.y, AppConstants::POSITION_SOL_Y));
    m_vitesse = sf::Vector2f(0.0f, 0.0f);
    m_surPlateforme = (m_position.y < AppConstants::POSITION_SOL_Y - 2.0f);
    m_etat = EtatMimic::CoffreFerme;
    m_regardeADroite = regardeADroite;
    reinitialiserStatsVie();
    m_cooldownAttaque = 0.30f;
    m_timerCadavre = 0.0f;
    m_attaqueDejaTouchee = false;
    m_utiliseAttaque2 = false;

    m_animIdleClosed.reinitialiser();
    m_animOpening.reinitialiser();
    m_animIdleOpen.reinitialiser();
    m_animTransform.reinitialiser();
    m_animIdleTransformed.reinitialiser();
    m_animWalk.reinitialiser();
    m_animAttack1.reinitialiser();
    m_animAttack2.reinitialiser();
    m_animHurt.reinitialiser();
    m_animDeath.reinitialiser();
    mettreAJourSprite();
}



void Mimic::eveillerSiNecessaire() {
    if (m_etat == EtatMimic::CoffreFerme) {
        m_etat = EtatMimic::Ouverture;
        m_animOpening.reinitialiser();
    }
}


void Mimic::mettreAJour(float dt, sf::Vector2f positionHero, bool heroEstMort,
    const std::vector<sf::FloatRect>& plateformes,
    GestionnaireParticules& /*particules*/, GestionnaireAudio* audio) {
    if (m_etat == EtatMimic::Termine) {
        return;
    }

    mettreAJourBarreVie(dt);

    if (m_cooldownAttaque > 0.0f) {
        m_cooldownAttaque -= dt;
    }

    if (m_etat == EtatMimic::Mort) {
        m_vitesse.x = 0.0f;
        appliquerGraviteEtPlateformes(dt, plateformes);
        m_animDeath.mettreAJour(dt);
        if (m_animDeath.estTerminee()) {
            m_timerCadavre += dt;
            if (m_timerCadavre >= AppConstants::DUREE_CADAVRE_MIMIC) {
                m_etat = EtatMimic::Termine;
            }
        }
        mettreAJourSprite();
        return;
    }

    if (m_etat == EtatMimic::Degat) {
        m_vitesse.x = 0.0f;
        appliquerGraviteEtPlateformes(dt, plateformes);
        m_animHurt.mettreAJour(dt);
        if (m_animHurt.estTerminee()) {
            m_etat = EtatMimic::Marche;
            m_animWalk.reinitialiser();
        }
        mettreAJourSprite();
        return;
    }

    if (m_etat == EtatMimic::Ouverture) {
        appliquerGraviteEtPlateformes(dt, plateformes);
        m_animOpening.mettreAJour(dt);
        if (m_animOpening.estTerminee()) {
            m_etat = EtatMimic::Transformation;
            m_animTransform.reinitialiser();
        }
        mettreAJourSprite();
        return;
    }

    if (m_etat == EtatMimic::Transformation) {
        appliquerGraviteEtPlateformes(dt, plateformes);
        m_animTransform.mettreAJour(dt);
        if (m_animTransform.estTerminee()) {
            // Bondit immédiatement à l'attaque après transformation si le héros est proche
            float dxPost = positionHero.x - m_position.x;
            float diffYPost = std::abs(m_position.y - positionHero.y);
            m_regardeADroite = (dxPost >= 0.0f);
            if (!heroEstMort && std::abs(dxPost) <= AppConstants::DISTANCE_EVEIL_MIMIC * 1.1f && diffYPost < 80.0f) {
                m_etat = EtatMimic::Attaque;
                m_attaqueDejaTouchee = false;
                m_animAttack1.reinitialiser();
                if (audio) {
                    audio->jouerSon(IdSon::PiqueChauveSouris, 0.90f);
                }
            }
            else {
                m_etat = EtatMimic::Marche;
                m_animWalk.reinitialiser();
            }
        }
        mettreAJourSprite();
        return;
    }

    if (m_etat == EtatMimic::Attaque) {
        Animation& animAtk = m_utiliseAttaque2 ? m_animAttack2 : m_animAttack1;
        std::size_t plan = animAtk.getIndexActuel();
        if (plan >= 4 && plan <= 9) {
            float dir = m_regardeADroite ? 1.0f : -1.0f;
            m_position.x += dir * (AppConstants::VITESSE_MIMIC * 0.85f) * dt;
        }

        appliquerGraviteEtPlateformes(dt, plateformes);
        animAtk.mettreAJour(dt);
        if (animAtk.estTerminee()) {
            m_etat = EtatMimic::Marche;
            m_cooldownAttaque = AppConstants::COOLDOWN_ATTAQUE_MIMIC;
            m_utiliseAttaque2 = !m_utiliseAttaque2;
            m_animWalk.reinitialiser();
        }
        mettreAJourSprite();
        return;
    }

    float dx = positionHero.x - m_position.x;
    float distanceX = std::abs(dx);
    float diffY = std::abs(m_position.y - positionHero.y);

    // Embuscade : reste immobile en coffre fermé tant que le héros est hors de portée (ou jusqu'à recevoir un coup)
    if (m_etat == EtatMimic::CoffreFerme) {
        m_vitesse.x = 0.0f;
        appliquerGraviteEtPlateformes(dt, plateformes);
        m_animIdleClosed.mettreAJour(dt);
        if (!heroEstMort && distanceX <= AppConstants::DISTANCE_EVEIL_MIMIC && diffY < 85.0f) {
            m_regardeADroite = (dx >= 0.0f);
            eveillerSiNecessaire();
            if (audio) {
                audio->jouerSon(IdSon::ParadeBouclier, 1.15f);
            }
        }
        mettreAJourSprite();
        return;
    }

    if (heroEstMort) {
        m_etat = EtatMimic::ReposTransforme;
        m_vitesse.x = 0.0f;
        appliquerGraviteEtPlateformes(dt, plateformes);
        m_animIdleTransformed.mettreAJour(dt);
        mettreAJourSprite();
        return;
    }

    m_regardeADroite = (dx >= 0.0f);

    if (distanceX <= AppConstants::DISTANCE_ATTAQUE_MIMIC &&
        diffY < 75.0f &&
        m_cooldownAttaque <= 0.0f) {
        m_etat = EtatMimic::Attaque;
        m_vitesse.x = 0.0f;
        m_attaqueDejaTouchee = false;
        if (m_utiliseAttaque2) {
            m_animAttack2.reinitialiser();
        }
        else {
            m_animAttack1.reinitialiser();
        }
        if (audio) {
            audio->jouerSon(IdSon::PiqueChauveSouris, 0.90f);
        }
    }
    else if (distanceX > AppConstants::DISTANCE_ATTAQUE_MIMIC * 0.75f) {
        m_etat = EtatMimic::Marche;
        float dir = m_regardeADroite ? 1.0f : -1.0f;
        m_vitesse.x = dir * AppConstants::VITESSE_MIMIC;
        m_position.x += m_vitesse.x * dt;
        m_animWalk.mettreAJour(dt);
    }
    else {
        m_etat = EtatMimic::ReposTransforme;
        m_vitesse.x = 0.0f;
        m_animIdleTransformed.mettreAJour(dt);
    }

    appliquerGraviteEtPlateformes(dt, plateformes);

    float demiLargeur = AppConstants::HURTBOX_MIMIC_LARGEUR / 2.0f;
    m_position.x = std::clamp(m_position.x, demiLargeur + 10.0f, static_cast<float>(AppConstants::LARGEUR_MONDE) - demiLargeur - 10.0f);

    mettreAJourSprite();
}


void Mimic::appliquerEtatReseau(sf::Vector2f position, bool regardeADroite, int indexEtat, bool attaque2, int pointsDeVie, int pointsDeVieMax, float dt) {
    m_position = position;
    m_regardeADroite = regardeADroite;
    m_utiliseAttaque2 = attaque2;
    m_pointsDeVieMax = std::max(1, pointsDeVieMax);
    if (pointsDeVie < m_pointsDeVie) {
        m_timerPauseTrainee = AppConstants::DELAI_PAUSE_TRAINEE_DEGAT;
    }
    m_pointsDeVie = std::max(0, pointsDeVie);
    mettreAJourBarreVie(dt);

    EtatMimic nouvelEtat = static_cast<EtatMimic>(indexEtat);
    if (m_etat != nouvelEtat) {
        m_etat = nouvelEtat;
        switch (m_etat) {
        case EtatMimic::CoffreFerme:     m_animIdleClosed.reinitialiser();      break;
        case EtatMimic::Ouverture:       m_animOpening.reinitialiser();         break;
        case EtatMimic::CoffreOuvert:    m_animIdleOpen.reinitialiser();        break;
        case EtatMimic::Transformation:  m_animTransform.reinitialiser();       break;
        case EtatMimic::ReposTransforme: m_animIdleTransformed.reinitialiser(); break;
        case EtatMimic::Marche:          m_animWalk.reinitialiser();            break;
        case EtatMimic::Attaque:
            if (m_utiliseAttaque2) m_animAttack2.reinitialiser();
            else m_animAttack1.reinitialiser();
            break;
        case EtatMimic::Degat:           m_animHurt.reinitialiser();            break;
        case EtatMimic::Mort:            m_animDeath.reinitialiser();           break;
        default: break;
        }
    }

    switch (m_etat) {
    case EtatMimic::CoffreFerme:     m_animIdleClosed.mettreAJour(dt);      break;
    case EtatMimic::Ouverture:       m_animOpening.mettreAJour(dt);         break;
    case EtatMimic::CoffreOuvert:    m_animIdleOpen.mettreAJour(dt);        break;
    case EtatMimic::Transformation:  m_animTransform.mettreAJour(dt);       break;
    case EtatMimic::ReposTransforme: m_animIdleTransformed.mettreAJour(dt); break;
    case EtatMimic::Marche:          m_animWalk.mettreAJour(dt);            break;
    case EtatMimic::Attaque:
        if (m_utiliseAttaque2) m_animAttack2.mettreAJour(dt);
        else m_animAttack1.mettreAJour(dt);
        break;
    case EtatMimic::Degat:           m_animHurt.mettreAJour(dt);            break;
    case EtatMimic::Mort:            m_animDeath.mettreAJour(dt);           break;
    default: break;
    }

    mettreAJourSprite();
}



void Mimic::mettreAJourSprite() {
    if (m_etat == EtatMimic::Termine) {
        return;
    }

    const Animation* animCourante = &m_animIdleClosed;
    const std::vector<float>* basCourants = &m_basIdleClosedY;
    switch (m_etat) {
    case EtatMimic::CoffreFerme:
        animCourante = &m_animIdleClosed;
        basCourants = &m_basIdleClosedY;
        break;
    case EtatMimic::Ouverture:
        animCourante = &m_animOpening;
        basCourants = &m_basOpeningY;
        break;
    case EtatMimic::CoffreOuvert:
        animCourante = &m_animIdleOpen;
        basCourants = &m_basIdleOpenY;
        break;
    case EtatMimic::Transformation:
        animCourante = &m_animTransform;
        basCourants = &m_basTransformY;
        break;
    case EtatMimic::ReposTransforme:
        animCourante = &m_animIdleTransformed;
        basCourants = &m_basIdleTransformedY;
        break;
    case EtatMimic::Marche:
        animCourante = &m_animWalk;
        basCourants = &m_basWalkY;
        break;
    case EtatMimic::Attaque:
        animCourante = m_utiliseAttaque2 ? &m_animAttack2 : &m_animAttack1;
        basCourants = m_utiliseAttaque2 ? &m_basAttack2Y : &m_basAttack1Y;
        break;
    case EtatMimic::Degat:
        animCourante = &m_animHurt;
        basCourants = &m_basHurtY;
        break;
    case EtatMimic::Mort:
        animCourante = &m_animDeath;
        basCourants = &m_basDeathY;
        break;
    case EtatMimic::Termine:
        return;
    }

    m_sprite.setTexture(animCourante->getTextureActuelle(), true);
    m_sprite.setTextureRect(animCourante->getRectActuel());

    sf::FloatRect limites = m_sprite.getLocalBounds();
    std::size_t idx = animCourante->getIndexActuel();
    float origineY = (idx < basCourants->size()) ? (*basCourants)[idx] : limites.height;
    m_sprite.setOrigin(limites.width / 2.0f, origineY);

    float echelleX = m_regardeADroite ? AppConstants::ECHELLE_MIMIC : -AppConstants::ECHELLE_MIMIC;
    m_sprite.setScale(echelleX, AppConstants::ECHELLE_MIMIC);
    m_sprite.setPosition(m_position.x, m_position.y + AppConstants::OFFSET_SOL_MIMIC_Y);
}

void Mimic::dessiner(sf::RenderTarget& cible) const {
    if (m_etat == EtatMimic::Termine) {
        return;
    }
    cible.draw(m_sprite);
    dessinerBarreVie(cible, true);
}

void Mimic::subirDegats(int degats, GestionnaireAudio* audio) {
    if (!estVivant()) {
        return;
    }

    eveillerSiNecessaire();
    m_pointsDeVie = std::max(0, m_pointsDeVie - degats);
    m_timerPauseTrainee = AppConstants::DELAI_PAUSE_TRAINEE_DEGAT;

    if (m_pointsDeVie == 0) {
        m_etat = EtatMimic::Mort;
        m_timerCadavre = 0.0f;
        m_animDeath.reinitialiser();
        if (audio) {
            audio->jouerSon(IdSon::FinDuel, 1.15f);
        }
    }
    else {
        m_etat = EtatMimic::Degat;
        m_animHurt.reinitialiser();
        if (audio) {
            audio->jouerSon(IdSon::ImpactEpeeChair, 1.10f);
        }
    }
}

void Mimic::tuerInstantane(GestionnaireAudio* audio) {
    if (!estVivant()) {
        return;
    }
    m_pointsDeVie = 0;
    m_etat = EtatMimic::Mort;
    m_timerCadavre = 0.0f;
    m_animDeath.reinitialiser();
    if (audio) {
        audio->jouerSon(IdSon::FinDuel, 1.15f);
    }
}

sf::FloatRect Mimic::getHurtbox() const {
    if (!estVivant()) {
        return sf::FloatRect(0.0f, 0.0f, 0.0f, 0.0f);
    }

    float l = AppConstants::HURTBOX_MIMIC_LARGEUR;
    float h = AppConstants::HURTBOX_MIMIC_HAUTEUR;
    return sf::FloatRect(
        m_position.x - l / 2.0f,
        m_position.y - h,
        l,
        h
    );
}

sf::FloatRect Mimic::getHitboxAttaque() const {
    if (!aUneAttaqueActive()) {
        return sf::FloatRect(0.0f, 0.0f, 0.0f, 0.0f);
    }

    float l = AppConstants::HITBOX_ATTAQUE_MIMIC_LARGEUR;
    float h = AppConstants::HITBOX_ATTAQUE_MIMIC_HAUTEUR;
    float decalageX = m_regardeADroite ? (l * 0.5f + 12.0f) : -(l * 0.5f + 12.0f);
    float centreX = m_position.x + decalageX;

    return sf::FloatRect(
        centreX - l / 2.0f,
        m_position.y - h,
        l,
        h
    );
}

bool Mimic::aUneAttaqueActive() const {
    if (m_etat != EtatMimic::Attaque || m_attaqueDejaTouchee) {
        return false;
    }
    const Animation& animAtk = m_utiliseAttaque2 ? m_animAttack2 : m_animAttack1;
    std::size_t plan = animAtk.getIndexActuel();
    return plan >= 5 && plan <= 9;
}

void Mimic::marquerAttaqueCommeTouchee() {
    m_attaqueDejaTouchee = true;
}