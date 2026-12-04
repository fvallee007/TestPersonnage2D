#include "ChauveSouris.h"
#include "AppConstants.h"
#include <algorithm>
#include <cmath>

namespace {
    constexpr float DECALAGE_TETE_CHAUVE_SOURIS_X = 25.0f;
    constexpr float LARGEUR_HURTBOX_TETE_BAT = 66.0f;
    constexpr float HAUTEUR_HURTBOX_TETE_BAT = 48.0f;
}

ChauveSouris::ChauveSouris()
    : Minion(
        AppConstants::PV_MAX_CHAUVE_SOURIS,
        AppConstants::OFFSET_BARRE_VIE_CHAUVE_SOURIS_Y,
        AppConstants::BARRE_VIE_CHAUVE_SOURIS_LARGEUR,
        AppConstants::BARRE_VIE_CHAUVE_SOURIS_HAUTEUR,
        sf::Color(195, 95, 235),
        sf::Color(190, 175, 135, 200)
    )
    , m_etat(EtatChauveSouris::EnAttenteRespawn)
    , m_ciblePique(AppConstants::POSITION_DEPART_HERO_X, AppConstants::POSITION_SOL_Y - 48.0f)
    , m_morsureDejaTouchee(false)
    , m_estAuSolMort(false)
    , m_cotePatrouille(1.0f)
    , m_tempsVolSinus(0.0f)
    , m_timerCooldownPique(1.60f)
    , m_timerEtatMort(0.0f)
{
    m_position = sf::Vector2f(AppConstants::POSITION_DEPART_CHAUVE_SOURIS_X, AppConstants::ALTITUDE_PATROUILLE_CHAUVE_SOURIS_Y);
}

bool ChauveSouris::initialiser(const sf::Font& police) {
    initialiserBase(&police);

    if (!m_animFly.chargerPlanche(
        AppConstants::CHEMIN_BAT_FLY, AppConstants::NB_PLANS_BAT_FLY, AppConstants::DUREE_PLAN_BAT_FLY, true)) {
        return false;
    }

    if (!m_animFlyToFall.chargerPlanche(
        AppConstants::CHEMIN_BAT_FLY_TO_FALL, AppConstants::NB_PLANS_BAT_FLY_TO_FALL, AppConstants::DUREE_PLAN_BAT_FLY_TO_FALL, false)) {
        return false;
    }

    if (!m_animFall.chargerPlanche(
        AppConstants::CHEMIN_BAT_FALL, AppConstants::NB_PLANS_BAT_FALL, AppConstants::DUREE_PLAN_BAT_FALL, true)) {
        return false;
    }

    if (!m_animAttack.chargerPlanche(
        AppConstants::CHEMIN_BAT_ATTACK, AppConstants::NB_PLANS_BAT_ATTACK, AppConstants::DUREE_PLAN_BAT_ATTACK, false)) {
        return false;
    }

    if (!m_animHurt.chargerPlanche(
        AppConstants::CHEMIN_BAT_HURT, AppConstants::NB_PLANS_BAT_HURT, AppConstants::DUREE_PLAN_BAT_HURT, false)) {
        return false;
    }

    if (!m_animDeath.chargerPlanche(
        AppConstants::CHEMIN_BAT_DEATH, AppConstants::NB_PLANS_BAT_DEATH, AppConstants::DUREE_PLAN_BAT_DEATH, false)) {
        return false;
    }

    if (!m_ascensionTrophee.animVol.chargerPlanche(
        AppConstants::CHEMIN_BAT_FLY, AppConstants::NB_PLANS_BAT_FLY, AppConstants::DUREE_PLAN_BAT_FLY * 0.85f, true)) {
        return false;
    }

    placerEnAttente();
    return true;
}

void ChauveSouris::placerEnAttente() {
    reinitialiserStatsVie();
    m_position = sf::Vector2f(AppConstants::POSITION_DEPART_CHAUVE_SOURIS_X, AppConstants::ALTITUDE_PATROUILLE_CHAUVE_SOURIS_Y);
    m_vitesse = sf::Vector2f(0.0f, 0.0f);
    m_regardeADroite = false;
    m_morsureDejaTouchee = false;
    m_estAuSolMort = false;
    m_cotePatrouille = 1.0f;
    m_tempsVolSinus = 0.0f;
    m_timerCooldownPique = 1.60f;
    m_timerEtatMort = 0.0f;
    m_textesFlottants.clear();
    m_ascensionTrophee.active = false;
    changerEtat(EtatChauveSouris::EnAttenteRespawn);
}

