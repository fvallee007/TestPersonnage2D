#include "Worm.h"
#include "AppConstants.h"
#include <algorithm>
#include <cmath>

Worm::Worm()
    : Ennemi(AppConstants::PV_MAX_WORM, AppConstants::OFFSET_BARRE_VIE_WORM_Y, sf::Color(245, 145, 50)),
    m_etat(EtatWorm::Repos),
    m_iaActive(true),
    m_bouleTireePendantAttaque(false),
    m_ondePsychiqueDeclenchee(false),
    m_demandeInvocationSlime(false),
    m_timerOndePsychique(0.0f),
    m_cooldownOndePsychique(0.0f),
    m_cooldownInvocationSlime(2.80f),
    m_timerRetournement(0.0f),
    m_cooldownTirIA(1.10f),
    m_directionPatrouilleIA(0),
    m_timerDecisionIA(0.40f),
    m_generateurIA(std::random_device{}()),
    m_cibleTirEnCours(0.0f, 0.0f),
    m_utiliseCibleTir(false),
    m_aProjectileEnAttente(false),
    m_aZoneEnAttente(false)
{
    m_position = sf::Vector2f(AppConstants::POSITION_DEPART_WORM_X, AppConstants::POSITION_SOL_Y);
    m_regardeADroite = false;
}

float Worm::aleatoireIA(float min, float max) {
    std::uniform_real_distribution<float> dist(min, max);
    return dist(m_generateurIA);
}

bool Worm::initialiser(const sf::Font& police) {
    initialiserHudEnnemi(police);

    if (!m_animIdle.chargerPlanche(AppConstants::CHEMIN_WORM_IDLE, AppConstants::NB_PLANS_WORM_IDLE, AppConstants::DUREE_PLAN_WORM_IDLE, true)) {
        return false;
    }
    if (!m_animWalk.chargerPlanche(AppConstants::CHEMIN_WORM_WALK, AppConstants::NB_PLANS_WORM_WALK, AppConstants::DUREE_PLAN_WORM_WALK, true)) {
        return false;
    }
    if (!m_animAttack.chargerPlanche(AppConstants::CHEMIN_WORM_ATTACK, AppConstants::NB_PLANS_WORM_ATTACK, AppConstants::DUREE_PLAN_WORM_ATTACK, false)) {
        return false;
    }
    if (!m_animGetHit.chargerPlanche(AppConstants::CHEMIN_WORM_GET_HIT, AppConstants::NB_PLANS_WORM_GET_HIT, AppConstants::DUREE_PLAN_WORM_GET_HIT, false)) {
        return false;
    }
    if (!m_animDeath.chargerPlanche(AppConstants::CHEMIN_WORM_DEATH, AppConstants::NB_PLANS_WORM_DEATH, AppConstants::DUREE_PLAN_WORM_DEATH, false)) {
        return false;
    }

    mettreAJourSprite();
    return true;
}

void Worm::reinitialiserCombat() {
    m_position = sf::Vector2f(AppConstants::POSITION_DEPART_WORM_X, AppConstants::POSITION_SOL_Y);
    m_velocite = sf::Vector2f(0.0f, 0.0f);
    m_etat = EtatWorm::Repos;
    m_regardeADroite = false;
    m_pointsDeVie = m_pointsDeVieMax;
    m_bouleTireePendantAttaque = false;
    m_ondePsychiqueDeclenchee = false;
    m_demandeInvocationSlime = false;
    m_timerOndePsychique = 0.0f;
    m_cooldownOndePsychique = 1.50f;
    m_cooldownInvocationSlime = 2.80f;
    m_timerRetournement = 0.0f;
    m_timerStun = 0.0f;
    m_timerImmuniteStun = 0.0f;
    m_cooldownTirIA = 1.10f;
    m_directionPatrouilleIA = 0;
    m_timerDecisionIA = 0.40f;
    m_utiliseCibleTir = false;
    m_aProjectileEnAttente = false;
    m_aZoneEnAttente = false;

    reinitialiserHudEnnemi();
    m_animIdle.reinitialiser();
    m_animWalk.reinitialiser();
    m_animAttack.reinitialiser();
    m_animGetHit.reinitialiser();
    m_animDeath.reinitialiser();
    mettreAJourSprite();
}

