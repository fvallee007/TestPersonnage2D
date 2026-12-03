#include "Personnage.h"
#include "AppConstants.h"
#include <algorithm>
#include <cmath>
#include <string>

Personnage::Personnage()
    : m_etat(EtatPersonnage::Idle)
    , m_position(AppConstants::POSITION_DEPART_HERO_X, AppConstants::POSITION_SOL_Y)
    , m_velocite(0.0f, 0.0f)
    , m_estAuSol(true)
    , m_surPlateforme(false)
    , m_regardeADroite(true)
    , m_pointsDeVie(AppConstants::PV_MAX_HERO)
    , m_pointsDeVieMax(AppConstants::PV_MAX_HERO)
    , m_vieAfficheeRetard(static_cast<float>(AppConstants::PV_MAX_HERO))
    , m_timerPauseTrainee(0.0f)
    , m_timerSansActionSoin(0.0f)
    , m_accumulateurRegenPv(0.0f)
    , m_endurance(AppConstants::ENDURANCE_MAX_HERO)
    , m_enduranceMax(AppConstants::ENDURANCE_MAX_HERO)
    , m_enduranceAfficheeRetard(AppConstants::ENDURANCE_MAX_HERO)
    , m_timerPauseTraineeEndurance(0.0f)
    , m_timerRegenEndurance(0.0f)
    , m_courseEpuisee(false)
    , m_timerCooldownRoulade(0.0f)
    , m_timerStun(0.0f)
    , m_coupDejaPorte(false)
    , m_rouladeDejaImpactee(false)
    , m_timerNomAttaque(0.0f)
{
}

bool Personnage::initialiser(const sf::Font& police) {
    m_police = police;

    m_texteNomAttaque.setFont(m_police);
    m_texteNomAttaque.setCharacterSize(15);
    m_texteNomAttaque.setStyle(sf::Text::Bold);

    if (!m_animIdle.charger(AppConstants::CHEMIN_IDLE, AppConstants::NB_PLANS_IDLE, AppConstants::DUREE_PLAN_IDLE, true)) {
        return false;
    }

    if (!m_animRun.charger(AppConstants::CHEMIN_RUN, AppConstants::NB_PLANS_RUN, AppConstants::DUREE_PLAN_MARCHE, true)) {
        return false;
    }

    if (!m_animJump.charger(AppConstants::CHEMIN_JUMP, AppConstants::NB_PLANS_JUMP, AppConstants::DUREE_PLAN_JUMP, false)) {
        return false;
    }

    if (!m_animRoll.charger(AppConstants::CHEMIN_ROLL, AppConstants::NB_PLANS_ROLL, AppConstants::DUREE_PLAN_ROLL, false)) {
        return false;
    }

    if (!m_animAttack1.charger(AppConstants::CHEMIN_ATTACK1, AppConstants::NB_PLANS_ATTACK1, AppConstants::DUREE_PLAN_ATTACK1, false)) {
        return false;
    }

    if (!m_animAttack2.charger(AppConstants::CHEMIN_ATTACK2, AppConstants::NB_PLANS_ATTACK2, AppConstants::DUREE_PLAN_ATTACK2, false)) {
        return false;
    }

    if (!m_animAttack3.charger(AppConstants::CHEMIN_ATTACK3, AppConstants::NB_PLANS_ATTACK3, AppConstants::DUREE_PLAN_ATTACK3, false)) {
        return false;
    }

    if (!m_animBlock.charger(AppConstants::CHEMIN_BLOCK, AppConstants::NB_PLANS_BLOCK, AppConstants::DUREE_PLAN_BLOCK, false)) {
        return false;
    }

    if (!m_animBlockIdle.charger(AppConstants::CHEMIN_BLOCK_IDLE, AppConstants::NB_PLANS_BLOCK_IDLE, AppConstants::DUREE_PLAN_BLOCK_IDLE, true)) {
        return false;
    }

    if (!m_animHurt.charger(AppConstants::CHEMIN_HURT, AppConstants::NB_PLANS_HURT, AppConstants::DUREE_PLAN_HURT, false)) {
        return false;
    }

    if (!m_animDeath.charger(AppConstants::CHEMIN_DEATH, AppConstants::NB_PLANS_DEATH, AppConstants::DUREE_PLAN_DEATH, false)) {
        return false;
    }

    mettreAJourSprite();
    return true;
}

void Personnage::reinitialiserCombat() {
    m_pointsDeVie = m_pointsDeVieMax;
    m_vieAfficheeRetard = static_cast<float>(m_pointsDeVieMax);
    m_timerPauseTrainee = 0.0f;
    m_timerSansActionSoin = 0.0f;
    m_accumulateurRegenPv = 0.0f;

    m_endurance = m_enduranceMax;
    m_enduranceAfficheeRetard = m_enduranceMax;
    m_timerPauseTraineeEndurance = 0.0f;
    m_timerRegenEndurance = 0.0f;
    m_courseEpuisee = false;

    m_timerCooldownRoulade = 0.0f;
    m_timerStun = 0.0f;
    m_position = sf::Vector2f(AppConstants::POSITION_DEPART_HERO_X, AppConstants::POSITION_SOL_Y);
    m_velocite = sf::Vector2f(0.0f, 0.0f);
    m_estAuSol = true;
    m_surPlateforme = false;
    m_regardeADroite = true;
    m_coupDejaPorte = false;
    m_rouladeDejaImpactee = false;
    m_degatsFlottants.clear();
    m_timerNomAttaque = 0.0f;
    changerEtat(EtatPersonnage::Idle);
    mettreAJourSprite();
}

