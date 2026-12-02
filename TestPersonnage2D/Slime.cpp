#include "Slime.h"
#include "AppConstants.h"
#include <algorithm>
#include <cmath>

Slime::Slime()
    : m_police(nullptr),
    m_position(AppConstants::POSITION_DEPART_SLIME_X, AppConstants::POSITION_SOL_Y),
    m_vitesse(0.0f, 0.0f),
    m_etat(EtatSlime::Termine),
    m_regardeADroite(false),
    m_pointsDeVie(AppConstants::PV_MAX_SLIME),
    m_pointsDeVieMax(AppConstants::PV_MAX_SLIME),
    m_vieAfficheeRetard(static_cast<float>(AppConstants::PV_MAX_SLIME)),
    m_timerPauseTrainee(0.0f),
    m_timerInvocation(0.0f),
    m_timerParticulesInvocation(0.0f),
    m_cooldownAttaque(0.0f),
    m_timerCadavre(0.0f),
    m_attaqueDejaTouchee(false)
{
}

bool Slime::initialiser(const sf::Font* police) {
    m_police = police;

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

    m_position = sf::Vector2f(std::clamp(positionSol.x, minX, maxX), AppConstants::POSITION_SOL_Y);
    m_vitesse = sf::Vector2f(0.0f, 0.0f);
    m_etat = EtatSlime::Invocation;
    m_regardeADroite = regardeADroite;
    m_pointsDeVie = m_pointsDeVieMax;
    m_vieAfficheeRetard = static_cast<float>(m_pointsDeVieMax);
    m_timerPauseTrainee = 0.0f;
    m_timerInvocation = AppConstants::DUREE_INVOCATION_SLIME;
    m_timerParticulesInvocation = 0.0f;
    m_cooldownAttaque = 0.25f;
    m_timerCadavre = 0.0f;
    m_attaqueDejaTouchee = false;

    m_animIdle.reinitialiser();
    m_animWalk.reinitialiser();
    m_animAttack.reinitialiser();
    m_animHurt.reinitialiser();
    m_animDeath.reinitialiser();
    mettreAJourSprite();
}

void Slime::mettreAJourBarreVie(float dt) {
    float vieActuelle = static_cast<float>(m_pointsDeVie);
    if (m_vieAfficheeRetard < vieActuelle) {
        m_vieAfficheeRetard = vieActuelle;
        m_timerPauseTrainee = 0.0f;
        return;
    }

    if (m_vieAfficheeRetard > vieActuelle) {
        if (m_timerPauseTrainee > 0.0f) {
            m_timerPauseTrainee = std::max(0.0f, m_timerPauseTrainee - dt);
        }
        else {
            m_vieAfficheeRetard = std::max(
                vieActuelle,
                m_vieAfficheeRetard - AppConstants::VITESSE_FONTE_TRAINEE_DEGAT * dt
            );
        }
    }
}

void Slime::dessinerBarreVie(sf::RenderTarget& cible) const {
    if (!estVivant() || m_pointsDeVieMax <= 0) {
        return;
    }

    float largeur = AppConstants::BARRE_VIE_SLIME_LARGEUR;
    float hauteur = AppConstants::BARRE_VIE_SLIME_HAUTEUR;
    float x = m_position.x - largeur / 2.0f;
    float y = m_position.y - AppConstants::OFFSET_BARRE_VIE_SLIME_Y;

    sf::RectangleShape fond(sf::Vector2f(largeur + 2.0f, hauteur + 2.0f));
    fond.setPosition(x - 1.0f, y - 1.0f);
    fond.setFillColor(sf::Color(10, 10, 14, 210));
    fond.setOutlineColor(sf::Color(145, 235, 145, 220));
    fond.setOutlineThickness(1.0f);
    cible.draw(fond);

    float ratioRetard = std::clamp(m_vieAfficheeRetard / static_cast<float>(m_pointsDeVieMax), 0.0f, 1.0f);
    if (ratioRetard > 0.0f) {
        sf::RectangleShape barreRouge(sf::Vector2f(largeur * ratioRetard, hauteur));
        barreRouge.setPosition(x, y);
        barreRouge.setFillColor(sf::Color(220, 50, 50, 235));
        cible.draw(barreRouge);
    }

    float ratioActuel = std::clamp(static_cast<float>(m_pointsDeVie) / static_cast<float>(m_pointsDeVieMax), 0.0f, 1.0f);
    if (ratioActuel > 0.0f) {
        sf::RectangleShape barreVie(sf::Vector2f(largeur * ratioActuel, hauteur));
        barreVie.setPosition(x, y);
        barreVie.setFillColor(sf::Color(85, 225, 105));
        cible.draw(barreVie);
    }

    if (m_police != nullptr) {
        sf::Text textePv(std::to_string(m_pointsDeVie), *m_police, 11);
        textePv.setStyle(sf::Text::Bold);
        textePv.setFillColor(sf::Color(245, 250, 245));
        sf::FloatRect rect = textePv.getLocalBounds();
        textePv.setPosition(m_position.x - rect.width / 2.0f, y - 14.0f);
        cible.draw(textePv);
    }
}

