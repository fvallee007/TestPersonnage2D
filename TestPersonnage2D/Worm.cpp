#include "Worm.h"
#include "AppConstants.h"
#include <algorithm>
#include <cmath>

Worm::Worm()
    : Ennemi(AppConstants::PV_MAX_WORM, AppConstants::OFFSET_BARRE_VIE_WORM_Y, sf::Color(235, 135, 50))
    , m_etatActuel(EtatWorm::Repos)
    , m_projectileTireCeTour(false)
    , m_tempsAvantRetournement(0.0f)
    , m_derniereCibleTir(AppConstants::POSITION_DEPART_HERO_X, AppConstants::POSITION_SOL_Y - 48.0f)
    , m_viserEnAngleCeTour(false)
    , m_tempsEtatPsychique(0.0f)
    , m_cooldownPsychiqueIA(0.0f)
    , m_ondePsychiqueDeclencheeCeTour(false)
    , m_tempsRechargeTirIA(1.2f)
    , m_generateurIA(std::random_device{}())
{
    m_position = sf::Vector2f(AppConstants::POSITION_DEPART_WORM_X, AppConstants::POSITION_SOL_Y + AppConstants::OFFSET_SOL_WORM_Y);
}

bool Worm::initialiser(const sf::Font& police) {
    initialiserHudEnnemi(police);

    if (!m_animations[EtatWorm::Repos].chargerPlanche(
        AppConstants::CHEMIN_WORM_IDLE, AppConstants::NB_PLANS_WORM_IDLE, AppConstants::DUREE_PLAN_WORM_IDLE, true)) {
        return false;
    }

    if (!m_animations[EtatWorm::Marche].chargerPlanche(
        AppConstants::CHEMIN_WORM_WALK, AppConstants::NB_PLANS_WORM_WALK, AppConstants::DUREE_PLAN_WORM_WALK, true)) {
        return false;
    }

    if (!m_animations[EtatWorm::Attaque].chargerPlanche(
        AppConstants::CHEMIN_WORM_ATTACK, AppConstants::NB_PLANS_WORM_ATTACK, AppConstants::DUREE_PLAN_WORM_ATTACK, false)) {
        return false;
    }

    if (!m_animations[EtatWorm::AttaquePsychique].chargerPlanche(
        AppConstants::CHEMIN_WORM_IDLE, AppConstants::NB_PLANS_WORM_IDLE, AppConstants::DUREE_PLAN_WORM_IDLE * 0.55f, true)) {
        return false;
    }

    if (!m_animations[EtatWorm::Degat].chargerPlanche(
        AppConstants::CHEMIN_WORM_GET_HIT, AppConstants::NB_PLANS_WORM_GET_HIT, AppConstants::DUREE_PLAN_WORM_GET_HIT, false)) {
        return false;
    }

    if (!m_animations[EtatWorm::Etourdi].chargerPlanche(
        AppConstants::CHEMIN_WORM_IDLE, AppConstants::NB_PLANS_WORM_IDLE, AppConstants::DUREE_PLAN_WORM_IDLE * 1.7f, true)) {
        return false;
    }

    if (!m_animations[EtatWorm::Mort].chargerPlanche(
        AppConstants::CHEMIN_WORM_DEATH, AppConstants::NB_PLANS_WORM_DEATH, AppConstants::DUREE_PLAN_WORM_DEATH, false)) {
        return false;
    }

    m_textePvRestants.setFont(police);
    m_textePvRestants.setCharacterSize(13);
    m_textePvRestants.setFillColor(sf::Color(255, 235, 215));
    m_textePvRestants.setOutlineThickness(1.0f);
    m_textePvRestants.setOutlineColor(sf::Color(15, 10, 10));

    m_texteStun.setFont(police);
    m_texteStun.setCharacterSize(14);
    m_texteStun.setStyle(sf::Text::Bold);
    m_texteStun.setString("STUN");
    m_texteStun.setFillColor(sf::Color(135, 225, 255));
    m_texteStun.setOutlineThickness(1.0f);
    m_texteStun.setOutlineColor(sf::Color(15, 20, 35));

    reinitialiserCombat();
    return true;
}

