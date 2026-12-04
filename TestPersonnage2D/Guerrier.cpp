#include "Guerrier.h"
#include "AppConstants.h"
#include <algorithm>
#include <cmath>

Guerrier::Guerrier()
    : Personnage(
        AppConstants::PV_MAX_GUERRIER,
        AppConstants::ENDURANCE_MAX_GUERRIER,
        AppConstants::VITESSE_MARCHE_GUERRIER,
        AppConstants::VITESSE_COURSE_GUERRIER,
        AppConstants::ECHELLE_GUERRIER
    )
{
    m_dureePlanMarche = AppConstants::DUREE_PLAN_GUERRIER_MARCHE;
    m_dureePlanCourse = AppConstants::DUREE_PLAN_GUERRIER_COURSE;
}

float Guerrier::getOffsetBarreVieY() const {
    return AppConstants::OFFSET_BARRE_VIE_GRANDE_TAILLE_Y;
}

void Guerrier::calculerPivotsCorporels(const std::string& cheminFichier, int nbPlans, bool ignorerPixelsBlancs, std::vector<float>& outPivotsX) const {
    outPivotsX.clear();

    sf::Image img;
    if (!img.loadFromFile(cheminFichier) || nbPlans <= 0) {
        return;
    }

    unsigned int largeurTotale = img.getSize().x;
    unsigned int hauteurTotale = img.getSize().y;
    unsigned int largeurCase = largeurTotale / static_cast<unsigned int>(nbPlans);

    unsigned int bandeHautY = (hauteurTotale * 34) / 100;
    unsigned int bandeBasY = (hauteurTotale * 66) / 100;

    for (int i = 0; i < nbPlans; ++i) {
        unsigned int debutX = static_cast<unsigned int>(i) * largeurCase;
        unsigned int finX = debutX + largeurCase;

        unsigned int minX = finX;
        unsigned int maxX = debutX;
        bool pixelTrouve = false;

        for (unsigned int y = bandeHautY; y < bandeBasY; ++y) {
            for (unsigned int x = debutX; x < finX; ++x) {
                sf::Color px = img.getPixel(x, y);
                bool estEffetLame = ignorerPixelsBlancs && (px.r > 215 && px.g > 215 && px.b > 215);
                if (px.a > 15 && !estEffetLame) {
                    if (x < minX) minX = x;
                    if (x > maxX) maxX = x;
                    pixelTrouve = true;
                }
            }
        }

        if (!pixelTrouve) {
            outPivotsX.push_back(static_cast<float>(largeurCase) / 2.0f);
            continue;
        }

        float minLocalX = static_cast<float>(minX - debutX);
        float maxLocalX = static_cast<float>(maxX - debutX);
        outPivotsX.push_back((minLocalX + maxLocalX) * 0.50f);
    }
}

