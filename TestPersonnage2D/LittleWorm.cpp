#include "LittleWorm.h"
#include "AppConstants.h"
#include <algorithm>
#include <cmath>

namespace {
    constexpr const char* CHEMIN_LITTLE_WORM_DROITE = "assets/Monsters/LittleWorm/Worm Sprite Sheet - Right.png";
    constexpr const char* CHEMIN_LITTLE_WORM_GAUCHE = "assets/Monsters/LittleWorm/Worm Sprite Sheet - Left.png";
    constexpr int COLONNES_GRILLE = 8;
    constexpr int LIGNES_GRILLE = 8;

    constexpr int NB_PLANS_LIGNE_0_IDLE = 8;
    constexpr int NB_PLANS_LIGNE_1_SAUT = 8;
    constexpr int NB_PLANS_LIGNE_2_CHARGE = 4;
    constexpr int NB_PLANS_LIGNE_3_EXPLOSION = 6;
    constexpr int NB_PLANS_LIGNE_4_TERRE_FRONT_FIXE = 1;
    constexpr int NB_PLANS_LIGNE_5_TERRE_BEHIND_FIXE = 1;
    constexpr int NB_PLANS_LIGNE_6_TERRE_FRONT = 4;
    constexpr int NB_PLANS_LIGNE_7_TERRE_BEHIND = 4;

    constexpr float DUREE_INVOCATION = 0.36f;
    constexpr float DUREE_SAUT = 0.56f;
    constexpr float DUREE_PLONGEE = 0.32f;
    constexpr float DUREE_SOUS_TERRE = 0.22f;
    constexpr float DUREE_PLAN_IDLE = 0.12f;
    constexpr float DUREE_PLAN_EXPLOSION = 0.08f;
    constexpr float DUREE_PLAN_TERRE = 0.08f;

    constexpr float DISTANCE_PAR_SAUT = 125.0f;
    constexpr float DISTANCE_SOUS_TERRE = 70.0f;
    constexpr float HAUTEUR_SAUT = 72.0f;
    constexpr float DISTANCE_DECLENCHEMENT_EXPLOSION = 58.0f;
    constexpr float ECHELLE_LITTLE_WORM = 2.4f;
    constexpr float OFFSET_SOL_LITTLE_WORM_Y = 8.0f;
    constexpr float HURTBOX_LARGEUR = 36.0f;
    constexpr float HURTBOX_HAUTEUR = 42.0f;
    constexpr float HITBOX_EXPLOSION_LARGEUR = 110.0f;
    constexpr float HITBOX_EXPLOSION_HAUTEUR = 90.0f;
    constexpr int PV_MAX_LITTLE_WORM = 35;
}

LittleWorm::LittleWorm()
    : Minion(
        PV_MAX_LITTLE_WORM,
        50.0f,
        44.0f,
        6.0f,
        sf::Color(115, 225, 90),
        sf::Color(180, 245, 140, 220)
    )
    , m_etat(EtatLittleWorm::Termine)
    , m_largeurFrame(32)
    , m_hauteurFrame(32)
    , m_posTerre(0.0f, AppConstants::POSITION_SOL_Y)
    , m_afficherTerre(false)
    , m_terreAnimee(false)
    , m_frameTerre(0)
    , m_timerFrameTerre(0.0f)
    , m_posDepartSaut(0.0f, AppConstants::POSITION_SOL_Y)
    , m_posCibleSaut(0.0f, AppConstants::POSITION_SOL_Y)
    , m_timerPhase(0.0f)
    , m_timerParticulesInvocation(0.0f)
    , m_frameActuelle(0)
    , m_timerFrame(0.0f)
    , m_attaqueDejaTouchee(false)
    , m_explosionDeclenchee(false)
{
    m_position = sf::Vector2f(0.0f, AppConstants::POSITION_SOL_Y);
}