bool Worm::estEnRage() const {
    return m_pointsDeVie > 0 && m_pointsDeVie <= AppConstants::SEUIL_PV_RAGE_WORM;
}

float Worm::tirerDelaiTirAleatoire() {
    float facteurRage = estEnRage() ? 0.72f : 1.0f;
    std::uniform_real_distribution<float> distribution(
        AppConstants::COOLDOWN_TIR_IA_WORM_MIN * facteurRage,
        AppConstants::COOLDOWN_TIR_IA_WORM_MAX * facteurRage
    );
    return distribution(m_generateurIA);
}

void Worm::reinitialiserCombat() {
    reinitialiserHudEnnemi();
    m_position = sf::Vector2f(AppConstants::POSITION_DEPART_WORM_X, AppConstants::POSITION_SOL_Y + AppConstants::OFFSET_SOL_WORM_Y);
    m_velocite = sf::Vector2f(0.0f, 0.0f);
    m_regardeADroite = false;
    m_projectileTireCeTour = false;
    m_viserEnAngleCeTour = false;
    m_tempsAvantRetournement = 0.0f;
    m_tempsEtatPsychique = 0.0f;
    m_cooldownPsychiqueIA = 0.0f;
    m_ondePsychiqueDeclencheeCeTour = false;
    m_tempsRechargeTirIA = 1.10f;
    m_etatActuel = EtatWorm::Repos;
    m_animations[EtatWorm::Repos].reinitialiser();
    mettreAJourSprite();
    mettreAJourIndicateursLocaux(0.0f);
}

void Worm::attaquer() {
    if (m_etatActuel != EtatWorm::Mort && m_etatActuel != EtatWorm::Attaque &&
        m_etatActuel != EtatWorm::AttaquePsychique && m_etatActuel != EtatWorm::Degat &&
        m_etatActuel != EtatWorm::Etourdi) {
        m_projectileTireCeTour = false;
        afficherNomAttaqueFlottant("BOULE DE FEU", sf::Color(255, 185, 55), 34.0f);
        changerEtat(EtatWorm::Attaque);
    }
}

void Worm::lancerAttaquePsychique() {
    if (m_etatActuel != EtatWorm::Mort && m_etatActuel != EtatWorm::Attaque &&
        m_etatActuel != EtatWorm::AttaquePsychique && m_etatActuel != EtatWorm::Degat &&
        m_etatActuel != EtatWorm::Etourdi) {
        m_tempsEtatPsychique = 0.0f;
        m_ondePsychiqueDeclencheeCeTour = false;
        afficherNomAttaqueFlottant("AURA PSYCHIQUE", sf::Color(235, 110, 255), 34.0f);
        changerEtat(EtatWorm::AttaquePsychique);
    }
}

void Worm::subirDegat(int degats) {
    if (m_etatActuel == EtatWorm::Mort) {
        return;
    }

    m_timerPauseTrainee = AppConstants::DELAI_PAUSE_TRAINEE_DEGAT;
    m_pointsDeVie = std::max(0, m_pointsDeVie - degats);
    m_timerStun = 0.0f;
    ajouterTexteDegatFlottant(degats, 26.0f);

    if (m_pointsDeVie == 0) {
        changerEtat(EtatWorm::Mort);
    }
    else {
        changerEtat(EtatWorm::Degat);
    }
}

bool Worm::recevoirImpactRoulade(float dureeStun) {
    if (m_etatActuel == EtatWorm::Mort || m_etatActuel == EtatWorm::Etourdi || m_timerImmuniteStun > 0.0f) {
        return false;
    }

    // Interrompt toute attaque ou charge psychique en cours sans infliger de dégâts
    m_timerStun = dureeStun;
    m_timerImmuniteStun = AppConstants::DUREE_IMMUNITE_STUN_WORM;
    m_timerNomAttaque = 0.0f;
    changerEtat(EtatWorm::Etourdi);
    return true;
}

void Worm::actionTestMortOuRelever() {
    if (m_etatActuel == EtatWorm::Mort) {
        m_pointsDeVie = m_pointsDeVieMax;
        m_vieAfficheeRetard = static_cast<float>(m_pointsDeVieMax);
        m_timerStun = 0.0f;
        changerEtat(EtatWorm::Repos);
    }
    else {
        ajouterTexteDegatFlottant(m_pointsDeVie, 26.0f);
        m_pointsDeVie = 0;
        m_timerStun = 0.0f;
        changerEtat(EtatWorm::Mort);
    }
}