void Personnage::changerEtat(EtatPersonnage nouvelEtat) {
    if (m_etat == nouvelEtat) {
        return;
    }

    m_etat = nouvelEtat;

    switch (m_etat) {
    case EtatPersonnage::Idle:      m_animIdle.reinitialiser();      break;
    case EtatPersonnage::Walk:
    case EtatPersonnage::Run:       m_animRun.reinitialiser();       break;
    case EtatPersonnage::Jump:      m_animJump.reinitialiser();      break;
    case EtatPersonnage::Roll:      m_animRoll.reinitialiser();      break;
    case EtatPersonnage::Attack1:   m_animAttack1.reinitialiser();   break;
    case EtatPersonnage::Attack2:   m_animAttack2.reinitialiser();   break;
    case EtatPersonnage::Attack3:   m_animAttack3.reinitialiser();   break;
    case EtatPersonnage::Block:     m_animBlock.reinitialiser();     break;
    case EtatPersonnage::BlockIdle: m_animBlockIdle.reinitialiser(); break;
    case EtatPersonnage::Hurt:      m_animHurt.reinitialiser();      break;
    case EtatPersonnage::Death:     m_animDeath.reinitialiser();     break;
    }
}

void Personnage::ajouterTexteDegatFlottant(int degats, bool estBloque, bool estCritique) {
    TexteDegatFlottant item;
    item.texte.setFont(m_police);
    item.texte.setStyle(sf::Text::Bold);

    if (estBloque) {
        item.texte.setCharacterSize(16);
        item.texte.setFillColor(sf::Color(115, 205, 255));
        item.texte.setString("BLOQUE");
    }
    else {
        item.texte.setCharacterSize(estCritique ? 22 : 18);
        item.texte.setFillColor(estCritique ? sf::Color(255, 220, 75) : sf::Color(255, 85, 85));
        item.texte.setString("-" + std::to_string(degats));
    }

    sf::FloatRect bounds = item.texte.getLocalBounds();
    item.texte.setOrigin(bounds.width / 2.0f, bounds.height / 2.0f);
    item.texte.setPosition(m_position.x, m_position.y - AppConstants::OFFSET_BARRE_VIE_HERO_Y - 22.0f);
    item.tempsRestant = AppConstants::DUREE_AFFICHAGE_DEGAT_FLOTTANT;

    m_degatsFlottants.push_back(std::move(item));
}

void Personnage::afficherNomAttaque(const std::string& nom, const sf::Color& couleur) {
    m_texteNomAttaque.setString(nom);
    m_texteNomAttaque.setFillColor(couleur);
    sf::FloatRect bounds = m_texteNomAttaque.getLocalBounds();
    m_texteNomAttaque.setOrigin(bounds.width / 2.0f, bounds.height / 2.0f);
    m_texteNomAttaque.setPosition(m_position.x, m_position.y - AppConstants::OFFSET_BARRE_VIE_HERO_Y - 40.0f);
    m_timerNomAttaque = AppConstants::DUREE_AFFICHAGE_NOM_ATTAQUE;
}

bool Personnage::sauter() {
    if (m_etat == EtatPersonnage::Death || m_timerStun > 0.0f) {
        return false;
    }

    if (m_estAuSol && m_etat != EtatPersonnage::Roll) {
        m_velocite.y = AppConstants::FORCE_SAUT;
        m_estAuSol = false;
        m_surPlateforme = false;
        changerEtat(EtatPersonnage::Jump);
        return true;
    }

    return false;
}

void Personnage::rouler(const GestionnaireManette& manette, SourceControle source) {
    if (m_etat == EtatPersonnage::Death || m_timerStun > 0.0f || m_timerCooldownRoulade > 0.0f) {
        return;
    }

    if (!m_estAuSol || m_etat == EtatPersonnage::Roll) {
        return;
    }

    if (m_endurance < AppConstants::COUT_ENDURANCE_ROULADE) {
        afficherNomAttaque("ENDURANCE INSUFFISANTE", sf::Color(255, 130, 110));
        return;
    }

    bool clavierAutorise = (source != SourceControle::ManetteUniquement);
    bool manetteAutorisee = (source != SourceControle::ClavierUniquement);

    bool gauche = (clavierAutorise && (sf::Keyboard::isKeyPressed(sf::Keyboard::Left) || sf::Keyboard::isKeyPressed(sf::Keyboard::A)))
        || (manetteAutorisee && manette.estGaucheMaintenu());
    bool droite = (clavierAutorise && (sf::Keyboard::isKeyPressed(sf::Keyboard::Right) || sf::Keyboard::isKeyPressed(sf::Keyboard::D)))
        || (manetteAutorisee && manette.estDroiteMaintenu());

    if (gauche) {
        m_regardeADroite = false;
    }
    else if (droite) {
        m_regardeADroite = true;
    }

    m_endurance = std::max(0.0f, m_endurance - AppConstants::COUT_ENDURANCE_ROULADE);
    m_timerPauseTraineeEndurance = AppConstants::DELAI_PAUSE_TRAINEE_ENDURANCE;
    m_timerRegenEndurance = AppConstants::DELAI_REGEN_ENDURANCE;
    m_timerSansActionSoin = 0.0f;

    m_timerCooldownRoulade = AppConstants::COOLDOWN_ROULADE;
    m_rouladeDejaImpactee = false;
    m_velocite.x = m_regardeADroite ? AppConstants::VITESSE_ROULADE : -AppConstants::VITESSE_ROULADE;
    afficherNomAttaque("ROULADE D'ESQUIVE", sf::Color(135, 225, 255));
    changerEtat(EtatPersonnage::Roll);
}