void Worm::lancerAttaqueBouleDeFeu(GestionnaireAudio& audio, bool utiliserVisee, sf::Vector2f cibleVisee) {
    m_etat = EtatWorm::Attaque;
    m_bouleTireePendantAttaque = false;
    m_utiliseCibleTir = utiliserVisee;
    m_cibleTirEnCours = cibleVisee;
    m_animAttack.reinitialiser();
    afficherNomAttaqueFlottant("BOULE DE FEU", sf::Color(255, 165, 70));
    audio.jouerSon(IdSon::TirBouleDeFeu);
}

void Worm::lancerOndePsychique(GestionnaireAudio& audio) {
    m_etat = EtatWorm::OndePsychique;
    m_ondePsychiqueDeclenchee = false;
    m_timerOndePsychique = 0.0f;
    m_cooldownOndePsychique = AppConstants::COOLDOWN_PSYCHIQUE_WORM;
    afficherNomAttaqueFlottant("AURA PSYCHIQUE", sf::Color(210, 130, 255));
    audio.jouerSon(IdSon::OndePsychiqueExplosion);
}

void Worm::traiterEvenementControle(
    const sf::Event& evenement,
    const ContexteCibleEnnemi& cible,
    const GestionnaireManette& manette,
    GestionnaireAudio& audio,
    SourceControle source)
{
    if (estMort() || estEtourdi()) {
        return;
    }

    float hauteurHeroAuDessusSol = AppConstants::POSITION_SOL_Y - cible.positionY;
    bool cibleEnHauteur = cible.estSurPlateforme || (hauteurHeroAuDessusSol > 55.0f);
    float hauteurViseeY = (cible.centreHurtboxY != 0.0f) ? cible.centreHurtboxY : (cible.positionY - 48.0f);
    sf::Vector2f pointVisee(cible.positionX, hauteurViseeY);

    bool clavierAutorise = (source != SourceControle::ManetteUniquement);
    bool manetteAutorisee = (source != SourceControle::ClavierUniquement);

    if (manetteAutorisee && evenement.type == sf::Event::JoystickButtonPressed) {
        ActionManette action = manette.traduireBoutonPresse(evenement);
        if (action == ActionManette::Attaque1 &&
            m_etat != EtatWorm::Attaque && m_etat != EtatWorm::OndePsychique && m_etat != EtatWorm::Degat) {
            lancerAttaqueBouleDeFeu(audio, cibleEnHauteur, pointVisee);
        }
        else if (action == ActionManette::Attaque2 &&
            m_etat != EtatWorm::Attaque && m_etat != EtatWorm::OndePsychique &&
            m_etat != EtatWorm::Degat && m_cooldownOndePsychique <= 0.0f) {
            lancerOndePsychique(audio);
        }
        else if (action == ActionManette::SubirDegatTest && m_cooldownInvocationSlime <= 0.0f) {
            m_demandeInvocationSlime = true;
            m_cooldownInvocationSlime = AppConstants::COOLDOWN_INVOCATION_SLIME_WORM;
            audio.jouerSon(IdSon::OndePsychiqueExplosion);
        }
    }
    else if (clavierAutorise && evenement.type == sf::Event::KeyPressed) {
        if ((evenement.key.code == sf::Keyboard::Space ||
            evenement.key.code == sf::Keyboard::Enter ||
            evenement.key.code == sf::Keyboard::J ||
            evenement.key.code == sf::Keyboard::Num1 ||
            evenement.key.code == sf::Keyboard::Numpad1) &&
            m_etat != EtatWorm::Attaque && m_etat != EtatWorm::OndePsychique && m_etat != EtatWorm::Degat) {
            lancerAttaqueBouleDeFeu(audio, cibleEnHauteur, pointVisee);
        }
        else if ((evenement.key.code == sf::Keyboard::N ||
            evenement.key.code == sf::Keyboard::K ||
            evenement.key.code == sf::Keyboard::Num2 ||
            evenement.key.code == sf::Keyboard::Numpad2) &&
            m_etat != EtatWorm::Attaque && m_etat != EtatWorm::OndePsychique &&
            m_etat != EtatWorm::Degat && m_cooldownOndePsychique <= 0.0f) {
            lancerOndePsychique(audio);
        }
        else if (evenement.key.code == sf::Keyboard::B && m_cooldownInvocationSlime <= 0.0f) {
            m_demandeInvocationSlime = true;
            m_cooldownInvocationSlime = AppConstants::COOLDOWN_INVOCATION_SLIME_WORM;
            audio.jouerSon(IdSon::OndePsychiqueExplosion);
        }
        else if (evenement.key.code == sf::Keyboard::H ||
            evenement.key.code == sf::Keyboard::Num3 ||
            evenement.key.code == sf::Keyboard::Numpad3) {
            subirDegat(10);
            audio.jouerSon(IdSon::ImpactEpeeChair);
        }
    }
    else if (clavierAutorise && evenement.type == sf::Event::MouseButtonPressed) {
        if (evenement.mouseButton.button == sf::Mouse::Left &&
            m_etat != EtatWorm::Attaque && m_etat != EtatWorm::OndePsychique && m_etat != EtatWorm::Degat) {
            lancerAttaqueBouleDeFeu(audio, cibleEnHauteur, pointVisee);
        }
        else if (evenement.mouseButton.button == sf::Mouse::Right &&
            m_etat != EtatWorm::Attaque && m_etat != EtatWorm::OndePsychique &&
            m_etat != EtatWorm::Degat && m_cooldownOndePsychique <= 0.0f) {
            lancerOndePsychique(audio);
        }
    }
}