void ChauveSouris::reinitialiserCombat() {
    placerEnAttente();
}

void ChauveSouris::invoquerEnVol(float positionX, bool regardeADroite) {
    reinitialiserStatsVie();
    float posClampedX = std::clamp(positionX, 80.0f, static_cast<float>(AppConstants::LARGEUR_FENETRE) - 80.0f);
    m_position = sf::Vector2f(posClampedX, 135.0f);
    m_vitesse = sf::Vector2f(0.0f, 0.0f);
    m_regardeADroite = regardeADroite;
    m_morsureDejaTouchee = false;
    m_estAuSolMort = false;
    m_cotePatrouille = regardeADroite ? -1.0f : 1.0f;
    m_timerCooldownPique = 1.40f;
    m_timerEtatMort = 0.0f;
    changerEtat(EtatChauveSouris::Patrouille);
    mettreAJourSprite();
}

void ChauveSouris::changerEtat(EtatChauveSouris nouvelEtat) {
    if (m_etat == nouvelEtat) {
        return;
    }

    m_etat = nouvelEtat;

    switch (m_etat) {
    case EtatChauveSouris::Patrouille:
    case EtatChauveSouris::Remontee:
        m_animFly.reinitialiser();
        break;
    case EtatChauveSouris::AmorcerPique:
        m_animFlyToFall.reinitialiser();
        break;
    case EtatChauveSouris::Pique:
        m_animFall.reinitialiser();
        break;
    case EtatChauveSouris::Attaque:
        m_animAttack.reinitialiser();
        break;
    case EtatChauveSouris::Hurt:
        m_animHurt.reinitialiser();
        break;
    case EtatChauveSouris::ChuteMort:
        m_animDeath.reinitialiser();
        break;
    case EtatChauveSouris::EnAttenteRespawn:
        break;
    }
}

bool ChauveSouris::lancerPique(float cibleX, float cibleY) {
    if (m_etat != EtatChauveSouris::Patrouille) {
        return false;
    }

    bool attaqueDepuisLaGauche = (m_position.x <= cibleX);
    float decalageAvantCibleX = attaqueDepuisLaGauche ? -44.0f : 44.0f;
    m_ciblePique = sf::Vector2f(cibleX + decalageAvantCibleX, cibleY - 46.0f);
    m_regardeADroite = attaqueDepuisLaGauche;
    m_morsureDejaTouchee = false;
    m_timerCooldownPique = AppConstants::COOLDOWN_PIQUE_CHAUVE_SOURIS;
    changerEtat(EtatChauveSouris::AmorcerPique);
    return true;
}

bool ChauveSouris::subirDegat(int degats) {
    if (!estActive()) {
        return false;
    }

    m_timerPauseTrainee = AppConstants::DELAI_PAUSE_TRAINEE_DEGAT;
    m_pointsDeVie = std::max(0, m_pointsDeVie - degats);
    ajouterTexteDegatFlottant(degats);

    if (m_pointsDeVie == 0) {
        m_estAuSolMort = false;
        m_timerEtatMort = AppConstants::DUREE_CADAVRE_CHAUVE_SOURIS;
        m_vitesse = sf::Vector2f(0.0f, 120.0f);
        changerEtat(EtatChauveSouris::ChuteMort);
        return true;
    }

    m_vitesse = sf::Vector2f(m_regardeADroite ? -90.0f : 90.0f, -80.0f);
    changerEtat(EtatChauveSouris::Hurt);
    return false;
}

void ChauveSouris::forcerChuteFinManche() {
    if (m_etat == EtatChauveSouris::ChuteMort || m_etat == EtatChauveSouris::EnAttenteRespawn) {
        return;
    }

    m_pointsDeVie = 0;
    m_estAuSolMort = false;
    m_timerEtatMort = 999.0f;
    m_vitesse = sf::Vector2f(0.0f, 140.0f);
    changerEtat(EtatChauveSouris::ChuteMort);
}

void ChauveSouris::marquerAttaqueCommeTouchee() {
    m_morsureDejaTouchee = true;
}