void Personnage::attaquer(int numeroAttaque) {
    if (m_etat == EtatPersonnage::Death || m_timerStun > 0.0f) {
        return;
    }

    if (m_etat == EtatPersonnage::Attack1 || m_etat == EtatPersonnage::Attack2 ||
        m_etat == EtatPersonnage::Attack3 || m_etat == EtatPersonnage::Hurt ||
        m_etat == EtatPersonnage::Roll) {
        return;
    }

    float coutEndurance = AppConstants::COUT_ENDURANCE_ATTAQUE1;
    if (numeroAttaque == 2) {
        coutEndurance = AppConstants::COUT_ENDURANCE_ATTAQUE2;
    }
    else if (numeroAttaque == 3) {
        coutEndurance = AppConstants::COUT_ENDURANCE_ATTAQUE3;
    }

    if (m_endurance < coutEndurance) {
        afficherNomAttaque("ENDURANCE INSUFFISANTE", sf::Color(255, 130, 110));
        return;
    }

    m_endurance = std::max(0.0f, m_endurance - coutEndurance);
    m_timerPauseTraineeEndurance = AppConstants::DELAI_PAUSE_TRAINEE_ENDURANCE;
    m_timerRegenEndurance = AppConstants::DELAI_REGEN_ENDURANCE;
    m_timerSansActionSoin = 0.0f;

    m_coupDejaPorte = false;

    if (numeroAttaque == 1) {
        afficherNomAttaque("FRAPPE RAPIDE", sf::Color(225, 235, 255));
        changerEtat(EtatPersonnage::Attack1);
    }
    else if (numeroAttaque == 2) {
        afficherNomAttaque("ENTAILLE LARGE", sf::Color(150, 220, 255));
        changerEtat(EtatPersonnage::Attack2);
    }
    else {
        afficherNomAttaque("COUP BRISANT !", sf::Color(255, 215, 95));
        changerEtat(EtatPersonnage::Attack3);
    }
}

bool Personnage::recevoirImpactProjectile(bool vientDeLaDroite, int degats) {
    if (m_etat == EtatPersonnage::Death || m_etat == EtatPersonnage::Roll) {
        return false;
    }

    bool enGarde = (m_etat == EtatPersonnage::Block || m_etat == EtatPersonnage::BlockIdle);
    bool faceAuProjectile = (vientDeLaDroite && m_regardeADroite) || (!vientDeLaDroite && !m_regardeADroite);

    // Le bouclier bloque l'attaque uniquement si le chevalier fait face au projectile
    if (enGarde && faceAuProjectile) {
        float directionRecul = vientDeLaDroite ? -1.0f : 1.0f;
        m_position.x = std::clamp(m_position.x + directionRecul * AppConstants::RECUL_PARADE_HERO, 60.0f, static_cast<float>(AppConstants::LARGEUR_FENETRE) - 60.0f);
        ajouterTexteDegatFlottant(0, true);
        changerEtat(EtatPersonnage::Block);
        return false;
    }

    // Dégâts encaissés : le chevalier se retourne vers la menace et subit un recul
    m_regardeADroite = vientDeLaDroite;
    float directionRecul = vientDeLaDroite ? -1.0f : 1.0f;
    m_position.x = std::clamp(m_position.x + directionRecul * AppConstants::RECUL_IMPACT_HERO, 60.0f, static_cast<float>(AppConstants::LARGEUR_FENETRE) - 60.0f);
    subirDegat(degats);
    return true;
}

bool Personnage::recevoirOndePsychique(float sourceX, int degats, float dureeStun) {
    if (m_etat == EtatPersonnage::Death || m_etat == EtatPersonnage::Roll) {
        return false;
    }

    bool vientDeLaDroite = (sourceX >= m_position.x);
    float directionRepulsion = vientDeLaDroite ? -1.0f : 1.0f;
    bool enGarde = (m_etat == EtatPersonnage::Block || m_etat == EtatPersonnage::BlockIdle);
    bool faceALaSource = (vientDeLaDroite && m_regardeADroite) || (!vientDeLaDroite && !m_regardeADroite);

    // Avec le bouclier levé face à l'onde : aucun dégât et aucun Stun, mais légère glissade arrière
    if (enGarde && faceALaSource) {
        m_position.x = std::clamp(
            m_position.x + directionRepulsion * AppConstants::RECUL_PSYCHIQUE_BLOQUE_HERO,
            60.0f,
            static_cast<float>(AppConstants::LARGEUR_FENETRE) - 60.0f
        );
        ajouterTexteDegatFlottant(0, true);
        changerEtat(EtatPersonnage::Block);
        return false;
    }

    // Sans bouclier : projection en arrière + étourdissement (Stun) de 2 secondes + 5 PV de dégâts
    m_regardeADroite = vientDeLaDroite;
    m_position.x = std::clamp(
        m_position.x + directionRepulsion * AppConstants::RECUL_PSYCHIQUE_HERO,
        60.0f,
        static_cast<float>(AppConstants::LARGEUR_FENETRE) - 60.0f
    );
    m_timerStun = std::max(m_timerStun, dureeStun);
    afficherNomAttaque("ETOURDI ! (2.0s)", sf::Color(205, 130, 255));
    subirDegat(degats);
    return true;
}

