#include "WaterPriestess.h"
#include "AppConstants.h"
#include <algorithm>
#include <cmath>

WaterPriestess::WaterPriestess()
    : Personnage(
        AppConstants::PV_MAX_WATER_PRIESTESS,
        AppConstants::ENDURANCE_MAX_WATER_PRIESTESS,
        AppConstants::VITESSE_MARCHE_WATER_PRIESTESS,
        AppConstants::VITESSE_COURSE_WATER_PRIESTESS,
        AppConstants::ECHELLE_WATER_PRIESTESS
    )
    , m_pivotFixeX(144.0f)
    , m_basPiedsFixeY(128.0f)
{
    m_dureePlanMarche = AppConstants::DUREE_PLAN_WATER_PRIESTESS_MARCHE;
    m_dureePlanCourse = AppConstants::DUREE_PLAN_WATER_PRIESTESS_COURSE;
}

float WaterPriestess::getOffsetBarreVieY() const {
    return AppConstants::OFFSET_BARRE_VIE_WATER_PRIESTESS_Y;
}

float WaterPriestess::getVitesseEsquive() const {
    return AppConstants::VITESSE_ESQUIVE_WATER_PRIESTESS;
}

float WaterPriestess::getCoutEnduranceEsquive() const {
    return AppConstants::COUT_ENDURANCE_ESQUIVE_WATER_PRIESTESS;
}

void WaterPriestess::calculerAncrageFixeLigne(int ligneCible, int nbPlansLigne, float& outPivotX, float& outBasPiedsY) const {
    sf::Image img;
    if (!img.loadFromFile(AppConstants::CHEMIN_WATER_PRIESTESS_SHEET) || nbPlansLigne <= 0) {
        outPivotX = 144.0f;
        outBasPiedsY = 128.0f;
        return;
    }

    unsigned int largeurCase = img.getSize().x / static_cast<unsigned int>(AppConstants::COLONNES_WATER_PRIESTESS_SHEET);
    unsigned int hauteurCase = img.getSize().y / static_cast<unsigned int>(AppConstants::LIGNES_WATER_PRIESTESS_SHEET);
    unsigned int debutY = static_cast<unsigned int>(ligneCible) * hauteurCase;
    unsigned int finY = debutY + hauteurCase;

    std::vector<float> pivotsMesuresX;
    std::vector<float> basMesuresY;
    pivotsMesuresX.reserve(nbPlansLigne);
    basMesuresY.reserve(nbPlansLigne);

    for (int col = 0; col < nbPlansLigne; ++col) {
        unsigned int debutX = static_cast<unsigned int>(col) * largeurCase;
        unsigned int finX = debutX + largeurCase;

        unsigned int minY = finY;
        unsigned int maxY = debutY;
        bool pixelTrouve = false;

        for (unsigned int y = debutY; y < finY; ++y) {
            for (unsigned int x = debutX; x < finX; ++x) {
                if (img.getPixel(x, y).a > 15) {
                    if (y < minY) minY = y;
                    if (y > maxY) maxY = y;
                    pixelTrouve = true;
                }
            }
        }

        if (!pixelTrouve) {
            continue;
        }

        float basLocalY = static_cast<float>((maxY - debutY) + 1);
        unsigned int hauteurVisible = (maxY >= minY) ? (maxY - minY + 1) : 1;
        unsigned int debutBandeBasseY = (maxY > debutY + static_cast<unsigned int>(hauteurVisible * 0.42f))
            ? (maxY - static_cast<unsigned int>(hauteurVisible * 0.42f))
            : minY;

        unsigned int minBandeX = finX;
        unsigned int maxBandeX = debutX;
        bool pixelBandeTrouve = false;

        for (unsigned int y = debutBandeBasseY; y <= maxY; ++y) {
            for (unsigned int x = debutX; x < finX; ++x) {
                if (img.getPixel(x, y).a > 15) {
                    if (x < minBandeX) minBandeX = x;
                    if (x > maxBandeX) maxBandeX = x;
                    pixelBandeTrouve = true;
                }
            }
        }

        if (pixelBandeTrouve) {
            float minLocalX = static_cast<float>(minBandeX - debutX);
            float maxLocalX = static_cast<float>(maxBandeX - debutX);
            pivotsMesuresX.push_back((minLocalX + maxLocalX) * 0.5f);
        }
        basMesuresY.push_back(basLocalY);
    }

    outPivotX = static_cast<float>(largeurCase) * 0.5f;
    if (!pivotsMesuresX.empty()) {
        std::sort(pivotsMesuresX.begin(), pivotsMesuresX.end());
        outPivotX = pivotsMesuresX[pivotsMesuresX.size() / 2];
    }

    outBasPiedsY = static_cast<float>(hauteurCase);
    if (!basMesuresY.empty()) {
        outBasPiedsY = *std::max_element(basMesuresY.begin(), basMesuresY.end());
    }
}

