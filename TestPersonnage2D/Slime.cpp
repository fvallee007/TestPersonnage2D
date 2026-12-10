#include "Slime.h"
#include "AppConstants.h"
#include <algorithm>
#include <cmath>

Slime::Slime()
    : Minion(
        AppConstants::PV_MAX_SLIME,
        AppConstants::OFFSET_BARRE_VIE_SLIME_Y,
        AppConstants::BARRE_VIE_SLIME_LARGEUR,
        AppConstants::BARRE_VIE_SLIME_HAUTEUR,
        sf::Color(85, 225, 105),
        sf::Color(145, 235, 145, 220)
    )
    , m_etat(EtatSlime::Termine)
    , m_timerInvocation(0.0f)
    , m_timerParticulesInvocation(0.0f)
    , m_cooldownAttaque(0.0f)
    , m_cooldownBond(0.0f)
    , m_timerCadavre(0.0f)
    , m_attaqueDejaTouchee(false)
{
    m_position = sf::Vector2f(AppConstants::POSITION_DEPART_SLIME_X, AppConstants::POSITION_SOL_Y);
}



bool Slime::initialiser(const sf::Font* police) {
    initialiserBase(police);

    if (!m_animIdle.chargerPlanche(AppConstants::CHEMIN_SLIME_IDLE, AppConstants::NB_PLANS_SLIME_IDLE, AppConstants::DUREE_PLAN_SLIME_IDLE, true)) {
        return false;
    }
    if (!m_animWalk.chargerPlanche(AppConstants::CHEMIN_SLIME_WALK, AppConstants::NB_PLANS_SLIME_WALK, AppConstants::DUREE_PLAN_SLIME_WALK, true)) {
        return false;
    }
    if (!m_animAttack.chargerPlanche(AppConstants::CHEMIN_SLIME_ATTACK, AppConstants::NB_PLANS_SLIME_ATTACK, AppConstants::DUREE_PLAN_SLIME_ATTACK, false)) {
        return false;
    }
    if (!m_animHurt.chargerPlanche(AppConstants::CHEMIN_SLIME_HURT, AppConstants::NB_PLANS_SLIME_HURT, AppConstants::DUREE_PLAN_SLIME_HURT, false)) {
        return false;
    }
    if (!m_animDeath.chargerPlanche(AppConstants::CHEMIN_SLIME_DEATH, AppConstants::NB_PLANS_SLIME_DEATH, AppConstants::DUREE_PLAN_SLIME_DEATH, false)) {
        return false;
    }

    mettreAJourSprite();
    return true;
}


void Slime::invoquerA(sf::Vector2f positionSol, bool regardeADroite) {
    float demiLargeur = AppConstants::HURTBOX_SLIME_LARGEUR / 2.0f;
    float minX = demiLargeur + 20.0f;
    float maxX = static_cast<float>(AppConstants::LARGEUR_FENETRE) - demiLargeur - 20.0f;

    m_position = sf::Vector2f(std::clamp(positionSol.x, minX, maxX), std::min(positionSol.y, AppConstants::POSITION_SOL_Y));
    m_vitesse = sf::Vector2f(0.0f, 0.0f);
    m_surPlateforme = (m_position.y < AppConstants::POSITION_SOL_Y - 2.0f);
    m_etat = EtatSlime::Invocation;
    m_regardeADroite = regardeADroite;
    reinitialiserStatsVie();
    m_timerInvocation = AppConstants::DUREE_INVOCATION_SLIME;
    m_timerParticulesInvocation = 0.0f;
    m_cooldownAttaque = 0.25f;
    m_cooldownBond = 0.65f;
    m_timerCadavre = 0.0f;
    m_attaqueDejaTouchee = false;

    m_animIdle.reinitialiser();
    m_animWalk.reinitialiser();
    m_animAttack.reinitialiser();
    m_animHurt.reinitialiser();
    m_animDeath.reinitialiser();
    mettreAJourSprite();
}



