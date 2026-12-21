#include "Minotaure.h"
#include "AppConstants.h"
#include <algorithm>
#include <cmath>

namespace {
    constexpr int NB_PLANS_LIGNE_0_IDLE = 16;
    constexpr int NB_PLANS_LIGNE_1_MARCHE = 12;
    constexpr int NB_PLANS_LIGNE_2_ATTAQUE = 16;

    // Deux fenêtres de frappe actives pendant l'animation d'attaque
    constexpr int PREMIER_COUP_DEBUT = 4;
    constexpr int PREMIER_COUP_FIN = 5;
    constexpr int SECOND_COUP_DEBUT = 10;
    constexpr int SECOND_COUP_FIN = 11;

    constexpr float DUREE_PLAN_IDLE = 0.08f;
    constexpr float DUREE_PLAN_MARCHE = 0.07f;
    constexpr float DUREE_PLAN_ATTAQUE = 0.075f;
    constexpr float DUREE_DISPARITION_MORT = 0.45f;
    constexpr float COOLDOWN_ATTAQUE_MINOTAURE = 0.90f;

    constexpr float VITESSE_MINOTAURE = 92.0f;
    constexpr float PORTEE_DECLENCHEMENT_ATTAQUE = 92.0f;
    constexpr float ECHELLE_MINOTAURE = 0.85f;
    constexpr float OFFSET_SOL_MINOTAURE_Y = 15.0f;

    constexpr float HURTBOX_LARGEUR = 50.0f;
    constexpr float HURTBOX_HAUTEUR = 76.0f;
    constexpr float HITBOX_HACHE_LARGEUR = 94.0f;
    constexpr float HITBOX_HACHE_HAUTEUR = 74.0f;
    constexpr float HITBOX_HACHE_DECALAGE_X = 38.0f;

    constexpr int PV_MAX_MINOTAURE = 95;
    constexpr int DEGATS_COUP_1_MINOTAURE = 14;
    constexpr int DEGATS_COUP_2_MINOTAURE = 18;
}

Minotaure::Minotaure()
    : Minion(
        PV_MAX_MINOTAURE,
        100.0f,
        56.0f,
        7.0f,
        sf::Color(205, 75, 55),
        sf::Color(255, 190, 120, 220)
    )
    , m_etat(EtatMinotaure::Termine)
    , m_largeurFrame(288)
    , m_hauteurFrame(160)
    , m_frameActuelle(0)
    , m_timerFrame(0.0f)
    , m_timerMort(0.0f)
    , m_cooldownAttaque(0.0f)
    , m_premierCoupTouche(false)
    , m_secondCoupTouche(false)
{
    m_position = sf::Vector2f(0.0f, AppConstants::POSITION_SOL_Y);
}

bool Minotaure::initialiser(const sf::Font* police, GestionnaireSprites* sprites) {
    initialiserBase(police);

    const DefinitionSpriteIdleMinion defIdle = GestionnaireSprites::getDefinitionIdleMinion(TypeMinionAssignation::Minotaure);

    if (sprites != nullptr) {
        m_texture = sprites->obtenirTexture(defIdle.chemin);
    }
    else {
        static GestionnaireSprites cacheLocal;
        m_texture = cacheLocal.obtenirTexture(defIdle.chemin);
    }

    if (!m_texture) {
        return false;
    }

    sf::Vector2u taille = m_texture->getSize();
    m_largeurFrame = static_cast<int>(taille.x) / defIdle.colonnes;
    m_hauteurFrame = static_cast<int>(taille.y) / defIdle.lignes;

    m_sprite.setTexture(*m_texture, true);
    mettreAJourSprite();
    return true;
}