void Personnage::appliquerAttractionMagnetique(float sourceX, float forcePixelsSec, float dt) {
    if (m_etat == EtatPersonnage::Death || m_etat == EtatPersonnage::Roll) {
        return;
    }

    float dx = sourceX - m_position.x;
    if (std::abs(dx) <= 68.0f) {
        return;
    }

    float directionVersSource = (dx >= 0.0f) ? 1.0f : -1.0f;
    m_position.x = std::clamp(
        m_position.x + directionVersSource * forcePixelsSec * dt,
        60.0f,
        static_cast<float>(AppConstants::LARGEUR_FENETRE) - 60.0f
    );
}

void Personnage::subirDegat(int degats) {
    if (m_etat == EtatPersonnage::Death) {
        return;
    }

    m_timerSansActionSoin = 0.0f;
    m_timerPauseTrainee = AppConstants::DELAI_PAUSE_TRAINEE_DEGAT;
    m_pointsDeVie = std::max(0, m_pointsDeVie - degats);
    ajouterTexteDegatFlottant(degats, false);

    if (m_pointsDeVie == 0) {
        m_timerStun = 0.0f;
        m_velocite.x = 0.0f;
        changerEtat(EtatPersonnage::Death);
    }
    else {
        changerEtat(EtatPersonnage::Hurt);
    }
}

void Personnage::basculerMort() {
    if (m_etat == EtatPersonnage::Death) {
        reinitialiserCombat();
    }
    else {
        m_timerPauseTrainee = AppConstants::DELAI_PAUSE_TRAINEE_DEGAT;
        m_pointsDeVie = 0;
        m_timerStun = 0.0f;
        m_velocite.x = 0.0f;
        changerEtat(EtatPersonnage::Death);
    }
}

void Personnage::marquerCoupPorte() {
    m_coupDejaPorte = true;
}

void Personnage::marquerImpactRouladeEffectue() {
    m_rouladeDejaImpactee = true;
}

void Personnage::mettreAJourBarresEtTextes(float dt) {
    // Régénération lente des PV après un répit au calme (sans attaquer, courir, rouler ni subir de coup)
    if (m_etat != EtatPersonnage::Death && m_pointsDeVie < m_pointsDeVieMax) {
        m_timerSansActionSoin += dt;
        if (m_timerSansActionSoin >= AppConstants::DELAI_REGEN_PV_HERO) {
            m_accumulateurRegenPv += AppConstants::VITESSE_REGEN_PV_HERO * dt;
            if (m_accumulateurRegenPv >= 1.0f) {
                int pvGagnes = static_cast<int>(m_accumulateurRegenPv);
                m_accumulateurRegenPv -= static_cast<float>(pvGagnes);
                m_pointsDeVie = std::min(m_pointsDeVieMax, m_pointsDeVie + pvGagnes);
                m_vieAfficheeRetard = std::max(m_vieAfficheeRetard, static_cast<float>(m_pointsDeVie));
            }
        }
    }
    else {
        m_accumulateurRegenPv = 0.0f;
    }

    // 1. Traînée rouge de dégâts (PV)
    float vieCible = static_cast<float>(m_pointsDeVie);
    if (m_vieAfficheeRetard > vieCible) {
        if (m_timerPauseTrainee > 0.0f) {
            m_timerPauseTrainee = std::max(0.0f, m_timerPauseTrainee - dt);
        }
        else {
            m_vieAfficheeRetard = std::max(vieCible, m_vieAfficheeRetard - AppConstants::VITESSE_FONTE_TRAINEE_DEGAT * dt);
        }
    }
    else {
        m_vieAfficheeRetard = vieCible;
    }

    // 2. Régénération et traînée d'endurance (Stamina)
    if (m_etat != EtatPersonnage::Death && m_etat != EtatPersonnage::Run && m_etat != EtatPersonnage::Roll &&
        m_etat != EtatPersonnage::Attack1 && m_etat != EtatPersonnage::Attack2 && m_etat != EtatPersonnage::Attack3) {
        if (m_timerRegenEndurance > 0.0f) {
            m_timerRegenEndurance = std::max(0.0f, m_timerRegenEndurance - dt);
        }
        else if (m_endurance < m_enduranceMax) {
            m_endurance = std::min(m_enduranceMax, m_endurance + AppConstants::VITESSE_REGEN_ENDURANCE * dt);
            if (m_courseEpuisee && m_endurance >= AppConstants::SEUIL_ENDURANCE_REPRISE_COURSE) {
                m_courseEpuisee = false;
            }
        }
    }

    if (m_enduranceAfficheeRetard > m_endurance) {
        if (m_timerPauseTraineeEndurance > 0.0f) {
            m_timerPauseTraineeEndurance = std::max(0.0f, m_timerPauseTraineeEndurance - dt);
        }
        else {
            m_enduranceAfficheeRetard = std::max(m_endurance, m_enduranceAfficheeRetard - AppConstants::VITESSE_FONTE_TRAINEE_ENDURANCE * dt);
        }
    }
    else {
        m_enduranceAfficheeRetard = m_endurance;
    }

    for (auto& item : m_degatsFlottants) {
        item.tempsRestant -= dt;
        item.texte.move(0.0f, -AppConstants::VITESSE_MONTEE_DEGAT_FLOTTANT * dt);

        float ratioAlpha = std::clamp(item.tempsRestant / AppConstants::DUREE_AFFICHAGE_DEGAT_FLOTTANT, 0.0f, 1.0f);
        sf::Color couleur = item.texte.getFillColor();
        couleur.a = static_cast<sf::Uint8>(255.0f * ratioAlpha);
        item.texte.setFillColor(couleur);
    }

    m_degatsFlottants.erase(
        std::remove_if(m_degatsFlottants.begin(), m_degatsFlottants.end(),
            [](const TexteDegatFlottant& item) { return item.tempsRestant <= 0.0f; }),
        m_degatsFlottants.end()
    );

    if (m_timerNomAttaque > 0.0f) {
        m_timerNomAttaque = std::max(0.0f, m_timerNomAttaque - dt);
        m_texteNomAttaque.move(0.0f, -AppConstants::VITESSE_MONTEE_NOM_ATTAQUE * dt);
        float ratioAlpha = std::clamp(m_timerNomAttaque / AppConstants::DUREE_AFFICHAGE_NOM_ATTAQUE, 0.0f, 1.0f);
        sf::Color couleur = m_texteNomAttaque.getFillColor();
        couleur.a = static_cast<sf::Uint8>(255.0f * ratioAlpha);
        m_texteNomAttaque.setFillColor(couleur);
    }
}