void Worm::mettreAJour(
    float dt,
    bool estControle,
    const ContexteCibleEnnemi& cible,
    bool iaActive,
    const std::vector<sf::FloatRect>& plateformes,
    const GestionnaireManette& manette,
    GestionnaireAudio& audio,
    SourceControle source)
{
    (void)plateformes;

    m_iaActive = iaActive;

    if (m_cooldownOndePsychique > 0.0f) {
        m_cooldownOndePsychique -= dt;
    }
    if (m_cooldownInvocationSlime > 0.0f) {
        m_cooldownInvocationSlime -= dt;
    }
    if (m_cooldownTirIA > 0.0f) {
        m_cooldownTirIA -= dt;
    }
    if (m_timerImmuniteStun > 0.0f) {
        m_timerImmuniteStun -= dt;
    }

    // État Mort : jouer l'animation de mort et immobiliser
    if (m_etat == EtatWorm::Mort) {
        m_velocite = sf::Vector2f(0.0f, 0.0f);
        m_animDeath.mettreAJour(dt);
        mettreAJourHudEnnemi(dt);
        mettreAJourSprite();
        return;
    }

    // État Étourdi : le Worm est sonné (ex: le Chevalier lui a fait une roulade dessus)
    if (m_timerStun > 0.0f) {
        m_timerStun -= dt;
        m_velocite.x = 0.0f;
        m_etat = EtatWorm::Repos;
        m_animIdle.mettreAJour(dt);
        mettreAJourHudEnnemi(dt);
        mettreAJourSprite();
        return;
    }

    // État Dégât : jouer l'animation Get Hit jusqu'à la fin
    if (m_etat == EtatWorm::Degat) {
        m_velocite.x = 0.0f;
        m_animGetHit.mettreAJour(dt);
        if (m_animGetHit.estTerminee()) {
            m_etat = EtatWorm::Repos;
            m_animIdle.reinitialiser();
        }
        mettreAJourHudEnnemi(dt);
        mettreAJourSprite();
        return;
    }

    // État Onde Psychique : charge courte suivie d'une répulsion circulaire
    if (m_etat == EtatWorm::OndePsychique) {
        m_velocite.x = 0.0f;
        m_timerOndePsychique += dt;
        m_animIdle.mettreAJour(dt);

        if (!m_ondePsychiqueDeclenchee && m_timerOndePsychique >= AppConstants::DUREE_CHARGE_PSYCHIQUE) {
            m_ondePsychiqueDeclenchee = true;
            m_aZoneEnAttente = true;
            m_zoneEnAttente.centre = sf::Vector2f(m_position.x, m_position.y - 45.0f);
            m_zoneEnAttente.rayon = AppConstants::RAYON_ONDE_PSYCHIQUE;
            m_zoneEnAttente.degats = AppConstants::DEGATS_AURA_PSYCHIQUE;
            m_zoneEnAttente.dureeStun = AppConstants::DUREE_STUN_PSYCHIQUE;
            m_zoneEnAttente.estOndePsychiqueWorm = true;
            m_zoneEnAttente.sonExplosion = IdSon::OndePsychiqueExplosion;
        }

        if (m_timerOndePsychique >= AppConstants::DUREE_TOTALE_PSYCHIQUE) {
            m_etat = EtatWorm::Repos;
            m_timerOndePsychique = 0.0f;
            m_animIdle.reinitialiser();
        }

        mettreAJourHudEnnemi(dt);
        mettreAJourSprite();
        return;
    }

    // État Attaque : jouer les 16 plans et libérer la Fire Ball au plan 11
    if (m_etat == EtatWorm::Attaque) {
        m_velocite.x = 0.0f;
        m_animAttack.mettreAJour(dt);

        if (!m_bouleTireePendantAttaque && m_animAttack.getIndexActuel() >= AppConstants::PLAN_TIR_WORM) {
            float dirX = m_regardeADroite ? 1.0f : -1.0f;
            sf::Vector2f pointDeDepart(
                m_position.x + dirX * AppConstants::DECALAGE_TIR_WORM_X,
                m_position.y + AppConstants::DECALAGE_TIR_WORM_Y
            );

            sf::Vector2f direction(dirX, 0.0f);
            if (m_utiliseCibleTir) {
                float hauteurTirY = (m_cibleTirEnCours.y != 0.0f)
                    ? m_cibleTirEnCours.y
                    : (cible.centreHurtboxY != 0.0f ? cible.centreHurtboxY : (cible.positionY - 48.0f));
                sf::Vector2f cibleActuelle(cible.positionX, hauteurTirY);
                sf::Vector2f delta = cibleActuelle - pointDeDepart;
                float norme = std::sqrt(delta.x * delta.x + delta.y * delta.y);
                if (norme > 1.0f) {
                    direction = sf::Vector2f(delta.x / norme, delta.y / norme);
                }
            }

            m_aProjectileEnAttente = true;
            m_projectileEnAttente.positionDepart = pointDeDepart;
            m_projectileEnAttente.directionNormalisee = direction;
            m_projectileEnAttente.estOrbeSorciere = false;
            m_projectileEnAttente.sonTir = IdSon::TirBouleDeFeu;

            m_bouleTireePendantAttaque = true;
            m_utiliseCibleTir = false;
        }

        if (m_animAttack.estTerminee()) {
            m_etat = EtatWorm::Repos;
            m_animIdle.reinitialiser();
        }

        mettreAJourHudEnnemi(dt);
        mettreAJourSprite();
        return;
    }

    bool modeRage = estEnRage();
    float multiplicateurRage = modeRage ? 1.32f : 1.0f;
    float delaiRetournementActuel = modeRage ? AppConstants::DELAI_RETOURNEMENT_WORM_RAGE : AppConstants::DELAI_RETOURNEMENT_WORM;

    // Contrôle manuel prioritaire en mode 1v1 ou bascule Tab
    if (estControle) {
        bool clavierAutorise = (source != SourceControle::ManetteUniquement);
        bool manetteAutorisee = (source != SourceControle::ClavierUniquement);

        bool veutGauche = (clavierAutorise && (sf::Keyboard::isKeyPressed(sf::Keyboard::Left) || sf::Keyboard::isKeyPressed(sf::Keyboard::A)))
            || (manetteAutorisee && manette.estGaucheMaintenu());
        bool veutDroite = (clavierAutorise && (sf::Keyboard::isKeyPressed(sf::Keyboard::Right) || sf::Keyboard::isKeyPressed(sf::Keyboard::D)))
            || (manetteAutorisee && manette.estDroiteMaintenu());

        m_velocite.x = 0.0f;
        if (veutGauche && !veutDroite) {
            m_velocite.x = -AppConstants::VITESSE_WORM;
            m_regardeADroite = false;
        }
        else if (veutDroite && !veutGauche) {
            m_velocite.x = AppConstants::VITESSE_WORM;
            m_regardeADroite = true;
        }
    }
    // Mode Intelligence Artificielle : contrôle autonome du Worm
    else if (m_iaActive) {
        if (cible.estMort) {
            m_velocite.x = 0.0f;
            m_etat = EtatWorm::Repos;
            m_animIdle.mettreAJour(dt);
            mettreAJourHudEnnemi(dt);
            mettreAJourSprite();
            return;
        }

        float dx = cible.positionX - m_position.x;
        float distanceX = std::abs(dx);
        bool heroEstADroite = (dx >= 0.0f);

        // Retournement avec temps de réaction pour laisser une fenêtre d'attaque dans le dos
        if (heroEstADroite != m_regardeADroite) {
            m_timerRetournement += dt;
            if (m_timerRetournement >= delaiRetournementActuel) {
                m_regardeADroite = heroEstADroite;
                m_timerRetournement = 0.0f;
            }
        }
        else {
            m_timerRetournement = 0.0f;
        }

        // Invocation périodique d'un Slime allié
        if (m_cooldownInvocationSlime <= 0.0f) {
            m_demandeInvocationSlime = true;
            m_cooldownInvocationSlime = modeRage
                ? (AppConstants::COOLDOWN_INVOCATION_SLIME_WORM * 0.80f)
                : AppConstants::COOLDOWN_INVOCATION_SLIME_WORM;
        }

        // 1. Défense rapprochée : Onde Psychique si le héros approche trop près
        if (distanceX <= AppConstants::DISTANCE_DECLENCHEMENT_PSYCHIQUE && m_cooldownOndePsychique <= 0.0f) {
            lancerOndePsychique(audio);
            mettreAJourHudEnnemi(dt);
            mettreAJourSprite();
            return;
        }

        // 2. Tir de Fire Ball à distance (horizontal au sol, ou diagonal vers les plateformes / cible en hauteur)
        float hauteurHeroAuDessusSol = AppConstants::POSITION_SOL_Y - cible.positionY;
        bool heroSurPlateforme = cible.estSurPlateforme || (hauteurHeroAuDessusSol > 55.0f);

        if (m_cooldownTirIA <= 0.0f && m_regardeADroite == heroEstADroite && distanceX > 130.0f) {
            float minCd = AppConstants::COOLDOWN_TIR_IA_WORM_MIN / multiplicateurRage;
            float maxCd = AppConstants::COOLDOWN_TIR_IA_WORM_MAX / multiplicateurRage;
            m_cooldownTirIA = aleatoireIA(minCd, maxCd);

            if (heroSurPlateforme) {
                float hauteurViseeY = (cible.centreHurtboxY != 0.0f) ? cible.centreHurtboxY : (cible.positionY - 48.0f);
                sf::Vector2f cibleVisee(cible.positionX, hauteurViseeY);
                lancerAttaqueBouleDeFeu(audio, true, cibleVisee);
            }
            else {
                lancerAttaqueBouleDeFeu(audio, false);
            }
            mettreAJourHudEnnemi(dt);
            mettreAJourSprite();
            return;
        }

        // 3. Placement tactique : conserver la distance optimale et reculer si le héros presse
        m_timerDecisionIA -= dt;
        float vitesseDeplacementIA = AppConstants::VITESSE_WORM * (modeRage ? 1.25f : 0.92f);

        if (distanceX < AppConstants::DISTANCE_IA_WORM_MIN) {
            float dirFuite = heroEstADroite ? -1.0f : 1.0f;
            bool bloqueeAGauche = (dirFuite < 0.0f && m_position.x <= AppConstants::MARGE_BORD_RECUL_IA_WORM);
            bool bloqueeADroite = (dirFuite > 0.0f && m_position.x >= static_cast<float>(AppConstants::LARGEUR_MONDE) - AppConstants::MARGE_BORD_RECUL_IA_WORM);
            if (!bloqueeAGauche && !bloqueeADroite) {
                m_velocite.x = dirFuite * vitesseDeplacementIA;
            }
            else {
                m_velocite.x = 0.0f;
            }
        }
        else if (distanceX > AppConstants::DISTANCE_IA_WORM_MAX) {
            float dirApproche = heroEstADroite ? 1.0f : -1.0f;
            m_velocite.x = dirApproche * vitesseDeplacementIA;
        }
        else {
            if (m_timerDecisionIA <= 0.0f) {
                m_timerDecisionIA = aleatoireIA(0.55f, 1.25f);
                float choix = aleatoireIA(0.0f, 1.0f);
                if (choix < 0.42f) {
                    m_directionPatrouilleIA = 0;
                }
                else if (choix < 0.71f) {
                    m_directionPatrouilleIA = -1;
                }
                else {
                    m_directionPatrouilleIA = 1;
                }
            }
            m_velocite.x = static_cast<float>(m_directionPatrouilleIA) * (vitesseDeplacementIA * 0.65f);
        }
    }
    else {
        m_velocite.x = 0.0f;
    }

    m_position.x += m_velocite.x * dt;

    // Limites de l'écran pour le Worm
    float demiLargeur = 70.0f;
    m_position.x = std::clamp(m_position.x, demiLargeur, static_cast<float>(AppConstants::LARGEUR_MONDE) - demiLargeur);
    if (std::abs(m_velocite.x) > 0.1f) {
        m_etat = EtatWorm::Marche;
        m_animWalk.mettreAJour(dt * multiplicateurRage);
    }
    else {
        m_etat = EtatWorm::Repos;
        m_animIdle.mettreAJour(dt * multiplicateurRage);
    }

    mettreAJourHudEnnemi(dt);
    mettreAJourSprite();
}