void Slime::mettreAJour(float dt, sf::Vector2f positionHero, bool heroEstMort,
    const std::vector<sf::FloatRect>& plateformes,
    GestionnaireParticules& particules, GestionnaireAudio* audio) {
    if (m_etat == EtatSlime::Termine) {
        return;
    }

    mettreAJourBarreVie(dt);

    // Phase d'invocation : bouillonnement de particules au sol avant l'apparition du Slime
    if (m_etat == EtatSlime::Invocation) {
        m_timerInvocation -= dt;
        m_timerParticulesInvocation -= dt;

        float progression = 1.0f - std::clamp(m_timerInvocation / AppConstants::DUREE_INVOCATION_SLIME, 0.0f, 1.0f);
        if (m_timerParticulesInvocation <= 0.0f) {
            particules.emettreInvocationSlime(m_position, progression);
            m_timerParticulesInvocation = 0.045f;
        }

        if (m_timerInvocation <= 0.0f) {
            m_etat = EtatSlime::Marche;
            m_regardeADroite = (positionHero.x >= m_position.x);
            m_animWalk.reinitialiser();
            particules.emettreInvocationSlime(m_position, 1.0f);
            particules.emettreInvocationSlime(m_position, 1.0f);
            if (audio) {
                audio->jouerSon(IdSon::OndePsychiqueExplosion);
            }
            mettreAJourSprite();
        }
        return;
    }

    if (m_cooldownAttaque > 0.0f) {
        m_cooldownAttaque -= dt;
    }
    if (m_cooldownBond > 0.0f) {
        m_cooldownBond -= dt;
    }

    // Gestion de la mort et de la disparition après fonte
    if (m_etat == EtatSlime::Mort) {
        m_vitesse.x = 0.0f;
        appliquerGraviteEtPlateformes(dt, plateformes);
        m_animDeath.mettreAJour(dt);
        if (m_animDeath.estTerminee()) {
            m_timerCadavre += dt;
            if (m_timerCadavre >= AppConstants::DUREE_CADAVRE_SLIME) {
                m_etat = EtatSlime::Termine;
            }
        }
        mettreAJourSprite();
        return;
    }

    // Subir un dégât : animation courte puis reprise de la poursuite
    if (m_etat == EtatSlime::Degat) {
        m_vitesse.x = 0.0f;
        appliquerGraviteEtPlateformes(dt, plateformes);
        m_animHurt.mettreAJour(dt);
        if (m_animHurt.estTerminee()) {
            m_etat = EtatSlime::Marche;
            m_animWalk.reinitialiser();
        }
        mettreAJourSprite();
        return;
    }

    // Attaque de vague acide en cours
    if (m_etat == EtatSlime::Attaque) {
        std::size_t plan = m_animAttack.getIndexActuel();
        if (plan >= 7 && plan <= 12) {
            float dir = m_regardeADroite ? 1.0f : -1.0f;
            m_position.x += dir * (AppConstants::VITESSE_SLIME * 0.70f) * dt;
        }

        appliquerGraviteEtPlateformes(dt, plateformes);
        m_animAttack.mettreAJour(dt);
        if (m_animAttack.estTerminee()) {
            m_etat = EtatSlime::Marche;
            m_cooldownAttaque = AppConstants::COOLDOWN_ATTAQUE_SLIME;
            m_animWalk.reinitialiser();
        }
        mettreAJourSprite();
        return;
    }

    if (heroEstMort) {
        m_etat = EtatSlime::Repos;
        m_vitesse.x = 0.0f;
        appliquerGraviteEtPlateformes(dt, plateformes);
        m_animIdle.mettreAJour(dt);
        mettreAJourSprite();
        return;
    }

    float dx = positionHero.x - m_position.x;
    float distanceX = std::abs(dx);
    float diffY = std::abs(m_position.y - positionHero.y);
    bool enLAir = (m_vitesse.y != 0.0f);

    m_regardeADroite = (dx >= 0.0f);

    // Petit bond vers l'avant à moyenne portée (uniquement vers l'avant, sans jamais viser une plateforme)
    if (!enLAir && m_cooldownBond <= 0.0f &&
        distanceX > AppConstants::DISTANCE_ATTAQUE_SLIME * 1.15f &&
        distanceX <= 215.0f && diffY < 65.0f) {
        m_cooldownBond = 2.40f;
        m_vitesse.y = -255.0f;
        m_surPlateforme = false;
        particules.emettreInvocationSlime(m_position, 0.75f);
        if (audio) {
            audio->jouerSon(IdSon::SautHero, 1.35f);
        }
    }

    if (!enLAir && distanceX <= AppConstants::DISTANCE_ATTAQUE_SLIME &&
        diffY < 75.0f &&
        m_cooldownAttaque <= 0.0f) {
        m_etat = EtatSlime::Attaque;
        m_vitesse.x = 0.0f;
        m_attaqueDejaTouchee = false;
        m_animAttack.reinitialiser();
        if (audio) {
            audio->jouerSon(IdSon::PiqueChauveSouris);
        }
    }
    else if (enLAir || distanceX > AppConstants::DISTANCE_ATTAQUE_SLIME * 0.78f) {
        m_etat = EtatSlime::Marche;
        float dir = m_regardeADroite ? 1.0f : -1.0f;
        float multBond = enLAir ? 1.75f : 1.0f;
        m_vitesse.x = dir * AppConstants::VITESSE_SLIME * multBond;
        m_position.x += m_vitesse.x * dt;
        m_animWalk.mettreAJour(dt);
    }
    else {
        m_etat = EtatSlime::Repos;
        m_vitesse.x = 0.0f;
        m_animIdle.mettreAJour(dt);
    }

    appliquerGraviteEtPlateformes(dt, plateformes);

    float demiLargeur = AppConstants::HURTBOX_SLIME_LARGEUR / 2.0f;
    m_position.x = std::clamp(m_position.x, demiLargeur + 10.0f, static_cast<float>(AppConstants::LARGEUR_FENETRE) - demiLargeur - 10.0f);

    mettreAJourSprite();
}