void Minotaure::faireApparaitreA(sf::Vector2f positionSol, bool regardeADroite) {
    float demiLargeur = HURTBOX_LARGEUR * 0.5f;
    float minX = demiLargeur + 20.0f;
    float maxX = static_cast<float>(AppConstants::LARGEUR_MONDE) - demiLargeur - 20.0f;

    m_position = sf::Vector2f(std::clamp(positionSol.x, minX, maxX), std::min(positionSol.y, AppConstants::POSITION_SOL_Y));
    m_vitesse = sf::Vector2f(0.0f, 0.0f);
    m_surPlateforme = (m_position.y < AppConstants::POSITION_SOL_Y - 2.0f);
    m_etat = EtatMinotaure::Repos;
    m_regardeADroite = regardeADroite;
    reinitialiserStatsVie();

    m_frameActuelle = 0;
    m_timerFrame = 0.0f;
    m_timerMort = 0.0f;
    m_cooldownAttaque = 0.25f;
    m_premierCoupTouche = false;
    m_secondCoupTouche = false;

    mettreAJourSprite();
}

int Minotaure::getIndexCoupActif() const {
    if (m_etat != EtatMinotaure::Attaque) {
        return 0;
    }
    if (m_frameActuelle >= PREMIER_COUP_DEBUT && m_frameActuelle <= PREMIER_COUP_FIN && !m_premierCoupTouche) {
        return 1;
    }
    if (m_frameActuelle >= SECOND_COUP_DEBUT && m_frameActuelle <= SECOND_COUP_FIN && !m_secondCoupTouche) {
        return 2;
    }
    return 0;
}

void Minotaure::mettreAJour(float dt, sf::Vector2f positionHero, bool heroEstMort,
    const std::vector<sf::FloatRect>& plateformes,
    GestionnaireParticules& particules, GestionnaireAudio* audio) {
    if (m_etat == EtatMinotaure::Termine) {
        return;
    }

    mettreAJourBarreVie(dt);

    if (m_cooldownAttaque > 0.0f) {
        m_cooldownAttaque = std::max(0.0f, m_cooldownAttaque - dt);
    }

    // Disparition progressive après la mort
    if (m_etat == EtatMinotaure::Mort) {
        m_vitesse.x = 0.0f;
        appliquerGraviteEtPlateformes(dt, plateformes);
        m_timerMort += dt;
        float progression = std::clamp(m_timerMort / DUREE_DISPARITION_MORT, 0.0f, 1.0f);
        sf::Uint8 alpha = static_cast<sf::Uint8>(255.0f * (1.0f - progression));
        m_sprite.setColor(sf::Color(255, 160, 160, alpha));

        if (m_timerMort >= DUREE_DISPARITION_MORT) {
            m_etat = EtatMinotaure::Termine;
        }
        return;
    }

    // Animation d'attaque (ligne 2 : 16 plans, 2 coups actifs)
    if (m_etat == EtatMinotaure::Attaque) {
        m_vitesse.x = 0.0f;
        appliquerGraviteEtPlateformes(dt, plateformes);

        m_timerFrame += dt;
        if (m_timerFrame >= DUREE_PLAN_ATTAQUE) {
            m_timerFrame = 0.0f;
            m_frameActuelle++;

            if (audio && (m_frameActuelle == PREMIER_COUP_DEBUT || m_frameActuelle == SECOND_COUP_DEBUT)) {
                audio->jouerSon(IdSon::PiqueChauveSouris, m_frameActuelle == PREMIER_COUP_DEBUT ? 0.72f : 0.62f);
            }

            if (m_frameActuelle >= NB_PLANS_LIGNE_2_ATTAQUE) {
                m_etat = EtatMinotaure::Repos;
                m_frameActuelle = 0;
                m_cooldownAttaque = COOLDOWN_ATTAQUE_MINOTAURE;
                m_premierCoupTouche = false;
                m_secondCoupTouche = false;
            }
        }
        mettreAJourSprite();
        return;
    }

    // Si le héros est mort, reste en animation Idle (ligne 0 : 16 plans)
    if (heroEstMort) {
        m_etat = EtatMinotaure::Repos;
        m_vitesse.x = 0.0f;
        appliquerGraviteEtPlateformes(dt, plateformes);

        m_timerFrame += dt;
        if (m_timerFrame >= DUREE_PLAN_IDLE) {
            m_timerFrame = 0.0f;
            m_frameActuelle = (m_frameActuelle + 1) % NB_PLANS_LIGNE_0_IDLE;
        }
        mettreAJourSprite();
        return;
    }

    float dx = positionHero.x - m_position.x;
    float distanceX = std::abs(dx);
    float diffY = std::abs(positionHero.y - m_position.y);

    // Déclenche le double coup de hache à portée
    if (distanceX <= PORTEE_DECLENCHEMENT_ATTAQUE && diffY <= 72.0f && m_cooldownAttaque <= 0.0f) {
        m_regardeADroite = (dx >= 0.0f);
        m_etat = EtatMinotaure::Attaque;
        m_frameActuelle = 0;
        m_timerFrame = 0.0f;
        m_premierCoupTouche = false;
        m_secondCoupTouche = false;
        mettreAJourSprite();
        return;
    }

    // Se rapproche du héros en marchant (ligne 1 : 12 plans)
    if (distanceX > PORTEE_DECLENCHEMENT_ATTAQUE * 0.85f) {
        m_etat = EtatMinotaure::Marche;
        m_regardeADroite = (dx >= 0.0f);
        float dir = m_regardeADroite ? 1.0f : -1.0f;
        m_vitesse.x = dir * VITESSE_MINOTAURE;
        m_position.x += m_vitesse.x * dt;

        appliquerGraviteEtPlateformes(dt, plateformes);

        float demiLargeur = HURTBOX_LARGEUR * 0.5f;
        m_position.x = std::clamp(m_position.x, demiLargeur + 10.0f, static_cast<float>(AppConstants::LARGEUR_MONDE) - demiLargeur - 10.0f);

        m_timerFrame += dt;
        if (m_timerFrame >= DUREE_PLAN_MARCHE) {
            m_timerFrame = 0.0f;
            m_frameActuelle = (m_frameActuelle + 1) % NB_PLANS_LIGNE_1_MARCHE;
        }
    }
    else {
        m_etat = EtatMinotaure::Repos;
        m_regardeADroite = (dx >= 0.0f);
        m_vitesse.x = 0.0f;
        appliquerGraviteEtPlateformes(dt, plateformes);

        m_timerFrame += dt;
        if (m_timerFrame >= DUREE_PLAN_IDLE) {
            m_timerFrame = 0.0f;
            m_frameActuelle = (m_frameActuelle + 1) % NB_PLANS_LIGNE_0_IDLE;
        }
    }

    mettreAJourSprite();
}

