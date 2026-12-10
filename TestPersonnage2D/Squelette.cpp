#include "Squelette.h"
#include "AppConstants.h"
#include <algorithm>
#include <cmath>

Squelette::Squelette()
    : Minion(
        AppConstants::PV_MAX_SQUELETTE,
        AppConstants::OFFSET_BARRE_VIE_SQUELETTE_Y,
        AppConstants::BARRE_VIE_SQUELETTE_LARGEUR,
        AppConstants::BARRE_VIE_SQUELETTE_HAUTEUR,
        sf::Color(225, 215, 185),
        sf::Color(215, 95, 115, 225)
    )
    , m_etat(EtatSquelette::Termine)
    , m_timerInvocation(0.0f)
    , m_timerParticulesInvocation(0.0f)
    , m_cooldownAttaque(0.0f)
    , m_timerCadavre(0.0f)
    , m_attaqueDejaTouchee(false)
    , m_paradeDisponible(true)
{
    m_position = sf::Vector2f(AppConstants::POSITION_DEPART_SQUELETTE_X, AppConstants::POSITION_SOL_Y);
}



bool Squelette::initialiser(const sf::Font* police) {
    initialiserBase(police);

    if (!m_animIdle.chargerPlanche(AppConstants::CHEMIN_SQUELETTE_IDLE, AppConstants::NB_PLANS_SQUELETTE_IDLE, AppConstants::DUREE_PLAN_SQUELETTE_IDLE, true)) {
        return false;
    }
    if (!m_animWalk.chargerPlanche(AppConstants::CHEMIN_SQUELETTE_WALK, AppConstants::NB_PLANS_SQUELETTE_WALK, AppConstants::DUREE_PLAN_SQUELETTE_WALK, true)) {
        return false;
    }
    if (!m_animAttack.chargerPlanche(AppConstants::CHEMIN_SQUELETTE_ATTACK, AppConstants::NB_PLANS_SQUELETTE_ATTACK, AppConstants::DUREE_PLAN_SQUELETTE_ATTACK, false)) {
        return false;
    }
    if (!m_animHurt.chargerPlanche(AppConstants::CHEMIN_SQUELETTE_HIT, AppConstants::NB_PLANS_SQUELETTE_HIT, AppConstants::DUREE_PLAN_SQUELETTE_HIT, false)) {
        return false;
    }
    if (!m_animDeath.chargerPlanche(AppConstants::CHEMIN_SQUELETTE_DEAD, AppConstants::NB_PLANS_SQUELETTE_DEAD, AppConstants::DUREE_PLAN_SQUELETTE_DEAD, false)) {
        return false;
    }
    if (!m_animReact.chargerPlanche(AppConstants::CHEMIN_SQUELETTE_REACT, AppConstants::NB_PLANS_SQUELETTE_REACT, AppConstants::DUREE_PLAN_SQUELETTE_REACT, false)) {
        return false;
    }

    mettreAJourSprite();
    return true;
}

void Squelette::invoquerA(sf::Vector2f positionSol, bool regardeADroite) {
    float demiLargeur = AppConstants::HURTBOX_SQUELETTE_LARGEUR / 2.0f;
    float minX = demiLargeur + 24.0f;
    float maxX = static_cast<float>(AppConstants::LARGEUR_FENETRE) - demiLargeur - 24.0f;

    m_position = sf::Vector2f(std::clamp(positionSol.x, minX, maxX), std::min(positionSol.y, AppConstants::POSITION_SOL_Y));
    m_vitesse = sf::Vector2f(0.0f, 0.0f);
    m_surPlateforme = (m_position.y < AppConstants::POSITION_SOL_Y - 2.0f);
    m_etat = EtatSquelette::Invocation;
    m_regardeADroite = regardeADroite;
    reinitialiserStatsVie();
    m_timerInvocation = AppConstants::DUREE_INVOCATION_SQUELETTE;
    m_timerParticulesInvocation = 0.0f;
    m_cooldownAttaque = 0.20f;
    m_timerCadavre = 0.0f;
    m_attaqueDejaTouchee = false;
    m_paradeDisponible = true;

    m_animIdle.reinitialiser();
    m_animWalk.reinitialiser();
    m_animAttack.reinitialiser();
    m_animHurt.reinitialiser();
    m_animDeath.reinitialiser();
    m_animReact.reinitialiser();
    mettreAJourSprite();
}