bool WaterPriestess::initialiser(const sf::Font& police) {
    initialiserPoliceEtTextes(police);

    const std::string& sheet = AppConstants::CHEMIN_WATER_PRIESTESS_SHEET;
    const int cols = AppConstants::COLONNES_WATER_PRIESTESS_SHEET;
    const int ligs = AppConstants::LIGNES_WATER_PRIESTESS_SHEET;

    if (!m_animIdle.chargerLigneGrille(sheet, cols, ligs, AppConstants::LIGNE_WATER_PRIESTESS_IDLE, AppConstants::NB_PLANS_WATER_PRIESTESS_IDLE, AppConstants::DUREE_PLAN_WATER_PRIESTESS_IDLE, true)) {
        return false;
    }
    if (!m_animRun.chargerLigneGrille(sheet, cols, ligs, AppConstants::LIGNE_WATER_PRIESTESS_RUN, AppConstants::NB_PLANS_WATER_PRIESTESS_RUN, AppConstants::DUREE_PLAN_WATER_PRIESTESS_MARCHE, true)) {
        return false;
    }
    // Réutilise la posture de course fluide en saut puisque seules les lignes 0, 1, 2, 7, 8, 10, 13, 14 sont utilisées
    if (!m_animJump.chargerLigneGrille(sheet, cols, ligs, AppConstants::LIGNE_WATER_PRIESTESS_RUN, AppConstants::NB_PLANS_WATER_PRIESTESS_RUN, AppConstants::DUREE_PLAN_WATER_PRIESTESS_COURSE, true)) {
        return false;
    }
    if (!m_animRoll.chargerLigneGrille(sheet, cols, ligs, AppConstants::LIGNE_WATER_PRIESTESS_ROLL, AppConstants::NB_PLANS_WATER_PRIESTESS_ROLL, AppConstants::DUREE_PLAN_WATER_PRIESTESS_ROLL, false)) {
        return false;
    }
    if (!m_animAttack1.chargerLigneGrille(sheet, cols, ligs, AppConstants::LIGNE_WATER_PRIESTESS_ATTACK1, AppConstants::NB_PLANS_WATER_PRIESTESS_ATTACK1, AppConstants::DUREE_PLAN_WATER_PRIESTESS_ATTACK1, false)) {
        return false;
    }
    if (!m_animAttack2.chargerLigneGrille(sheet, cols, ligs, AppConstants::LIGNE_WATER_PRIESTESS_ATTACK2, AppConstants::NB_PLANS_WATER_PRIESTESS_ATTACK2, AppConstants::DUREE_PLAN_WATER_PRIESTESS_ATTACK2, false)) {
        return false;
    }
    if (!m_animAttack3.chargerLigneGrille(sheet, cols, ligs, AppConstants::LIGNE_WATER_PRIESTESS_ATTACK3, AppConstants::NB_PLANS_WATER_PRIESTESS_ATTACK3, AppConstants::DUREE_PLAN_WATER_PRIESTESS_ATTACK3, false)) {
        return false;
    }
    if (!m_animHurt.chargerLigneGrille(sheet, cols, ligs, AppConstants::LIGNE_WATER_PRIESTESS_HURT, AppConstants::NB_PLANS_WATER_PRIESTESS_HURT, AppConstants::DUREE_PLAN_WATER_PRIESTESS_HURT, false)) {
        return false;
    }
    if (!m_animDeath.chargerLigneGrille(sheet, cols, ligs, AppConstants::LIGNE_WATER_PRIESTESS_DEATH, AppConstants::NB_PLANS_WATER_PRIESTESS_DEATH, AppConstants::DUREE_PLAN_WATER_PRIESTESS_DEATH, false)) {
        return false;
    }

    calculerAncrageFixeLigne(AppConstants::LIGNE_WATER_PRIESTESS_IDLE, AppConstants::NB_PLANS_WATER_PRIESTESS_IDLE, m_pivotFixeX, m_basPiedsFixeY);

    mettreAJourSprite();
    return true;
}