void Personnage::mettreAJour(
    float dt,
    bool estControle,
    const sf::FloatRect& hitboxPlateforme,
    const GestionnaireManette& manette,
    SourceControle source)
{
    mettreAJourBarresEtTextes(dt);

    if (m_timerCooldownRoulade > 0.0f) {
        m_timerCooldownRoulade = std::max(0.0f, m_timerCooldownRoulade - dt);
    }

    if (m_timerStun > 0.0f) {
        m_timerStun = std::max(0.0f, m_timerStun - dt);
    }

    // 1. Gestion de la mort
    if (m_etat == EtatPersonnage::Death) {
        m_velocite.x = 0.0f;
        m_animDeath.mettreAJour(dt);
        mettreAJourSprite();
        return;
    }

    // 2. Lecture des commandes de déplacement (clavier et/ou manette PS4 selon la source autorisée)
    bool estEnActionBloquante = (m_etat == EtatPersonnage::Attack1 || m_etat == EtatPersonnage::Attack2 ||
        m_etat == EtatPersonnage::Attack3 || m_etat == EtatPersonnage::Hurt ||
        m_etat == EtatPersonnage::Roll);

    bool clavierAutorise = (source != SourceControle::ManetteUniquement);
    bool manetteAutorisee = (source != SourceControle::ClavierUniquement);

    bool veutGauche = estControle && (
        (clavierAutorise && (sf::Keyboard::isKeyPressed(sf::Keyboard::Left) || sf::Keyboard::isKeyPressed(sf::Keyboard::A))) ||
        (manetteAutorisee && manette.estGaucheMaintenu())
        );
    bool veutDroite = estControle && (
        (clavierAutorise && (sf::Keyboard::isKeyPressed(sf::Keyboard::Right) || sf::Keyboard::isKeyPressed(sf::Keyboard::D))) ||
        (manetteAutorisee && manette.estDroiteMaintenu())
        );
    bool veutDescendrePlateforme = estControle && (
        (clavierAutorise && (sf::Keyboard::isKeyPressed(sf::Keyboard::Down) || sf::Keyboard::isKeyPressed(sf::Keyboard::S))) ||
        (manetteAutorisee && manette.estBasMaintenu())
        );
    bool veutCourir = estControle && (
        (clavierAutorise && (sf::Keyboard::isKeyPressed(sf::Keyboard::LShift) || sf::Keyboard::isKeyPressed(sf::Keyboard::RShift))) ||
        (manetteAutorisee && manette.estCourseMaintenue())
        );
    bool veutBloquer = estControle && m_estAuSol && (m_timerStun <= 0.0f) && (
        (clavierAutorise && (sf::Keyboard::isKeyPressed(sf::Keyboard::C) || sf::Mouse::isButtonPressed(sf::Mouse::Right))) ||
        (manetteAutorisee && manette.estGardeMaintenue())
        );

    if (m_etat == EtatPersonnage::Roll) {
        // Impulsion constante dans la direction de la roulade
        m_velocite.x = m_regardeADroite ? AppConstants::VITESSE_ROULADE : -AppConstants::VITESSE_ROULADE;
    }
    else if (m_timerStun > 0.0f) {
        // Étourdi : incapable de se déplacer, d'attaquer ou de bloquer
        m_velocite.x = 0.0f;
        if (m_etat == EtatPersonnage::Hurt) {
            m_animHurt.mettreAJour(dt);
            if (m_animHurt.estTerminee()) {
                changerEtat(EtatPersonnage::Idle);
            }
        }
        else if (m_estAuSol && m_etat != EtatPersonnage::Idle) {
            changerEtat(EtatPersonnage::Idle);
        }
    }
    else if (!estEnActionBloquante && !veutBloquer) {
        bool peutCourir = veutCourir && !m_courseEpuisee && (m_endurance > 0.5f);

        if (veutGauche && !veutDroite) {
            m_regardeADroite = false;
            m_velocite.x = -(peutCourir ? AppConstants::VITESSE_COURSE : AppConstants::VITESSE_MARCHE);
        }
        else if (veutDroite && !veutGauche) {
            m_regardeADroite = true;
            m_velocite.x = (peutCourir ? AppConstants::VITESSE_COURSE : AppConstants::VITESSE_MARCHE);
        }
        else {
            m_velocite.x = 0.0f;
        }
    }
    else {
        m_velocite.x = 0.0f;
    }

    // 3. Gravité et position (sol principal + plateforme de repli semi-traversable)
    float ancienY = m_position.y;
    if (!m_estAuSol) {
        m_velocite.y += AppConstants::GRAVITE * dt;
    }

    m_position += m_velocite * dt;

    float margeBord = 60.0f;
    m_position.x = std::clamp(m_position.x, margeBord, static_cast<float>(AppConstants::LARGEUR_FENETRE) - margeBord);

    bool dansLaLargeurPlateforme = (m_position.x >= hitboxPlateforme.left + 12.0f) &&
        (m_position.x <= hitboxPlateforme.left + hitboxPlateforme.width - 12.0f);

    if (m_surPlateforme) {
        if (veutDescendrePlateforme || !dansLaLargeurPlateforme) {
            m_surPlateforme = false;
            m_estAuSol = false;
        }
        else {
            m_position.y = hitboxPlateforme.top;
            m_velocite.y = 0.0f;
            m_estAuSol = true;
        }
    }
    else if (m_velocite.y >= 0.0f && dansLaLargeurPlateforme &&
        ancienY <= hitboxPlateforme.top + 6.0f && m_position.y >= hitboxPlateforme.top) {
        m_position.y = hitboxPlateforme.top;
        m_velocite.y = 0.0f;
        m_estAuSol = true;
        m_surPlateforme = true;
    }
    else if (m_position.y >= AppConstants::POSITION_SOL_Y) {
        m_position.y = AppConstants::POSITION_SOL_Y;
        m_velocite.y = 0.0f;
        m_estAuSol = true;
        m_surPlateforme = false;
    }

    // 4. Mise à jour des états et animations
    if (m_timerStun > 0.0f) {
        // État déjà géré plus haut pendant la durée de l'étourdissement
    }
    else if (m_etat == EtatPersonnage::Roll) {
        m_animRoll.mettreAJour(dt);
        if (m_animRoll.estTerminee()) {
            m_velocite.x = 0.0f;
            changerEtat(m_estAuSol ? EtatPersonnage::Idle : EtatPersonnage::Jump);
        }
    }
    else if (m_etat == EtatPersonnage::Attack1) {
        m_animAttack1.mettreAJour(dt);
        if (m_animAttack1.estTerminee()) {
            changerEtat(m_estAuSol ? EtatPersonnage::Idle : EtatPersonnage::Jump);
        }
    }
    else if (m_etat == EtatPersonnage::Attack2) {
        m_animAttack2.mettreAJour(dt);
        if (m_animAttack2.estTerminee()) {
            changerEtat(m_estAuSol ? EtatPersonnage::Idle : EtatPersonnage::Jump);
        }
    }
    else if (m_etat == EtatPersonnage::Attack3) {
        m_animAttack3.mettreAJour(dt);
        if (m_animAttack3.estTerminee()) {
            changerEtat(m_estAuSol ? EtatPersonnage::Idle : EtatPersonnage::Jump);
        }
    }
    else if (m_etat == EtatPersonnage::Hurt) {
        m_animHurt.mettreAJour(dt);
        if (m_animHurt.estTerminee()) {
            changerEtat(m_estAuSol ? EtatPersonnage::Idle : EtatPersonnage::Jump);
        }
    }
    else if (veutBloquer) {
        if (m_etat != EtatPersonnage::Block && m_etat != EtatPersonnage::BlockIdle) {
            changerEtat(EtatPersonnage::Block);
        }

        if (m_etat == EtatPersonnage::Block) {
            m_animBlock.mettreAJour(dt);
            if (m_animBlock.estTerminee()) {
                changerEtat(EtatPersonnage::BlockIdle);
            }
        }
        else {
            m_animBlockIdle.mettreAJour(dt);
        }
    }
    else if (!m_estAuSol) {
        changerEtat(EtatPersonnage::Jump);
        m_animJump.mettreAJour(dt);
    }
    else if (std::abs(m_velocite.x) > 0.1f) {
        bool enCourse = (std::abs(m_velocite.x) > AppConstants::VITESSE_MARCHE + 10.0f);
        if (enCourse) {
            m_endurance = std::max(0.0f, m_endurance - AppConstants::COUT_ENDURANCE_COURSE_SEC * dt);
            m_timerPauseTraineeEndurance = AppConstants::DELAI_PAUSE_TRAINEE_ENDURANCE;
            m_timerRegenEndurance = AppConstants::DELAI_REGEN_ENDURANCE;
            m_timerSansActionSoin = 0.0f;
            if (m_endurance <= 0.0f) {
                m_courseEpuisee = true;
            }
            changerEtat(EtatPersonnage::Run);
            m_animRun.setDureeParPlan(AppConstants::DUREE_PLAN_COURSE);
        }
        else {
            changerEtat(EtatPersonnage::Walk);
            m_animRun.setDureeParPlan(AppConstants::DUREE_PLAN_MARCHE);
        }
        m_animRun.mettreAJour(dt);
    }
    else {
        changerEtat(EtatPersonnage::Idle);
        m_animIdle.mettreAJour(dt);
    }

    mettreAJourSprite();
}