bool LittleWorm::initialiser(const sf::Font* police, GestionnaireSprites* sprites) {
    initialiserBase(police);

    const DefinitionSpriteIdleMinion defIdle = GestionnaireSprites::getDefinitionIdleMinion(TypeMinionAssignation::LittleWorm);

    if (sprites != nullptr) {
        m_textureDroite = sprites->obtenirTexture(defIdle.chemin);
        m_textureGauche = sprites->obtenirTexture(CHEMIN_LITTLE_WORM_GAUCHE);
    }
    else {
        static GestionnaireSprites cacheLocal;
        m_textureDroite = cacheLocal.obtenirTexture(defIdle.chemin);
        m_textureGauche = cacheLocal.obtenirTexture(CHEMIN_LITTLE_WORM_GAUCHE);
    }

    if (!m_textureDroite || !m_textureGauche) {
        return false;
    }

    sf::Vector2u taille = m_textureDroite->getSize();
    m_largeurFrame = static_cast<int>(taille.x) / defIdle.colonnes;
    m_hauteurFrame = static_cast<int>(taille.y) / defIdle.lignes;

    mettreAJourSprite();
    mettreAJourSpritesTerre();
    return true;
}

void LittleWorm::invoquerA(sf::Vector2f positionSol, bool regardeADroite) {
    float demiLargeur = HURTBOX_LARGEUR * 0.5f;
    float minX = demiLargeur + 20.0f;
    float maxX = static_cast<float>(AppConstants::LARGEUR_MONDE) - demiLargeur - 20.0f;

    float x = std::clamp(positionSol.x, minX, maxX);
    float y = std::min(positionSol.y, AppConstants::POSITION_SOL_Y);

    m_position = sf::Vector2f(x, y);
    m_posTerre = m_position;
    m_posDepartSaut = m_position;
    m_posCibleSaut = m_position;
    m_vitesse = sf::Vector2f(0.0f, 0.0f);
    m_surPlateforme = (y < AppConstants::POSITION_SOL_Y - 2.0f);

    m_etat = EtatLittleWorm::Invocation;
    m_regardeADroite = regardeADroite;
    reinitialiserStatsVie();

    m_afficherTerre = true;
    m_terreAnimee = true;
    m_frameTerre = 0;
    m_timerFrameTerre = 0.0f;

    m_frameActuelle = 0;
    m_timerFrame = 0.0f;
    m_timerPhase = DUREE_INVOCATION;
    m_timerParticulesInvocation = 0.0f;
    m_attaqueDejaTouchee = false;
    m_explosionDeclenchee = false;

    mettreAJourSprite();
    mettreAJourSpritesTerre();
}

void LittleWorm::preparerProchainSaut(sf::Vector2f positionHero, const std::vector<sf::FloatRect>& plateformes) {
    float dx = positionHero.x - m_position.x;
    m_regardeADroite = (dx >= 0.0f);
    float dir = m_regardeADroite ? 1.0f : -1.0f;
    float dist = std::min(std::abs(dx), DISTANCE_PAR_SAUT);

    float minX = HURTBOX_LARGEUR * 0.5f + 20.0f;
    float maxX = static_cast<float>(AppConstants::LARGEUR_MONDE) - HURTBOX_LARGEUR * 0.5f - 20.0f;

    m_posDepartSaut = sf::Vector2f(m_position.x, m_posTerre.y);
    float cibleX = std::clamp(m_posDepartSaut.x + dir * dist, minX, maxX);
    float cibleY = AppConstants::POSITION_SOL_Y;

    // Si une plateforme est sous le point d'atterrissage, le ver atterrit dessus
    for (const auto& plat : plateformes) {
        if (cibleX >= plat.left && cibleX <= plat.left + plat.width &&
            std::abs(m_posDepartSaut.y - plat.top) <= 12.0f) {
            cibleY = plat.top;
            break;
        }
    }

    m_posCibleSaut = sf::Vector2f(cibleX, cibleY);
    m_etat = EtatLittleWorm::Saut;
    m_timerPhase = 0.0f;
    m_frameActuelle = 0;

    // Le monticule reste figé au point de départ pendant l'émergence
    m_posTerre = m_posDepartSaut;
    m_afficherTerre = true;
    m_terreAnimee = false;
}