void WaterPriestess::rouler(const GestionnaireManette& manette, SourceControle source) {
    (void)manette;
    (void)source;

    if (!peutEsquiver()) {
        return;
    }

    if (m_etat == EtatPersonnage::Death || m_timerStun > 0.0f || m_timerCooldownRoulade > 0.0f) {
        return;
    }

    if (!m_estAuSol || m_etat == EtatPersonnage::Roll) {
        return;
    }

    float coutEndurance = getCoutEnduranceEsquive();
    if (m_endurance < coutEndurance) {
        afficherNomAttaque("ENDURANCE INSUFFISANTE", sf::Color(255, 130, 110));
        return;
    }

    m_endurance = std::max(0.0f, m_endurance - coutEndurance);
    m_timerPauseTraineeEndurance = AppConstants::DELAI_PAUSE_TRAINEE_ENDURANCE;
    m_timerRegenEndurance = AppConstants::DELAI_REGEN_ENDURANCE;
    m_timerSansActionSoin = 0.0f;

    m_timerCooldownRoulade = AppConstants::COOLDOWN_ROULADE;
    m_timerEsquiveRestant = 0.0f;
    m_rouladeDejaImpactee = false;

    // Esquive vers l'arrière en conservant l'orientation du regard vers l'ennemi
    float vitesseEsq = getVitesseEsquive();
    m_velocite.x = m_regardeADroite ? -vitesseEsq : vitesseEsq;
    afficherNomAttaque(getNomEsquive(), sf::Color(115, 225, 255));
    changerEtat(EtatPersonnage::Roll);
}

void WaterPriestess::mettreAJour(
    float dt,
    bool estControle,
    const std::vector<sf::FloatRect>& plateformes,
    const GestionnaireManette& manette,
    SourceControle source)
{
    Personnage::mettreAJour(dt, estControle, plateformes, manette, source);

    // Maintient le recul horizontal vers l'arrière tout au long de l'animation d'esquive (ligne 2)
    if (m_etat == EtatPersonnage::Roll) {
        float vitesseEsq = getVitesseEsquive();
        m_velocite.x = m_regardeADroite ? -vitesseEsq : vitesseEsq;
        mettreAJourSprite();
    }
}

void WaterPriestess::attaquer(int numeroAttaque) {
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
        afficherNomAttaque("LAME D'EAU VIVE", sf::Color(125, 225, 255));
        changerEtat(EtatPersonnage::Attack1);
    }
    else if (numeroAttaque == 2) {
        afficherNomAttaque("LANCE DES ABYSSES", sf::Color(95, 200, 255));
        changerEtat(EtatPersonnage::Attack2);
    }
    else {
        afficherNomAttaque("RAZ-DE-MAREE !", sf::Color(150, 245, 255));
        changerEtat(EtatPersonnage::Attack3);
    }
}