void ChauveSouris::ajouterTexteDegatFlottant(int degats) {
    if (m_police == nullptr) {
        return;
    }

    float decalageTeteX = m_regardeADroite ? DECALAGE_TETE_CHAUVE_SOURIS_X : -DECALAGE_TETE_CHAUVE_SOURIS_X;

    TexteDegatFlottant item;
    item.texte.setFont(*m_police);
    item.texte.setStyle(sf::Text::Bold);
    item.texte.setCharacterSize(17);
    item.texte.setFillColor(sf::Color(255, 130, 110));
    item.texte.setString("-" + std::to_string(degats));

    sf::FloatRect bounds = item.texte.getLocalBounds();
    item.texte.setOrigin(bounds.width / 2.0f, bounds.height / 2.0f);
    item.texte.setPosition(m_position.x + decalageTeteX, m_position.y - AppConstants::OFFSET_BARRE_VIE_CHAUVE_SOURIS_Y - 14.0f);
    item.dureeMax = AppConstants::DUREE_AFFICHAGE_DEGAT_FLOTTANT;
    item.tempsRestant = item.dureeMax;

    m_textesFlottants.push_back(std::move(item));
}

void ChauveSouris::afficherProgressionCompteur(const sf::Vector2f& positionDepart, int totalAbattues, int prochainPalier) {
    if (m_police == nullptr) {
        return;
    }

    TexteDegatFlottant item;
    item.texte.setFont(*m_police);
    item.texte.setStyle(sf::Text::Bold);
    item.texte.setCharacterSize(16);
    item.texte.setFillColor(sf::Color(225, 200, 255));

    if (prochainPalier > 0) {
        item.texte.setString(std::to_string(totalAbattues) + " / " + std::to_string(prochainPalier));
    }
    else {
        item.texte.setString(std::to_string(totalAbattues) + " (PLATINE)");
    }

    sf::FloatRect bounds = item.texte.getLocalBounds();
    item.texte.setOrigin(bounds.width / 2.0f, bounds.height / 2.0f);
    item.texte.setPosition(positionDepart.x, positionDepart.y - 26.0f);
    item.dureeMax = 1.25f;
    item.tempsRestant = item.dureeMax;

    m_textesFlottants.push_back(std::move(item));
}

void ChauveSouris::declencherAscensionTrophee(const sf::Vector2f& positionDepart, int palierAtteint) {
    if (m_police == nullptr) {
        return;
    }

    m_ascensionTrophee.active = true;
    m_ascensionTrophee.position = positionDepart;
    m_ascensionTrophee.tempsEcoule = 0.0f;
    m_ascensionTrophee.dureeTotale = 2.75f;
    m_ascensionTrophee.couleur = getCouleurPalier(palierAtteint);
    m_ascensionTrophee.animVol.reinitialiser();

    m_ascensionTrophee.textePalier.setFont(*m_police);
    m_ascensionTrophee.textePalier.setStyle(sf::Text::Bold);
    m_ascensionTrophee.textePalier.setCharacterSize(26);
    m_ascensionTrophee.textePalier.setFillColor(m_ascensionTrophee.couleur);
    m_ascensionTrophee.textePalier.setOutlineThickness(1.5f);
    m_ascensionTrophee.textePalier.setOutlineColor(sf::Color(15, 16, 24));
    m_ascensionTrophee.textePalier.setString(std::to_string(palierAtteint));

    sf::FloatRect bNum = m_ascensionTrophee.textePalier.getLocalBounds();
    m_ascensionTrophee.textePalier.setOrigin(bNum.width / 2.0f, bNum.height / 2.0f);

    m_ascensionTrophee.texteTitre.setFont(*m_police);
    m_ascensionTrophee.texteTitre.setStyle(sf::Text::Bold);
    m_ascensionTrophee.texteTitre.setCharacterSize(14);
    m_ascensionTrophee.texteTitre.setFillColor(m_ascensionTrophee.couleur);
    m_ascensionTrophee.texteTitre.setOutlineThickness(1.0f);
    m_ascensionTrophee.texteTitre.setOutlineColor(sf::Color(15, 16, 24));
    m_ascensionTrophee.texteTitre.setString("TROPHEE " + getNomPalier(palierAtteint));

    sf::FloatRect bTitre = m_ascensionTrophee.texteTitre.getLocalBounds();
    m_ascensionTrophee.texteTitre.setOrigin(bTitre.width / 2.0f, bTitre.height / 2.0f);
}

