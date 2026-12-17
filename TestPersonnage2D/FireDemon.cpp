#include "FireDemon.h"
#include "AppConstants.h"
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <sstream>

namespace {
    std::string formaterNumeroPlan3(int indexUnBase) {
        std::ostringstream oss;
        oss << std::setw(3) << std::setfill('0') << indexUnBase;
        return oss.str();
    }
}

FireDemon::FireDemon()
    : Minion(
        AppConstants::PV_MAX_FIRE_DEMON,
        AppConstants::OFFSET_BARRE_VIE_FIRE_DEMON_Y,
        AppConstants::BARRE_VIE_FIRE_DEMON_LARGEUR,
        AppConstants::BARRE_VIE_FIRE_DEMON_HAUTEUR,
        sf::Color(255, 115, 55),
        sf::Color(255, 195, 120, 225)
    )
    , m_etat(EtatFireDemon::Termine)
    , m_cooldownAttaque(0.0f)
    , m_timerRepli(0.0f)
    , m_timerCadavre(0.0f)
    , m_attaqueDejaTouchee(false)
{
    m_position = sf::Vector2f(AppConstants::POSITION_DEPART_FIRE_DEMON_X, AppConstants::POSITION_SOL_Y);
}

void FireDemon::calculerBasPixelsSequence(
    const std::string& dossierBase,
    int nbPlans,
    std::vector<float>& outBasY)
{
    outBasY.clear();
    float dernierBasValide = 0.0f;

    for (int i = 1; i <= nbPlans; ++i) {
        std::string chemin = dossierBase + formaterNumeroPlan3(i) + ".png";
        sf::Image img;
        if (!img.loadFromFile(chemin)) {
            outBasY.push_back(dernierBasValide);
            continue;
        }

        unsigned int largeur = img.getSize().x;
        unsigned int hauteur = img.getSize().y;
        unsigned int maxY = 0;
        bool pixelTrouve = false;

        for (unsigned int y = 0; y < hauteur; ++y) {
            for (unsigned int x = 0; x < largeur; ++x) {
                if (img.getPixel(x, y).a > 15) {
                    if (y > maxY) {
                        maxY = y;
                    }
                    pixelTrouve = true;
                }
            }
        }

        if (pixelTrouve) {
            dernierBasValide = static_cast<float>(maxY + 1);
            outBasY.push_back(dernierBasValide);
        }
        else {
            outBasY.push_back(dernierBasValide > 0.0f ? dernierBasValide : static_cast<float>(hauteur));
        }
    }
}

bool FireDemon::initialiser(const sf::Font* police) {
    initialiserBase(police);

    if (!m_animIdle.chargerSequenceNumerotee(
        AppConstants::CHEMIN_FIRE_DEMON_IDLE,
        AppConstants::NB_PLANS_FIRE_DEMON_IDLE,
        1,
        3,
        AppConstants::DUREE_PLAN_FIRE_DEMON_IDLE,
        true)) {
        return false;
    }
    if (!m_animWalk.chargerSequenceNumerotee(
        AppConstants::CHEMIN_FIRE_DEMON_WALK,
        AppConstants::NB_PLANS_FIRE_DEMON_WALK,
        1,
        3,
        AppConstants::DUREE_PLAN_FIRE_DEMON_WALK,
        true)) {
        return false;
    }
    if (!m_animAttack.chargerSequenceNumerotee(
        AppConstants::CHEMIN_FIRE_DEMON_ATTACK,
        AppConstants::NB_PLANS_FIRE_DEMON_ATTACK,
        1,
        3,
        AppConstants::DUREE_PLAN_FIRE_DEMON_ATTACK,
        false)) {
        return false;
    }
    if (!m_animHurt.chargerSequenceNumerotee(
        AppConstants::CHEMIN_FIRE_DEMON_HURT,
        AppConstants::NB_PLANS_FIRE_DEMON_HURT,
        1,
        3,
        AppConstants::DUREE_PLAN_FIRE_DEMON_HURT,
        false)) {
        return false;
    }
    if (!m_animDeath.chargerSequenceNumerotee(
        AppConstants::CHEMIN_FIRE_DEMON_DEATH,
        AppConstants::NB_PLANS_FIRE_DEMON_DEATH,
        1,
        3,
        AppConstants::DUREE_PLAN_FIRE_DEMON_DEATH,
        false)) {
        return false;
    }

    calculerBasPixelsSequence(AppConstants::CHEMIN_FIRE_DEMON_IDLE, AppConstants::NB_PLANS_FIRE_DEMON_IDLE, m_basIdleY);
    calculerBasPixelsSequence(AppConstants::CHEMIN_FIRE_DEMON_WALK, AppConstants::NB_PLANS_FIRE_DEMON_WALK, m_basWalkY);
    calculerBasPixelsSequence(AppConstants::CHEMIN_FIRE_DEMON_ATTACK, AppConstants::NB_PLANS_FIRE_DEMON_ATTACK, m_basAttackY);
    calculerBasPixelsSequence(AppConstants::CHEMIN_FIRE_DEMON_HURT, AppConstants::NB_PLANS_FIRE_DEMON_HURT, m_basHurtY);
    calculerBasPixelsSequence(AppConstants::CHEMIN_FIRE_DEMON_DEATH, AppConstants::NB_PLANS_FIRE_DEMON_DEATH, m_basDeathY);

    mettreAJourSprite();
    return true;
}