void WaterPriestess::mettreAJourSprite() {
    const Animation* animCourante = &m_animIdle;

    switch (m_etat) {
    case EtatPersonnage::Idle:      animCourante = &m_animIdle;    break;
    case EtatPersonnage::Walk:
    case EtatPersonnage::Run:       animCourante = &m_animRun;     break;
    case EtatPersonnage::Jump:
    case EtatPersonnage::Fall:      animCourante = &m_animJump;    break;
    case EtatPersonnage::Roll:      animCourante = &m_animRoll;    break;
    case EtatPersonnage::Attack1:   animCourante = &m_animAttack1; break;
    case EtatPersonnage::Attack2:   animCourante = &m_animAttack2; break;
    case EtatPersonnage::Attack3:   animCourante = &m_animAttack3; break;
    case EtatPersonnage::Block:
    case EtatPersonnage::BlockIdle: animCourante = &m_animIdle;    break;
    case EtatPersonnage::Hurt:      animCourante = &m_animHurt;    break;
    case EtatPersonnage::Death:     animCourante = &m_animDeath;   break;
    }

    m_sprite.setTexture(animCourante->getTextureActuelle(), true);
    m_sprite.setTextureRect(animCourante->getRectActuel());
    m_sprite.setOrigin(m_pivotFixeX, m_basPiedsFixeY);

    float echelleX = m_regardeADroite ? m_echelleSprite : -m_echelleSprite;
    m_sprite.setScale(echelleX, m_echelleSprite);
    m_sprite.setPosition(m_position);

    if (m_timerStun > 0.0f && m_etat != EtatPersonnage::Death) {
        float pulsation = 0.5f + 0.5f * std::sin(m_timerStun * 16.0f);
        sf::Uint8 canalRouge = static_cast<sf::Uint8>(195 + 60 * pulsation);
        sf::Uint8 canalVert = static_cast<sf::Uint8>(125 + 45 * pulsation);
        m_sprite.setColor(sf::Color(canalRouge, canalVert, 255));
    }
    else if (m_etat == EtatPersonnage::Roll) {
        m_sprite.setColor(sf::Color(155, 235, 255, 225));
    }
    else {
        m_sprite.setColor(sf::Color::White);
    }
}

bool WaterPriestess::aUneAttaqueActive() const {
    if (m_coupDejaPorte) {
        return false;
    }

    if (m_etat == EtatPersonnage::Attack1) {
        std::size_t plan = m_animAttack1.getIndexActuel();
        return plan >= 2 && plan <= 5;
    }
    if (m_etat == EtatPersonnage::Attack2) {
        std::size_t plan = m_animAttack2.getIndexActuel();
        return (plan >= 6 && plan <= 9) || (plan >= 14 && plan <= 18);
    }
    if (m_etat == EtatPersonnage::Attack3) {
        // Impact de la sphère d'eau et vague déferlante devant elle (ligne 10)
        std::size_t plan = m_animAttack3.getIndexActuel();
        return plan >= 15 && plan <= 24;
    }
    return false;
}

int WaterPriestess::getDegatsAttaqueActive() const {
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

sf::FloatRect WaterPriestess::getHurtbox() const {
    float largeur = 42.0f;
    float hauteur = 98.0f;
    return sf::FloatRect(
        m_position.x - largeur / 2.0f,
        m_position.y - hauteur,
        largeur,
        hauteur
    );
}

sf::FloatRect WaterPriestess::getHitboxAttaque() const {
    float direction = m_regardeADroite ? 1.0f : -1.0f;

    if (m_etat == EtatPersonnage::Attack3) {
        // Grande attaque de zone devant elle (raz-de-marée)
        float largeur = 215.0f;
        float hauteur = 115.0f;
        float centreX = m_position.x + direction * 150.0f;
        float centreY = m_position.y - 58.0f;
        return sf::FloatRect(
            centreX - largeur / 2.0f,
            centreY - hauteur / 2.0f,
            largeur,
            hauteur
        );
    }

    if (m_etat == EtatPersonnage::Attack2) {
        float largeur = 165.0f;
        float hauteur = 68.0f;
        float centreX = m_position.x + direction * 130.0f;
        float centreY = m_position.y - 62.0f;
        return sf::FloatRect(
            centreX - largeur / 2.0f,
            centreY - hauteur / 2.0f,
            largeur,
            hauteur
        );
    }

    float largeur = 118.0f;
    float hauteur = 58.0f;
    float centreX = m_position.x + direction * 105.0f;
    float centreY = m_position.y - 60.0f;
    return sf::FloatRect(
        centreX - largeur / 2.0f,
        centreY - hauteur / 2.0f,
        largeur,
        hauteur
    );
}