bool Worm::verifierEtRecupererInvocationSlime(sf::Vector2f& positionInvocation, bool& regardeADroite) {
    if (!m_demandeInvocationSlime || estMort()) {
        m_demandeInvocationSlime = false;
        return false;
    }

    m_demandeInvocationSlime = false;
    float dir = m_regardeADroite ? 1.0f : -1.0f;
    positionInvocation = sf::Vector2f(m_position.x + dir * 78.0f, AppConstants::POSITION_SOL_Y);
    regardeADroite = m_regardeADroite;
    return true;
}

bool Worm::verifierEtRecupererProjectile(EmissionProjectileEnnemi& outEmission) {
    if (!m_aProjectileEnAttente) {
        return false;
    }
    outEmission = m_projectileEnAttente;
    m_aProjectileEnAttente = false;
    return true;
}

bool Worm::verifierEtRecupererZone(EmissionZoneEnnemi& outZone) {
    if (!m_aZoneEnAttente) {
        return false;
    }
    outZone = m_zoneEnAttente;
    m_aZoneEnAttente = false;
    return true;
}

void Worm::mettreAJourSprite() {
    const Animation* animCourante = &m_animIdle;

    switch (m_etat) {
    case EtatWorm::Repos:
        animCourante = &m_animIdle;
        break;
    case EtatWorm::Marche:
        animCourante = &m_animWalk;
        break;
    case EtatWorm::Attaque:
        animCourante = &m_animAttack;
        break;
    case EtatWorm::OndePsychique:
        animCourante = &m_animIdle;
        break;
    case EtatWorm::Degat:
        animCourante = &m_animGetHit;
        break;
    case EtatWorm::Mort:
        animCourante = &m_animDeath;
        break;
    }

    m_sprite.setTexture(animCourante->getTextureActuelle(), true);
    m_sprite.setTextureRect(animCourante->getRectActuel());

    sf::FloatRect limites = m_sprite.getLocalBounds();
    m_sprite.setOrigin(limites.width / 2.0f, limites.height);

    float echelleX = m_regardeADroite ? AppConstants::ECHELLE_WORM : -AppConstants::ECHELLE_WORM;
    m_sprite.setScale(echelleX, AppConstants::ECHELLE_WORM);
    m_sprite.setPosition(m_position.x, m_position.y + AppConstants::OFFSET_SOL_WORM_Y);
}