void ChauveSouris::mettreAJourBarreVieEtTextes(float dt) {
    mettreAJourBarreVie(dt);

    for (auto& item : m_textesFlottants) {
        item.tempsRestant -= dt;
        item.texte.move(0.0f, -AppConstants::VITESSE_MONTEE_DEGAT_FLOTTANT * dt);

        float ratioAlpha = std::clamp(item.tempsRestant / item.dureeMax, 0.0f, 1.0f);
        sf::Color couleur = item.texte.getFillColor();
        couleur.a = static_cast<sf::Uint8>(255.0f * ratioAlpha);
        item.texte.setFillColor(couleur);
    }

    m_textesFlottants.erase(
        std::remove_if(m_textesFlottants.begin(), m_textesFlottants.end(),
            [](const TexteDegatFlottant& item) { return item.tempsRestant <= 0.0f; }),
        m_textesFlottants.end()
    );

    if (m_ascensionTrophee.active) {
        m_ascensionTrophee.tempsEcoule += dt;
        m_ascensionTrophee.animVol.mettreAJour(dt);
        m_ascensionTrophee.position.y -= 92.0f * dt;
        m_ascensionTrophee.position.x += std::sin(m_ascensionTrophee.tempsEcoule * 5.5f) * 28.0f * dt;

        if (m_ascensionTrophee.tempsEcoule >= m_ascensionTrophee.dureeTotale) {
            m_ascensionTrophee.active = false;
        }
    }
}