void Personnage::mettreAJourSprite() {
    const Animation* animCourante = &m_animIdle;

    switch (m_etat) {
    case EtatPersonnage::Idle:      animCourante = &m_animIdle;      break;
    case EtatPersonnage::Walk:
    case EtatPersonnage::Run:       animCourante = &m_animRun;       break;
    case EtatPersonnage::Jump:      animCourante = &m_animJump;      break;
    case EtatPersonnage::Roll:      animCourante = &m_animRoll;      break;
    case EtatPersonnage::Attack1:   animCourante = &m_animAttack1;   break;
    case EtatPersonnage::Attack2:   animCourante = &m_animAttack2;   break;
    case EtatPersonnage::Attack3:   animCourante = &m_animAttack3;   break;
    case EtatPersonnage::Block:     animCourante = &m_animBlock;     break;
    case EtatPersonnage::BlockIdle: animCourante = &m_animBlockIdle; break;
    case EtatPersonnage::Hurt:      animCourante = &m_animHurt;      break;
    case EtatPersonnage::Death:     animCourante = &m_animDeath;     break;
    }

    m_sprite.setTexture(animCourante->getTextureActuelle());

    sf::FloatRect limites = m_sprite.getLocalBounds();
    m_sprite.setOrigin(limites.width / 2.0f, limites.height);

    float echelleX = m_regardeADroite ? AppConstants::ECHELLE_SPRITE : -AppConstants::ECHELLE_SPRITE;
    m_sprite.setScale(echelleX, AppConstants::ECHELLE_SPRITE);
    m_sprite.setPosition(m_position);

    // Teinte violette pulsée pendant l'étourdissement (Stun) ou bleutée pendant l'esquive (Roll)
    if (m_timerStun > 0.0f && m_etat != EtatPersonnage::Death) {
        float pulsation = 0.5f + 0.5f * std::sin(m_timerStun * 16.0f);
        sf::Uint8 canalRouge = static_cast<sf::Uint8>(195 + 60 * pulsation);
        sf::Uint8 canalVert = static_cast<sf::Uint8>(125 + 45 * pulsation);
        m_sprite.setColor(sf::Color(canalRouge, canalVert, 255));
    }
    else if (m_etat == EtatPersonnage::Roll) {
        m_sprite.setColor(sf::Color(185, 230, 255, 225));
    }
    else {
        m_sprite.setColor(sf::Color::White);
    }
}