void LittleWorm::declencherExplosion(GestionnaireParticules& particules, GestionnaireAudio* audio) {
    if (m_explosionDeclenchee) {
        return;
    }
    m_explosionDeclenchee = true;
    m_etat = EtatLittleWorm::Explosion;
    m_frameActuelle = 0;
    m_timerFrame = 0.0f;
    m_vitesse.x = 0.0f;
    m_afficherTerre = false;

    // Nuage vaporeux toxique de poison (bouffées vertes étagées)
    particules.emettreInvocationSlime(sf::Vector2f(m_position.x, m_position.y - 8.0f), 1.0f);
    particules.emettreInvocationSlime(sf::Vector2f(m_position.x - 16.0f, m_position.y - 24.0f), 1.0f);
    particules.emettreInvocationSlime(sf::Vector2f(m_position.x + 16.0f, m_position.y - 24.0f), 1.0f);
    particules.emettreInvocationSlime(sf::Vector2f(m_position.x, m_position.y - 40.0f), 0.9f);

    if (audio) {
        audio->jouerSon(IdSon::ExplosionBouleDeFeu, 0.85f);
    }
}

void LittleWorm::mettreAJour(float dt, sf::Vector2f positionHero, bool heroEstMort,
    const std::vector<sf::FloatRect>& plateformes,
    GestionnaireParticules& particules, GestionnaireAudio* audio) {
    if (m_etat == EtatLittleWorm::Termine) {
        return;
    }

    mettreAJourBarreVie(dt);

    // 1. Apparition du monticule de terre (lignes 6 et 7 animées)
    if (m_etat == EtatLittleWorm::Invocation) {
        m_timerPhase -= dt;
        m_timerFrameTerre += dt;
        m_timerParticulesInvocation -= dt;

        if (m_timerFrameTerre >= DUREE_PLAN_TERRE) {
            m_timerFrameTerre = 0.0f;
            if (m_frameTerre < NB_PLANS_LIGNE_6_TERRE_FRONT - 1) {
                m_frameTerre++;
            }
        }

        if (m_timerParticulesInvocation <= 0.0f) {
            float progression = 1.0f - std::clamp(m_timerPhase / DUREE_INVOCATION, 0.0f, 1.0f);
            particules.emettreInvocationSlime(m_posTerre, progression * 0.6f);
            m_timerParticulesInvocation = 0.06f;
        }

        mettreAJourSpritesTerre();

        if (m_timerPhase <= 0.0f) {
            if (heroEstMort) {
                m_etat = EtatLittleWorm::Repos;
                m_frameActuelle = 0;
                m_terreAnimee = false;
                m_afficherTerre = true;
            }
            else {
                preparerProchainSaut(positionHero, plateformes);
            }
            mettreAJourSprite();
            mettreAJourSpritesTerre();
        }
        return;
    }

    // 2. Explosion toxique (ligne 3 : 6 plans)
    if (m_etat == EtatLittleWorm::Explosion) {
        m_vitesse.x = 0.0f;
        appliquerGraviteEtPlateformes(dt, plateformes);

        m_timerParticulesInvocation -= dt;
        if (m_timerParticulesInvocation <= 0.0f && m_frameActuelle <= 4) {
            particules.emettreInvocationSlime(sf::Vector2f(m_position.x, m_position.y - 22.0f), 0.75f);
            m_timerParticulesInvocation = 0.07f;
        }

        m_timerFrame += dt;
        if (m_timerFrame >= DUREE_PLAN_EXPLOSION) {
            m_timerFrame = 0.0f;
            m_frameActuelle++;
            if (m_frameActuelle >= NB_PLANS_LIGNE_3_EXPLOSION) {
                m_etat = EtatLittleWorm::Termine;
                return;
            }
        }
        mettreAJourSprite();
        return;
    }

    // 3. Repos si le héros est mort (monticule fixe sous lui, ligne 0 Idle)
    if (heroEstMort) {
        m_etat = EtatLittleWorm::Repos;
        m_posTerre = m_position;
        m_afficherTerre = true;
        m_terreAnimee = false;
        m_timerFrame += dt;
        if (m_timerFrame >= DUREE_PLAN_IDLE) {
            m_timerFrame = 0.0f;
            m_frameActuelle = (m_frameActuelle + 1) % NB_PLANS_LIGNE_0_IDLE;
        }
        mettreAJourSprite();
        mettreAJourSpritesTerre();
        return;
    }

    // 4. Émergence + saut en arc parabolique (ligne 1, plans 0 -> 4)
    if (m_etat == EtatLittleWorm::Saut) {
        m_timerPhase += dt;
        float t = std::clamp(m_timerPhase / DUREE_SAUT, 0.0f, 1.0f);

        // Arc parabolique entre posDepart et posCible
        float x = m_posDepartSaut.x + (m_posCibleSaut.x - m_posDepartSaut.x) * t;
        float yBase = m_posDepartSaut.y + (m_posCibleSaut.y - m_posDepartSaut.y) * t;
        float yArc = -4.0f * HAUTEUR_SAUT * t * (1.0f - t);
        m_position = sf::Vector2f(x, yBase + yArc);

        // Le monticule de départ reste sur place au début puis disparaît quand le ver est en l'air
        m_afficherTerre = (t < 0.32f);
        m_terreAnimee = false;

        // Plans 0 à 4 de la ligne 1 (émergence -> vol -> début de descente)
        m_frameActuelle = std::min(4, static_cast<int>(t * 5.0f));

        // Explosion immédiate au contact en plein saut
        float distanceX = std::abs(positionHero.x - m_position.x);
        float diffY = std::abs(positionHero.y - m_position.y);
        if (distanceX <= DISTANCE_DECLENCHEMENT_EXPLOSION && diffY <= 60.0f) {
            declencherExplosion(particules, audio);
            mettreAJourSprite();
            return;
        }

        if (t >= 1.0f) {
            m_position = m_posCibleSaut;
            float distSol = std::abs(positionHero.x - m_position.x);
            if (distSol <= DISTANCE_DECLENCHEMENT_EXPLOSION * 1.15f && std::abs(positionHero.y - m_position.y) <= 60.0f) {
                declencherExplosion(particules, audio);
            }
            else {
                // Transition vers la plongée : un nouveau monticule apparaît à l'atterrissage
                m_etat = EtatLittleWorm::Plongee;
                m_timerPhase = 0.0f;
                m_posTerre = m_posCibleSaut;
                m_afficherTerre = true;
                m_terreAnimee = true;
                m_frameTerre = 0;
                m_timerFrameTerre = 0.0f;
            }
        }

        mettreAJourSprite();
        mettreAJourSpritesTerre();
        return;
    }

    // 5. Plongée dans le sol (ligne 1, plans 5 -> 7) + nouveau monticule qui s'ouvre
    if (m_etat == EtatLittleWorm::Plongee) {
        m_timerPhase += dt;
        float t = std::clamp(m_timerPhase / DUREE_PLONGEE, 0.0f, 1.0f);

        m_frameActuelle = std::min(NB_PLANS_LIGNE_1_SAUT - 1, 5 + static_cast<int>(t * 3.0f));

        m_timerFrameTerre += dt;
        if (m_timerFrameTerre >= DUREE_PLAN_TERRE) {
            m_timerFrameTerre = 0.0f;
            if (m_frameTerre < NB_PLANS_LIGNE_6_TERRE_FRONT - 1) {
                m_frameTerre++;
            }
        }

        if (t >= 1.0f) {
            // Le ver et le monticule disparaissent brièvement sous terre
            m_etat = EtatLittleWorm::SousTerre;
            m_timerPhase = DUREE_SOUS_TERRE;
            m_afficherTerre = false;
        }

        mettreAJourSprite();
        mettreAJourSpritesTerre();
        return;
    }

    // 6. Bref déplacement sous terre avant de réapparaître un brin plus loin
    if (m_etat == EtatLittleWorm::SousTerre) {
        m_timerPhase -= dt;
        if (m_timerPhase <= 0.0f) {
            float dx = positionHero.x - m_position.x;
            m_regardeADroite = (dx >= 0.0f);
            float dir = m_regardeADroite ? 1.0f : -1.0f;
            float dist = std::min(std::abs(dx), DISTANCE_SOUS_TERRE);

            float minX = HURTBOX_LARGEUR * 0.5f + 20.0f;
            float maxX = static_cast<float>(AppConstants::LARGEUR_MONDE) - HURTBOX_LARGEUR * 0.5f - 20.0f;

            // Si le ver était sur une plateforme, rester borné à cette plateforme
            for (const auto& plat : plateformes) {
                if (std::abs(m_position.y - plat.top) <= 12.0f &&
                    m_position.x >= plat.left - 10.0f && m_position.x <= plat.left + plat.width + 10.0f) {
                    minX = plat.left + HURTBOX_LARGEUR * 0.5f + 10.0f;
                    maxX = plat.left + plat.width - HURTBOX_LARGEUR * 0.5f - 10.0f;
                    break;
                }
            }

            m_position.x = std::clamp(m_position.x + dir * dist, minX, maxX);

            m_etat = EtatLittleWorm::Invocation;
            m_posTerre = m_position;
            m_afficherTerre = true;
            m_terreAnimee = true;
            m_frameTerre = 0;
            m_timerFrameTerre = 0.0f;
            m_timerPhase = DUREE_INVOCATION;
            mettreAJourSpritesTerre();
        }
    }
}