void Worm::traiterEvenementControle(const sf::Event& evenement, const ContexteCibleEnnemi& cible, const GestionnaireManette& manette, GestionnaireAudio& audio) {
    (void)cible;
    if (evenement.type == sf::Event::JoystickButtonPressed) {
        ActionManette action = manette.traduireBoutonPresse(evenement);
        if (action == ActionManette::Attaque1) {
            attaquer();
        }
        else if (action == ActionManette::Attaque2) {
            lancerAttaquePsychique();
            audio.jouerSon(IdSon::ChargeAuraPsychique);
        }
        else if (action == ActionManette::SubirDegatTest) {
            subirDegat(10);
            audio.jouerSon(IdSon::ImpactEpeeChair);
        }
    }
    else if (evenement.type == sf::Event::KeyPressed) {
        if (evenement.key.code == sf::Keyboard::J || evenement.key.code == sf::Keyboard::Num1 || evenement.key.code == sf::Keyboard::Numpad1 || evenement.key.code == sf::Keyboard::Enter) {
            attaquer();
        }
        else if (evenement.key.code == sf::Keyboard::K || evenement.key.code == sf::Keyboard::Num2 || evenement.key.code == sf::Keyboard::Numpad2) {
            lancerAttaquePsychique();
            audio.jouerSon(IdSon::ChargeAuraPsychique);
        }
        else if (evenement.key.code == sf::Keyboard::H || evenement.key.code == sf::Keyboard::Num3 || evenement.key.code == sf::Keyboard::Numpad3) {
            subirDegat(10);
            audio.jouerSon(IdSon::ImpactEpeeChair);
        }
        else if (evenement.key.code == sf::Keyboard::M) {
            actionTestMortOuRelever();
        }
    }
    else if (evenement.type == sf::Event::MouseButtonPressed) {
        if (evenement.mouseButton.button == sf::Mouse::Left) {
            attaquer();
        }
        else if (evenement.mouseButton.button == sf::Mouse::Right) {
            lancerAttaquePsychique();
            audio.jouerSon(IdSon::ChargeAuraPsychique);
        }
    }
}

void Worm::mettreAJour(
    float dt,
    bool estControle,
    const ContexteCibleEnnemi& cible,
    bool iaActive,
    const sf::FloatRect& hitboxPlateforme,
    const GestionnaireManette& manette,
    GestionnaireAudio& audio)
{
    (void)hitboxPlateforme;
    (void)audio;
    m_velocite.x = 0.0f;
    m_derniereCibleTir = sf::Vector2f(cible.positionX, cible.centreHurtboxY);

    if (m_cooldownPsychiqueIA > 0.0f) {
        m_cooldownPsychiqueIA = std::max(0.0f, m_cooldownPsychiqueIA - dt);
    }

    if (m_timerImmuniteStun > 0.0f) {
        m_timerImmuniteStun = std::max(0.0f, m_timerImmuniteStun - dt);
    }

    if (m_etatActuel == EtatWorm::Mort) {
        m_tempsAvantRetournement = 0.0f;
        m_timerStun = 0.0f;
    }
    else if (m_etatActuel == EtatWorm::Etourdi) {
        m_tempsAvantRetournement = 0.0f;
        m_timerStun = std::max(0.0f, m_timerStun - dt);
        if (m_timerStun <= 0.0f) {
            changerEtat(EtatWorm::Repos);
        }
    }
    else if (m_etatActuel == EtatWorm::AttaquePsychique) {
        m_tempsEtatPsychique += dt;
        if (m_tempsEtatPsychique >= AppConstants::DUREE_TOTALE_PSYCHIQUE) {
            changerEtat(EtatWorm::Repos);
        }
    }
    else if (m_etatActuel == EtatWorm::Attaque || m_etatActuel == EtatWorm::Degat) {
        if (m_animations[m_etatActuel].estTerminee()) {
            changerEtat(EtatWorm::Repos);
        }
    }
    else if (!estControle) {
        gererOrientationVersHero(dt, cible.positionX);
        if (iaActive && !cible.estMort) {
            gererIntelligenceArtificielle(dt, cible);
        }
        else {
            changerEtat(EtatWorm::Repos);
        }
    }
    else {
        m_tempsAvantRetournement = 0.0f;
        m_viserEnAngleCeTour = false;
        gererDeplacements(dt, manette);
    }

    m_position.x += m_velocite.x * dt;

    float demiLargeur = (m_sprite.getLocalBounds().width * AppConstants::ECHELLE_WORM) / 2.0f;
    m_position.x = std::clamp(m_position.x, demiLargeur, static_cast<float>(AppConstants::LARGEUR_FENETRE) - demiLargeur);

    m_animations[m_etatActuel].mettreAJour(dt);
    mettreAJourSprite();
    mettreAJourHudEnnemi(dt);
    mettreAJourIndicateursLocaux(dt);
}

