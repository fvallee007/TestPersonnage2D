#include "Duelliste.h"
#include "AppConstants.h"
#include <algorithm>
#include <cmath>

Duelliste::Duelliste()
    : Personnage(
        AppConstants::PV_MAX_DUELLISTE,
        AppConstants::ENDURANCE_MAX_DUELLISTE,
        AppConstants::VITESSE_MARCHE_DUELLISTE,
        AppConstants::VITESSE_COURSE_DUELLISTE,
        AppConstants::ECHELLE_DUELLISTE
    )
{
    m_dureePlanMarche = AppConstants::DUREE_PLAN_DUELLISTE_MARCHE;
    m_dureePlanCourse = AppConstants::DUREE_PLAN_DUELLISTE_COURSE;
}

float Duelliste::getOffsetBarreVieY() const {
    return AppConstants::OFFSET_BARRE_VIE_GRANDE_TAILLE_Y;
}

void Duelliste::calculerPivotsCorporels(const std::string& cheminFichier, int nbPlans, std::vector<float>& outPivotsX) const {
    outPivotsX.clear();

    sf::Image img;
    if (!img.loadFromFile(cheminFichier) || nbPlans <= 0) {
        return;
    }

    unsigned int largeurTotale = img.getSize().x;
    unsigned int hauteurTotale = img.getSize().y;
    unsigned int largeurCase = largeurTotale / static_cast<unsigned int>(nbPlans);

    // Bande verticale du buste/épaules : ignore l'arc cyan en hauteur et le bas de cape/jambes écartées
    unsigned int bandeHautY = (hauteurTotale * 34) / 100;
    unsigned int bandeBasY = (hauteurTotale * 54) / 100;

    for (int i = 0; i < nbPlans; ++i) {
        unsigned int debutX = static_cast<unsigned int>(i) * largeurCase;
        unsigned int finX = debutX + largeurCase;

        unsigned int minX = finX;
        unsigned int maxX = debutX;
        bool pixelTrouve = false;

        for (unsigned int y = bandeHautY; y < bandeBasY; ++y) {
            for (unsigned int x = debutX; x < finX; ++x) {
                sf::Color px = img.getPixel(x, y);
                bool estEffetCyan = (px.g > 180 && px.b > 190);
                bool estLameClaire = (px.r > 195 && px.g > 205 && px.b > 220);
                if (px.a > 15 && !estEffetCyan && !estLameClaire) {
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

bool Duelliste::initialiser(const sf::Font& police) {
    initialiserPoliceEtTextes(police);

    if (!m_animIdle.chargerPlanche(AppConstants::CHEMIN_DUELLISTE_IDLE, AppConstants::NB_PLANS_DUELLISTE_IDLE, AppConstants::DUREE_PLAN_DUELLISTE_IDLE, true)) {
        return false;
    }
    if (!m_animRun.chargerPlanche(AppConstants::CHEMIN_DUELLISTE_RUN, AppConstants::NB_PLANS_DUELLISTE_RUN, AppConstants::DUREE_PLAN_DUELLISTE_MARCHE, true)) {
        return false;
    }
    if (!m_animJump.chargerPlanche(AppConstants::CHEMIN_DUELLISTE_JUMP, AppConstants::NB_PLANS_DUELLISTE_JUMP, AppConstants::DUREE_PLAN_DUELLISTE_JUMP, false)) {
        return false;
    }
    if (!m_animFall.chargerPlanche(AppConstants::CHEMIN_DUELLISTE_FALL, AppConstants::NB_PLANS_DUELLISTE_FALL, AppConstants::DUREE_PLAN_DUELLISTE_FALL, false)) {
        return false;
    }
    if (!m_animAttack1.chargerPlanche(AppConstants::CHEMIN_DUELLISTE_ATTACK1, AppConstants::NB_PLANS_DUELLISTE_ATTACK1, AppConstants::DUREE_PLAN_DUELLISTE_ATTACK1, false)) {
        return false;
    }
    if (!m_animAttack2.chargerPlanche(AppConstants::CHEMIN_DUELLISTE_ATTACK2, AppConstants::NB_PLANS_DUELLISTE_ATTACK2, AppConstants::DUREE_PLAN_DUELLISTE_ATTACK2, false)) {
        return false;
    }
    if (!m_animAttack3.chargerPlanche(AppConstants::CHEMIN_DUELLISTE_ATTACK3, AppConstants::NB_PLANS_DUELLISTE_ATTACK3, AppConstants::DUREE_PLAN_DUELLISTE_ATTACK3, false)) {
        return false;
    }
    if (!m_animHurt.chargerPlanche(AppConstants::CHEMIN_DUELLISTE_HURT, AppConstants::NB_PLANS_DUELLISTE_HURT, AppConstants::DUREE_PLAN_DUELLISTE_HURT, false)) {
        return false;
    }
    if (!m_animDeath.chargerPlanche(AppConstants::CHEMIN_DUELLISTE_DEATH, AppConstants::NB_PLANS_DUELLISTE_DEATH, AppConstants::DUREE_PLAN_DUELLISTE_DEATH, false)) {
        return false;
    }

    m_offsetSolPieds = mesurerOffsetSolDepuisPlanche(AppConstants::CHEMIN_DUELLISTE_IDLE, AppConstants::NB_PLANS_DUELLISTE_IDLE);

    calculerPivotsCorporels(AppConstants::CHEMIN_DUELLISTE_IDLE, AppConstants::NB_PLANS_DUELLISTE_IDLE, m_pivotsIdleX);
    calculerPivotsCorporels(AppConstants::CHEMIN_DUELLISTE_RUN, AppConstants::NB_PLANS_DUELLISTE_RUN, m_pivotsRunX);
    calculerPivotsCorporels(AppConstants::CHEMIN_DUELLISTE_JUMP, AppConstants::NB_PLANS_DUELLISTE_JUMP, m_pivotsJumpX);
    calculerPivotsCorporels(AppConstants::CHEMIN_DUELLISTE_FALL, AppConstants::NB_PLANS_DUELLISTE_FALL, m_pivotsFallX);
    calculerPivotsCorporels(AppConstants::CHEMIN_DUELLISTE_ATTACK1, AppConstants::NB_PLANS_DUELLISTE_ATTACK1, m_pivotsAttack1X);
    calculerPivotsCorporels(AppConstants::CHEMIN_DUELLISTE_ATTACK2, AppConstants::NB_PLANS_DUELLISTE_ATTACK2, m_pivotsAttack2X);
    calculerPivotsCorporels(AppConstants::CHEMIN_DUELLISTE_ATTACK3, AppConstants::NB_PLANS_DUELLISTE_ATTACK3, m_pivotsAttack3X);
    calculerPivotsCorporels(AppConstants::CHEMIN_DUELLISTE_HURT, AppConstants::NB_PLANS_DUELLISTE_HURT, m_pivotsHurtX);
    calculerPivotsCorporels(AppConstants::CHEMIN_DUELLISTE_DEATH, AppConstants::NB_PLANS_DUELLISTE_DEATH, m_pivotsDeathX);

    mettreAJourSprite();
    return true;
}

float Duelliste::getDecalageCorpsX() const {
    float direction = m_regardeADroite ? 1.0f : -1.0f;
    if (m_etat == EtatPersonnage::Attack1 && m_animAttack1.getIndexActuel() >= 3) {
        return direction * 16.0f;
    }
    if (m_etat == EtatPersonnage::Attack2 && m_animAttack2.getIndexActuel() >= 2) {
        return direction * 14.0f;
    }
    if (m_etat == EtatPersonnage::Attack3 && m_animAttack3.getIndexActuel() >= 4) {
        return direction * 18.0f;
    }
    return 0.0f;
}

float Duelliste::getVitesseEsquive() const {
    return AppConstants::VITESSE_DASH_DUELLISTE;
}

float Duelliste::getDureeEsquive() const {
    return AppConstants::DUREE_DASH_DUELLISTE;
}

float Duelliste::getCoutEnduranceEsquive() const {
    return AppConstants::COUT_ENDURANCE_DASH_DUELLISTE;
}

void Duelliste::attaquer(int numeroAttaque) {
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
        afficherNomAttaque("ESTOC TURQUOISE", sf::Color(110, 245, 255));
        changerEtat(EtatPersonnage::Attack1);
    }
    else if (numeroAttaque == 2) {
        afficherNomAttaque("CROISSANT AZUR", sf::Color(90, 225, 255));
        changerEtat(EtatPersonnage::Attack2);
    }
    else {
        afficherNomAttaque("LACERATION ETHEREE !", sf::Color(165, 255, 235));
        changerEtat(EtatPersonnage::Attack3);
    }
}

void Duelliste::mettreAJourSprite() {
    const Animation* animCourante = &m_animIdle;
    const std::vector<float>* pivotsCourants = &m_pivotsIdleX;

    switch (m_etat) {
    case EtatPersonnage::Idle:
    case EtatPersonnage::Block:
    case EtatPersonnage::BlockIdle:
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
    case EtatPersonnage::Hurt:
        animCourante = &m_animHurt;
        pivotsCourants = &m_pivotsHurtX;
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

    if (m_timerStun > 0.0f && m_etat != EtatPersonnage::Death) {
        float pulsation = 0.5f + 0.5f * std::sin(m_timerStun * 16.0f);
        sf::Uint8 canalRouge = static_cast<sf::Uint8>(195 + 60 * pulsation);
        sf::Uint8 canalVert = static_cast<sf::Uint8>(125 + 45 * pulsation);
        m_sprite.setColor(sf::Color(canalRouge, canalVert, 255));
    }
    else if (m_etat == EtatPersonnage::Roll) {
        m_sprite.setColor(sf::Color(135, 245, 255, 210));
    }
    else {
        m_sprite.setColor(sf::Color::White);
    }
}

bool Duelliste::aUneAttaqueActive() const {
    if (m_coupDejaPorte) {
        return false;
    }

    if (m_etat == EtatPersonnage::Attack1) {
        std::size_t plan = m_animAttack1.getIndexActuel();
        return plan >= 4 && plan <= 5;
    }
    if (m_etat == EtatPersonnage::Attack2) {
        std::size_t plan = m_animAttack2.getIndexActuel();
        return plan >= 2 && plan <= 4;
    }
    if (m_etat == EtatPersonnage::Attack3) {
        std::size_t plan = m_animAttack3.getIndexActuel();
        return plan >= 4 && plan <= 6;
    }
    return false;
}

int Duelliste::getDegatsAttaqueActive() const {
    if (m_etat == EtatPersonnage::Attack1) {
        return AppConstants::DEGATS_DUELLISTE_ATTAQUE1;
    }
    if (m_etat == EtatPersonnage::Attack2) {
        return AppConstants::DEGATS_DUELLISTE_ATTAQUE2;
    }
    if (m_etat == EtatPersonnage::Attack3) {
        return AppConstants::DEGATS_DUELLISTE_ATTAQUE3;
    }
    return 0;
}

sf::FloatRect Duelliste::getHurtbox() const {
    float largeur = 46.0f;
    float hauteur = AppConstants::HURTBOX_GRANDE_TAILLE_HAUTEUR;
    float centreCorpsX = m_position.x + getDecalageCorpsX();
    return sf::FloatRect(
        centreCorpsX - largeur / 2.0f,
        m_position.y - hauteur,
        largeur,
        hauteur
    );
}

sf::FloatRect Duelliste::getHitboxAttaque() const {
    float direction = m_regardeADroite ? 1.0f : -1.0f;
    float centreCorpsX = m_position.x + getDecalageCorpsX();

    if (m_etat == EtatPersonnage::Attack2) {
        // Croissant azur ascendant/large
        float largeur = 128.0f;
        float hauteur = 118.0f;
        float centreX = centreCorpsX + direction * 52.0f;
        float centreY = m_position.y - 56.0f;
        return sf::FloatRect(
            centreX - largeur / 2.0f,
            centreY - hauteur / 2.0f,
            largeur,
            hauteur
        );
    }

    if (m_etat == EtatPersonnage::Attack3) {
        // Lacération éthérée haute et plongeante
        float largeur = 138.0f;
        float hauteur = 136.0f;
        float centreX = centreCorpsX + direction * 60.0f;
        float haut = m_position.y - hauteur;
        return sf::FloatRect(
            centreX - largeur / 2.0f,
            haut,
            largeur,
            hauteur
        );
    }

    // Attack 1 : arc turquoise devant le torse
    float largeur = 112.0f;
    float hauteur = 92.0f;
    float centreX = centreCorpsX + direction * 54.0f;
    float centreY = m_position.y - 48.0f;
    return sf::FloatRect(
        centreX - largeur / 2.0f,
        centreY - hauteur / 2.0f,
        largeur,
        hauteur
    );
}