void Personnage::dessinerBarreVie(sf::RenderWindow& fenetre) const {
    float largeur = AppConstants::BARRE_VIE_LARGEUR;
    float hauteurVie = AppConstants::BARRE_VIE_HAUTEUR;
    float hauteurEndurance = AppConstants::BARRE_ENDURANCE_HAUTEUR;
    float gauche = m_position.x - largeur / 2.0f;
    float hautVie = m_position.y - AppConstants::OFFSET_BARRE_VIE_HERO_Y;
    const sf::Color couleurBarreVieHero(55, 215, 95);

    // 1. Barre de Points de Vie (PV)
    sf::RectangleShape fondVie(sf::Vector2f(largeur + 4.0f, hauteurVie + 4.0f));
    fondVie.setPosition(gauche - 2.0f, hautVie - 2.0f);
    fondVie.setFillColor(sf::Color(12, 12, 18, 215));
    fondVie.setOutlineThickness(1.0f);
    fondVie.setOutlineColor(sf::Color(200, 185, 130, 210));
    fenetre.draw(fondVie);

    float ratioRetardVie = std::clamp(m_vieAfficheeRetard / static_cast<float>(m_pointsDeVieMax), 0.0f, 1.0f);
    if (ratioRetardVie > 0.0f) {
        sf::RectangleShape barreRetard(sf::Vector2f(largeur * ratioRetardVie, hauteurVie));
        barreRetard.setPosition(gauche, hautVie);
        barreRetard.setFillColor(sf::Color(215, 45, 45, 235));
        fenetre.draw(barreRetard);
    }

    float ratioVie = std::clamp(static_cast<float>(m_pointsDeVie) / static_cast<float>(m_pointsDeVieMax), 0.0f, 1.0f);
    if (ratioVie > 0.0f) {
        sf::RectangleShape barreVie(sf::Vector2f(largeur * ratioVie, hauteurVie));
        barreVie.setPosition(gauche, hautVie);
        barreVie.setFillColor(couleurBarreVieHero);
        fenetre.draw(barreVie);
    }

    if (!estMort()) {
        sf::Text textePv(std::to_string(m_pointsDeVie), m_police, 13);
        textePv.setStyle(sf::Text::Bold);
        textePv.setFillColor(couleurBarreVieHero);
        sf::FloatRect rectPv = textePv.getLocalBounds();
        textePv.setPosition(m_position.x - rectPv.width / 2.0f, hautVie - 18.0f);
        fenetre.draw(textePv);
    }

    // 2. Barre d'Endurance (Stamina) juste sous la barre de PV
    float hautEndurance = hautVie + hauteurVie + AppConstants::ESPACEMENT_BARRES_HERO_Y + 2.0f;
    sf::RectangleShape fondEndurance(sf::Vector2f(largeur + 4.0f, hauteurEndurance + 3.0f));
    fondEndurance.setPosition(gauche - 2.0f, hautEndurance - 1.5f);
    fondEndurance.setFillColor(sf::Color(12, 14, 22, 210));
    fondEndurance.setOutlineThickness(1.0f);
    fondEndurance.setOutlineColor(sf::Color(110, 155, 205, 190));
    fenetre.draw(fondEndurance);

    float ratioRetardEndurance = std::clamp(m_enduranceAfficheeRetard / m_enduranceMax, 0.0f, 1.0f);
    if (ratioRetardEndurance > 0.0f) {
        sf::RectangleShape barreRetardEnd(sf::Vector2f(largeur * ratioRetardEndurance, hauteurEndurance));
        barreRetardEnd.setPosition(gauche, hautEndurance);
        barreRetardEnd.setFillColor(sf::Color(235, 140, 45, 220));
        fenetre.draw(barreRetardEnd);
    }

    float ratioEndurance = std::clamp(m_endurance / m_enduranceMax, 0.0f, 1.0f);
    if (ratioEndurance > 0.0f) {
        sf::RectangleShape barreEndurance(sf::Vector2f(largeur * ratioEndurance, hauteurEndurance));
        barreEndurance.setPosition(gauche, hautEndurance);
        barreEndurance.setFillColor(m_courseEpuisee ? sf::Color(235, 95, 75) : sf::Color(65, 185, 255));
        fenetre.draw(barreEndurance);
    }

    for (const auto& item : m_degatsFlottants) {
        fenetre.draw(item.texte);
    }

    if (m_timerNomAttaque > 0.0f) {
        fenetre.draw(m_texteNomAttaque);
    }
}