void Worm::gererOrientationVersHero(float dt, float positionHeroX) {
    float differenceX = positionHeroX - m_position.x;

    // Zone morte de 10 pixels pour éviter qu'il ne clignote si le héros passe exactement au-dessus de son centre
    if (std::abs(differenceX) < 10.0f) {
        return;
    }

    bool heroEstADroite = differenceX > 0.0f;
    float delaiRetournement = estEnRage() ? AppConstants::DELAI_RETOURNEMENT_WORM_RAGE : AppConstants::DELAI_RETOURNEMENT_WORM;

    // Si le héros est dans le dos du Worm, on déclenche le temps de réaction avant le retournement
    if (heroEstADroite != m_regardeADroite) {
        m_tempsAvantRetournement += dt;
        if (m_tempsAvantRetournement >= delaiRetournement) {
            m_regardeADroite = heroEstADroite;
            m_tempsAvantRetournement = 0.0f;
        }
    }
    else {
        m_tempsAvantRetournement = 0.0f;
    }
}

void Worm::gererIntelligenceArtificielle(float dt, const ContexteCibleEnnemi& cible) {
    if (cible.estMort) {
        changerEtat(EtatWorm::Repos);
        return;
    }

    if (m_tempsRechargeTirIA > 0.0f) {
        m_tempsRechargeTirIA = std::max(0.0f, m_tempsRechargeTirIA - dt);
    }

    float differenceX = cible.positionX - m_position.x;
    float distanceX = std::abs(differenceX);
    bool heroEstADroite = differenceX > 0.0f;
    float vitesseDeplacement = estEnRage() ? (AppConstants::VITESSE_WORM * 1.20f) : AppConstants::VITESSE_WORM;

    // Tant que le Worm est surpris (héros dans son dos), il reste figé en attente du retournement
    if (heroEstADroite != m_regardeADroite) {
        changerEtat(EtatWorm::Repos);
        return;
    }

    // Distance 2D réelle depuis le centre d'émission de l'aura psychique
    float epicentreY = AppConstants::POSITION_SOL_Y - 42.0f;
    float dyOnde = cible.centreHurtboxY - epicentreY;
    float distance2DOnde = std::sqrt(differenceX * differenceX + dyOnde * dyOnde);

    // 1. Punition sur Stun : si le héros est étourdi, le Worm ne recule pas et enchaîne une boule de feu
    if (cible.estEtourdi) {
        changerEtat(EtatWorm::Repos);
        if (m_tempsRechargeTirIA <= 0.35f) {
            m_viserEnAngleCeTour = cible.estSurPlateforme || (cible.positionY < AppConstants::POSITION_SOL_Y - 35.0f);
            m_tempsRechargeTirIA = tirerDelaiTirAleatoire();
            attaquer();
        }
        return;
    }

    // 2. Défense rapprochée / délogement vertical : si le héros est dans le rayon (au sol ou sur la plateforme) et l'aura prête
    if (distance2DOnde <= AppConstants::DISTANCE_DECLENCHEMENT_PSYCHIQUE && m_cooldownPsychiqueIA <= 0.0f) {
        m_cooldownPsychiqueIA = estEnRage() ? (AppConstants::COOLDOWN_PSYCHIQUE_WORM * 0.80f) : AppConstants::COOLDOWN_PSYCHIQUE_WORM;
        lancerAttaquePsychique();
        return;
    }

    // 3. Contre-mesure face à la plateforme de repli ou au bouclier maintenu :
    if (cible.estSurPlateforme || (cible.estEnGarde && m_cooldownPsychiqueIA <= 1.2f)) {
        float distanceCibleApproche = cible.estSurPlateforme ? 95.0f : 130.0f;
        if (distanceX > distanceCibleApproche) {
            if (cible.estSurPlateforme && distanceX > AppConstants::RAYON_ONDE_PSYCHIQUE && m_tempsRechargeTirIA <= 0.0f) {
                m_viserEnAngleCeTour = true;
                m_tempsRechargeTirIA = tirerDelaiTirAleatoire();
                attaquer();
                return;
            }
            m_velocite.x = m_regardeADroite ? vitesseDeplacement : -vitesseDeplacement;
            changerEtat(EtatWorm::Marche);
            return;
        }
    }

    // 4. Trop loin : le Worm avance pour se mettre à portée de tir
    if (distanceX > AppConstants::DISTANCE_IA_WORM_MAX) {
        m_velocite.x = m_regardeADroite ? vitesseDeplacement : -vitesseDeplacement;
        changerEtat(EtatWorm::Marche);
        return;
    }

    // 5. Trop près (et héros non étourdi) : le Worm recule pour garder une distance de sécurité
    if (distanceX < AppConstants::DISTANCE_IA_WORM_MIN) {
        float directionRecul = m_regardeADroite ? -1.0f : 1.0f;
        bool peutReculerAGauche = directionRecul < 0.0f && m_position.x > AppConstants::MARGE_BORD_RECUL_IA_WORM;
        bool peutReculerADroite = directionRecul > 0.0f && m_position.x < (static_cast<float>(AppConstants::LARGEUR_FENETRE) - AppConstants::MARGE_BORD_RECUL_IA_WORM);

        if (peutReculerAGauche || peutReculerADroite) {
            m_velocite.x = directionRecul * (vitesseDeplacement * 0.85f);
            changerEtat(EtatWorm::Marche);
            return;
        }
    }

    // 6. À portée idéale (ou acculé au bord) : le Worm s'arrête et tire (en angle si le héros est en hauteur/plateforme)
    changerEtat(EtatWorm::Repos);
    if (m_tempsRechargeTirIA <= 0.0f) {
        m_viserEnAngleCeTour = cible.estSurPlateforme || (cible.positionY < AppConstants::POSITION_SOL_Y - 35.0f);
        m_tempsRechargeTirIA = tirerDelaiTirAleatoire();
        attaquer();
    }
}

