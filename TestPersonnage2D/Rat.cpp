#include "Rat.h"
#include "AppConstants.h"
#include "GestionnaireSprites.h"
#include <algorithm>
#include <cmath>

Rat::Rat()
    : Minion(
        AppConstants::PV_MAX_RAT,
        AppConstants::OFFSET_BARRE_VIE_RAT_Y,
        AppConstants::BARRE_VIE_RAT_LARGEUR,
        AppConstants::BARRE_VIE_RAT_HAUTEUR,
        sf::Color(225, 115, 115),
        sf::Color(220, 175, 155, 220)
    )
    , m_etat(EtatRat::Termine)
    , m_cooldownAttaque(0.0f)
    , m_timerRepli(0.0f)
    , m_timerCadavre(0.0f)
    , m_attaqueDejaTouchee(false)
{
    m_position = sf::Vector2f(AppConstants::POSITION_DEPART_RAT_X, AppConstants::POSITION_SOL_Y);
}



void Rat::calculerBasPixelsVisibles(const std::string& cheminFichier, int nbPlans, std::vector<float>& outBasY) {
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

bool Rat::initialiser(const sf::Font* police) {
    initialiserBase(police);

    const DefinitionSpriteIdleMinion defIdle = GestionnaireSprites::getDefinitionIdleMinion(TypeMinionAssignation::Rat);
    if (!GestionnaireSprites::chargerAnimationIdleMinion(m_animIdle, TypeMinionAssignation::Rat)) {
        return false;
    }
    if (!m_animRun.chargerPlanche(AppConstants::CHEMIN_RAT_RUN, AppConstants::NB_PLANS_RAT_RUN, AppConstants::DUREE_PLAN_RAT_RUN, true)) {
        return false;
    }
    if (!m_animAttack.chargerPlanche(AppConstants::CHEMIN_RAT_ATTACK, AppConstants::NB_PLANS_RAT_ATTACK, AppConstants::DUREE_PLAN_RAT_ATTACK, false)) {
        return false;
    }
    if (!m_animHurt.chargerPlanche(AppConstants::CHEMIN_RAT_HURT, AppConstants::NB_PLANS_RAT_HURT, AppConstants::DUREE_PLAN_RAT_HURT, false)) {
        return false;
    }
    if (!m_animDeath.chargerPlanche(AppConstants::CHEMIN_RAT_DEATH, AppConstants::NB_PLANS_RAT_DEATH, AppConstants::DUREE_PLAN_RAT_DEATH, false)) {
        return false;
    }

    calculerBasPixelsVisibles(defIdle.chemin, defIdle.nbPlans, m_basIdleY);
    calculerBasPixelsVisibles(AppConstants::CHEMIN_RAT_RUN, AppConstants::NB_PLANS_RAT_RUN, m_basRunY);
    calculerBasPixelsVisibles(AppConstants::CHEMIN_RAT_ATTACK, AppConstants::NB_PLANS_RAT_ATTACK, m_basAttackY);
    calculerBasPixelsVisibles(AppConstants::CHEMIN_RAT_HURT, AppConstants::NB_PLANS_RAT_HURT, m_basHurtY);
    calculerBasPixelsVisibles(AppConstants::CHEMIN_RAT_DEATH, AppConstants::NB_PLANS_RAT_DEATH, m_basDeathY);

    mettreAJourSprite();
    return true;
}

void Rat::faireApparaitreA(sf::Vector2f positionSol, bool regardeADroite) {
    float demiLargeur = AppConstants::HURTBOX_RAT_LARGEUR / 2.0f;
    float minX = demiLargeur + 20.0f;
    float maxX = static_cast<float>(AppConstants::LARGEUR_MONDE) - demiLargeur - 20.0f;

    m_position = sf::Vector2f(std::clamp(positionSol.x, minX, maxX), std::min(positionSol.y, AppConstants::POSITION_SOL_Y));
    m_vitesse = sf::Vector2f(0.0f, 0.0f);
    m_surPlateforme = (m_position.y < AppConstants::POSITION_SOL_Y - 2.0f);
    m_etat = EtatRat::Course;
    m_regardeADroite = regardeADroite;
    reinitialiserStatsVie();
    m_cooldownAttaque = 0.20f;
    m_timerRepli = 0.0f;
    m_timerCadavre = 0.0f;
    m_attaqueDejaTouchee = false;

    m_animIdle.reinitialiser();
    m_animRun.reinitialiser();
    m_animAttack.reinitialiser();
    m_animHurt.reinitialiser();
    m_animDeath.reinitialiser();
    mettreAJourSprite();
}

void Rat::mettreAJour(float dt, sf::Vector2f positionHero, bool heroEstMort,
    const std::vector<sf::FloatRect>& plateformes,
    GestionnaireParticules& /*particules*/, GestionnaireAudio* audio) {
    if (m_etat == EtatRat::Termine) {
        return;
    }

    mettreAJourBarreVie(dt);

    if (m_cooldownAttaque > 0.0f) {
        m_cooldownAttaque -= dt;
    }
    if (m_timerRepli > 0.0f) {
        m_timerRepli -= dt;
    }

    if (m_etat == EtatRat::Mort) {
        m_vitesse.x = 0.0f;
        appliquerGraviteEtPlateformes(dt, plateformes);
        m_animDeath.mettreAJour(dt);
        if (m_animDeath.estTerminee()) {
            m_timerCadavre += dt;
            if (m_timerCadavre >= AppConstants::DUREE_CADAVRE_RAT) {
                m_etat = EtatRat::Termine;
            }
        }
        mettreAJourSprite();
        return;
    }

    if (m_etat == EtatRat::Degat) {
        m_vitesse.x = 0.0f;
        appliquerGraviteEtPlateformes(dt, plateformes);
        m_animHurt.mettreAJour(dt);
        if (m_animHurt.estTerminee()) {
            m_etat = EtatRat::Course;
            m_animRun.reinitialiser();
        }
        mettreAJourSprite();
        return;
    }

    if (m_etat == EtatRat::Attaque) {
        std::size_t plan = m_animAttack.getIndexActuel();
        if (plan >= 2 && plan <= 6) {
            float dir = m_regardeADroite ? 1.0f : -1.0f;
            m_position.x += dir * (AppConstants::VITESSE_RAT * 0.85f) * dt;
        }

        appliquerGraviteEtPlateformes(dt, plateformes);
        m_animAttack.mettreAJour(dt);
        if (m_animAttack.estTerminee()) {
            m_etat = EtatRat::Course;
            m_cooldownAttaque = AppConstants::COOLDOWN_ATTAQUE_RAT;
            m_timerRepli = 0.58f;
            m_animRun.reinitialiser();
        }
        mettreAJourSprite();
        return;
    }

    if (heroEstMort) {
        m_etat = EtatRat::Repos;
        m_vitesse.x = 0.0f;
        appliquerGraviteEtPlateformes(dt, plateformes);
        m_animIdle.mettreAJour(dt);
        mettreAJourSprite();
        return;
    }

    float dx = positionHero.x - m_position.x;
    float distanceX = std::abs(dx);
    float diffY = std::abs(m_position.y - positionHero.y);

    // Phase de repli hit-and-run juste après une morsure
    if (m_timerRepli > 0.0f && distanceX < 195.0f) {
        m_etat = EtatRat::Course;
        bool fuirVersDroite = (dx < 0.0f);
        m_regardeADroite = fuirVersDroite;
        float dirFuite = fuirVersDroite ? 1.0f : -1.0f;
        m_vitesse.x = dirFuite * (AppConstants::VITESSE_RAT * 1.15f);
        m_position.x += m_vitesse.x * dt;
        m_animRun.mettreAJour(dt);
    }
    else {
        m_regardeADroite = (dx >= 0.0f);

        if (distanceX <= AppConstants::DISTANCE_ATTAQUE_RAT &&
            diffY < 70.0f &&
            m_cooldownAttaque <= 0.0f) {
            m_etat = EtatRat::Attaque;
            m_vitesse.x = 0.0f;
            m_attaqueDejaTouchee = false;
            m_animAttack.reinitialiser();
            if (audio) {
                audio->jouerSon(IdSon::PiqueChauveSouris, 1.25f);
            }
        }
        else if (distanceX > AppConstants::DISTANCE_ATTAQUE_RAT * 0.72f) {
            m_etat = EtatRat::Course;
            float dir = m_regardeADroite ? 1.0f : -1.0f;
            m_vitesse.x = dir * AppConstants::VITESSE_RAT;
            m_position.x += m_vitesse.x * dt;
            m_animRun.mettreAJour(dt);
        }
        else {
            m_etat = EtatRat::Repos;
            m_vitesse.x = 0.0f;
            m_animIdle.mettreAJour(dt);
        }
    }

    appliquerGraviteEtPlateformes(dt, plateformes);

    float demiLargeur = AppConstants::HURTBOX_RAT_LARGEUR / 2.0f;
    m_position.x = std::clamp(m_position.x, demiLargeur + 10.0f, static_cast<float>(AppConstants::LARGEUR_MONDE) - demiLargeur - 10.0f);

    mettreAJourSprite();
}


void Rat::mettreAJourSprite() {
    if (m_etat == EtatRat::Termine) {
        return;
    }

    const Animation* animCourante = &m_animRun;
    const std::vector<float>* basCourants = &m_basRunY;
    switch (m_etat) {
    case EtatRat::Repos:
        animCourante = &m_animIdle;
        basCourants = &m_basIdleY;
        break;
    case EtatRat::Course:
        animCourante = &m_animRun;
        basCourants = &m_basRunY;
        break;
    case EtatRat::Attaque:
        animCourante = &m_animAttack;
        basCourants = &m_basAttackY;
        break;
    case EtatRat::Degat:
        animCourante = &m_animHurt;
        basCourants = &m_basHurtY;
        break;
    case EtatRat::Mort:
        animCourante = &m_animDeath;
        basCourants = &m_basDeathY;
        break;
    case EtatRat::Termine:
        return;
    }

    m_sprite.setTexture(animCourante->getTextureActuelle(), true);
    m_sprite.setTextureRect(animCourante->getRectActuel());

    sf::FloatRect limites = m_sprite.getLocalBounds();
    std::size_t idx = animCourante->getIndexActuel();
    float origineY = (idx < basCourants->size()) ? (*basCourants)[idx] : limites.height;
    m_sprite.setOrigin(limites.width / 2.0f, origineY);

    // Les sprites originaux du Rat regardent vers la droite
    float echelleX = m_regardeADroite ? AppConstants::ECHELLE_RAT : -AppConstants::ECHELLE_RAT;
    m_sprite.setScale(echelleX, AppConstants::ECHELLE_RAT);
    m_sprite.setPosition(m_position.x, m_position.y + AppConstants::OFFSET_SOL_RAT_Y);
}

void Rat::dessiner(sf::RenderTarget& cible) const {
    if (m_etat == EtatRat::Termine) {
        return;
    }
    cible.draw(m_sprite);
    dessinerBarreVie(cible, true);
}

void Rat::subirDegats(int degats, GestionnaireAudio* audio) {
    if (!estVivant()) {
        return;
    }

    m_pointsDeVie = std::max(0, m_pointsDeVie - degats);
    m_timerPauseTrainee = AppConstants::DELAI_PAUSE_TRAINEE_DEGAT;

    if (m_pointsDeVie == 0) {
        m_etat = EtatRat::Mort;
        m_timerCadavre = 0.0f;
        m_animDeath.reinitialiser();
        if (audio) {
            audio->jouerSon(IdSon::FinDuel, 1.30f);
        }
    }
    else {
        m_etat = EtatRat::Degat;
        m_animHurt.reinitialiser();
        if (audio) {
            audio->jouerSon(IdSon::ImpactEpeeChair, 1.28f);
        }
    }
}

void Rat::tuerInstantane(GestionnaireAudio* audio) {
    if (!estVivant()) {
        return;
    }
    m_pointsDeVie = 0;
    m_etat = EtatRat::Mort;
    m_timerCadavre = 0.0f;
    m_animDeath.reinitialiser();
    if (audio) {
        audio->jouerSon(IdSon::FinDuel, 1.30f);
    }
}

sf::FloatRect Rat::getHurtbox() const {
    if (!estVivant()) {
        return sf::FloatRect(0.0f, 0.0f, 0.0f, 0.0f);
    }

    float l = AppConstants::HURTBOX_RAT_LARGEUR;
    float h = AppConstants::HURTBOX_RAT_HAUTEUR;
    return sf::FloatRect(
        m_position.x - l / 2.0f,
        m_position.y - h,
        l,
        h
    );
}

sf::FloatRect Rat::getHitboxAttaque() const {
    if (!aUneAttaqueActive()) {
        return sf::FloatRect(0.0f, 0.0f, 0.0f, 0.0f);
    }

    float l = AppConstants::HITBOX_ATTAQUE_RAT_LARGEUR;
    float h = AppConstants::HITBOX_ATTAQUE_RAT_HAUTEUR;
    float decalageX = m_regardeADroite ? (l * 0.5f + 10.0f) : -(l * 0.5f + 10.0f);
    float centreX = m_position.x + decalageX;

    return sf::FloatRect(
        centreX - l / 2.0f,
        m_position.y - h,
        l,
        h
    );
}

bool Rat::aUneAttaqueActive() const {
    if (m_etat != EtatRat::Attaque || m_attaqueDejaTouchee) {
        return false;
    }
    std::size_t plan = m_animAttack.getIndexActuel();
    return plan >= 3 && plan <= 6;
}

void Rat::marquerAttaqueCommeTouchee() {
    m_attaqueDejaTouchee = true;
}



void Rat::appliquerEtatReseau(sf::Vector2f position, bool regardeADroite, int indexEtat, int pointsDeVie, int pointsDeVieMax, float dt) {
    m_position = position;
    m_regardeADroite = regardeADroite;
    m_pointsDeVieMax = std::max(1, pointsDeVieMax);
    if (pointsDeVie < m_pointsDeVie) {
        m_timerPauseTrainee = AppConstants::DELAI_PAUSE_TRAINEE_DEGAT;
    }
    m_pointsDeVie = std::max(0, pointsDeVie);
    mettreAJourBarreVie(dt);

    EtatRat nouvelEtat = static_cast<EtatRat>(indexEtat);
    if (m_etat != nouvelEtat) {
        m_etat = nouvelEtat;
        switch (m_etat) {
        case EtatRat::Repos:   m_animIdle.reinitialiser();   break;
        case EtatRat::Course:  m_animRun.reinitialiser();    break;
        case EtatRat::Attaque: m_animAttack.reinitialiser(); break;
        case EtatRat::Degat:   m_animHurt.reinitialiser();   break;
        case EtatRat::Mort:    m_animDeath.reinitialiser();  break;
        default: break;
        }
    }

    switch (m_etat) {
    case EtatRat::Repos:   m_animIdle.mettreAJour(dt);   break;
    case EtatRat::Course:  m_animRun.mettreAJour(dt);    break;
    case EtatRat::Attaque: m_animAttack.mettreAJour(dt); break;
    case EtatRat::Degat:   m_animHurt.mettreAJour(dt);   break;
    case EtatRat::Mort:    m_animDeath.mettreAJour(dt);  break;
    default: break;
    }

    mettreAJourSprite();
}