float Worm::getProgressionChargePsychique() const {
    if (m_etat != EtatWorm::OndePsychique) {
        return 0.0f;
    }
    return std::clamp(m_timerOndePsychique / AppConstants::DUREE_TOTALE_PSYCHIQUE, 0.0f, 1.0f);
}

void Worm::dessiner(sf::RenderWindow& fenetre, bool afficherHitboxes) const {
    if (estEnChargePsychique() || aUneAuraPsychiqueActive()) {
        float progression = getProgressionChargePsychique();
        float rayon = AppConstants::RAYON_ONDE_PSYCHIQUE * (0.35f + 0.65f * progression);

        sf::CircleShape onde(rayon);
        onde.setOrigin(rayon, rayon);
        onde.setPosition(m_position.x, m_position.y - 45.0f);

        if (aUneAuraPsychiqueActive()) {
            onde.setFillColor(sf::Color(175, 70, 255, 95));
            onde.setOutlineColor(sf::Color(235, 165, 255, 230));
            onde.setOutlineThickness(4.0f);
        }
        else {
            onde.setFillColor(sf::Color(150, 60, 230, 40));
            onde.setOutlineColor(sf::Color(205, 135, 255, 160));
            onde.setOutlineThickness(2.0f);
        }

        fenetre.draw(onde);
    }

    fenetre.draw(m_sprite);
    dessinerBarreVieEnnemi(fenetre);

    if (afficherHitboxes) {
        for (const auto& hb : getHurtboxes()) {
            sf::RectangleShape boite(sf::Vector2f(hb.width, hb.height));
            boite.setPosition(hb.left, hb.top);
            boite.setFillColor(sf::Color(0, 220, 255, 55));
            boite.setOutlineColor(sf::Color::Cyan);
            boite.setOutlineThickness(2.0f);
            fenetre.draw(boite);
        }
    }
}

