#include "LeafRanger.h"
#include "AppConstants.h"
#include <algorithm>
#include <cmath>

LeafRanger::LeafRanger()
    : Personnage(
        AppConstants::PV_MAX_LEAF_RANGER,
        AppConstants::ENDURANCE_MAX_LEAF_RANGER,
        AppConstants::VITESSE_MARCHE_LEAF_RANGER,
        AppConstants::VITESSE_COURSE_LEAF_RANGER,
        AppConstants::ECHELLE_LEAF_RANGER
    )
    , m_pivotFixeX(144.0f)
    , m_basPiedsFixeY(128.0f)
    , m_flecheDejaTiree(false)
    , m_flechePrete(false)
    , m_cibleCombatX(AppConstants::POSITION_DEPART_WORM_X)
    , m_cibleCombatY(AppConstants::POSITION_SOL_Y)
    , m_voleeDeclenchee(false)
{
    m_dureePlanMarche = AppConstants::DUREE_PLAN_LEAF_RANGER_MARCHE;
    m_dureePlanCourse = AppConstants::DUREE_PLAN_LEAF_RANGER_COURSE;
}

float LeafRanger::getOffsetBarreVieY() const {
    return AppConstants::OFFSET_BARRE_VIE_LEAF_RANGER_Y;
}

float LeafRanger::getReductionDegatsParade() const {
    return AppConstants::REDUCTION_PARADE_LEAF_RANGER;
}

float LeafRanger::getVitesseEsquive() const {
    return AppConstants::VITESSE_ROULADE_LEAF_RANGER;
}

float LeafRanger::getCoutEnduranceEsquive() const {
    return AppConstants::COUT_ENDURANCE_GLISSADE_LEAF_RANGER;
}