bool Worm::verifierEtRecupererProjectile(EmissionProjectileEnnemi& outEmission) {
    if (m_etatActuel == EtatWorm::Attaque &&
        !m_projectileTireCeTour &&
        m_animations[EtatWorm::Attaque].getIndexActuel() >= AppConstants::PLAN_TIR_WORM) {
        m_projectileTireCeTour = true;

        float decalageX = m_regardeADroite ? AppConstants::DECALAGE_TIR_WORM_X : -AppConstants::DECALAGE_TIR_WORM_X;
        outEmission.positionDepart = sf::Vector2f(m_position.x + decalageX, AppConstants::POSITION_SOL_Y + AppConstants::DECALAGE_TIR_WORM_Y);
        outEmission.estOrbeSorciere = false;
        outEmission.sonTir = IdSon::TirBouleDeFeu;

        float dirXHorizontal = m_regardeADroite ? 1.0f : -1.0f;
        if (!m_viserEnAngleCeTour) {
            outEmission.directionNormalisee = sf::Vector2f(dirXHorizontal, 0.0f);
            return true;
        }

        float dx = m_derniereCibleTir.x - outEmission.positionDepart.x;
        float dy = m_derniereCibleTir.y - outEmission.positionDepart.y;

        if ((m_regardeADroite && dx < 40.0f) || (!m_regardeADroite && dx > -40.0f)) {
            dx = dirXHorizontal * 120.0f;
        }

        constexpr float DEG_TO_RAD = 0.0174532925f;
        float maxPente = std::tan(AppConstants::ANGLE_MAX_TIR_DIAGONAL_DEG * DEG_TO_RAD);
        float absDx = std::abs(dx);
        float dyLimite = std::clamp(dy, -absDx * maxPente, absDx * 0.25f);

        float norme = std::sqrt(dx * dx + dyLimite * dyLimite);
        if (norme > 0.001f) {
            outEmission.directionNormalisee = sf::Vector2f(dx / norme, dyLimite / norme);
        }
        else {
            outEmission.directionNormalisee = sf::Vector2f(dirXHorizontal, 0.0f);
        }

        m_viserEnAngleCeTour = false;
        return true;
    }
    return false;
}