void Squelette::mettreAJour(float dt, sf::Vector2f positionHero, bool heroEstMort,
    const std::vector<sf::FloatRect>& plateformes,
    GestionnaireParticules& particules, GestionnaireAudio* audio) {
    if (m_etat == EtatSquelette::Termine) {
        return;
    }

    mettreAJourBarreVie(dt);

    if (m_etat == EtatSquelette::Invocation) {
        m_timerInvocation -= dt;
        m_timerParticulesInvocation -= dt;
        appliquerGraviteEtPlateformes(dt, plateformes);
        m_animReact.mettreAJour(dt);

        if (m_timerParticulesInvocation <= 0.0f) {
            particules.emettre(m_position, TypeImpactParticule::OndePsychique, m_regardeADroite ? 1 : -1);
            m_timerParticulesInvocation = 0.24f;
        }

        if (m_timerInvocation <= 0.0f) {
            m_etat = EtatSquelette::Marche;
            m_regardeADroite = (positionHero.x >= m_position.x);
            m_animWalk.reinitialiser();
            if (audio) {
                audio->jouerSon(IdSon::OndePsychiqueExplosion, 1.25f);
            }
        }
        mettreAJourSprite();
        return;
    }

    if (m_cooldownAttaque > 0.0f) {
        m_cooldownAttaque -= dt;
    }

    if (m_etat == EtatSquelette::Mort) {
        m_vitesse.x = 0.0f;
        appliquerGraviteEtPlateformes(dt, plateformes);
        m_animDeath.mettreAJour(dt);
        if (m_animDeath.estTerminee()) {
            m_timerCadavre += dt;
            if (m_timerCadavre >= AppConstants::DUREE_CADAVRE_SQUELETTE) {
                m_etat = EtatSquelette::Termine;
            }
        }
        mettreAJourSprite();
        return;
    }

    if (m_etat == EtatSquelette::Parade) {
        m_vitesse.x = 0.0f;
        appliquerGraviteEtPlateformes(dt, plateformes);
        m_animReact.mettreAJour(dt);
        if (m_animReact.estTerminee()) {
            // Contre-attaque immédiate à la hache après avoir encaissé en garde
            m_regardeADroite = (positionHero.x >= m_position.x);
            m_etat = EtatSquelette::Attaque;
            m_attaqueDejaTouchee = false;
            m_animAttack.reinitialiser();
            if (audio) {
                audio->jouerSon(IdSon::EpeeAttaque2, 0.85f);
            }
        }
        mettreAJourSprite();
        return;
    }

    if (m_etat == EtatSquelette::Degat) {
        m_vitesse.x = 0.0f;
        appliquerGraviteEtPlateformes(dt, plateformes);
        m_animHurt.mettreAJour(dt);
        if (m_animHurt.estTerminee()) {
            m_etat = EtatSquelette::Marche;
            m_animWalk.reinitialiser();
        }
        mettreAJourSprite();
        return;
    }

    if (m_etat == EtatSquelette::Attaque) {
        std::size_t plan = m_animAttack.getIndexActuel();
        if (plan >= 6 && plan <= 8) {
            float dir = m_regardeADroite ? 1.0f : -1.0f;
            m_position.x += dir * (AppConstants::VITESSE_SQUELETTE * 0.55f) * dt;
        }

        appliquerGraviteEtPlateformes(dt, plateformes);
        m_animAttack.mettreAJour(dt);
        if (m_animAttack.estTerminee()) {
            m_etat = EtatSquelette::Marche;
            m_cooldownAttaque = AppConstants::COOLDOWN_ATTAQUE_SQUELETTE;
            m_animWalk.reinitialiser();
        }
        mettreAJourSprite();
        return;
    }

    if (heroEstMort) {
        m_etat = EtatSquelette::Repos;
        m_vitesse.x = 0.0f;
        appliquerGraviteEtPlateformes(dt, plateformes);
        m_animIdle.mettreAJour(dt);
        mettreAJourSprite();
        return;
    }

    float dx = positionHero.x - m_position.x;
    float distanceX = std::abs(dx);
    float diffY = std::abs(m_position.y - positionHero.y);

    m_regardeADroite = (dx >= 0.0f);

    if (distanceX <= AppConstants::DISTANCE_ATTAQUE_SQUELETTE &&
        diffY < 80.0f &&
        m_cooldownAttaque <= 0.0f) {
        m_etat = EtatSquelette::Attaque;
        m_vitesse.x = 0.0f;
        m_attaqueDejaTouchee = false;
        m_animAttack.reinitialiser();
        if (audio) {
            audio->jouerSon(IdSon::EpeeAttaque2, 0.85f);
        }
    }
    else if (distanceX > AppConstants::DISTANCE_ATTAQUE_SQUELETTE * 0.78f) {
        m_etat = EtatSquelette::Marche;
        float dir = m_regardeADroite ? 1.0f : -1.0f;
        m_vitesse.x = dir * AppConstants::VITESSE_SQUELETTE;
        m_position.x += m_vitesse.x * dt;
        m_animWalk.mettreAJour(dt);
    }
    else {
        m_etat = EtatSquelette::Repos;
        m_vitesse.x = 0.0f;
        m_animIdle.mettreAJour(dt);
    }

    appliquerGraviteEtPlateformes(dt, plateformes);

    float demiLargeur = AppConstants::HURTBOX_SQUELETTE_LARGEUR / 2.0f;
    m_position.x = std::clamp(m_position.x, demiLargeur + 14.0f, static_cast<float>(AppConstants::LARGEUR_FENETRE) - demiLargeur - 14.0f);

    mettreAJourSprite();
}