bool Guerrier::initialiser(const sf::Font& police) {
    initialiserPoliceEtTextes(police);

    if (!m_animIdle.chargerPlanche(AppConstants::CHEMIN_GUERRIER_IDLE, AppConstants::NB_PLANS_GUERRIER_IDLE, AppConstants::DUREE_PLAN_GUERRIER_IDLE, true)) {
        return false;
    }
    if (!m_animRun.chargerPlanche(AppConstants::CHEMIN_GUERRIER_RUN, AppConstants::NB_PLANS_GUERRIER_RUN, AppConstants::DUREE_PLAN_GUERRIER_MARCHE, true)) {
        return false;
    }
    if (!m_animJump.chargerPlanche(AppConstants::CHEMIN_GUERRIER_JUMP, AppConstants::NB_PLANS_GUERRIER_JUMP, AppConstants::DUREE_PLAN_GUERRIER_JUMP, false)) {
        return false;
    }
    if (!m_animFall.chargerPlanche(AppConstants::CHEMIN_GUERRIER_FALL, AppConstants::NB_PLANS_GUERRIER_FALL, AppConstants::DUREE_PLAN_GUERRIER_FALL, false)) {
        return false;
    }
    if (!m_animAttack1.chargerPlanche(AppConstants::CHEMIN_GUERRIER_ATTACK1, AppConstants::NB_PLANS_GUERRIER_ATTACK1, AppConstants::DUREE_PLAN_GUERRIER_ATTACK1, false)) {
        return false;
    }
    if (!m_animAttack2.chargerPlanche(AppConstants::CHEMIN_GUERRIER_ATTACK2, AppConstants::NB_PLANS_GUERRIER_ATTACK2, AppConstants::DUREE_PLAN_GUERRIER_ATTACK2, false)) {
        return false;
    }
    if (!m_animAttack3.chargerPlanche(AppConstants::CHEMIN_GUERRIER_ATTACK3, AppConstants::NB_PLANS_GUERRIER_ATTACK3, AppConstants::DUREE_PLAN_GUERRIER_ATTACK3, false)) {
        return false;
    }
    if (!m_animHurt.chargerPlanche(AppConstants::CHEMIN_GUERRIER_HURT, AppConstants::NB_PLANS_GUERRIER_HURT, AppConstants::DUREE_PLAN_GUERRIER_HURT, false)) {
        return false;
    }
    if (!m_animDeath.chargerPlanche(AppConstants::CHEMIN_GUERRIER_DEATH, AppConstants::NB_PLANS_GUERRIER_DEATH, AppConstants::DUREE_PLAN_GUERRIER_DEATH, false)) {
        return false;
    }

    if (!m_animBlock.chargerPlanche(AppConstants::CHEMIN_GUERRIER_IDLE, AppConstants::NB_PLANS_GUERRIER_IDLE, AppConstants::DUREE_PLAN_GUERRIER_IDLE, false)) {
        return false;
    }
    if (!m_animBlockIdle.chargerPlanche(AppConstants::CHEMIN_GUERRIER_IDLE, AppConstants::NB_PLANS_GUERRIER_IDLE, AppConstants::DUREE_PLAN_GUERRIER_IDLE, true)) {
        return false;
    }

    m_offsetSolPieds = mesurerOffsetSolDepuisPlanche(AppConstants::CHEMIN_GUERRIER_IDLE, AppConstants::NB_PLANS_GUERRIER_IDLE);

    calculerPivotsCorporels(AppConstants::CHEMIN_GUERRIER_IDLE, AppConstants::NB_PLANS_GUERRIER_IDLE, true, m_pivotsIdleX);
    calculerPivotsCorporels(AppConstants::CHEMIN_GUERRIER_RUN, AppConstants::NB_PLANS_GUERRIER_RUN, true, m_pivotsRunX);
    calculerPivotsCorporels(AppConstants::CHEMIN_GUERRIER_JUMP, AppConstants::NB_PLANS_GUERRIER_JUMP, true, m_pivotsJumpX);
    calculerPivotsCorporels(AppConstants::CHEMIN_GUERRIER_FALL, AppConstants::NB_PLANS_GUERRIER_FALL, true, m_pivotsFallX);
    calculerPivotsCorporels(AppConstants::CHEMIN_GUERRIER_ATTACK1, AppConstants::NB_PLANS_GUERRIER_ATTACK1, true, m_pivotsAttack1X);
    calculerPivotsCorporels(AppConstants::CHEMIN_GUERRIER_ATTACK2, AppConstants::NB_PLANS_GUERRIER_ATTACK2, true, m_pivotsAttack2X);
    calculerPivotsCorporels(AppConstants::CHEMIN_GUERRIER_ATTACK3, AppConstants::NB_PLANS_GUERRIER_ATTACK3, true, m_pivotsAttack3X);
    calculerPivotsCorporels(AppConstants::CHEMIN_GUERRIER_HURT, AppConstants::NB_PLANS_GUERRIER_HURT, false, m_pivotsHurtX);
    calculerPivotsCorporels(AppConstants::CHEMIN_GUERRIER_DEATH, AppConstants::NB_PLANS_GUERRIER_DEATH, true, m_pivotsDeathX);

    mettreAJourSprite();
    return true;
}

float Guerrier::getDecalageCorpsX() const {
    float direction = m_regardeADroite ? 1.0f : -1.0f;
    if (m_etat == EtatPersonnage::Attack1 && m_animAttack1.getIndexActuel() >= 2) {
        return direction * 20.0f;
    }
    if (m_etat == EtatPersonnage::Attack2 && m_animAttack2.getIndexActuel() >= 2) {
        return direction * 18.0f;
    }
    if (m_etat == EtatPersonnage::Attack3 && m_animAttack3.getIndexActuel() >= 2) {
        return direction * 26.0f;
    }
    return 0.0f;
}

void Guerrier::attaquer(int numeroAttaque) {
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
        afficherNomAttaque("REVERS D'ACIER", sf::Color(225, 235, 255));
        changerEtat(EtatPersonnage::Attack1);
    }
    else if (numeroAttaque == 2) {
        afficherNomAttaque("TAILLE ECRASEUSE", sf::Color(255, 195, 115));
        changerEtat(EtatPersonnage::Attack2);
    }
    else {
        afficherNomAttaque("PERCEE DE LANCE !", sf::Color(255, 220, 95));
        changerEtat(EtatPersonnage::Attack3);
    }
}