void LeafRanger::calculerAncrageFixeLigne(int ligneCible, int nbPlansLigne, float& outPivotX, float& outBasPiedsY) const {
    sf::Image img;
    if (!img.loadFromFile(AppConstants::CHEMIN_LEAF_RANGER_SHEET) || nbPlansLigne <= 0) {
        outPivotX = 144.0f;
        outBasPiedsY = 128.0f;
        return;
    }

    unsigned int largeurCase = img.getSize().x / static_cast<unsigned int>(AppConstants::COLONNES_LEAF_RANGER_SHEET);
    unsigned int hauteurCase = img.getSize().y / static_cast<unsigned int>(AppConstants::LIGNES_LEAF_RANGER_SHEET);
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

bool LeafRanger::initialiser(const sf::Font& police) {
    initialiserPoliceEtTextes(police);

    const std::string& sheet = AppConstants::CHEMIN_LEAF_RANGER_SHEET;
    const int cols = AppConstants::COLONNES_LEAF_RANGER_SHEET;
    const int ligs = AppConstants::LIGNES_LEAF_RANGER_SHEET;

    if (!m_animIdle.chargerLigneGrille(sheet, cols, ligs, AppConstants::LIGNE_LEAF_RANGER_IDLE, AppConstants::NB_PLANS_LEAF_RANGER_IDLE, AppConstants::DUREE_PLAN_LEAF_RANGER_IDLE, true)) {
        return false;
    }
    if (!m_animRun.chargerLigneGrille(sheet, cols, ligs, AppConstants::LIGNE_LEAF_RANGER_RUN, AppConstants::NB_PLANS_LEAF_RANGER_RUN, AppConstants::DUREE_PLAN_LEAF_RANGER_MARCHE, true)) {
        return false;
    }
    if (!m_animJump.chargerLigneGrille(sheet, cols, ligs, AppConstants::LIGNE_LEAF_RANGER_JUMP, AppConstants::NB_PLANS_LEAF_RANGER_JUMP, AppConstants::DUREE_PLAN_LEAF_RANGER_JUMP, false)) {
        return false;
    }
    if (!m_animFall.chargerLigneGrille(sheet, cols, ligs, AppConstants::LIGNE_LEAF_RANGER_FALL, AppConstants::NB_PLANS_LEAF_RANGER_FALL, AppConstants::DUREE_PLAN_LEAF_RANGER_FALL, false)) {
        return false;
    }
    if (!m_animRoll.chargerLigneGrille(sheet, cols, ligs, AppConstants::LIGNE_LEAF_RANGER_ROLL, AppConstants::NB_PLANS_LEAF_RANGER_ROLL, AppConstants::DUREE_PLAN_LEAF_RANGER_ROLL, false)) {
        return false;
    }
    if (!m_animBlock.chargerLigneGrille(sheet, cols, ligs, AppConstants::LIGNE_LEAF_RANGER_DEFEND, AppConstants::NB_PLANS_LEAF_RANGER_DEFEND, AppConstants::DUREE_PLAN_LEAF_RANGER_DEFEND, false)) {
        return false;
    }
    if (!m_animBlockIdle.chargerLigneGrille(sheet, cols, ligs, AppConstants::LIGNE_LEAF_RANGER_DEFEND, AppConstants::NB_PLANS_LEAF_RANGER_DEFEND, AppConstants::DUREE_PLAN_LEAF_RANGER_DEFEND, true)) {
        return false;
    }
    if (!m_animAttack1.chargerLigneGrille(sheet, cols, ligs, AppConstants::LIGNE_LEAF_RANGER_ATTACK1, AppConstants::NB_PLANS_LEAF_RANGER_ATTACK1, AppConstants::DUREE_PLAN_LEAF_RANGER_ATTACK1, false)) {
        return false;
    }
    if (!m_animAttack2.chargerLigneGrille(sheet, cols, ligs, AppConstants::LIGNE_LEAF_RANGER_ATTACK2, AppConstants::NB_PLANS_LEAF_RANGER_ATTACK2, AppConstants::DUREE_PLAN_LEAF_RANGER_ATTACK2, false)) {
        return false;
    }
    if (!m_animAttack3.chargerLigneGrille(sheet, cols, ligs, AppConstants::LIGNE_LEAF_RANGER_ATTACK3, AppConstants::NB_PLANS_LEAF_RANGER_ATTACK3, AppConstants::DUREE_PLAN_LEAF_RANGER_ATTACK3, false)) {
        return false;
    }
    if (!m_animHurt.chargerLigneGrille(sheet, cols, ligs, AppConstants::LIGNE_LEAF_RANGER_HURT, AppConstants::NB_PLANS_LEAF_RANGER_HURT, AppConstants::DUREE_PLAN_LEAF_RANGER_HURT, false)) {
        return false;
    }
    if (!m_animDeath.chargerLigneGrille(sheet, cols, ligs, AppConstants::LIGNE_LEAF_RANGER_DEATH, AppConstants::NB_PLANS_LEAF_RANGER_DEATH, AppConstants::DUREE_PLAN_LEAF_RANGER_DEATH, false)) {
        return false;
    }

    // Ancrage commun calibré sur l'Idle pour garantir zéro saut horizontal ou vertical
    calculerAncrageFixeLigne(AppConstants::LIGNE_LEAF_RANGER_IDLE, AppConstants::NB_PLANS_LEAF_RANGER_IDLE, m_pivotFixeX, m_basPiedsFixeY);

    mettreAJourSprite();
    return true;
}

void LeafRanger::definirPositionCibleCombat(float cibleX, float cibleY) {
    m_cibleCombatX = cibleX;
    m_cibleCombatY = cibleY;
}

void LeafRanger::attaquer(int numeroAttaque) {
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
    m_flecheDejaTiree = false;
    m_flechePrete = false;
    m_voleeDeclenchee = false;

    if (numeroAttaque == 1) {
        afficherNomAttaque("LAME SYLVESTRE", sf::Color(155, 250, 165));
        changerEtat(EtatPersonnage::Attack1);
    }
    else if (numeroAttaque == 2) {
        afficherNomAttaque("FLECHE PERCANTE", sf::Color(185, 255, 135));
        changerEtat(EtatPersonnage::Attack2);
    }
    else {
        afficherNomAttaque("VOLEE DE FLECHES !", sf::Color(125, 255, 195));
        changerEtat(EtatPersonnage::Attack3);
    }
}


void LeafRanger::mettreAJour(
    float dt,
    bool estControle,
    const std::vector<sf::FloatRect>& plateformes,
    const GestionnaireManette& manette,
    SourceControle source)
{
    EtatPersonnage etatAvant = m_etat;

    Personnage::mettreAJour(dt, estControle, plateformes, manette, source);

    if (m_etat == EtatPersonnage::Attack2 && !m_flecheDejaTiree) {
        if (m_animAttack2.getIndexActuel() >= AppConstants::PLAN_TIR_FLECHE_LEAF_RANGER) {
            m_flecheDejaTiree = true;
            float dirX = m_regardeADroite ? 1.0f : -1.0f;
            m_prochaineFleche.positionDepart = sf::Vector2f(
                m_position.x + dirX * AppConstants::DECALAGE_TIR_LEAF_RANGER_X,
                m_position.y + AppConstants::DECALAGE_TIR_LEAF_RANGER_Y
            );
            m_prochaineFleche.directionNormalisee = sf::Vector2f(dirX, 0.0f);
            m_prochaineFleche.estVoleeFleches = false;
            m_flechePrete = true;
        }
    }
    else if (etatAvant == EtatPersonnage::Attack3 && m_animAttack3.estTerminee() && !m_voleeDeclenchee) {
        // Une fois les 12 plans de la ligne 12 terminés, la volée de flèches tombe directement sur la surface (sol ou plateforme) de l'ennemi
        m_voleeDeclenchee = true;
        float dirX = (m_cibleCombatX >= m_position.x) ? 1.0f : -1.0f;
        m_prochaineFleche.positionDepart = sf::Vector2f(m_cibleCombatX, m_cibleCombatY - 14.0f);
        m_prochaineFleche.directionNormalisee = sf::Vector2f(dirX, 0.0f);
        m_prochaineFleche.estVoleeFleches = true;
        m_flechePrete = true;
    }
}


bool LeafRanger::verifierEtRecupererProjectile(EmissionProjectileHeros& outEmission) {
    if (!m_flechePrete) {
        return false;
    }
    outEmission = m_prochaineFleche;
    m_flechePrete = false;
    return true;
}

void LeafRanger::mettreAJourSprite() {
    const Animation* animCourante = &m_animIdle;

    switch (m_etat) {
    case EtatPersonnage::Idle:      animCourante = &m_animIdle;      break;
    case EtatPersonnage::Walk:
    case EtatPersonnage::Run:       animCourante = &m_animRun;       break;
    case EtatPersonnage::Jump:      animCourante = &m_animJump;      break;
    case EtatPersonnage::Fall:      animCourante = &m_animFall;      break;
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
        m_sprite.setColor(sf::Color(165, 255, 195, 220));
    }
    else {
        m_sprite.setColor(sf::Color::White);
    }
}

bool LeafRanger::aUneAttaqueActive() const {
    if (m_coupDejaPorte) {
        return false;
    }

    if (m_etat == EtatPersonnage::Attack1) {
        std::size_t plan = m_animAttack1.getIndexActuel();
        return plan >= 4 && plan <= 7;
    }
    return false;
}

int LeafRanger::getDegatsAttaqueActive() const {
    if (m_etat == EtatPersonnage::Attack1) {
        return AppConstants::DEGATS_LEAF_RANGER_DAGUE;
    }
    return 0;
}

sf::FloatRect LeafRanger::getHurtbox() const {
    float largeur = 42.0f;
    float hauteur = 98.0f;
    return sf::FloatRect(
        m_position.x - largeur / 2.0f,
        m_position.y - hauteur,
        largeur,
        hauteur
    );
}

sf::FloatRect LeafRanger::getHitboxAttaque() const {
    float direction = m_regardeADroite ? 1.0f : -1.0f;
    float largeur = 105.0f;
    float hauteur = 46.0f;
    float centreX = m_position.x + direction * 150.0f;
    float centreY = m_position.y - 75.0f;
    return sf::FloatRect(
        centreX - largeur / 2.0f,
        centreY - hauteur / 2.0f,
        largeur,
        hauteur
    );
}