void Squelette::mettreAJourSprite() {
    if (m_etat == EtatSquelette::Termine) {
        return;
    }

    const Animation* animCourante = &m_animWalk;

    switch (m_etat) {
    case EtatSquelette::Invocation:
    case EtatSquelette::Parade:
        animCourante = &m_animReact;
        break;
    case EtatSquelette::Marche:
        animCourante = &m_animWalk;
        break;
    case EtatSquelette::Repos:
        animCourante = &m_animIdle;
        break;
    case EtatSquelette::Attaque:
        animCourante = &m_animAttack;
        break;
    case EtatSquelette::Degat:
        animCourante = &m_animHurt;
        break;
    case EtatSquelette::Mort:
        animCourante = &m_animDeath;
        break;
    case EtatSquelette::Termine:
        return;
    }

    m_sprite.setTexture(animCourante->getTextureActuelle(), true);
    m_sprite.setTextureRect(animCourante->getRectActuel());

    sf::FloatRect limites = m_sprite.getLocalBounds();
    // Le squelette sur la planche est légèrement décalé à gauche pour laisser place à l'arc de hache à droite
    float pivotX = (m_etat == EtatSquelette::Attaque) ? (limites.width * 0.34f) : (limites.width * 0.44f);
    m_sprite.setOrigin(pivotX, limites.height);

    float echelleX = m_regardeADroite ? AppConstants::ECHELLE_SQUELETTE : -AppConstants::ECHELLE_SQUELETTE;
    m_sprite.setScale(echelleX, AppConstants::ECHELLE_SQUELETTE);
    m_sprite.setPosition(m_position.x, m_position.y);

    if (m_etat == EtatSquelette::Invocation) {
        float progression = 1.0f - std::clamp(m_timerInvocation / AppConstants::DUREE_INVOCATION_SQUELETTE, 0.0f, 1.0f);
        sf::Uint8 alpha = static_cast<sf::Uint8>(90.0f + 165.0f * progression);
        m_sprite.setColor(sf::Color(225, 195, 255, alpha));
    }
    else if (m_etat == EtatSquelette::Parade) {
        m_sprite.setColor(sf::Color(175, 220, 255));
    }
    else {
        m_sprite.setColor(sf::Color::White);
    }
}



void Squelette::dessiner(sf::RenderTarget& cible) const {
    if (m_etat == EtatSquelette::Termine) {
        return;
    }
    cible.draw(m_sprite);
    if (m_etat != EtatSquelette::Invocation) {
        dessinerBarreVie(cible, true);
    }
}

void Squelette::subirDegats(int degats, GestionnaireAudio* audio) {
    if (!estVivant()) {
        return;
    }

    // Encaisse le premier coup en garde (dégâts réduits à 25 %) avant de contre-attaquer à la hache
    if (m_paradeDisponible && m_etat != EtatSquelette::Attaque) {
        m_paradeDisponible = false;
        int degatsReduits = std::max(1, static_cast<int>(std::round(static_cast<float>(degats) * 0.25f)));
        m_pointsDeVie = std::max(0, m_pointsDeVie - degatsReduits);
        m_timerPauseTrainee = AppConstants::DELAI_PAUSE_TRAINEE_DEGAT;

        if (m_pointsDeVie == 0) {
            m_etat = EtatSquelette::Mort;
            m_timerCadavre = 0.0f;
            m_animDeath.reinitialiser();
            if (audio) {
                audio->jouerSon(IdSon::FinDuel, 1.15f);
            }
        }
        else {
            m_etat = EtatSquelette::Parade;
            m_animReact.reinitialiser();
            if (audio) {
                audio->jouerSon(IdSon::ParadeBouclier, 1.15f);
            }
        }
        return;
    }

    m_pointsDeVie = std::max(0, m_pointsDeVie - degats);
    m_timerPauseTrainee = AppConstants::DELAI_PAUSE_TRAINEE_DEGAT;

    if (m_pointsDeVie == 0) {
        m_etat = EtatSquelette::Mort;
        m_timerCadavre = 0.0f;
        m_animDeath.reinitialiser();
        if (audio) {
            audio->jouerSon(IdSon::FinDuel, 1.15f);
        }
    }
    else {
        m_etat = EtatSquelette::Degat;
        m_animHurt.reinitialiser();
        if (audio) {
            audio->jouerSon(IdSon::ImpactEpeeChair, 1.15f);
        }
    }
}