void Guerrier::mettreAJourSprite() {
    const Animation* animCourante = &m_animIdle;
    const std::vector<float>* pivotsCourants = &m_pivotsIdleX;

    switch (m_etat) {
    case EtatPersonnage::Idle:
    case EtatPersonnage::Block:
    case EtatPersonnage::BlockIdle:
    case EtatPersonnage::Hurt:
        animCourante = &m_animIdle;
        pivotsCourants = &m_pivotsIdleX;
        break;
    case EtatPersonnage::Walk:
    case EtatPersonnage::Run:
    case EtatPersonnage::Roll:
        animCourante = &m_animRun;
        pivotsCourants = &m_pivotsRunX;
        break;
    case EtatPersonnage::Jump:
        animCourante = &m_animJump;
        pivotsCourants = &m_pivotsJumpX;
        break;
    case EtatPersonnage::Fall:
        animCourante = &m_animFall;
        pivotsCourants = &m_pivotsFallX;
        break;
    case EtatPersonnage::Attack1:
        animCourante = &m_animAttack1;
        pivotsCourants = &m_pivotsAttack1X;
        break;
    case EtatPersonnage::Attack2:
        animCourante = &m_animAttack2;
        pivotsCourants = &m_pivotsAttack2X;
        break;
    case EtatPersonnage::Attack3:
        animCourante = &m_animAttack3;
        pivotsCourants = &m_pivotsAttack3X;
        break;
    case EtatPersonnage::Death:
        animCourante = &m_animDeath;
        pivotsCourants = &m_pivotsDeathX;
        break;
    }

    m_sprite.setTexture(animCourante->getTextureActuelle(), true);
    m_sprite.setTextureRect(animCourante->getRectActuel());

    sf::FloatRect limites = m_sprite.getLocalBounds();
    std::size_t idx = animCourante->getIndexActuel();
    float origineX = (idx < pivotsCourants->size())
        ? (*pivotsCourants)[idx]
        : (limites.width / 2.0f);

    m_sprite.setOrigin(origineX, limites.height);

    float echelleX = m_regardeADroite ? m_echelleSprite : -m_echelleSprite;
    m_sprite.setScale(echelleX, m_echelleSprite);
    m_sprite.setPosition(m_position.x, m_position.y + m_offsetSolPieds);

    if (m_etat == EtatPersonnage::Hurt) {
        std::size_t planHurt = m_animHurt.getIndexActuel();
        if (planHurt >= 1) {
            m_sprite.setColor(sf::Color(255, 115, 115));
        }
        else {
            m_sprite.setColor(sf::Color(255, 200, 200));
        }
    }
    else if (m_timerStun > 0.0f && m_etat != EtatPersonnage::Death) {
        float pulsation = 0.5f + 0.5f * std::sin(m_timerStun * 16.0f);
        sf::Uint8 canalRouge = static_cast<sf::Uint8>(195 + 60 * pulsation);
        sf::Uint8 canalVert = static_cast<sf::Uint8>(125 + 45 * pulsation);
        m_sprite.setColor(sf::Color(canalRouge, canalVert, 255));
    }
    else if (m_etat == EtatPersonnage::Block || m_etat == EtatPersonnage::BlockIdle) {
        m_sprite.setColor(sf::Color(175, 220, 255));
    }
    else {
        m_sprite.setColor(sf::Color::White);
    }
}

bool Guerrier::aUneAttaqueActive() const {
    if (m_coupDejaPorte) {
        return false;
    }

    if (m_etat == EtatPersonnage::Attack1 || m_etat == EtatPersonnage::Attack2 || m_etat == EtatPersonnage::Attack3) {
        std::size_t plan = (m_etat == EtatPersonnage::Attack1)
            ? m_animAttack1.getIndexActuel()
            : ((m_etat == EtatPersonnage::Attack2) ? m_animAttack2.getIndexActuel() : m_animAttack3.getIndexActuel());
        return plan >= 2 && plan <= 3;
    }
    return false;
}

int Guerrier::getDegatsAttaqueActive() const {
    if (m_etat == EtatPersonnage::Attack1) {
        return AppConstants::DEGATS_GUERRIER_ATTAQUE1;
    }
    if (m_etat == EtatPersonnage::Attack2) {
        return AppConstants::DEGATS_GUERRIER_ATTAQUE2;
    }
    if (m_etat == EtatPersonnage::Attack3) {
        return AppConstants::DEGATS_GUERRIER_ATTAQUE3;
    }
    return 0;
}

sf::FloatRect Guerrier::getHurtbox() const {
    float largeur = 50.0f;
    float hauteur = AppConstants::HURTBOX_GRANDE_TAILLE_HAUTEUR;
    float centreCorpsX = m_position.x + getDecalageCorpsX();
    return sf::FloatRect(
        centreCorpsX - largeur / 2.0f,
        m_position.y - hauteur,
        largeur,
        hauteur
    );
}

sf::FloatRect Guerrier::getHitboxAttaque() const {
    float direction = m_regardeADroite ? 1.0f : -1.0f;
    float centreCorpsX = m_position.x + getDecalageCorpsX();

    if (m_etat == EtatPersonnage::Attack2) {
        float largeur = 152.0f;
        float hauteur = 166.0f;
        float centreX = centreCorpsX + direction * 54.0f;
        float haut = m_position.y - hauteur;
        return sf::FloatRect(
            centreX - largeur / 2.0f,
            haut,
            largeur,
            hauteur
        );
    }

    if (m_etat == EtatPersonnage::Attack3) {
        float largeur = 185.0f;
        float hauteur = 44.0f;
        float centreX = centreCorpsX + direction * 96.0f;
        float centreY = m_position.y - 46.0f;
        return sf::FloatRect(
            centreX - largeur / 2.0f,
            centreY - hauteur / 2.0f,
            largeur,
            hauteur
        );
    }

    float largeur = 98.0f;
    float hauteur = 84.0f;
    float centreX = centreCorpsX + direction * 58.0f;
    float centreY = m_position.y - 48.0f;
    return sf::FloatRect(
        centreX - largeur / 2.0f,
        centreY - hauteur / 2.0f,
        largeur,
        hauteur
    );
}