void FireDemon::faireApparaitreA(sf::Vector2f positionSol, bool regardeADroite) {
    float demiLargeur = AppConstants::HURTBOX_FIRE_DEMON_LARGEUR / 2.0f;
    float minX = demiLargeur + 20.0f;
    float maxX = static_cast<float>(AppConstants::LARGEUR_FENETRE) - demiLargeur - 20.0f;

    m_position = sf::Vector2f(std::clamp(positionSol.x, minX, maxX), std::min(positionSol.y, AppConstants::POSITION_SOL_Y));
    m_vitesse = sf::Vector2f(0.0f, 0.0f);
    m_surPlateforme = (m_position.y < AppConstants::POSITION_SOL_Y - 2.0f);
    m_etat = EtatFireDemon::Marche;
    m_regardeADroite = regardeADroite;
    reinitialiserStatsVie();
    m_cooldownAttaque = 0.25f;
    m_timerRepli = 0.0f;
    m_timerCadavre = 0.0f;
    m_attaqueDejaTouchee = false;

    m_animIdle.reinitialiser();
    m_animWalk.reinitialiser();
    m_animAttack.reinitialiser();
    m_animHurt.reinitialiser();
    m_animDeath.reinitialiser();
    mettreAJourSprite();
}

void FireDemon::mettreAJour(
    float dt,
    sf::Vector2f positionHero,
    bool heroEstMort,
    const std::vector<sf::FloatRect>& plateformes,
    GestionnaireParticules& /*particules*/,
    GestionnaireAudio* audio)
{
    if (m_etat == EtatFireDemon::Termine) {
        return;
    }

    mettreAJourBarreVie(dt);

    if (m_cooldownAttaque > 0.0f) {
        m_cooldownAttaque -= dt;
    }
    if (m_timerRepli > 0.0f) {
        m_timerRepli -= dt;
    }

    if (m_etat == EtatFireDemon::Mort) {
        m_vitesse.x = 0.0f;
        appliquerGraviteEtPlateformes(dt, plateformes);
        m_animDeath.mettreAJour(dt);
        if (m_animDeath.estTerminee()) {
            m_timerCadavre += dt;
            if (m_timerCadavre >= AppConstants::DUREE_CADAVRE_FIRE_DEMON) {
                m_etat = EtatFireDemon::Termine;
            }
        }
        mettreAJourSprite();
        return;
    }

    if (m_etat == EtatFireDemon::Degat) {
        m_vitesse.x = 0.0f;
        appliquerGraviteEtPlateformes(dt, plateformes);
        m_animHurt.mettreAJour(dt);
        if (m_animHurt.estTerminee()) {
            m_etat = EtatFireDemon::Marche;
            m_animWalk.reinitialiser();
        }
        mettreAJourSprite();
        return;
    }

    if (m_etat == EtatFireDemon::Attaque) {
        std::size_t plan = m_animAttack.getIndexActuel();
        if (plan >= 8 && plan <= 11) {
            float dir = m_regardeADroite ? 1.0f : -1.0f;
            m_position.x += dir * (AppConstants::VITESSE_FIRE_DEMON * 0.72f) * dt;
        }

        appliquerGraviteEtPlateformes(dt, plateformes);
        m_animAttack.mettreAJour(dt);
        if (m_animAttack.estTerminee()) {
            m_etat = EtatFireDemon::Marche;
            m_cooldownAttaque = AppConstants::COOLDOWN_ATTAQUE_FIRE_DEMON;
            m_timerRepli = 0.56f;
            m_animWalk.reinitialiser();
        }
        mettreAJourSprite();
        return;
    }

    if (heroEstMort) {
        m_etat = EtatFireDemon::Repos;
        m_vitesse.x = 0.0f;
        appliquerGraviteEtPlateformes(dt, plateformes);
        m_animIdle.mettreAJour(dt);
        mettreAJourSprite();
        return;
    }

    float dx = positionHero.x - m_position.x;
    float distanceX = std::abs(dx);
    float diffY = std::abs(m_position.y - positionHero.y);

    // Phase de repli tactique hit-and-run juste après une frappe
    if (m_timerRepli > 0.0f && distanceX < 190.0f) {
        m_etat = EtatFireDemon::Marche;
        bool fuirVersDroite = (dx < 0.0f);
        m_regardeADroite = fuirVersDroite;
        float dirFuite = fuirVersDroite ? 1.0f : -1.0f;
        m_vitesse.x = dirFuite * (AppConstants::VITESSE_FIRE_DEMON * 1.12f);
        m_position.x += m_vitesse.x * dt;
        m_animWalk.mettreAJour(dt);
    }
    else {
        m_regardeADroite = (dx >= 0.0f);

        if (distanceX <= AppConstants::DISTANCE_ATTAQUE_FIRE_DEMON &&
            diffY < 80.0f &&
            m_cooldownAttaque <= 0.0f) {
            m_etat = EtatFireDemon::Attaque;
            m_vitesse.x = 0.0f;
            m_attaqueDejaTouchee = false;
            m_animAttack.reinitialiser();
            if (audio) {
                audio->jouerSon(IdSon::EpeeAttaque2, 0.92f);
            }
        }
        else if (distanceX > AppConstants::DISTANCE_ATTAQUE_FIRE_DEMON * 0.72f) {
            m_etat = EtatFireDemon::Marche;
            float dir = m_regardeADroite ? 1.0f : -1.0f;
            m_vitesse.x = dir * AppConstants::VITESSE_FIRE_DEMON;
            m_position.x += m_vitesse.x * dt;
            m_animWalk.mettreAJour(dt);
        }
        else {
            m_etat = EtatFireDemon::Repos;
            m_vitesse.x = 0.0f;
            m_animIdle.mettreAJour(dt);
        }
    }

    appliquerGraviteEtPlateformes(dt, plateformes);

    float demiLargeur = AppConstants::HURTBOX_FIRE_DEMON_LARGEUR / 2.0f;
    m_position.x = std::clamp(
        m_position.x,
        demiLargeur + 10.0f,
        static_cast<float>(AppConstants::LARGEUR_FENETRE) - demiLargeur - 10.0f
    );

    mettreAJourSprite();
}