void LittleWorm::appliquerEtatReseau(sf::Vector2f position, bool regardeADroite, int indexEtat, int pointsDeVie, int pointsDeVieMax, float dt) {
    m_position = position;
    m_regardeADroite = regardeADroite;
    m_pointsDeVieMax = std::max(1, pointsDeVieMax);
    if (pointsDeVie < m_pointsDeVie) {
        m_timerPauseTrainee = AppConstants::DELAI_PAUSE_TRAINEE_DEGAT;
    }
    m_pointsDeVie = std::max(0, pointsDeVie);
    mettreAJourBarreVie(dt);

    EtatLittleWorm nouvelEtat = static_cast<EtatLittleWorm>(indexEtat);
    if (m_etat != nouvelEtat) {
        m_etat = nouvelEtat;
        m_frameActuelle = 0;
        m_timerFrame = 0.0f;
    }

    mettreAJourSprite();
    mettreAJourSpritesTerre();
}

void LittleWorm::mettreAJourSprite() {
    if (m_etat == EtatLittleWorm::Invocation || m_etat == EtatLittleWorm::SousTerre || m_etat == EtatLittleWorm::Termine) {
        return;
    }

    const sf::Texture* texPtr = m_regardeADroite ? m_textureDroite : m_textureGauche;
    if (!texPtr) {
        return;
    }
    const sf::Texture& tex = *texPtr;
    m_sprite.setTexture(tex, true);

    int ligne = 0;
    int col = 0;
    if (m_etat == EtatLittleWorm::Repos) {
        ligne = 0;
        col = m_frameActuelle % NB_PLANS_LIGNE_0_IDLE;
    }
    else if (m_etat == EtatLittleWorm::Saut || m_etat == EtatLittleWorm::Plongee) {
        ligne = 1;
        col = std::clamp(m_frameActuelle, 0, NB_PLANS_LIGNE_1_SAUT - 1);
    }
    else if (m_etat == EtatLittleWorm::Explosion) {
        ligne = 3;
        col = std::min(m_frameActuelle, NB_PLANS_LIGNE_3_EXPLOSION - 1);
    }

    m_sprite.setTextureRect(sf::IntRect(
        col * m_largeurFrame,
        ligne * m_hauteurFrame,
        m_largeurFrame,
        m_hauteurFrame
    ));

    m_sprite.setOrigin(static_cast<float>(m_largeurFrame) * 0.5f, static_cast<float>(m_hauteurFrame));
    m_sprite.setScale(ECHELLE_LITTLE_WORM, ECHELLE_LITTLE_WORM);
    m_sprite.setPosition(m_position.x, m_position.y + OFFSET_SOL_LITTLE_WORM_Y);
}