void ChauveSouris::mettreAJour(
    float dt,
    const ContexteCibleWorm& cible,
    bool wormEstEnChargePsychique,
    bool wormEstMort,
    bool iaActive)
{
    mettreAJourBarreVieEtTextes(dt);
    m_tempsVolSinus += dt;

    if (m_etat == EtatChauveSouris::EnAttenteRespawn) {
        return;
    }

    if (m_etat == EtatChauveSouris::ChuteMort) {
        if (!m_estAuSolMort) {
            m_vitesse.y += AppConstants::GRAVITE * 0.65f * dt;
            m_position.y += m_vitesse.y * dt;
            if (m_position.y >= AppConstants::POSITION_SOL_Y - 8.0f) {
                m_position.y = AppConstants::POSITION_SOL_Y - 8.0f;
                m_vitesse = sf::Vector2f(0.0f, 0.0f);
                m_estAuSolMort = true;
            }
        }
        m_animDeath.mettreAJour(dt);

        if (m_estAuSolMort && !wormEstMort) {
            m_timerEtatMort -= dt;
            if (m_timerEtatMort <= 0.0f) {
                changerEtat(EtatChauveSouris::EnAttenteRespawn);
                return;
            }
        }

        mettreAJourSprite();
        return;
    }

    if (m_timerCooldownPique > 0.0f) {
        m_timerCooldownPique = std::max(0.0f, m_timerCooldownPique - dt);
    }

    if (m_etat == EtatChauveSouris::Hurt) {
        m_position += m_vitesse * dt;
        m_position.x = std::clamp(m_position.x, 70.0f, static_cast<float>(AppConstants::LARGEUR_FENETRE) - 70.0f);
        m_position.y = std::clamp(m_position.y, 85.0f, AppConstants::POSITION_SOL_Y - 40.0f);
        m_animHurt.mettreAJour(dt);
        if (m_animHurt.estTerminee()) {
            changerEtat(EtatChauveSouris::Remontee);
        }
        mettreAJourSprite();
        return;
    }

    float altitudeCroisiereCible = cible.estSurPlateforme
        ? AppConstants::ALTITUDE_PATROUILLE_PLATEFORME_CHAUVE_SOURIS_Y
        : AppConstants::ALTITUDE_PATROUILLE_CHAUVE_SOURIS_Y;

    const float largeurArene = static_cast<float>(AppConstants::LARGEUR_FENETRE);
    const float margeBordX = 65.0f;
    auto calculerPositionAttenteX = [&]() -> float {
        float coteEffectif = m_cotePatrouille;
        float espaceDuCote = (coteEffectif < 0.0f)
            ? (cible.positionX - margeBordX)
            : (largeurArene - margeBordX - cible.positionX);

        if (espaceDuCote < 75.0f) {
            coteEffectif = -coteEffectif;
            espaceDuCote = (coteEffectif < 0.0f)
                ? (cible.positionX - margeBordX)
                : (largeurArene - margeBordX - cible.positionX);
        }

        float retrait = std::min(165.0f, std::max(75.0f, espaceDuCote));
        return std::clamp(cible.positionX + coteEffectif * retrait, margeBordX, largeurArene - margeBordX);
        };

    if (m_etat == EtatChauveSouris::Patrouille) {
        m_animFly.mettreAJour(dt);

        float cibleVolX = calculerPositionAttenteX();
        float cibleVolY = altitudeCroisiereCible + std::sin(m_tempsVolSinus * 3.4f) * 20.0f;

        sf::Vector2f delta(cibleVolX - m_position.x, cibleVolY - m_position.y);
        float dist = std::sqrt(delta.x * delta.x + delta.y * delta.y);
        if (dist > 4.0f) {
            sf::Vector2f dir = delta / dist;
            float vitesse = std::min(AppConstants::VITESSE_VOL_CHAUVE_SOURIS, dist * 3.5f);
            m_position += dir * (vitesse * dt);
        }

        m_regardeADroite = (cible.positionX >= m_position.x);

        float distanceX = std::abs(cible.positionX - m_position.x);
        bool coteGaucheCible = (cibleVolX < cible.positionX);
        bool bonCoteCible = coteGaucheCible ? (m_position.x < cible.positionX - 25.0f) : (m_position.x > cible.positionX + 25.0f);
        if (iaActive && !cible.estMort && !wormEstEnChargePsychique && m_timerCooldownPique <= 0.0f && bonCoteCible && distanceX >= 55.0f && distanceX <= 260.0f) {
            lancerPique(cible.positionX, cible.positionY);
        }
    }
    else if (m_etat == EtatChauveSouris::AmorcerPique) {
        m_animFlyToFall.mettreAJour(dt);
        if (m_animFlyToFall.estTerminee()) {
            changerEtat(EtatChauveSouris::Pique);
        }
    }
    else if (m_etat == EtatChauveSouris::Pique) {
        m_animFall.mettreAJour(dt);
        sf::Vector2f delta = m_ciblePique - m_position;
        float dist = std::sqrt(delta.x * delta.x + delta.y * delta.y);

        if (dist <= 14.0f || m_position.y >= AppConstants::POSITION_SOL_Y - 28.0f) {
            changerEtat(EtatChauveSouris::Attaque);
        }
        else {
            sf::Vector2f dir = delta / dist;
            m_position += dir * (AppConstants::VITESSE_PIQUE_CHAUVE_SOURIS * dt);
        }
    }
    else if (m_etat == EtatChauveSouris::Attaque) {
        m_animAttack.mettreAJour(dt);
        float avance = (m_regardeADroite ? 1.0f : -1.0f) * 65.0f * dt;
        m_position.x = std::clamp(m_position.x + avance, 65.0f, largeurArene - 65.0f);
        if (m_animAttack.estTerminee()) {
            m_cotePatrouille = -m_cotePatrouille;
            changerEtat(EtatChauveSouris::Remontee);
        }
    }
    else if (m_etat == EtatChauveSouris::Remontee) {
        m_animFly.mettreAJour(dt);

        float cibleRetourX = calculerPositionAttenteX();
        float cibleRetourY = altitudeCroisiereCible;

        sf::Vector2f delta(cibleRetourX - m_position.x, cibleRetourY - m_position.y);
        float dist = std::sqrt(delta.x * delta.x + delta.y * delta.y);

        if (dist > 6.0f) {
            sf::Vector2f dir = delta / dist;
            if (std::abs(delta.x) > 10.0f) {
                m_regardeADroite = (delta.x > 0.0f);
            }
            m_position += dir * (AppConstants::VITESSE_VOL_CHAUVE_SOURIS * 1.25f * dt);
            m_position.x = std::clamp(m_position.x, margeBordX, largeurArene - margeBordX);
        }

        if (dist <= 18.0f) {
            m_position = sf::Vector2f(cibleRetourX, cibleRetourY);
            m_regardeADroite = (cible.positionX >= m_position.x);
            changerEtat(EtatChauveSouris::Patrouille);
        }
    }

    mettreAJourSprite();
}