void FireDemon::mettreAJourSprite() {
    if (m_etat == EtatFireDemon::Termine) {
        return;
    }

    const Animation* animCourante = &m_animWalk;
    const std::vector<float>* basCourants = &m_basWalkY;

    switch (m_etat) {
    case EtatFireDemon::Repos:
        animCourante = &m_animIdle;
        basCourants = &m_basIdleY;
        break;
    case EtatFireDemon::Marche:
        animCourante = &m_animWalk;
        basCourants = &m_basWalkY;
        break;
    case EtatFireDemon::Attaque:
        animCourante = &m_animAttack;
        basCourants = &m_basAttackY;
        break;
    case EtatFireDemon::Degat:
        animCourante = &m_animHurt;
        basCourants = &m_basHurtY;
        break;
    case EtatFireDemon::Mort:
        animCourante = &m_animDeath;
        basCourants = &m_basDeathY;
        break;
    case EtatFireDemon::Termine:
        return;
    }

    m_sprite.setTexture(animCourante->getTextureActuelle(), true);
    m_sprite.setTextureRect(animCourante->getRectActuel());

    sf::FloatRect limites = m_sprite.getLocalBounds();
    std::size_t idx = animCourante->getIndexActuel();
    float origineY = (idx < basCourants->size() && (*basCourants)[idx] > 0.0f) ? (*basCourants)[idx] : limites.height;
    m_sprite.setOrigin(limites.width / 2.0f, origineY);

    // Les sprites originaux du FireDemon regardent vers la gauche
    float echelleX = m_regardeADroite ? -AppConstants::ECHELLE_FIRE_DEMON : AppConstants::ECHELLE_FIRE_DEMON;
    m_sprite.setScale(echelleX, AppConstants::ECHELLE_FIRE_DEMON);
    m_sprite.setPosition(m_position.x, m_position.y + AppConstants::OFFSET_SOL_FIRE_DEMON_Y);
}


void FireDemon::dessiner(sf::RenderTarget& cible) const {
    if (m_etat == EtatFireDemon::Termine) {
        return;
    }
    cible.draw(m_sprite);
    dessinerBarreVie(cible, true);
}