void Slime::appliquerEtatReseau(sf::Vector2f position, bool regardeADroite, int indexEtat, int pointsDeVie, int pointsDeVieMax, float dt) {
    m_position = position;
    m_regardeADroite = regardeADroite;
    m_pointsDeVieMax = std::max(1, pointsDeVieMax);
    if (pointsDeVie < m_pointsDeVie) {
        m_timerPauseTrainee = AppConstants::DELAI_PAUSE_TRAINEE_DEGAT;
    }
    m_pointsDeVie = std::max(0, pointsDeVie);
    mettreAJourBarreVie(dt);

    EtatSlime nouvelEtat = static_cast<EtatSlime>(indexEtat);
    if (m_etat != nouvelEtat) {
        m_etat = nouvelEtat;
        switch (m_etat) {
        case EtatSlime::Marche:  m_animWalk.reinitialiser();   break;
        case EtatSlime::Repos:   m_animIdle.reinitialiser();   break;
        case EtatSlime::Attaque: m_animAttack.reinitialiser(); break;
        case EtatSlime::Degat:   m_animHurt.reinitialiser();   break;
        case EtatSlime::Mort:    m_animDeath.reinitialiser();  break;
        default: break;
        }
    }

    switch (m_etat) {
    case EtatSlime::Marche:  m_animWalk.mettreAJour(dt);   break;
    case EtatSlime::Repos:   m_animIdle.mettreAJour(dt);   break;
    case EtatSlime::Attaque: m_animAttack.mettreAJour(dt); break;
    case EtatSlime::Degat:   m_animHurt.mettreAJour(dt);   break;
    case EtatSlime::Mort:    m_animDeath.mettreAJour(dt);  break;
    default: break;
    }

    mettreAJourSprite();
}