void LittleWorm::mettreAJourSpritesTerre() {
    if (!m_afficherTerre) {
        return;
    }

    const sf::Texture* texPtr = m_regardeADroite ? m_textureDroite : m_textureGauche;
    if (!texPtr) {
        return;
    }
    const sf::Texture& tex = *texPtr;

    int ligneFront = m_terreAnimee ? 6 : 4;
    int colFront = m_terreAnimee ? std::min(m_frameTerre, NB_PLANS_LIGNE_6_TERRE_FRONT - 1) : 0;
    int ligneBehind = m_terreAnimee ? 7 : 5;
    int colBehind = m_terreAnimee ? std::min(m_frameTerre, NB_PLANS_LIGNE_7_TERRE_BEHIND - 1) : 0;

    m_spriteTerreFront.setTexture(tex, true);
    m_spriteTerreFront.setTextureRect(sf::IntRect(
        colFront * m_largeurFrame,
        ligneFront * m_hauteurFrame,
        m_largeurFrame,
        m_hauteurFrame
    ));
    m_spriteTerreFront.setOrigin(static_cast<float>(m_largeurFrame) * 0.5f, static_cast<float>(m_hauteurFrame));
    m_spriteTerreFront.setScale(ECHELLE_LITTLE_WORM, ECHELLE_LITTLE_WORM);
    m_spriteTerreFront.setPosition(m_posTerre.x, m_posTerre.y + OFFSET_SOL_LITTLE_WORM_Y);

    m_spriteTerreBehind.setTexture(tex, true);
    m_spriteTerreBehind.setTextureRect(sf::IntRect(
        colBehind * m_largeurFrame,
        ligneBehind * m_hauteurFrame,
        m_largeurFrame,
        m_hauteurFrame
    ));
    m_spriteTerreBehind.setOrigin(static_cast<float>(m_largeurFrame) * 0.5f, static_cast<float>(m_hauteurFrame));
    m_spriteTerreBehind.setScale(ECHELLE_LITTLE_WORM, ECHELLE_LITTLE_WORM);
    m_spriteTerreBehind.setPosition(m_posTerre.x, m_posTerre.y + OFFSET_SOL_LITTLE_WORM_Y);
}