bool Worm::verifierEtRecupererZone(EmissionZoneEnnemi& outZone) {
    if (m_etatActuel == EtatWorm::AttaquePsychique &&
        !m_ondePsychiqueDeclencheeCeTour &&
        m_tempsEtatPsychique >= AppConstants::DUREE_CHARGE_PSYCHIQUE) {
        m_ondePsychiqueDeclencheeCeTour = true;
        outZone.centre = sf::Vector2f(m_position.x, AppConstants::POSITION_SOL_Y - 42.0f);
        outZone.rayon = AppConstants::RAYON_ONDE_PSYCHIQUE;
        outZone.degats = AppConstants::DEGATS_AURA_PSYCHIQUE;
        outZone.dureeStun = AppConstants::DUREE_STUN_PSYCHIQUE;
        outZone.estOndePsychiqueWorm = true;
        outZone.sonExplosion = IdSon::OndePsychiqueExplosion;
        return true;
    }
    return false;
}

void Worm::gererDeplacements(float dt, const GestionnaireManette& manette) {
    (void)dt;
    bool gauche = sf::Keyboard::isKeyPressed(sf::Keyboard::Left) || sf::Keyboard::isKeyPressed(sf::Keyboard::A) || manette.estGaucheMaintenu();
    bool droite = sf::Keyboard::isKeyPressed(sf::Keyboard::Right) || sf::Keyboard::isKeyPressed(sf::Keyboard::D) || manette.estDroiteMaintenu();

    if (gauche && !droite) {
        m_velocite.x = -AppConstants::VITESSE_WORM;
        m_regardeADroite = false;
        changerEtat(EtatWorm::Marche);
    }
    else if (droite && !gauche) {
        m_velocite.x = AppConstants::VITESSE_WORM;
        m_regardeADroite = true;
        changerEtat(EtatWorm::Marche);
    }
    else {
        changerEtat(EtatWorm::Repos);
    }
}

void Worm::mettreAJourSprite() {
    m_sprite.setTexture(m_animations[m_etatActuel].getTextureActuelle());
    m_sprite.setTextureRect(m_animations[m_etatActuel].getRectActuel());

    sf::FloatRect bounds = m_sprite.getLocalBounds();
    m_sprite.setOrigin(bounds.width / 2.0f, bounds.height);

    // Note : sur les planches, le Worm regarde naturellement vers la droite
    float echelleX = m_regardeADroite ? AppConstants::ECHELLE_WORM : -AppConstants::ECHELLE_WORM;
    m_sprite.setScale(echelleX, AppConstants::ECHELLE_WORM);
    m_sprite.setPosition(m_position);

    if (m_etatActuel == EtatWorm::Etourdi) {
        m_sprite.setColor(sf::Color(150, 210, 255));
    }
    else if (m_etatActuel == EtatWorm::AttaquePsychique) {
        float pulsation = 0.5f + 0.5f * std::sin(m_tempsEtatPsychique * 26.0f);
        sf::Uint8 vert = static_cast<sf::Uint8>(85.0f + 75.0f * pulsation);
        m_sprite.setColor(sf::Color(255, vert, 255));
    }
    else if (estEnRage()) {
        m_sprite.setColor(sf::Color(255, 195, 175));
    }
    else {
        m_sprite.setColor(sf::Color::White);
    }
}