void Worm::subirDegat(int degats) {
    if (estMort() || degats <= 0) {
        return;
    }

    m_pointsDeVie = std::max(0, m_pointsDeVie - degats);
    m_timerStun = 0.0f; // Un coup réveille immédiatement le Worm
    m_timerPauseTrainee = AppConstants::DELAI_PAUSE_TRAINEE_DEGAT;
    ajouterTexteDegatFlottant(degats);

    if (m_pointsDeVie == 0) {
        m_etat = EtatWorm::Mort;
        m_animDeath.reinitialiser();
    }
    else if (m_etat != EtatWorm::Attaque && m_etat != EtatWorm::OndePsychique) {
        m_etat = EtatWorm::Degat;
        m_animGetHit.reinitialiser();
    }
}

bool Worm::recevoirImpactRoulade(float dureeStun) {
    if (estMort() || estEtourdi() || m_timerImmuniteStun > 0.0f) {
        return false;
    }

    m_timerStun = dureeStun;
    m_timerImmuniteStun = AppConstants::DUREE_IMMUNITE_STUN_WORM;
    m_velocite.x = 0.0f;
    m_etat = EtatWorm::Repos;
    m_animIdle.reinitialiser();
    afficherNomAttaqueFlottant("ETOURDI !", sf::Color(255, 225, 70));
    return true;
}