void Personnage::dessiner(sf::RenderWindow& fenetre, bool afficherHitboxes) const {
    fenetre.draw(m_sprite);
    dessinerBarreVie(fenetre);

    if (afficherHitboxes) {
        sf::FloatRect hurt = getHurtbox();
        sf::RectangleShape rectHurt(sf::Vector2f(hurt.width, hurt.height));
        rectHurt.setPosition(hurt.left, hurt.top);
        rectHurt.setFillColor(sf::Color(0, 220, 100, 55));
        rectHurt.setOutlineThickness(1.5f);
        rectHurt.setOutlineColor(sf::Color::Green);
        fenetre.draw(rectHurt);

        if (aUneAttaqueActive()) {
            sf::FloatRect hit = getHitboxAttaque();
            sf::RectangleShape rectHit(sf::Vector2f(hit.width, hit.height));
            rectHit.setPosition(hit.left, hit.top);
            rectHit.setFillColor(sf::Color(255, 50, 50, 80));
            rectHit.setOutlineThickness(1.5f);
            rectHit.setOutlineColor(sf::Color::Red);
            fenetre.draw(rectHit);
        }
    }
}

float Personnage::getPositionX() const {
    return m_position.x;
}

float Personnage::getPositionY() const {
    return m_position.y;
}

int Personnage::getPointsDeVie() const {
    return m_pointsDeVie;
}

bool Personnage::estMort() const {
    return m_etat == EtatPersonnage::Death;
}

bool Personnage::estEtourdi() const {
    return m_timerStun > 0.0f;
}

bool Personnage::estEnRoulade() const {
    return m_etat == EtatPersonnage::Roll;
}

bool Personnage::peutEtourdirParRoulade() const {
    return (m_etat == EtatPersonnage::Roll) && !m_rouladeDejaImpactee;
}

bool Personnage::estEnGardeActive() const {
    return (m_etat == EtatPersonnage::Block || m_etat == EtatPersonnage::BlockIdle);
}

bool Personnage::estSurPlateforme() const {
    return m_surPlateforme;
}

bool Personnage::aUneAttaqueActive() const {
    if (m_coupDejaPorte) {
        return false;
    }

    if (m_etat == EtatPersonnage::Attack1) {
        std::size_t plan = m_animAttack1.getIndexActuel();
        return plan >= 2 && plan <= 3;
    }
    if (m_etat == EtatPersonnage::Attack2) {
        std::size_t plan = m_animAttack2.getIndexActuel();
        return plan >= 2 && plan <= 3;
    }
    if (m_etat == EtatPersonnage::Attack3) {
        std::size_t plan = m_animAttack3.getIndexActuel();
        return plan >= 3 && plan <= 5;
    }
    return false;
}

int Personnage::getDegatsAttaqueActive() const {
    if (m_etat == EtatPersonnage::Attack1) {
        return AppConstants::DEGATS_ATTAQUE1;
    }
    if (m_etat == EtatPersonnage::Attack2) {
        return AppConstants::DEGATS_ATTAQUE2;
    }
    if (m_etat == EtatPersonnage::Attack3) {
        return AppConstants::DEGATS_ATTAQUE3;
    }
    return 0;
}

sf::FloatRect Personnage::getHurtbox() const {
    return sf::FloatRect(
        m_position.x - AppConstants::HURTBOX_HERO_LARGEUR / 2.0f,
        m_position.y - AppConstants::HURTBOX_HERO_HAUTEUR,
        AppConstants::HURTBOX_HERO_LARGEUR,
        AppConstants::HURTBOX_HERO_HAUTEUR
    );
}

sf::FloatRect Personnage::getHitboxAttaque() const {
    float direction = m_regardeADroite ? 1.0f : -1.0f;
    float centreX = m_position.x + direction * AppConstants::HITBOX_EPEE_DECALAGE_X;
    float centreY = m_position.y - AppConstants::HURTBOX_HERO_HAUTEUR * 0.52f;

    return sf::FloatRect(
        centreX - AppConstants::HITBOX_EPEE_LARGEUR / 2.0f,
        centreY - AppConstants::HITBOX_EPEE_HAUTEUR / 2.0f,
        AppConstants::HITBOX_EPEE_LARGEUR,
        AppConstants::HITBOX_EPEE_HAUTEUR
    );
}