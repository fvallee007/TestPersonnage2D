#include "HeroKnight.h"
#include "AppConstants.h"
#include <cmath>

HeroKnight::HeroKnight()
    : Personnage(
        AppConstants::PV_MAX_HERO,
        AppConstants::ENDURANCE_MAX_HERO,
        AppConstants::VITESSE_MARCHE,
        AppConstants::VITESSE_COURSE,
        AppConstants::ECHELLE_SPRITE
    )
{
}

bool HeroKnight::initialiser(const sf::Font& police) {
    initialiserPoliceEtTextes(police);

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

void HeroKnight::mettreAJourSprite() {
    const Animation* animCourante = &m_animIdle;

    switch (m_etat) {
    case EtatPersonnage::Idle:      animCourante = &m_animIdle;      break;
    case EtatPersonnage::Walk:
    case EtatPersonnage::Run:       animCourante = &m_animRun;       break;
    case EtatPersonnage::Jump:
    case EtatPersonnage::Fall:      animCourante = &m_animJump;      break;
    case EtatPersonnage::Roll:      animCourante = &m_animRoll;      break;
    case EtatPersonnage::Attack1:   animCourante = &m_animAttack1;   break;
    case EtatPersonnage::Attack2:   animCourante = &m_animAttack2;   break;
    case EtatPersonnage::Attack3:   animCourante = &m_animAttack3;   break;
    case EtatPersonnage::Block:     animCourante = &m_animBlock;     break;
    case EtatPersonnage::BlockIdle: animCourante = &m_animBlockIdle; break;
    case EtatPersonnage::Hurt:      animCourante = &m_animHurt;      break;
    case EtatPersonnage::Death:     animCourante = &m_animDeath;     break;
    }

    m_sprite.setTexture(animCourante->getTextureActuelle(), true);
    m_sprite.setTextureRect(animCourante->getRectActuel());

    sf::FloatRect limites = m_sprite.getLocalBounds();
    m_sprite.setOrigin(limites.width / 2.0f, limites.height);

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
        m_sprite.setColor(sf::Color(185, 230, 255, 225));
    }
    else {
        m_sprite.setColor(sf::Color::White);
    }
}

bool HeroKnight::peutEtourdirParRoulade() const {
    return (m_etat == EtatPersonnage::Roll) && !m_rouladeDejaImpactee;
}

bool HeroKnight::aUneAttaqueActive() const {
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

int HeroKnight::getDegatsAttaqueActive() const {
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