void ChauveSouris::mettreAJourSprite() {
    const Animation* animCourante = &m_animFly;
    switch (m_etat) {
    case EtatChauveSouris::Patrouille:
    case EtatChauveSouris::Remontee:
        animCourante = &m_animFly;
        break;
    case EtatChauveSouris::AmorcerPique:
        animCourante = &m_animFlyToFall;
        break;
    case EtatChauveSouris::Pique:
        animCourante = &m_animFall;
        break;
    case EtatChauveSouris::Attaque:
        animCourante = &m_animAttack;
        break;
    case EtatChauveSouris::Hurt:
        animCourante = &m_animHurt;
        break;
    case EtatChauveSouris::ChuteMort:
        animCourante = &m_animDeath;
        break;
    case EtatChauveSouris::EnAttenteRespawn:
        return;
    }

    m_sprite.setTexture(animCourante->getTextureActuelle(), true);
    m_sprite.setTextureRect(animCourante->getRectActuel());

    sf::FloatRect bounds = m_sprite.getLocalBounds();
    m_sprite.setOrigin(bounds.width / 2.0f, bounds.height / 2.0f);

    float echelleX = m_regardeADroite ? AppConstants::ECHELLE_CHAUVE_SOURIS : -AppConstants::ECHELLE_CHAUVE_SOURIS;
    m_sprite.setScale(echelleX, AppConstants::ECHELLE_CHAUVE_SOURIS);
    m_sprite.setPosition(m_position);
}

void ChauveSouris::dessiner(sf::RenderWindow& fenetre, bool afficherHitboxes) const {
    if (m_etat != EtatChauveSouris::EnAttenteRespawn) {
        fenetre.draw(m_sprite);

        float decalageTeteX = m_regardeADroite ? DECALAGE_TETE_CHAUVE_SOURIS_X : -DECALAGE_TETE_CHAUVE_SOURIS_X;
        dessinerBarreVie(fenetre, true, decalageTeteX);

        if (afficherHitboxes && estActive()) {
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
                rectHit.setFillColor(sf::Color(255, 50, 50, 75));
                rectHit.setOutlineThickness(1.5f);
                rectHit.setOutlineColor(sf::Color::Red);
                fenetre.draw(rectHit);
            }
        }
    }

    for (const auto& item : m_textesFlottants) {
        fenetre.draw(item.texte);
    }

    if (m_ascensionTrophee.active) {
        float progression = std::clamp(m_ascensionTrophee.tempsEcoule / m_ascensionTrophee.dureeTotale, 0.0f, 1.0f);
        float alphaRatio = (progression < 0.15f)
            ? (progression / 0.15f)
            : (1.0f - (progression - 0.15f) / 0.85f);
        sf::Uint8 alpha = static_cast<sf::Uint8>(255.0f * std::clamp(alphaRatio, 0.0f, 1.0f));

        sf::Sprite spriteSpectre;
        spriteSpectre.setTexture(m_ascensionTrophee.animVol.getTextureActuelle(), true);
        spriteSpectre.setTextureRect(m_ascensionTrophee.animVol.getRectActuel());
        sf::FloatRect bSpec = spriteSpectre.getLocalBounds();
        spriteSpectre.setOrigin(bSpec.width / 2.0f, bSpec.height / 2.0f);

        float echelleSpectre = AppConstants::ECHELLE_CHAUVE_SOURIS * (1.15f + 0.25f * progression);
        spriteSpectre.setScale(echelleSpectre, echelleSpectre);
        spriteSpectre.setPosition(m_ascensionTrophee.position);

        sf::Color teinte = m_ascensionTrophee.couleur;
        teinte.a = alpha;
        spriteSpectre.setColor(teinte);
        fenetre.draw(spriteSpectre);

        sf::Text txtNum = m_ascensionTrophee.textePalier;
        sf::Color cNum = m_ascensionTrophee.couleur;
        cNum.a = alpha;
        sf::Color cOut = sf::Color(15, 16, 24, alpha);
        txtNum.setFillColor(cNum);
        txtNum.setOutlineColor(cOut);
        txtNum.setPosition(m_ascensionTrophee.position.x, m_ascensionTrophee.position.y - 44.0f);
        fenetre.draw(txtNum);

        sf::Text txtTitre = m_ascensionTrophee.texteTitre;
        txtTitre.setFillColor(cNum);
        txtTitre.setOutlineColor(cOut);
        txtTitre.setPosition(m_ascensionTrophee.position.x, m_ascensionTrophee.position.y - 68.0f);
        fenetre.draw(txtTitre);
    }
}