void Slime::mettreAJourSprite() {
    if (m_etat == EtatSlime::Invocation || m_etat == EtatSlime::Termine) {
        return;
    }

    const Animation* animCourante = &m_animWalk;

    switch (m_etat) {
    case EtatSlime::Marche:
        animCourante = &m_animWalk;
        break;
    case EtatSlime::Repos:
        animCourante = &m_animIdle;
        break;
    case EtatSlime::Attaque:
        animCourante = &m_animAttack;
        break;
    case EtatSlime::Degat:
        animCourante = &m_animHurt;
        break;
    case EtatSlime::Mort:
        animCourante = &m_animDeath;
        break;
    case EtatSlime::Invocation:
    case EtatSlime::Termine:
        return;
    }

    m_sprite.setTexture(animCourante->getTextureActuelle(), true);
    m_sprite.setTextureRect(animCourante->getRectActuel());

    sf::FloatRect limites = m_sprite.getLocalBounds();
    m_sprite.setOrigin(limites.width / 2.0f, limites.height);

    float echelleX = m_regardeADroite ? AppConstants::ECHELLE_SLIME : -AppConstants::ECHELLE_SLIME;
    m_sprite.setScale(echelleX, AppConstants::ECHELLE_SLIME);
    m_sprite.setPosition(m_position.x, m_position.y + AppConstants::OFFSET_SOL_SLIME_Y);
}

void Slime::dessiner(sf::RenderTarget& cible) const {
    if (m_etat == EtatSlime::Invocation || m_etat == EtatSlime::Termine) {
        return;
    }
    cible.draw(m_sprite);
    dessinerBarreVie(cible, true);
}

void Slime::subirDegats(int degats, GestionnaireAudio* audio) {
    if (!estVivant()) {
        return;
    }

    m_pointsDeVie = std::max(0, m_pointsDeVie - degats);
    m_timerPauseTrainee = AppConstants::DELAI_PAUSE_TRAINEE_DEGAT;

    if (m_pointsDeVie == 0) {
        m_etat = EtatSlime::Mort;
        m_timerCadavre = 0.0f;
        m_animDeath.reinitialiser();
        if (audio) {
            audio->jouerSon(IdSon::FinDuel, 1.25f);
        }
    }
    else {
        m_etat = EtatSlime::Degat;
        m_animHurt.reinitialiser();
        if (audio) {
            audio->jouerSon(IdSon::ImpactEpeeChair, 1.25f);
        }
    }
}

void Slime::tuerInstantane(GestionnaireAudio* audio) {
    if (!estVivant() && m_etat != EtatSlime::Invocation) {
        return;
    }
    m_pointsDeVie = 0;
    m_etat = EtatSlime::Mort;
    m_timerCadavre = 0.0f;
    m_animDeath.reinitialiser();
    if (audio) {
        audio->jouerSon(IdSon::FinDuel, 1.25f);
    }
}

sf::FloatRect Slime::getHurtbox() const {
    if (!estVivant()) {
        return sf::FloatRect(0.0f, 0.0f, 0.0f, 0.0f);
    }

    float l = AppConstants::HURTBOX_SLIME_LARGEUR;
    float h = AppConstants::HURTBOX_SLIME_HAUTEUR;
    return sf::FloatRect(
        m_position.x - l / 2.0f,
        m_position.y - h,
        l,
        h
    );
}

sf::FloatRect Slime::getHitboxAttaque() const {
    if (!aUneAttaqueActive()) {
        return sf::FloatRect(0.0f, 0.0f, 0.0f, 0.0f);
    }

    float l = AppConstants::HITBOX_ATTAQUE_SLIME_LARGEUR;
    float h = AppConstants::HITBOX_ATTAQUE_SLIME_HAUTEUR;
    float decalageX = m_regardeADroite ? (l * 0.5f + 12.0f) : -(l * 0.5f + 12.0f);
    float centreX = m_position.x + decalageX;

    return sf::FloatRect(
        centreX - l / 2.0f,
        m_position.y - h,
        l,
        h
    );
}

bool Slime::aUneAttaqueActive() const {
    if (m_etat != EtatSlime::Attaque || m_attaqueDejaTouchee) {
        return false;
    }
    std::size_t plan = m_animAttack.getIndexActuel();
    return plan >= 9 && plan <= 14;
}

void Slime::marquerAttaqueCommeTouchee() {
    m_attaqueDejaTouchee = true;
}