std::vector<sf::FloatRect> Worm::getHurtboxes() const {
    if (estMort()) {
        return {};
    }

    float dir = m_regardeADroite ? 1.0f : -1.0f;

    // 1. Hurtbox du corps dressé (tête et torse à l'avant)
    float lCorps = AppConstants::HURTBOX_WORM_CORPS_LARGEUR;
    float hCorps = AppConstants::HURTBOX_WORM_CORPS_HAUTEUR;
    float centreCorpsX = m_position.x + dir * AppConstants::HURTBOX_WORM_CORPS_DECALAGE_X;
    sf::FloatRect hbCorps(centreCorpsX - lCorps / 2.0f, m_position.y - hCorps, lCorps, hCorps);

    // 2. Hurtbox de la queue allongée au ras du sol à l'arrière
    float lQueue = AppConstants::HURTBOX_WORM_QUEUE_LARGEUR;
    float hQueue = AppConstants::HURTBOX_WORM_QUEUE_HAUTEUR;
    float centreQueueX = m_position.x + dir * AppConstants::HURTBOX_WORM_QUEUE_DECALAGE_X;
    sf::FloatRect hbQueue(centreQueueX - lQueue / 2.0f, m_position.y - hQueue, lQueue, hQueue);

    return { hbCorps, hbQueue };
}

void Worm::attaquer(int numeroAttaque) {
    if (estMort() || estEtourdi() ||
        m_etat == EtatWorm::Attaque ||
        m_etat == EtatWorm::OndePsychique ||
        m_etat == EtatWorm::Degat) {
        return;
    }

    if (numeroAttaque == 1) {
        float hauteurHeroAuDessusSol = AppConstants::POSITION_SOL_Y - m_cibleCombatY;
        bool cibleEnHauteur = (hauteurHeroAuDessusSol > 55.0f);
        sf::Vector2f pointVisee(m_cibleCombatX, m_cibleCombatY - 48.0f);
        m_etat = EtatWorm::Attaque;
        m_bouleTireePendantAttaque = false;
        m_utiliseCibleTir = cibleEnHauteur;
        m_cibleTirEnCours = pointVisee;
        m_animAttack.reinitialiser();
        afficherNomAttaqueFlottant("BOULE DE FEU", sf::Color(255, 165, 70));
    }
    else if (numeroAttaque == 2 && m_cooldownOndePsychique <= 0.0f) {
        m_etat = EtatWorm::OndePsychique;
        m_ondePsychiqueDeclenchee = false;
        m_timerOndePsychique = 0.0f;
        m_cooldownOndePsychique = AppConstants::COOLDOWN_PSYCHIQUE_WORM;
        afficherNomAttaqueFlottant("AURA PSYCHIQUE", sf::Color(210, 130, 255));
    }
}