void Minotaure::appliquerEtatReseau(sf::Vector2f position, bool regardeADroite, int indexEtat, int pointsDeVie, int pointsDeVieMax, float dt) {
    m_position = position;
    m_regardeADroite = regardeADroite;
    m_pointsDeVieMax = std::max(1, pointsDeVieMax);
    if (pointsDeVie < m_pointsDeVie) {
        m_timerPauseTrainee = AppConstants::DELAI_PAUSE_TRAINEE_DEGAT;
    }
    m_pointsDeVie = std::max(0, pointsDeVie);
    mettreAJourBarreVie(dt);

    EtatMinotaure nouvelEtat = static_cast<EtatMinotaure>(indexEtat);
    if (m_etat != nouvelEtat) {
        m_etat = nouvelEtat;
        m_frameActuelle = 0;
        m_timerFrame = 0.0f;
    }

    mettreAJourSprite();
}

void Minotaure::mettreAJourSprite() {
    if (m_etat == EtatMinotaure::Termine || !m_texture) {
        return;
    }

    m_sprite.setTexture(*m_texture, true);

    int ligne = 0;
    int col = 0;
    if (m_etat == EtatMinotaure::Repos || m_etat == EtatMinotaure::Mort) {
        ligne = 0;
        col = m_frameActuelle % NB_PLANS_LIGNE_0_IDLE;
    }
    else if (m_etat == EtatMinotaure::Marche) {
        ligne = 1;
        col = m_frameActuelle % NB_PLANS_LIGNE_1_MARCHE;
    }
    else if (m_etat == EtatMinotaure::Attaque) {
        ligne = 2;
        col = std::clamp(m_frameActuelle, 0, NB_PLANS_LIGNE_2_ATTAQUE - 1);
    }

    m_sprite.setTextureRect(sf::IntRect(
        col * m_largeurFrame,
        ligne * m_hauteurFrame,
        m_largeurFrame,
        m_hauteurFrame
    ));

    m_sprite.setOrigin(static_cast<float>(m_largeurFrame) * 0.5f, static_cast<float>(m_hauteurFrame));
    // La spritesheet regarde naturellement vers la gauche : on inverse le signe
    float scaleX = m_regardeADroite ? -ECHELLE_MINOTAURE : ECHELLE_MINOTAURE;
    m_sprite.setScale(scaleX, ECHELLE_MINOTAURE);
    m_sprite.setPosition(m_position.x, m_position.y + OFFSET_SOL_MINOTAURE_Y);
}