bool ChauveSouris::estActive() const {
    return m_etat != EtatChauveSouris::ChuteMort && m_etat != EtatChauveSouris::EnAttenteRespawn;
}

bool ChauveSouris::estEnAttenteRespawn() const {
    return m_etat == EtatChauveSouris::EnAttenteRespawn;
}

bool ChauveSouris::aUneAttaqueActive() const {
    if (m_etat != EtatChauveSouris::Attaque || m_morsureDejaTouchee) {
        return false;
    }
    std::size_t idx = m_animAttack.getIndexActuel();
    return idx >= 7 && idx <= 9;
}

sf::FloatRect ChauveSouris::getHurtbox() const {
    float decalageTeteX = m_regardeADroite ? DECALAGE_TETE_CHAUVE_SOURIS_X : -DECALAGE_TETE_CHAUVE_SOURIS_X;
    return sf::FloatRect(
        m_position.x + decalageTeteX - LARGEUR_HURTBOX_TETE_BAT / 2.0f,
        m_position.y - HAUTEUR_HURTBOX_TETE_BAT / 2.0f + 4.0f,
        LARGEUR_HURTBOX_TETE_BAT,
        HAUTEUR_HURTBOX_TETE_BAT
    );
}

sf::FloatRect ChauveSouris::getHitboxAttaque() const {
    float decalageX = m_regardeADroite ? 28.0f : -28.0f;
    return sf::FloatRect(
        m_position.x + decalageX - AppConstants::HITBOX_MORSURE_CHAUVE_SOURIS_LARGEUR / 2.0f,
        m_position.y - AppConstants::HITBOX_MORSURE_CHAUVE_SOURIS_HAUTEUR / 2.0f + 8.0f,
        AppConstants::HITBOX_MORSURE_CHAUVE_SOURIS_LARGEUR,
        AppConstants::HITBOX_MORSURE_CHAUVE_SOURIS_HAUTEUR
    );
}

int ChauveSouris::getProchainPalier(int totalAbattues) {
    if (totalAbattues < AppConstants::PALIER_TROPHEE_BRONZE) return AppConstants::PALIER_TROPHEE_BRONZE;
    if (totalAbattues < AppConstants::PALIER_TROPHEE_ARGENT) return AppConstants::PALIER_TROPHEE_ARGENT;
    if (totalAbattues < AppConstants::PALIER_TROPHEE_OR) return AppConstants::PALIER_TROPHEE_OR;
    if (totalAbattues < AppConstants::PALIER_TROPHEE_PLATINE) return AppConstants::PALIER_TROPHEE_PLATINE;
    return 0;
}

int ChauveSouris::getPalierActuel(int totalAbattues) {
    if (totalAbattues >= AppConstants::PALIER_TROPHEE_PLATINE) return AppConstants::PALIER_TROPHEE_PLATINE;
    if (totalAbattues >= AppConstants::PALIER_TROPHEE_OR) return AppConstants::PALIER_TROPHEE_OR;
    if (totalAbattues >= AppConstants::PALIER_TROPHEE_ARGENT) return AppConstants::PALIER_TROPHEE_ARGENT;
    if (totalAbattues >= AppConstants::PALIER_TROPHEE_BRONZE) return AppConstants::PALIER_TROPHEE_BRONZE;
    return 0;
}

std::string ChauveSouris::getNomPalier(int palier) {
    switch (palier) {
    case AppConstants::PALIER_TROPHEE_BRONZE:  return "BRONZE";
    case AppConstants::PALIER_TROPHEE_ARGENT:  return "ARGENT";
    case AppConstants::PALIER_TROPHEE_OR:      return "OR";
    case AppConstants::PALIER_TROPHEE_PLATINE: return "PLATINE";
    default:                                   return "AUCUN";
    }
}

sf::Color ChauveSouris::getCouleurPalier(int palier) {
    switch (palier) {
    case AppConstants::PALIER_TROPHEE_BRONZE:  return sf::Color(225, 145, 75);
    case AppConstants::PALIER_TROPHEE_ARGENT:  return sf::Color(215, 232, 250);
    case AppConstants::PALIER_TROPHEE_OR:      return sf::Color(255, 215, 65);
    case AppConstants::PALIER_TROPHEE_PLATINE: return sf::Color(155, 245, 255);
    default:                                   return sf::Color(200, 205, 220);
    }
}