void FireDemon::subirDegats(int degats, GestionnaireAudio* audio) {
    if (!estVivant()) {
        return;
    }

    m_pointsDeVie = std::max(0, m_pointsDeVie - degats);
    m_timerPauseTrainee = AppConstants::DELAI_PAUSE_TRAINEE_DEGAT;

    if (m_pointsDeVie == 0) {
        m_etat = EtatFireDemon::Mort;
        m_timerCadavre = 0.0f;
        m_animDeath.reinitialiser();
        if (audio) {
            audio->jouerSon(IdSon::ExplosionBouleDeFeu, 1.05f);
        }
    }
    else {
        m_etat = EtatFireDemon::Degat;
        m_animHurt.reinitialiser();
        if (audio) {
            audio->jouerSon(IdSon::ImpactEpeeChair, 1.08f);
        }
    }
}

void FireDemon::tuerInstantane(GestionnaireAudio* audio) {
    if (!estVivant()) {
        return;
    }
    m_pointsDeVie = 0;
    m_etat = EtatFireDemon::Mort;
    m_timerCadavre = 0.0f;
    m_animDeath.reinitialiser();
    if (audio) {
        audio->jouerSon(IdSon::ExplosionBouleDeFeu, 1.05f);
    }
}

sf::FloatRect FireDemon::getHurtbox() const {
    if (!estVivant()) {
        return sf::FloatRect(0.0f, 0.0f, 0.0f, 0.0f);
    }

    float l = AppConstants::HURTBOX_FIRE_DEMON_LARGEUR;
    float h = AppConstants::HURTBOX_FIRE_DEMON_HAUTEUR;
    return sf::FloatRect(
        m_position.x - l / 2.0f,
        m_position.y - h,
        l,
        h
    );
}

sf::FloatRect FireDemon::getHitboxAttaque() const {
    if (!aUneAttaqueActive()) {
        return sf::FloatRect(0.0f, 0.0f, 0.0f, 0.0f);
    }

    float l = AppConstants::HITBOX_ATTAQUE_FIRE_DEMON_LARGEUR;
    float h = AppConstants::HITBOX_ATTAQUE_FIRE_DEMON_HAUTEUR;
    float decalageX = m_regardeADroite ? (l * 0.5f + 12.0f) : -(l * 0.5f + 12.0f);
    float centreX = m_position.x + decalageX;

    return sf::FloatRect(
        centreX - l / 2.0f,
        m_position.y - h,
        l,
        h
    );
}

bool FireDemon::aUneAttaqueActive() const {
    if (m_etat != EtatFireDemon::Attaque || m_attaqueDejaTouchee) {
        return false;
    }
    std::size_t plan = m_animAttack.getIndexActuel();
    return plan >= 8 && plan <= 11;
}

void FireDemon::marquerAttaqueCommeTouchee() {
    m_attaqueDejaTouchee = true;
}

void FireDemon::appliquerEtatReseau(
    sf::Vector2f position,
    bool regardeADroite,
    int indexEtat,
    int pointsDeVie,
    int pointsDeVieMax,
    float dt)
{
    m_position = position;
    m_regardeADroite = regardeADroite;
    m_pointsDeVieMax = std::max(1, pointsDeVieMax);
    if (pointsDeVie < m_pointsDeVie) {
        m_timerPauseTrainee = AppConstants::DELAI_PAUSE_TRAINEE_DEGAT;
    }
    m_pointsDeVie = std::max(0, pointsDeVie);
    mettreAJourBarreVie(dt);

    EtatFireDemon nouvelEtat = static_cast<EtatFireDemon>(indexEtat);
    if (m_etat != nouvelEtat) {
        m_etat = nouvelEtat;
        switch (m_etat) {
        case EtatFireDemon::Repos:   m_animIdle.reinitialiser();   break;
        case EtatFireDemon::Marche:  m_animWalk.reinitialiser();   break;
        case EtatFireDemon::Attaque: m_animAttack.reinitialiser(); break;
        case EtatFireDemon::Degat:   m_animHurt.reinitialiser();   break;
        case EtatFireDemon::Mort:    m_animDeath.reinitialiser();  break;
        default: break;
        }
    }

    switch (m_etat) {
    case EtatFireDemon::Repos:   m_animIdle.mettreAJour(dt);   break;
    case EtatFireDemon::Marche:  m_animWalk.mettreAJour(dt);   break;
    case EtatFireDemon::Attaque: m_animAttack.mettreAJour(dt); break;
    case EtatFireDemon::Degat:   m_animHurt.mettreAJour(dt);   break;
    case EtatFireDemon::Mort:    m_animDeath.mettreAJour(dt);  break;
    default: break;
    }

    mettreAJourSprite();
}