void Minotaure::dessiner(sf::RenderTarget& cible) const {
    if (m_etat == EtatMinotaure::Termine) {
        return;
    }

    cible.draw(m_sprite);
    if (estVivant()) {
        dessinerBarreVie(cible, true);
    }
}

void Minotaure::subirDegats(int degats, GestionnaireAudio* audio) {
    if (!estVivant()) {
        return;
    }

    m_pointsDeVie = std::max(0, m_pointsDeVie - degats);
    m_timerPauseTrainee = AppConstants::DELAI_PAUSE_TRAINEE_DEGAT;

    if (m_pointsDeVie == 0) {
        m_etat = EtatMinotaure::Mort;
        m_timerMort = 0.0f;
        m_vitesse.x = 0.0f;
        if (audio) {
            audio->jouerSon(IdSon::FinDuel, 0.92f);
        }
    }
    else if (audio) {
        audio->jouerSon(IdSon::ImpactEpeeChair, 0.85f);
    }
}

void Minotaure::tuerInstantane(GestionnaireAudio* audio) {
    if (!estVivant()) {
        return;
    }
    m_pointsDeVie = 0;
    m_etat = EtatMinotaure::Mort;
    m_timerMort = 0.0f;
    m_vitesse.x = 0.0f;
    m_premierCoupTouche = true;
    m_secondCoupTouche = true;
    if (audio) {
        audio->jouerSon(IdSon::FinDuel, 1.0f);
    }
}

sf::FloatRect Minotaure::getHurtbox() const {
    if (!estVivant()) {
        return sf::FloatRect(0.0f, 0.0f, 0.0f, 0.0f);
    }
    return sf::FloatRect(
        m_position.x - HURTBOX_LARGEUR * 0.5f,
        m_position.y - HURTBOX_HAUTEUR,
        HURTBOX_LARGEUR,
        HURTBOX_HAUTEUR
    );
}

sf::FloatRect Minotaure::getHitboxAttaque() const {
    if (!aUneAttaqueActive()) {
        return sf::FloatRect(0.0f, 0.0f, 0.0f, 0.0f);
    }
    float decalageX = m_regardeADroite ? HITBOX_HACHE_DECALAGE_X : -HITBOX_HACHE_DECALAGE_X;
    float centreX = m_position.x + decalageX;
    return sf::FloatRect(
        centreX - HITBOX_HACHE_LARGEUR * 0.5f,
        m_position.y - HITBOX_HACHE_HAUTEUR,
        HITBOX_HACHE_LARGEUR,
        HITBOX_HACHE_HAUTEUR
    );
}

bool Minotaure::aUneAttaqueActive() const {
    return (getIndexCoupActif() != 0);
}

void Minotaure::marquerAttaqueCommeTouchee() {
    int coup = getIndexCoupActif();
    if (coup == 1) {
        m_premierCoupTouche = true;
    }
    else if (coup == 2) {
        m_secondCoupTouche = true;
    }
}

int Minotaure::getDegatsAttaque() const {
    return (getIndexCoupActif() == 2) ? DEGATS_COUP_2_MINOTAURE : DEGATS_COUP_1_MINOTAURE;
}