void LittleWorm::dessiner(sf::RenderTarget& cible) const {
    if (m_etat == EtatLittleWorm::Termine || m_etat == EtatLittleWorm::SousTerre) {
        return;
    }

    if (m_afficherTerre) {
        cible.draw(m_spriteTerreBehind);
    }

    if (m_etat != EtatLittleWorm::Invocation) {
        cible.draw(m_sprite);
    }

    if (m_afficherTerre) {
        cible.draw(m_spriteTerreFront);
    }

    if (m_etat != EtatLittleWorm::Invocation) {
        dessinerBarreVie(cible, true);
    }
}

void LittleWorm::subirDegats(int degats, GestionnaireAudio* audio) {
    if (!estVivant()) {
        return;
    }

    m_pointsDeVie = std::max(0, m_pointsDeVie - degats);
    m_timerPauseTrainee = AppConstants::DELAI_PAUSE_TRAINEE_DEGAT;

    if (m_pointsDeVie == 0) {
        m_etat = EtatLittleWorm::Explosion;
        m_frameActuelle = 0;
        m_timerFrame = 0.0f;
        m_explosionDeclenchee = true;
        m_afficherTerre = false;
        if (audio) {
            audio->jouerSon(IdSon::ExplosionBouleDeFeu, 0.90f);
        }
    }
    else if (audio) {
        audio->jouerSon(IdSon::ImpactEpeeChair, 1.25f);
    }
}

void LittleWorm::tuerInstantane(GestionnaireAudio* audio) {
    if (!estVivant() && m_etat != EtatLittleWorm::Invocation && m_etat != EtatLittleWorm::SousTerre) {
        return;
    }
    m_pointsDeVie = 0;
    m_etat = EtatLittleWorm::Explosion;
    m_frameActuelle = 0;
    m_timerFrame = 0.0f;
    m_explosionDeclenchee = true;
    m_attaqueDejaTouchee = true;
    m_afficherTerre = false;
    if (audio) {
        audio->jouerSon(IdSon::FinDuel, 1.25f);
    }
}

sf::FloatRect LittleWorm::getHurtbox() const {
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

sf::FloatRect LittleWorm::getHitboxAttaque() const {
    if (!aUneAttaqueActive()) {
        return sf::FloatRect(0.0f, 0.0f, 0.0f, 0.0f);
    }
    return sf::FloatRect(
        m_position.x - HITBOX_EXPLOSION_LARGEUR * 0.5f,
        m_position.y - HITBOX_EXPLOSION_HAUTEUR,
        HITBOX_EXPLOSION_LARGEUR,
        HITBOX_EXPLOSION_HAUTEUR
    );
}

bool LittleWorm::aUneAttaqueActive() const {
    return (m_etat == EtatLittleWorm::Explosion && !m_attaqueDejaTouchee && m_frameActuelle >= 1 && m_frameActuelle <= 4);
}

void LittleWorm::marquerAttaqueCommeTouchee() {
    m_attaqueDejaTouchee = true;
}