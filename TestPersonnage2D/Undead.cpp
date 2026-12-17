#include "Undead.h"
#include "AppConstants.h"
#include <algorithm>
#include <cmath>

Undead::Undead()
    : Minion(
        AppConstants::PV_MAX_UNDEAD,
        AppConstants::OFFSET_BARRE_VIE_UNDEAD_Y,
        AppConstants::BARRE_VIE_UNDEAD_LARGEUR,
        AppConstants::BARRE_VIE_UNDEAD_HAUTEUR,
        sf::Color(185, 115, 255),
        sf::Color(225, 185, 255, 225)
    )
    , m_etat(EtatUndead::Termine)
    , m_cooldownAttaque(0.0f)
    , m_timerRepli(0.0f)
    , m_timerCadavre(0.0f)
    , m_attaqueDejaTouchee(false)
{
    m_position = sf::Vector2f(AppConstants::POSITION_DEPART_UNDEAD_X, AppConstants::POSITION_SOL_Y);
}

void Undead::calculerBasPixelsGrille(
    const std::string& cheminFichier,
    int colonnes,
    int lignes,
    int ligneCible,
    int nbPlans,
    std::vector<float>& outBasY)
{
    outBasY.clear();

    sf::Image img;
    if (!img.loadFromFile(cheminFichier) || colonnes <= 0 || lignes <= 0 || nbPlans <= 0) {
        return;
    }

    unsigned int largeurCase = img.getSize().x / static_cast<unsigned int>(colonnes);
    unsigned int hauteurCase = img.getSize().y / static_cast<unsigned int>(lignes);
    unsigned int debutY = static_cast<unsigned int>(ligneCible) * hauteurCase;
    unsigned int finY = debutY + hauteurCase;

    float dernierBasValide = static_cast<float>(hauteurCase) * 0.78f;

    for (int i = 0; i < nbPlans; ++i) {
        unsigned int debutX = static_cast<unsigned int>(i) * largeurCase;
        unsigned int finX = debutX + largeurCase;

        unsigned int maxY = 0;
        bool pixelTrouve = false;

        for (unsigned int y = debutY; y < finY; ++y) {
            for (unsigned int x = debutX; x < finX; ++x) {
                if (img.getPixel(x, y).a > 15) {
                    unsigned int localY = y - debutY;
                    if (localY > maxY) {
                        maxY = localY;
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
            outBasY.push_back(dernierBasValide);
        }
    }
}

bool Undead::initialiser(const sf::Font* police) {
    initialiserBase(police);

    if (!m_animIdle.chargerLigneGrille(
        AppConstants::CHEMIN_UNDEAD_SHEET,
        AppConstants::COLONNES_UNDEAD_SHEET,
        AppConstants::LIGNES_UNDEAD_SHEET,
        AppConstants::LIGNE_UNDEAD_IDLE,
        AppConstants::NB_PLANS_UNDEAD_IDLE,
        AppConstants::DUREE_PLAN_UNDEAD_IDLE,
        true)) {
        return false;
    }
    if (!m_animRun.chargerLigneGrille(
        AppConstants::CHEMIN_UNDEAD_SHEET,
        AppConstants::COLONNES_UNDEAD_SHEET,
        AppConstants::LIGNES_UNDEAD_SHEET,
        AppConstants::LIGNE_UNDEAD_RUN,
        AppConstants::NB_PLANS_UNDEAD_RUN,
        AppConstants::DUREE_PLAN_UNDEAD_RUN,
        true)) {
        return false;
    }
    if (!m_animAttack.chargerLigneGrille(
        AppConstants::CHEMIN_UNDEAD_SHEET,
        AppConstants::COLONNES_UNDEAD_SHEET,
        AppConstants::LIGNES_UNDEAD_SHEET,
        AppConstants::LIGNE_UNDEAD_ATTACK,
        AppConstants::NB_PLANS_UNDEAD_ATTACK,
        AppConstants::DUREE_PLAN_UNDEAD_ATTACK,
        false)) {
        return false;
    }
    if (!m_animHurt.chargerLigneGrille(
        AppConstants::CHEMIN_UNDEAD_SHEET,
        AppConstants::COLONNES_UNDEAD_SHEET,
        AppConstants::LIGNES_UNDEAD_SHEET,
        AppConstants::LIGNE_UNDEAD_HURT,
        AppConstants::NB_PLANS_UNDEAD_HURT,
        AppConstants::DUREE_PLAN_UNDEAD_HURT,
        false)) {
        return false;
    }
    if (!m_animDeath.chargerLigneGrille(
        AppConstants::CHEMIN_UNDEAD_SHEET,
        AppConstants::COLONNES_UNDEAD_SHEET,
        AppConstants::LIGNES_UNDEAD_SHEET,
        AppConstants::LIGNE_UNDEAD_DEATH,
        AppConstants::NB_PLANS_UNDEAD_DEATH,
        AppConstants::DUREE_PLAN_UNDEAD_DEATH,
        false)) {
        return false;
    }

    calculerBasPixelsGrille(
        AppConstants::CHEMIN_UNDEAD_SHEET,
        AppConstants::COLONNES_UNDEAD_SHEET,
        AppConstants::LIGNES_UNDEAD_SHEET,
        AppConstants::LIGNE_UNDEAD_IDLE,
        AppConstants::NB_PLANS_UNDEAD_IDLE,
        m_basIdleY
    );
    calculerBasPixelsGrille(
        AppConstants::CHEMIN_UNDEAD_SHEET,
        AppConstants::COLONNES_UNDEAD_SHEET,
        AppConstants::LIGNES_UNDEAD_SHEET,
        AppConstants::LIGNE_UNDEAD_RUN,
        AppConstants::NB_PLANS_UNDEAD_RUN,
        m_basRunY
    );
    calculerBasPixelsGrille(
        AppConstants::CHEMIN_UNDEAD_SHEET,
        AppConstants::COLONNES_UNDEAD_SHEET,
        AppConstants::LIGNES_UNDEAD_SHEET,
        AppConstants::LIGNE_UNDEAD_ATTACK,
        AppConstants::NB_PLANS_UNDEAD_ATTACK,
        m_basAttackY
    );
    calculerBasPixelsGrille(
        AppConstants::CHEMIN_UNDEAD_SHEET,
        AppConstants::COLONNES_UNDEAD_SHEET,
        AppConstants::LIGNES_UNDEAD_SHEET,
        AppConstants::LIGNE_UNDEAD_HURT,
        AppConstants::NB_PLANS_UNDEAD_HURT,
        m_basHurtY
    );
    calculerBasPixelsGrille(
        AppConstants::CHEMIN_UNDEAD_SHEET,
        AppConstants::COLONNES_UNDEAD_SHEET,
        AppConstants::LIGNES_UNDEAD_SHEET,
        AppConstants::LIGNE_UNDEAD_DEATH,
        AppConstants::NB_PLANS_UNDEAD_DEATH,
        m_basDeathY
    );

    mettreAJourSprite();
    return true;
}

void Undead::faireApparaitreA(sf::Vector2f positionSol, bool regardeADroite) {
    float demiLargeur = AppConstants::HURTBOX_UNDEAD_LARGEUR / 2.0f;
    float minX = demiLargeur + 20.0f;
    float maxX = static_cast<float>(AppConstants::LARGEUR_FENETRE) - demiLargeur - 20.0f;

    m_position = sf::Vector2f(std::clamp(positionSol.x, minX, maxX), std::min(positionSol.y, AppConstants::POSITION_SOL_Y));
    m_vitesse = sf::Vector2f(0.0f, 0.0f);
    m_surPlateforme = (m_position.y < AppConstants::POSITION_SOL_Y - 2.0f);
    m_etat = EtatUndead::Course;
    m_regardeADroite = regardeADroite;
    reinitialiserStatsVie();
    m_cooldownAttaque = 0.25f;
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

void Undead::mettreAJour(
    float dt,
    sf::Vector2f positionHero,
    bool heroEstMort,
    const std::vector<sf::FloatRect>& plateformes,
    GestionnaireParticules& /*particules*/,
    GestionnaireAudio* audio)
{
    if (m_etat == EtatUndead::Termine) {
        return;
    }

    mettreAJourBarreVie(dt);

    if (m_cooldownAttaque > 0.0f) {
        m_cooldownAttaque -= dt;
    }
    if (m_timerRepli > 0.0f) {
        m_timerRepli -= dt;
    }

    if (m_etat == EtatUndead::Mort) {
        m_vitesse.x = 0.0f;
        appliquerGraviteEtPlateformes(dt, plateformes);
        m_animDeath.mettreAJour(dt);
        if (m_animDeath.estTerminee()) {
            m_timerCadavre += dt;
            if (m_timerCadavre >= AppConstants::DUREE_CADAVRE_UNDEAD) {
                m_etat = EtatUndead::Termine;
            }
        }
        mettreAJourSprite();
        return;
    }

    if (m_etat == EtatUndead::Degat) {
        m_vitesse.x = 0.0f;
        appliquerGraviteEtPlateformes(dt, plateformes);
        m_animHurt.mettreAJour(dt);
        if (m_animHurt.estTerminee()) {
            m_etat = EtatUndead::Course;
            m_animRun.reinitialiser();
        }
        mettreAJourSprite();
        return;
    }

    if (m_etat == EtatUndead::Attaque) {
        std::size_t plan = m_animAttack.getIndexActuel();
        if (plan >= 8 && plan <= 10) {
            float dir = m_regardeADroite ? 1.0f : -1.0f;
            m_position.x += dir * (AppConstants::VITESSE_UNDEAD * 0.75f) * dt;
        }

        appliquerGraviteEtPlateformes(dt, plateformes);
        m_animAttack.mettreAJour(dt);
        if (m_animAttack.estTerminee()) {
            m_etat = EtatUndead::Course;
            m_cooldownAttaque = AppConstants::COOLDOWN_ATTAQUE_UNDEAD;
            m_timerRepli = 0.52f;
            m_animRun.reinitialiser();
        }
        mettreAJourSprite();
        return;
    }

    if (heroEstMort) {
        m_etat = EtatUndead::Repos;
        m_vitesse.x = 0.0f;
        appliquerGraviteEtPlateformes(dt, plateformes);
        m_animIdle.mettreAJour(dt);
        mettreAJourSprite();
        return;
    }

    float dx = positionHero.x - m_position.x;
    float distanceX = std::abs(dx);
    float diffY = std::abs(m_position.y - positionHero.y);

    // Léger recul tactique hit-and-run juste après un coup d'épée
    if (m_timerRepli > 0.0f && distanceX < 185.0f) {
        m_etat = EtatUndead::Course;
        bool fuirVersDroite = (dx < 0.0f);
        m_regardeADroite = fuirVersDroite;
        float dirFuite = fuirVersDroite ? 1.0f : -1.0f;
        m_vitesse.x = dirFuite * (AppConstants::VITESSE_UNDEAD * 1.10f);
        m_position.x += m_vitesse.x * dt;
        m_animRun.mettreAJour(dt);
    }
    else {
        m_regardeADroite = (dx >= 0.0f);

        if (distanceX <= AppConstants::DISTANCE_ATTAQUE_UNDEAD &&
            diffY < 75.0f &&
            m_cooldownAttaque <= 0.0f) {
            m_etat = EtatUndead::Attaque;
            m_vitesse.x = 0.0f;
            m_attaqueDejaTouchee = false;
            m_animAttack.reinitialiser();
            if (audio) {
                audio->jouerSon(IdSon::EpeeAttaque2, 1.15f);
            }
        }
        else if (distanceX > AppConstants::DISTANCE_ATTAQUE_UNDEAD * 0.72f) {
            m_etat = EtatUndead::Course;
            float dir = m_regardeADroite ? 1.0f : -1.0f;
            m_vitesse.x = dir * AppConstants::VITESSE_UNDEAD;
            m_position.x += m_vitesse.x * dt;
            m_animRun.mettreAJour(dt);
        }
        else {
            m_etat = EtatUndead::Repos;
            m_vitesse.x = 0.0f;
            m_animIdle.mettreAJour(dt);
        }
    }

    appliquerGraviteEtPlateformes(dt, plateformes);

    float demiLargeur = AppConstants::HURTBOX_UNDEAD_LARGEUR / 2.0f;
    m_position.x = std::clamp(
        m_position.x,
        demiLargeur + 10.0f,
        static_cast<float>(AppConstants::LARGEUR_FENETRE) - demiLargeur - 10.0f
    );

    mettreAJourSprite();
}

void Undead::mettreAJourSprite() {
    if (m_etat == EtatUndead::Termine) {
        return;
    }

    const Animation* animCourante = &m_animRun;
    const std::vector<float>* basCourants = &m_basRunY;

    switch (m_etat) {
    case EtatUndead::Repos:
        animCourante = &m_animIdle;
        basCourants = &m_basIdleY;
        break;
    case EtatUndead::Course:
        animCourante = &m_animRun;
        basCourants = &m_basRunY;
        break;
    case EtatUndead::Attaque:
        animCourante = &m_animAttack;
        basCourants = &m_basAttackY;
        break;
    case EtatUndead::Degat:
        animCourante = &m_animHurt;
        basCourants = &m_basHurtY;
        break;
    case EtatUndead::Mort:
        animCourante = &m_animDeath;
        basCourants = &m_basDeathY;
        break;
    case EtatUndead::Termine:
        return;
    }

    m_sprite.setTexture(animCourante->getTextureActuelle(), true);
    m_sprite.setTextureRect(animCourante->getRectActuel());

    sf::FloatRect limites = m_sprite.getLocalBounds();
    std::size_t idx = animCourante->getIndexActuel();
    float origineY = (idx < basCourants->size()) ? (*basCourants)[idx] : (limites.height * 0.78f);
    m_sprite.setOrigin(limites.width / 2.0f, origineY);

    // Les sprites originaux du NightBorne regardent vers la droite
    float echelleX = m_regardeADroite ? AppConstants::ECHELLE_UNDEAD : -AppConstants::ECHELLE_UNDEAD;
    m_sprite.setScale(echelleX, AppConstants::ECHELLE_UNDEAD);
    m_sprite.setPosition(m_position.x, m_position.y + AppConstants::OFFSET_SOL_UNDEAD_Y);
}

void Undead::dessiner(sf::RenderTarget& cible) const {
    if (m_etat == EtatUndead::Termine) {
        return;
    }
    cible.draw(m_sprite);
    dessinerBarreVie(cible, true);
}

void Undead::subirDegats(int degats, GestionnaireAudio* audio) {
    if (!estVivant()) {
        return;
    }

    m_pointsDeVie = std::max(0, m_pointsDeVie - degats);
    m_timerPauseTrainee = AppConstants::DELAI_PAUSE_TRAINEE_DEGAT;

    if (m_pointsDeVie == 0) {
        m_etat = EtatUndead::Mort;
        m_timerCadavre = 0.0f;
        m_animDeath.reinitialiser();
        if (audio) {
            audio->jouerSon(IdSon::ExplosionBouleDeFeu, 1.25f);
        }
    }
    else {
        m_etat = EtatUndead::Degat;
        m_animHurt.reinitialiser();
        if (audio) {
            audio->jouerSon(IdSon::ImpactEpeeChair, 1.20f);
        }
    }
}

void Undead::tuerInstantane(GestionnaireAudio* audio) {
    if (!estVivant()) {
        return;
    }
    m_pointsDeVie = 0;
    m_etat = EtatUndead::Mort;
    m_timerCadavre = 0.0f;
    m_animDeath.reinitialiser();
    if (audio) {
        audio->jouerSon(IdSon::ExplosionBouleDeFeu, 1.25f);
    }
}

sf::FloatRect Undead::getHurtbox() const {
    if (!estVivant()) {
        return sf::FloatRect(0.0f, 0.0f, 0.0f, 0.0f);
    }

    float l = AppConstants::HURTBOX_UNDEAD_LARGEUR;
    float h = AppConstants::HURTBOX_UNDEAD_HAUTEUR;
    return sf::FloatRect(
        m_position.x - l / 2.0f,
        m_position.y - h,
        l,
        h
    );
}

sf::FloatRect Undead::getHitboxAttaque() const {
    if (!aUneAttaqueActive()) {
        return sf::FloatRect(0.0f, 0.0f, 0.0f, 0.0f);
    }

    float l = AppConstants::HITBOX_ATTAQUE_UNDEAD_LARGEUR;
    float h = AppConstants::HITBOX_ATTAQUE_UNDEAD_HAUTEUR;
    float decalageX = m_regardeADroite ? (l * 0.5f + 12.0f) : -(l * 0.5f + 12.0f);
    float centreX = m_position.x + decalageX;

    return sf::FloatRect(
        centreX - l / 2.0f,
        m_position.y - h,
        l,
        h
    );
}

bool Undead::aUneAttaqueActive() const {
    if (m_etat != EtatUndead::Attaque || m_attaqueDejaTouchee) {
        return false;
    }
    std::size_t plan = m_animAttack.getIndexActuel();
    return plan >= 9 && plan <= 10;
}

void Undead::marquerAttaqueCommeTouchee() {
    m_attaqueDejaTouchee = true;
}

void Undead::appliquerEtatReseau(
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

    EtatUndead nouvelEtat = static_cast<EtatUndead>(indexEtat);
    if (m_etat != nouvelEtat) {
        m_etat = nouvelEtat;
        switch (m_etat) {
        case EtatUndead::Repos:   m_animIdle.reinitialiser();   break;
        case EtatUndead::Course:  m_animRun.reinitialiser();    break;
        case EtatUndead::Attaque: m_animAttack.reinitialiser(); break;
        case EtatUndead::Degat:   m_animHurt.reinitialiser();   break;
        case EtatUndead::Mort:    m_animDeath.reinitialiser();  break;
        default: break;
        }
    }

    switch (m_etat) {
    case EtatUndead::Repos:   m_animIdle.mettreAJour(dt);   break;
    case EtatUndead::Course:  m_animRun.mettreAJour(dt);    break;
    case EtatUndead::Attaque: m_animAttack.mettreAJour(dt); break;
    case EtatUndead::Degat:   m_animHurt.mettreAJour(dt);   break;
    case EtatUndead::Mort:    m_animDeath.mettreAJour(dt);  break;
    default: break;
    }

    mettreAJourSprite();
}