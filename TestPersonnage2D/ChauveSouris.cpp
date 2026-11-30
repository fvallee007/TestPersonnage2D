#include "ChauveSouris.h"
#include "AppConstants.h"
#include <algorithm>
#include <cmath>

ChauveSouris::ChauveSouris()
    : m_etat(EtatChauveSouris::Patrouille)
    , m_position(AppConstants::POSITION_DEPART_CHAUVE_SOURIS_X, AppConstants::ALTITUDE_PATROUILLE_CHAUVE_SOURIS_Y)
    , m_velocite(0.0f, 0.0f)
    , m_ciblePique(AppConstants::POSITION_DEPART_HERO_X, AppConstants::POSITION_SOL_Y - 48.0f)
    , m_regardeADroite(false)
    , m_morsureDejaTouchee(false)
    , m_estAuSolMort(false)
    , m_cotePatrouille(1.0f)
    , m_pointsDeVie(AppConstants::PV_MAX_CHAUVE_SOURIS)
    , m_pointsDeVieMax(AppConstants::PV_MAX_CHAUVE_SOURIS)
    , m_vieAfficheeRetard(static_cast<float>(AppConstants::PV_MAX_CHAUVE_SOURIS))
    , m_timerPauseTrainee(0.0f)
    , m_tempsVolSinus(0.0f)
    , m_timerCooldownPique(2.20f)
    , m_timerEtatMort(0.0f)
    , m_timerRespawn(0.0f)
{
}

bool ChauveSouris::initialiser(const sf::Font& police) {
    m_police = police;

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

    // Prépare aussi l'animation de vol spectrale pour la renaissance lors d'un trophée
    if (!m_ascensionTrophee.animVol.chargerPlanche(
        AppConstants::CHEMIN_BAT_FLY, AppConstants::NB_PLANS_BAT_FLY, AppConstants::DUREE_PLAN_BAT_FLY * 0.85f, true)) {
        return false;
    }

    mettreAJourSprite();
    return true;
}

void ChauveSouris::reinitialiserCombat() {
    m_pointsDeVie = m_pointsDeVieMax;
    m_vieAfficheeRetard = static_cast<float>(m_pointsDeVieMax);
    m_timerPauseTrainee = 0.0f;
    m_position = sf::Vector2f(AppConstants::POSITION_DEPART_CHAUVE_SOURIS_X, AppConstants::ALTITUDE_PATROUILLE_CHAUVE_SOURIS_Y);
    m_velocite = sf::Vector2f(0.0f, 0.0f);
    m_regardeADroite = false;
    m_morsureDejaTouchee = false;
    m_estAuSolMort = false;
    m_cotePatrouille = 1.0f;
    m_tempsVolSinus = 0.0f;
    m_timerCooldownPique = 2.20f;
    m_timerEtatMort = 0.0f;
    m_timerRespawn = 0.0f;
    m_textesFlottants.clear();
    m_ascensionTrophee.active = false;
    changerEtat(EtatChauveSouris::Patrouille);
    mettreAJourSprite();
}

void ChauveSouris::reapparaitreEnVol() {
    m_pointsDeVie = m_pointsDeVieMax;
    m_vieAfficheeRetard = static_cast<float>(m_pointsDeVieMax);
    m_timerPauseTrainee = 0.0f;
    m_position = sf::Vector2f(AppConstants::POSITION_DEPART_CHAUVE_SOURIS_X + 120.0f, 95.0f);
    m_velocite = sf::Vector2f(0.0f, 0.0f);
    m_regardeADroite = false;
    m_morsureDejaTouchee = false;
    m_estAuSolMort = false;
    m_cotePatrouille = 1.0f;
    m_timerCooldownPique = 2.40f;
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

    // Vise juste devant le buste du Chevalier (côté attaque) pour le frapper sans dépasser sa hurtbox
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
        m_velocite = sf::Vector2f(0.0f, 120.0f);
        changerEtat(EtatChauveSouris::ChuteMort);
        return true;
    }

    m_velocite = sf::Vector2f(m_regardeADroite ? -90.0f : 90.0f, -80.0f);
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
    m_velocite = sf::Vector2f(0.0f, 140.0f);
    changerEtat(EtatChauveSouris::ChuteMort);
}

void ChauveSouris::marquerMorsureDejaTouchee() {
    m_morsureDejaTouchee = true;
}

void ChauveSouris::ajouterTexteDegatFlottant(int degats) {
    TexteDegatFlottant item;
    item.texte.setFont(m_police);
    item.texte.setStyle(sf::Text::Bold);
    item.texte.setCharacterSize(17);
    item.texte.setFillColor(sf::Color(255, 130, 110));
    item.texte.setString("-" + std::to_string(degats));

    sf::FloatRect bounds = item.texte.getLocalBounds();
    item.texte.setOrigin(bounds.width / 2.0f, bounds.height / 2.0f);
    item.texte.setPosition(m_position.x, m_position.y - AppConstants::OFFSET_BARRE_VIE_CHAUVE_SOURIS_Y - 14.0f);
    item.dureeMax = AppConstants::DUREE_AFFICHAGE_DEGAT_FLOTTANT;
    item.tempsRestant = item.dureeMax;

    m_textesFlottants.push_back(std::move(item));
}