void Squelette::appliquerEtatReseau(sf::Vector2f position, bool regardeADroite, int indexEtat, int pointsDeVie, int pointsDeVieMax, float dt) {
    m_position = position;
    m_regardeADroite = regardeADroite;
    m_pointsDeVieMax = std::max(1, pointsDeVieMax);
    if (pointsDeVie < m_pointsDeVie) {
        m_timerPauseTrainee = AppConstants::DELAI_PAUSE_TRAINEE_DEGAT;
    }
    m_pointsDeVie = std::max(0, pointsDeVie);
    mettreAJourBarreVie(dt);

    EtatSquelette nouvelEtat = static_cast<EtatSquelette>(indexEtat);
    if (m_etat != nouvelEtat) {
        m_etat = nouvelEtat;
        switch (m_etat) {
        case EtatSquelette::Invocation:
        case EtatSquelette::Parade:  m_animReact.reinitialiser();  break;
        case EtatSquelette::Marche:  m_animWalk.reinitialiser();   break;
        case EtatSquelette::Repos:   m_animIdle.reinitialiser();   break;
        case EtatSquelette::Attaque: m_animAttack.reinitialiser(); break;
        case EtatSquelette::Degat:   m_animHurt.reinitialiser();   break;
        case EtatSquelette::Mort:    m_animDeath.reinitialiser();  break;
        default: break;
        }
    }

    switch (m_etat) {
    case EtatSquelette::Invocation:
    case EtatSquelette::Parade:  m_animReact.mettreAJour(dt);  break;
    case EtatSquelette::Marche:  m_animWalk.mettreAJour(dt);   break;
    case EtatSquelette::Repos:   m_animIdle.mettreAJour(dt);   break;
    case EtatSquelette::Attaque: m_animAttack.mettreAJour(dt); break;
    case EtatSquelette::Degat:   m_animHurt.mettreAJour(dt);   break;
    case EtatSquelette::Mort:    m_animDeath.mettreAJour(dt);  break;
    default: break;
    }

    mettreAJourSprite();
}



void Squelette::tuerInstantane(GestionnaireAudio* audio) {
    if (!estVivant() && m_etat != EtatSquelette::Invocation) {
        return;
    }
    m_pointsDeVie = 0;
    m_etat = EtatSquelette::Mort;
    m_timerCadavre = 0.0f;
    m_animDeath.reinitialiser();
    if (audio) {
        audio->jouerSon(IdSon::FinDuel, 1.15f);
    }
}

sf::FloatRect Squelette::getHurtbox() const {
    if (!estVivant()) {
        return sf::FloatRect(0.0f, 0.0f, 0.0f, 0.0f);
    }

    float l = AppConstants::HURTBOX_SQUELETTE_LARGEUR;
    float h = AppConstants::HURTBOX_SQUELETTE_HAUTEUR;
    return sf::FloatRect(
        m_position.x - l / 2.0f,
        m_position.y - h,
        l,
        h
    );
}

sf::FloatRect Squelette::getHitboxAttaque() const {
    if (!aUneAttaqueActive()) {
        return sf::FloatRect(0.0f, 0.0f, 0.0f, 0.0f);
    }

    float l = AppConstants::HITBOX_ATTAQUE_SQUELETTE_LARGEUR;
    float h = AppConstants::HITBOX_ATTAQUE_SQUELETTE_HAUTEUR;
    float decalageX = m_regardeADroite ? (l * 0.5f + 10.0f) : -(l * 0.5f + 10.0f);
    float centreX = m_position.x + decalageX;

    return sf::FloatRect(
        centreX - l / 2.0f,
        m_position.y - h,
        l,
        h
    );
}

bool Squelette::aUneAttaqueActive() const {
    if (m_etat != EtatSquelette::Attaque || m_attaqueDejaTouchee) {
        return false;
    }
    std::size_t plan = m_animAttack.getIndexActuel();
    return plan >= 7 && plan <= 10;
}

void Squelette::marquerAttaqueCommeTouchee() {
    m_attaqueDejaTouchee = true;
}