void Slime::mettreAJour(float dt, sf::Vector2f positionHero, bool heroEstMort,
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

    // Gestion de la mort et de la disparition après fonte
    if (m_etat == EtatSlime::Mort) {
        m_vitesse = sf::Vector2f(0.0f, 0.0f);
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
        // Légère glissade vers l'avant pendant l'élan (plans 7 à 12)
        std::size_t plan = m_animAttack.getIndexActuel();
        if (plan >= 7 && plan <= 12) {
            float dir = m_regardeADroite ? 1.0f : -1.0f;
            m_position.x += dir * (AppConstants::VITESSE_SLIME * 0.70f) * dt;
        }

        m_animAttack.mettreAJour(dt);
        if (m_animAttack.estTerminee()) {
            m_etat = EtatSlime::Marche;
            m_cooldownAttaque = AppConstants::COOLDOWN_ATTAQUE_SLIME;
            m_animWalk.reinitialiser();
        }
        mettreAJourSprite();
        return;
    }

    // Dès qu'il est invoqué, le Slime fonce directement vers le héros
    if (heroEstMort) {
        m_etat = EtatSlime::Repos;
        m_vitesse.x = 0.0f;
        m_animIdle.mettreAJour(dt);
        mettreAJourSprite();
        return;
    }

    float dx = positionHero.x - m_position.x;
    float distanceX = std::abs(dx);
    float hauteurHeroAuDessusSol = AppConstants::POSITION_SOL_Y - positionHero.y;

    m_regardeADroite = (dx >= 0.0f);

    if (distanceX <= AppConstants::DISTANCE_ATTAQUE_SLIME &&
        hauteurHeroAuDessusSol < 80.0f &&
        m_cooldownAttaque <= 0.0f) {
        m_etat = EtatSlime::Attaque;
        m_vitesse.x = 0.0f;
        m_attaqueDejaTouchee = false;
        m_animAttack.reinitialiser();
        if (audio) {
            audio->jouerSon(IdSon::PiqueChauveSouris);
        }
    }
    else if (distanceX > AppConstants::DISTANCE_ATTAQUE_SLIME * 0.78f) {
        m_etat = EtatSlime::Marche;
        float dir = m_regardeADroite ? 1.0f : -1.0f;
        m_vitesse.x = dir * AppConstants::VITESSE_SLIME;
        m_position.x += m_vitesse.x * dt;
        m_animWalk.mettreAJour(dt);
    }
    else {
        m_etat = EtatSlime::Repos;
        m_vitesse.x = 0.0f;
        m_animIdle.mettreAJour(dt);
    }

    // Limites horizontales de l'arène
    float demiLargeur = AppConstants::HURTBOX_SLIME_LARGEUR / 2.0f;
    m_position.x = std::clamp(m_position.x, demiLargeur + 10.0f, static_cast<float>(AppConstants::LARGEUR_FENETRE) - demiLargeur - 10.0f);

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

    // Sur les planches du Slime (128x128), le sprite regarde naturellement vers la droite
    float echelleX = m_regardeADroite ? AppConstants::ECHELLE_SLIME : -AppConstants::ECHELLE_SLIME;
    m_sprite.setScale(echelleX, AppConstants::ECHELLE_SLIME);
    m_sprite.setPosition(m_position.x, m_position.y + AppConstants::OFFSET_SOL_SLIME_Y);
}

void Slime::dessiner(sf::RenderTarget& cible) const {
    if (m_etat == EtatSlime::Invocation || m_etat == EtatSlime::Termine) {
        return;
    }
    cible.draw(m_sprite);
    dessinerBarreVie(cible);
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