void ChauveSouris::afficherProgressionCompteur(const sf::Vector2f& positionDepart, int totalAbattues, int prochainPalier) {
    TexteDegatFlottant item;
    item.texte.setFont(m_police);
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
    m_ascensionTrophee.active = true;
    m_ascensionTrophee.position = positionDepart;
    m_ascensionTrophee.tempsEcoule = 0.0f;
    m_ascensionTrophee.dureeTotale = 2.75f;
    m_ascensionTrophee.couleur = getCouleurPalier(palierAtteint);
    m_ascensionTrophee.animVol.reinitialiser();

    m_ascensionTrophee.textePalier.setFont(m_police);
    m_ascensionTrophee.textePalier.setStyle(sf::Text::Bold);
    m_ascensionTrophee.textePalier.setCharacterSize(26);
    m_ascensionTrophee.textePalier.setFillColor(m_ascensionTrophee.couleur);
    m_ascensionTrophee.textePalier.setOutlineThickness(1.5f);
    m_ascensionTrophee.textePalier.setOutlineColor(sf::Color(15, 16, 24));
    m_ascensionTrophee.textePalier.setString(std::to_string(palierAtteint));

    sf::FloatRect bNum = m_ascensionTrophee.textePalier.getLocalBounds();
    m_ascensionTrophee.textePalier.setOrigin(bNum.width / 2.0f, bNum.height / 2.0f);

    m_ascensionTrophee.texteTitre.setFont(m_police);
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
        // S'élève doucement en battant des ailes avec une légère ondulation horizontale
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
        if (!wormEstMort) {
            m_timerRespawn -= dt;
            if (m_timerRespawn <= 0.0f) {
                reapparaitreEnVol();
            }
        }
        return;
    }

    if (m_etat == EtatChauveSouris::ChuteMort) {
        if (!m_estAuSolMort) {
            m_velocite.y += AppConstants::GRAVITE * 0.65f * dt;
            m_position.y += m_velocite.y * dt;
            if (m_position.y >= AppConstants::POSITION_SOL_Y - 8.0f) {
                m_position.y = AppConstants::POSITION_SOL_Y - 8.0f;
                m_velocite = sf::Vector2f(0.0f, 0.0f);
                m_estAuSolMort = true;
            }
        }
        m_animDeath.mettreAJour(dt);

        if (m_estAuSolMort && !wormEstMort) {
            m_timerEtatMort -= dt;
            if (m_timerEtatMort <= 0.0f) {
                m_timerRespawn = AppConstants::COOLDOWN_RESPAWN_CHAUVE_SOURIS;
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
        m_position += m_velocite * dt;
        m_position.x = std::clamp(m_position.x, 70.0f, static_cast<float>(AppConstants::LARGEUR_FENETRE) - 70.0f);
        m_position.y = std::clamp(m_position.y, 85.0f, AppConstants::POSITION_SOL_Y - 40.0f);
        m_animHurt.mettreAJour(dt);
        if (m_animHurt.estTerminee()) {
            changerEtat(EtatChauveSouris::Remontee);
        }
        mettreAJourSprite();
        return;
    }

    // Altitude relative constante au-dessus du Chevalier (sol ou plateforme) pour conserver le même piqué
    float altitudeCroisiereCible = cible.estSurPlateforme
        ? AppConstants::ALTITUDE_PATROUILLE_PLATEFORME_CHAUVE_SOURIS_Y
        : AppConstants::ALTITUDE_PATROUILLE_CHAUVE_SOURIS_Y;

    // Calcul symétrique de la position d'attente (gauche ou droite) en s'adaptant à l'espace disponible près des bords
    const float largeurArene = static_cast<float>(AppConstants::LARGEUR_FENETRE);
    const float margeBordX = 65.0f;
    auto calculerPositionAttenteX = [&]() -> float {
        float coteEffectif = m_cotePatrouille;
        float espaceDuCote = (coteEffectif < 0.0f)
            ? (cible.positionX - margeBordX)
            : (largeurArene - margeBordX - cible.positionX);

        // Bascule uniquement si le Chevalier est collé au bord (moins de 75 px disponibles)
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

        // Déclenche le piqué une fois positionnée du côté d'attaque choisi (gauche ou droite, même près des bords)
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
        // Légère avancée maîtrisée devant le Chevalier pour que la morsure touche sans traverser sa hurtbox
        float avance = (m_regardeADroite ? 1.0f : -1.0f) * 65.0f * dt;
        m_position.x = std::clamp(m_position.x + avance, 65.0f, largeurArene - 65.0f);
        if (m_animAttack.estTerminee()) {
            // Bascule de côté immédiatement pour remonter directement vers l'autre flanc du Chevalier
            m_cotePatrouille = -m_cotePatrouille;
            changerEtat(EtatChauveSouris::Remontee);
        }
    }
    else if (m_etat == EtatChauveSouris::Remontee) {
        m_animFly.mettreAJour(dt);

        // Remonte directement vers la position d'attente du nouveau côté (traversée au-dessus du Chevalier)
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

void ChauveSouris::dessinerBarreVie(sf::RenderWindow& fenetre) const {
    if (!estActive()) {
        return;
    }

    float largeur = AppConstants::BARRE_VIE_CHAUVE_SOURIS_LARGEUR;
    float hauteur = AppConstants::BARRE_VIE_CHAUVE_SOURIS_HAUTEUR;
    float gauche = m_position.x - largeur / 2.0f;
    float haut = m_position.y - AppConstants::OFFSET_BARRE_VIE_CHAUVE_SOURIS_Y;

    sf::RectangleShape fond(sf::Vector2f(largeur + 4.0f, hauteur + 4.0f));
    fond.setPosition(gauche - 2.0f, haut - 2.0f);
    fond.setFillColor(sf::Color(12, 12, 18, 210));
    fond.setOutlineThickness(1.0f);
    fond.setOutlineColor(sf::Color(190, 175, 135, 200));
    fenetre.draw(fond);

    float ratioRetard = std::clamp(m_vieAfficheeRetard / static_cast<float>(m_pointsDeVieMax), 0.0f, 1.0f);
    if (ratioRetard > 0.0f) {
        sf::RectangleShape barreRetard(sf::Vector2f(largeur * ratioRetard, hauteur));
        barreRetard.setPosition(gauche, haut);
        barreRetard.setFillColor(sf::Color(215, 45, 45, 235));
        fenetre.draw(barreRetard);
    }

    float ratioVie = std::clamp(static_cast<float>(m_pointsDeVie) / static_cast<float>(m_pointsDeVieMax), 0.0f, 1.0f);
    if (ratioVie > 0.0f) {
        sf::RectangleShape barreVie(sf::Vector2f(largeur * ratioVie, hauteur));
        barreVie.setPosition(gauche, haut);
        barreVie.setFillColor(sf::Color(195, 95, 235));
        fenetre.draw(barreVie);
    }
}

void ChauveSouris::dessiner(sf::RenderWindow& fenetre, bool afficherHitboxes) const {
    if (m_etat != EtatChauveSouris::EnAttenteRespawn) {
        fenetre.draw(m_sprite);
        dessinerBarreVie(fenetre);

        if (afficherHitboxes && estActive()) {
            sf::FloatRect hurt = getHurtbox();
            sf::RectangleShape rectHurt(sf::Vector2f(hurt.width, hurt.height));
            rectHurt.setPosition(hurt.left, hurt.top);
            rectHurt.setFillColor(sf::Color(0, 220, 100, 55));
            rectHurt.setOutlineThickness(1.5f);
            rectHurt.setOutlineColor(sf::Color::Green);
            fenetre.draw(rectHurt);

            if (aUneAttaqueMorsureActive()) {
                sf::FloatRect hit = getHitboxMorsure();
                sf::RectangleShape rectHit(sf::Vector2f(hit.width, hit.height));
                rectHit.setPosition(hit.left, hit.top);
                rectHit.setFillColor(sf::Color(255, 50, 50, 75));
                rectHit.setOutlineThickness(1.5f);
                rectHit.setOutlineColor(sf::Color::Red);
                fenetre.draw(rectHit);
            }
        }
    }

    // Textes flottants (dégâts et compteur intermédiaire ex. "14 / 25")
    for (const auto& item : m_textesFlottants) {
        fenetre.draw(item.texte);
    }

    // Chauve-souris spectrale renaissant de ses cendres aux couleurs du palier atteint
    if (m_ascensionTrophee.active) {
        float progression = std::clamp(m_ascensionTrophee.tempsEcoule / m_ascensionTrophee.dureeTotale, 0.0f, 1.0f);
        // Apparition rapide puis disparition progressive vers le haut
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

sf::Vector2f ChauveSouris::getPosition() const {
    return m_position;
}

bool ChauveSouris::estActive() const {
    return m_etat != EtatChauveSouris::ChuteMort && m_etat != EtatChauveSouris::EnAttenteRespawn;
}

bool ChauveSouris::estEnAttenteRespawn() const {
    return m_etat == EtatChauveSouris::EnAttenteRespawn;
}

bool ChauveSouris::aUneAttaqueMorsureActive() const {
    if (m_etat != EtatChauveSouris::Attaque || m_morsureDejaTouchee) {
        return false;
    }
    std::size_t idx = m_animAttack.getIndexActuel();
    return idx >= 7 && idx <= 9;
}

sf::FloatRect ChauveSouris::getHurtbox() const {
    return sf::FloatRect(
        m_position.x - AppConstants::HURTBOX_CHAUVE_SOURIS_LARGEUR / 2.0f,
        m_position.y - AppConstants::HURTBOX_CHAUVE_SOURIS_HAUTEUR / 2.0f,
        AppConstants::HURTBOX_CHAUVE_SOURIS_LARGEUR,
        AppConstants::HURTBOX_CHAUVE_SOURIS_HAUTEUR
    );
}

sf::FloatRect ChauveSouris::getHitboxMorsure() const {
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