void Worm::mettreAJourIndicateursLocaux(float dt) {
    (void)dt;
    float hautBarre = m_position.y - m_offsetBarreVieY;

    m_textePvRestants.setString(std::to_string(m_pointsDeVie));
    sf::FloatRect boundsPv = m_textePvRestants.getLocalBounds();
    m_textePvRestants.setPosition(
        m_position.x - (boundsPv.width / 2.0f) - boundsPv.left,
        hautBarre - boundsPv.height - 6.0f
    );

    if (m_etatActuel == EtatWorm::Etourdi) {
        sf::FloatRect boundsStun = m_texteStun.getLocalBounds();
        float oscillationX = std::sin(m_timerStun * 16.0f) * 4.5f;
        m_texteStun.setPosition(
            m_position.x - (boundsStun.width / 2.0f) - boundsStun.left + oscillationX,
            hautBarre - boundsPv.height - boundsStun.height - 14.0f
        );
    }
}

void Worm::changerEtat(EtatWorm nouvelEtat) {
    if (m_etatActuel != nouvelEtat) {
        m_etatActuel = nouvelEtat;
        m_animations[m_etatActuel].reinitialiser();
    }
}

std::vector<sf::FloatRect> Worm::getHurtboxes() const {
    return { getHurtboxCorps(), getHurtboxQueue() };
}

sf::FloatRect Worm::getHurtboxCorps() const {
    float decalageX = m_regardeADroite ? AppConstants::HURTBOX_WORM_CORPS_DECALAGE_X : -AppConstants::HURTBOX_WORM_CORPS_DECALAGE_X;
    float centreX = m_position.x + decalageX;

    return sf::FloatRect(
        centreX - AppConstants::HURTBOX_WORM_CORPS_LARGEUR / 2.0f,
        AppConstants::POSITION_SOL_Y - AppConstants::HURTBOX_WORM_CORPS_HAUTEUR,
        AppConstants::HURTBOX_WORM_CORPS_LARGEUR,
        AppConstants::HURTBOX_WORM_CORPS_HAUTEUR
    );
}

sf::FloatRect Worm::getHurtboxQueue() const {
    float decalageX = m_regardeADroite ? AppConstants::HURTBOX_WORM_QUEUE_DECALAGE_X : -AppConstants::HURTBOX_WORM_QUEUE_DECALAGE_X;
    float centreX = m_position.x + decalageX;

    return sf::FloatRect(
        centreX - AppConstants::HURTBOX_WORM_QUEUE_LARGEUR / 2.0f,
        AppConstants::POSITION_SOL_Y - AppConstants::HURTBOX_WORM_QUEUE_HAUTEUR,
        AppConstants::HURTBOX_WORM_QUEUE_LARGEUR,
        AppConstants::HURTBOX_WORM_QUEUE_HAUTEUR
    );
}

bool Worm::estMort() const {
    return m_etatActuel == EtatWorm::Mort;
}

void Worm::dessiner(sf::RenderWindow& fenetre, bool afficherHitboxes) const {
    fenetre.draw(m_sprite);
    dessinerBarreVieEnnemi(fenetre);

    if (!estMort()) {
        fenetre.draw(m_textePvRestants);
        if (m_etatActuel == EtatWorm::Etourdi) {
            fenetre.draw(m_texteStun);
        }
    }

    if (afficherHitboxes && !estMort()) {
        sf::FloatRect hbCorps = getHurtboxCorps();
        sf::RectangleShape rectCorps(sf::Vector2f(hbCorps.width, hbCorps.height));
        rectCorps.setPosition(hbCorps.left, hbCorps.top);
        rectCorps.setFillColor(sf::Color(0, 255, 0, 45));
        rectCorps.setOutlineThickness(1.5f);
        rectCorps.setOutlineColor(sf::Color::Green);
        fenetre.draw(rectCorps);

        sf::FloatRect hbQueue = getHurtboxQueue();
        sf::RectangleShape rectQueue(sf::Vector2f(hbQueue.width, hbQueue.height));
        rectQueue.setPosition(hbQueue.left, hbQueue.top);
        rectQueue.setFillColor(sf::Color(0, 220, 120, 45));
        rectQueue.setOutlineThickness(1.5f);
        rectQueue.setOutlineColor(sf::Color(0, 220, 120));
        fenetre.draw(rectQueue);
    }
}