#include "EcransMatch.h"
#include "AppConstants.h"
#include <algorithm>
#include <cmath>


EcransMatch::EcransMatch()
    : m_typeActif(TypeModal::Aucun)
    , m_heroAffiche(TypeHeros::HeroKnight)
    , m_adversaireAffiche(TypeAdversaire::FireWorm)
    , m_indexSelection(0)
    , m_indexSurvol(-1)
    , m_clicMaintenu(false)
    , m_cooldownNavManette(0.0f)
    , m_heroGagneManche(true)
    , m_heroVainqueurMatch(true)
    , m_mancheTerminee(1)
    , m_victoiresHero(0)
    , m_victoiresWorm(0)
    , m_generateur(std::random_device{}())
    , m_kitUi(nullptr)
{
}


void EcransMatch::calculerPivotsPieds(const std::string& cheminFichier, int nbPlans, std::vector<float>& outPivotsX, std::vector<float>& outBasPiedsY) {
    outPivotsX.clear();
    outBasPiedsY.clear();

    sf::Image img;
    if (!img.loadFromFile(cheminFichier) || nbPlans <= 0) {
        return;
    }

    unsigned int largeurTotale = img.getSize().x;
    unsigned int hauteurTotale = img.getSize().y;
    unsigned int largeurCase = largeurTotale / static_cast<unsigned int>(nbPlans);

    for (int i = 0; i < nbPlans; ++i) {
        unsigned int debutX = static_cast<unsigned int>(i) * largeurCase;
        unsigned int finX = debutX + largeurCase;

        unsigned int minY = hauteurTotale;
        unsigned int maxY = 0;
        bool pixelTrouve = false;

        for (unsigned int y = 0; y < hauteurTotale; ++y) {
            for (unsigned int x = debutX; x < finX; ++x) {
                if (img.getPixel(x, y).a > 15) {
                    if (y < minY) minY = y;
                    if (y > maxY) maxY = y;
                    pixelTrouve = true;
                }
            }
        }

        if (!pixelTrouve) {
            outPivotsX.push_back(static_cast<float>(largeurCase) / 2.0f);
            outBasPiedsY.push_back(static_cast<float>(hauteurTotale));
            continue;
        }

        float basLocalY = static_cast<float>(maxY + 1);
        unsigned int hauteurVisible = (maxY >= minY) ? (maxY - minY + 1) : 1;
        unsigned int debutBandeBasseY = (maxY > static_cast<unsigned int>(hauteurVisible * 0.38f))
            ? (maxY - static_cast<unsigned int>(hauteurVisible * 0.38f))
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

        if (!pixelBandeTrouve) {
            outPivotsX.push_back(static_cast<float>(largeurCase) / 2.0f);
        }
        else {
            float minLocalX = static_cast<float>(minBandeX - debutX);
            float maxLocalX = static_cast<float>(maxBandeX - debutX);
            outPivotsX.push_back((minLocalX + maxLocalX) / 2.0f);
        }

        outBasPiedsY.push_back(basLocalY);
    }
}

void EcransMatch::calculerPivotsGrille(
    const std::string& cheminFichier,
    int colonnes,
    int lignes,
    int ligneCible,
    int nbPlansLigne,
    std::vector<float>& outPivotsX,
    std::vector<float>& outBasPiedsY)
{
    outPivotsX.clear();
    outBasPiedsY.clear();

    sf::Image img;
    if (!img.loadFromFile(cheminFichier) || colonnes <= 0 || lignes <= 0 || nbPlansLigne <= 0) {
        return;
    }

    unsigned int largeurCase = img.getSize().x / static_cast<unsigned int>(colonnes);
    unsigned int hauteurCase = img.getSize().y / static_cast<unsigned int>(lignes);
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
        unsigned int debutBandeBasseY = (maxY > debutY + static_cast<unsigned int>(hauteurVisible * 0.40f))
            ? (maxY - static_cast<unsigned int>(hauteurVisible * 0.40f))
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

    float pivotFixeX = static_cast<float>(largeurCase) * 0.5f;
    if (!pivotsMesuresX.empty()) {
        std::sort(pivotsMesuresX.begin(), pivotsMesuresX.end());
        pivotFixeX = pivotsMesuresX[pivotsMesuresX.size() / 2];
    }

    float basFixeY = static_cast<float>(hauteurCase) * 0.78f;
    if (!basMesuresY.empty()) {
        basFixeY = *std::max_element(basMesuresY.begin(), basMesuresY.end());
    }

    outPivotsX.assign(nbPlansLigne, pivotFixeX);
    outBasPiedsY.assign(nbPlansLigne, basFixeY);
}

bool EcransMatch::initialiser(const sf::Font& police, const InterfacePixel* kitUi) {
    m_police = police;
    m_kitUi = kitUi;

    if (!m_animHeroIdle.charger(
        AppConstants::CHEMIN_IDLE, AppConstants::NB_PLANS_IDLE, AppConstants::DUREE_PLAN_IDLE, true)) {
        return false;
    }

    if (!m_animHeroDeath.charger(
        AppConstants::CHEMIN_DEATH, AppConstants::NB_PLANS_DEATH, AppConstants::DUREE_PLAN_DEATH, false)) {
        return false;
    }

    if (!m_animGuerrierIdle.chargerPlanche(
        AppConstants::CHEMIN_GUERRIER_IDLE, AppConstants::NB_PLANS_GUERRIER_IDLE, AppConstants::DUREE_PLAN_GUERRIER_IDLE, true)) {
        return false;
    }

    if (!m_animGuerrierDeath.chargerPlanche(
        AppConstants::CHEMIN_GUERRIER_DEATH, AppConstants::NB_PLANS_GUERRIER_DEATH, AppConstants::DUREE_PLAN_GUERRIER_DEATH, false)) {
        return false;
    }

    if (!m_animDuellisteIdle.chargerPlanche(
        AppConstants::CHEMIN_DUELLISTE_IDLE, AppConstants::NB_PLANS_DUELLISTE_IDLE, AppConstants::DUREE_PLAN_DUELLISTE_IDLE, true)) {
        return false;
    }

    if (!m_animDuellisteDeath.chargerPlanche(
        AppConstants::CHEMIN_DUELLISTE_DEATH, AppConstants::NB_PLANS_DUELLISTE_DEATH, AppConstants::DUREE_PLAN_DUELLISTE_DEATH, false)) {
        return false;
    }

    if (!m_animLeafRangerIdle.chargerLigneGrille(
        AppConstants::CHEMIN_LEAF_RANGER_SHEET, AppConstants::COLONNES_LEAF_RANGER_SHEET, AppConstants::LIGNES_LEAF_RANGER_SHEET,
        AppConstants::LIGNE_LEAF_RANGER_IDLE, AppConstants::NB_PLANS_LEAF_RANGER_IDLE, AppConstants::DUREE_PLAN_LEAF_RANGER_IDLE, true)) {
        return false;
    }

    if (!m_animLeafRangerDeath.chargerLigneGrille(
        AppConstants::CHEMIN_LEAF_RANGER_SHEET, AppConstants::COLONNES_LEAF_RANGER_SHEET, AppConstants::LIGNES_LEAF_RANGER_SHEET,
        AppConstants::LIGNE_LEAF_RANGER_DEATH, AppConstants::NB_PLANS_LEAF_RANGER_DEATH, AppConstants::DUREE_PLAN_LEAF_RANGER_DEATH, false)) {
        return false;
    }

    if (!m_animWaterPriestessIdle.chargerLigneGrille(
        AppConstants::CHEMIN_WATER_PRIESTESS_SHEET, AppConstants::COLONNES_WATER_PRIESTESS_SHEET, AppConstants::LIGNES_WATER_PRIESTESS_SHEET,
        AppConstants::LIGNE_WATER_PRIESTESS_IDLE, AppConstants::NB_PLANS_WATER_PRIESTESS_IDLE, AppConstants::DUREE_PLAN_WATER_PRIESTESS_IDLE, true)) {
        return false;
    }

    if (!m_animWaterPriestessDeath.chargerLigneGrille(
        AppConstants::CHEMIN_WATER_PRIESTESS_SHEET, AppConstants::COLONNES_WATER_PRIESTESS_SHEET, AppConstants::LIGNES_WATER_PRIESTESS_SHEET,
        AppConstants::LIGNE_WATER_PRIESTESS_DEATH, AppConstants::NB_PLANS_WATER_PRIESTESS_DEATH, AppConstants::DUREE_PLAN_WATER_PRIESTESS_DEATH, false)) {
        return false;
    }

    if (!m_animWormIdle.chargerPlanche(
        AppConstants::CHEMIN_WORM_IDLE, AppConstants::NB_PLANS_WORM_IDLE, AppConstants::DUREE_PLAN_WORM_IDLE, true)) {
        return false;
    }

    if (!m_animWormDeath.chargerPlanche(
        AppConstants::CHEMIN_WORM_DEATH, AppConstants::NB_PLANS_WORM_DEATH, AppConstants::DUREE_PLAN_WORM_DEATH, false)) {
        return false;
    }

    if (!m_animWizardIdle.chargerPlanche(
        AppConstants::CHEMIN_WIZARD_IDLE, AppConstants::NB_PLANS_WIZARD_IDLE, AppConstants::DUREE_PLAN_WIZARD_IDLE, true)) {
        return false;
    }

    if (!m_animWizardDeath.chargerPlanche(
        AppConstants::CHEMIN_WIZARD_DEATH, AppConstants::NB_PLANS_WIZARD_DEATH, AppConstants::DUREE_PLAN_WIZARD_DEATH, false)) {
        return false;
    }

    if (!m_animSorciereIdle.chargerPlanche(
        AppConstants::CHEMIN_SORCIERE_IDLE, AppConstants::NB_PLANS_SORCIERE_IDLE, AppConstants::DUREE_PLAN_SORCIERE_IDLE, true)) {
        return false;
    }

    if (!m_animSorciereDeath.chargerPlanche(
        AppConstants::CHEMIN_SORCIERE_DEATH, AppConstants::NB_PLANS_SORCIERE_DEATH, AppConstants::DUREE_PLAN_SORCIERE_DEATH, false)) {
        return false;
    }

    if (!m_animWizard2Idle.chargerPlanche(
        AppConstants::CHEMIN_WIZARD2_IDLE, AppConstants::NB_PLANS_WIZARD2_IDLE, AppConstants::DUREE_PLAN_WIZARD2_IDLE, true)) {
        return false;
    }

    if (!m_animWizard2Death.chargerPlanche(
        AppConstants::CHEMIN_WIZARD2_DEATH, AppConstants::NB_PLANS_WIZARD2_DEATH, AppConstants::DUREE_PLAN_WIZARD2_DEATH, false)) {
        return false;
    }

    if (!m_animNecromancienIdle.chargerLigneGrille(
        AppConstants::CHEMIN_NECROMANCIEN_SHEET, AppConstants::COLONNES_NECROMANCIEN_SHEET, AppConstants::LIGNES_NECROMANCIEN_SHEET,
        AppConstants::LIGNE_NECROMANCIEN_IDLE, AppConstants::NB_PLANS_NECROMANCIEN_IDLE, AppConstants::DUREE_PLAN_NECROMANCIEN_IDLE, true)) {
        return false;
    }

    if (!m_animNecromancienDeath.chargerLigneGrille(
        AppConstants::CHEMIN_NECROMANCIEN_SHEET, AppConstants::COLONNES_NECROMANCIEN_SHEET, AppConstants::LIGNES_NECROMANCIEN_SHEET,
        AppConstants::LIGNE_NECROMANCIEN_DEATH, AppConstants::NB_PLANS_NECROMANCIEN_DEATH, AppConstants::DUREE_PLAN_NECROMANCIEN_DEATH, false)) {
        return false;
    }

    if (!m_animGolemIdle.chargerLigneGrille(
        AppConstants::CHEMIN_GOLEM_SHEET, AppConstants::COLONNES_GOLEM_SHEET, AppConstants::LIGNES_GOLEM_SHEET,
        AppConstants::LIGNE_GOLEM_IDLE, AppConstants::NB_PLANS_GOLEM_IDLE, AppConstants::DUREE_PLAN_GOLEM_IDLE, true)) {
        return false;
    }

    if (!m_animGolemDeath.chargerSegmentsGrille(
        AppConstants::CHEMIN_GOLEM_SHEET, AppConstants::COLONNES_GOLEM_SHEET, AppConstants::LIGNES_GOLEM_SHEET,
        {
            { AppConstants::LIGNE_GOLEM_DEATH_1, AppConstants::NB_PLANS_GOLEM_DEATH_1 },
            { AppConstants::LIGNE_GOLEM_DEATH_2, AppConstants::NB_PLANS_GOLEM_DEATH_2 }
        },
        AppConstants::DUREE_PLAN_GOLEM_DEATH, false)) {
        return false;
    }

    calculerPivotsPieds(AppConstants::CHEMIN_GUERRIER_IDLE, AppConstants::NB_PLANS_GUERRIER_IDLE, m_pivotsGuerrierIdleX, m_basGuerrierIdleY);
    calculerPivotsPieds(AppConstants::CHEMIN_GUERRIER_DEATH, AppConstants::NB_PLANS_GUERRIER_DEATH, m_pivotsGuerrierDeathX, m_basGuerrierDeathY);

    calculerPivotsPieds(AppConstants::CHEMIN_DUELLISTE_IDLE, AppConstants::NB_PLANS_DUELLISTE_IDLE, m_pivotsDuellisteIdleX, m_basDuellisteIdleY);
    calculerPivotsPieds(AppConstants::CHEMIN_DUELLISTE_DEATH, AppConstants::NB_PLANS_DUELLISTE_DEATH, m_pivotsDuellisteDeathX, m_basDuellisteDeathY);

    calculerPivotsGrille(
        AppConstants::CHEMIN_LEAF_RANGER_SHEET, AppConstants::COLONNES_LEAF_RANGER_SHEET, AppConstants::LIGNES_LEAF_RANGER_SHEET,
        AppConstants::LIGNE_LEAF_RANGER_IDLE, AppConstants::NB_PLANS_LEAF_RANGER_IDLE, m_pivotsLeafRangerIdleX, m_basLeafRangerIdleY
    );
    calculerPivotsGrille(
        AppConstants::CHEMIN_LEAF_RANGER_SHEET, AppConstants::COLONNES_LEAF_RANGER_SHEET, AppConstants::LIGNES_LEAF_RANGER_SHEET,
        AppConstants::LIGNE_LEAF_RANGER_DEATH, AppConstants::NB_PLANS_LEAF_RANGER_DEATH, m_pivotsLeafRangerDeathX, m_basLeafRangerDeathY
    );

    calculerPivotsGrille(
        AppConstants::CHEMIN_WATER_PRIESTESS_SHEET, AppConstants::COLONNES_WATER_PRIESTESS_SHEET, AppConstants::LIGNES_WATER_PRIESTESS_SHEET,
        AppConstants::LIGNE_WATER_PRIESTESS_IDLE, AppConstants::NB_PLANS_WATER_PRIESTESS_IDLE, m_pivotsWaterPriestessIdleX, m_basWaterPriestessIdleY
    );
    calculerPivotsGrille(
        AppConstants::CHEMIN_WATER_PRIESTESS_SHEET, AppConstants::COLONNES_WATER_PRIESTESS_SHEET, AppConstants::LIGNES_WATER_PRIESTESS_SHEET,
        AppConstants::LIGNE_WATER_PRIESTESS_DEATH, AppConstants::NB_PLANS_WATER_PRIESTESS_DEATH, m_pivotsWaterPriestessDeathX, m_basWaterPriestessDeathY
    );

    calculerPivotsPieds(AppConstants::CHEMIN_WIZARD2_IDLE, AppConstants::NB_PLANS_WIZARD2_IDLE, m_pivotsWizard2IdleX, m_basWizard2IdleY);
    calculerPivotsPieds(AppConstants::CHEMIN_WIZARD2_DEATH, AppConstants::NB_PLANS_WIZARD2_DEATH, m_pivotsWizard2DeathX, m_basWizard2DeathY);

    calculerPivotsGrille(
        AppConstants::CHEMIN_NECROMANCIEN_SHEET, AppConstants::COLONNES_NECROMANCIEN_SHEET, AppConstants::LIGNES_NECROMANCIEN_SHEET,
        AppConstants::LIGNE_NECROMANCIEN_IDLE, AppConstants::NB_PLANS_NECROMANCIEN_IDLE, m_pivotsNecromancienIdleX, m_basNecromancienIdleY
    );
    calculerPivotsGrille(
        AppConstants::CHEMIN_NECROMANCIEN_SHEET, AppConstants::COLONNES_NECROMANCIEN_SHEET, AppConstants::LIGNES_NECROMANCIEN_SHEET,
        AppConstants::LIGNE_NECROMANCIEN_DEATH, AppConstants::NB_PLANS_NECROMANCIEN_DEATH, m_pivotsNecromancienDeathX, m_basNecromancienDeathY
    );

    calculerPivotsGrille(
        AppConstants::CHEMIN_GOLEM_SHEET, AppConstants::COLONNES_GOLEM_SHEET, AppConstants::LIGNES_GOLEM_SHEET,
        AppConstants::LIGNE_GOLEM_IDLE, AppConstants::NB_PLANS_GOLEM_IDLE, m_pivotsGolemIdleX, m_basGolemIdleY
    );
    calculerPivotsGrille(
        AppConstants::CHEMIN_GOLEM_SHEET, AppConstants::COLONNES_GOLEM_SHEET, AppConstants::LIGNES_GOLEM_SHEET,
        AppConstants::LIGNE_GOLEM_DEATH_1, AppConstants::NB_PLANS_GOLEM_DEATH_1 + AppConstants::NB_PLANS_GOLEM_DEATH_2, m_pivotsGolemDeathX, m_basGolemDeathY
    );

    m_voileFond.setSize(sf::Vector2f(
        static_cast<float>(AppConstants::LARGEUR_FENETRE),
        static_cast<float>(AppConstants::HAUTEUR_FENETRE)
    ));
    m_voileFond.setFillColor(sf::Color(8, 10, 18, 195));

    m_panneau.setFillColor(sf::Color(16, 18, 28, 245));
    m_panneau.setOutlineThickness(2.0f);
    m_panneau.setOutlineColor(sf::Color(220, 185, 85));

    m_titre.setFont(m_police);
    m_titre.setStyle(sf::Text::Bold);
    m_titre.setFillColor(sf::Color(255, 232, 135));

    m_sousTitre.setFont(m_police);
    m_sousTitre.setFillColor(sf::Color(210, 220, 235));

    m_aide.setFont(m_police);
    m_aide.setCharacterSize(14);
    m_aide.setFillColor(sf::Color(165, 175, 195));

    return true;
}



void EcransMatch::fermerTout() {
    m_typeActif = TypeModal::Aucun;
    m_indexSurvol = -1;
    m_clicMaintenu = false;
    m_particulesFinales.clear();
}

void EcransMatch::ouvrirConfirmationQuitterAccueil() {
    m_typeActif = TypeModal::QuitterAccueil;
    m_indexSelection = 1;
    m_indexSurvol = -1;
    m_clicMaintenu = false;
    m_cooldownNavManette = 0.18f;
}

bool EcransMatch::estConfirmationQuitterAccueilOuverte() const {
    return m_typeActif == TypeModal::QuitterAccueil;
}

void EcransMatch::ouvrirConfirmationQuitterMatch(TypeHeros heroActif, TypeAdversaire adversaireActif) {
    m_typeActif = TypeModal::QuitterMatch;
    m_heroAffiche = heroActif;
    m_adversaireAffiche = adversaireActif;
    m_indexSelection = 1;
    m_indexSurvol = -1;
    m_clicMaintenu = false;
    m_cooldownNavManette = 0.18f;
    m_animHeroIdle.reinitialiser();
    m_animGuerrierIdle.reinitialiser();
    m_animDuellisteIdle.reinitialiser();
    m_animLeafRangerIdle.reinitialiser();
    m_animWaterPriestessIdle.reinitialiser();
    m_animWormIdle.reinitialiser();
    m_animWizardIdle.reinitialiser();
    m_animSorciereIdle.reinitialiser();
    m_animWizard2Idle.reinitialiser();
    m_animNecromancienIdle.reinitialiser();
    m_animGolemIdle.reinitialiser();
    mettreAJourSprites();
}



bool EcransMatch::estConfirmationQuitterMatchOuverte() const {
    return m_typeActif == TypeModal::QuitterMatch;
}

void EcransMatch::ouvrirPanneauInterManche(TypeHeros heroManche, TypeAdversaire adversaireManche, bool heroGagneManche, int mancheTerminee, int victoiresHero, int victoiresWorm) {
    m_typeActif = TypeModal::InterManche;
    m_heroAffiche = heroManche;
    m_adversaireAffiche = adversaireManche;
    m_indexSelection = 0;
    m_indexSurvol = -1;
    m_clicMaintenu = false;
    m_cooldownNavManette = 0.25f;
    m_heroGagneManche = heroGagneManche;
    m_mancheTerminee = mancheTerminee;
    m_victoiresHero = victoiresHero;
    m_victoiresWorm = victoiresWorm;

    m_animHeroIdle.reinitialiser();
    m_animHeroDeath.reinitialiser();
    m_animGuerrierIdle.reinitialiser();
    m_animGuerrierDeath.reinitialiser();
    m_animDuellisteIdle.reinitialiser();
    m_animDuellisteDeath.reinitialiser();
    m_animLeafRangerIdle.reinitialiser();
    m_animLeafRangerDeath.reinitialiser();
    m_animWaterPriestessIdle.reinitialiser();
    m_animWaterPriestessDeath.reinitialiser();
    m_animWormIdle.reinitialiser();
    m_animWormDeath.reinitialiser();
    m_animWizardIdle.reinitialiser();
    m_animWizardDeath.reinitialiser();
    m_animSorciereIdle.reinitialiser();
    m_animSorciereDeath.reinitialiser();
    m_animWizard2Idle.reinitialiser();
    m_animWizard2Death.reinitialiser();
    m_animNecromancienIdle.reinitialiser();
    m_animNecromancienDeath.reinitialiser();
    m_animGolemIdle.reinitialiser();
    m_animGolemDeath.reinitialiser();
    mettreAJourSprites();
}

bool EcransMatch::estPanneauInterMancheOuvert() const {
    return m_typeActif == TypeModal::InterManche;
}

void EcransMatch::ouvrirPanneauFinMatch(TypeHeros dernierHero, TypeAdversaire dernierAdversaire, bool heroVainqueurMatch, int victoiresHero, int victoiresWorm) {
    m_typeActif = TypeModal::FinMatch;
    m_heroAffiche = dernierHero;
    m_adversaireAffiche = dernierAdversaire;
    m_indexSelection = 0;
    m_indexSurvol = -1;
    m_clicMaintenu = false;
    m_cooldownNavManette = 0.25f;
    m_heroVainqueurMatch = heroVainqueurMatch;
    m_victoiresHero = victoiresHero;
    m_victoiresWorm = victoiresWorm;

    m_animHeroIdle.reinitialiser();
    m_animHeroDeath.reinitialiser();
    m_animGuerrierIdle.reinitialiser();
    m_animGuerrierDeath.reinitialiser();
    m_animDuellisteIdle.reinitialiser();
    m_animDuellisteDeath.reinitialiser();
    m_animLeafRangerIdle.reinitialiser();
    m_animLeafRangerDeath.reinitialiser();
    m_animWaterPriestessIdle.reinitialiser();
    m_animWaterPriestessDeath.reinitialiser();
    mettreAJourSprites();
    initialiserParticulesFinMatch();
}


bool EcransMatch::estPanneauFinMatchOuvert() const {
    return m_typeActif == TypeModal::FinMatch;
}

void EcransMatch::initialiserParticulesFinMatch() {
    m_particulesFinales.clear();
    float centreX = static_cast<float>(AppConstants::LARGEUR_FENETRE) / 2.0f;

    if (m_heroVainqueurMatch) {
        std::uniform_real_distribution<float> distX(-52.0f, 52.0f);
        std::uniform_real_distribution<float> distY(0.0f, 130.0f);
        std::uniform_real_distribution<float> distVitY(-95.0f, -38.0f);
        std::uniform_real_distribution<float> distVitX(-18.0f, 18.0f);
        std::uniform_real_distribution<float> distTaille(3.0f, 6.5f);

        for (int i = 0; i < 42; ++i) {
            ParticuleFinale p;
            p.position = sf::Vector2f(centreX + distX(m_generateur), 415.0f - distY(m_generateur));
            p.velocite = sf::Vector2f(distVitX(m_generateur), distVitY(m_generateur));
            p.taille = distTaille(m_generateur);
            p.alpha = 220.0f;
            p.estPluie = false;
            m_particulesFinales.push_back(p);
        }
    }
    else {
        std::uniform_real_distribution<float> distX(-130.0f, 130.0f);
        std::uniform_real_distribution<float> distY(0.0f, 175.0f);
        std::uniform_real_distribution<float> distVitY(250.0f, 380.0f);
        std::uniform_real_distribution<float> distTaille(8.0f, 14.0f);

        for (int i = 0; i < 55; ++i) {
            ParticuleFinale p;
            p.position = sf::Vector2f(centreX + distX(m_generateur), 245.0f + distY(m_generateur));
            p.velocite = sf::Vector2f(-28.0f, distVitY(m_generateur));
            p.taille = distTaille(m_generateur);
            p.alpha = 185.0f;
            p.estPluie = true;
            m_particulesFinales.push_back(p);
        }
    }
}

void EcransMatch::mettreAJourParticulesFinMatch(float dt) {
    float centreX = static_cast<float>(AppConstants::LARGEUR_FENETRE) / 2.0f;

    if (m_heroVainqueurMatch) {
        std::uniform_real_distribution<float> distX(-48.0f, 48.0f);
        std::uniform_real_distribution<float> distVitY(-95.0f, -40.0f);

        for (auto& p : m_particulesFinales) {
            p.position += p.velocite * dt;
            float hauteurParcourue = 415.0f - p.position.y;
            if (hauteurParcourue > 135.0f) {
                p.position = sf::Vector2f(centreX + distX(m_generateur), 415.0f);
                p.velocite.y = distVitY(m_generateur);
                p.alpha = 230.0f;
            }
            else {
                float ratio = 1.0f - std::clamp(hauteurParcourue / 135.0f, 0.0f, 1.0f);
                p.alpha = 230.0f * ratio;
            }
        }
    }
    else {
        std::uniform_real_distribution<float> distX(-130.0f, 130.0f);

        for (auto& p : m_particulesFinales) {
            p.position += p.velocite * dt;
            if (p.position.y > 422.0f) {
                p.position = sf::Vector2f(centreX + distX(m_generateur), 245.0f);
            }
        }
    }
}

ActionModal EcransMatch::validerChoixActuel() const {
    if (m_typeActif == TypeModal::QuitterAccueil || m_typeActif == TypeModal::QuitterMatch) {
        return (m_indexSelection == 0) ? ActionModal::ConfirmerOui : ActionModal::AnnulerNon;
    }
    if (m_typeActif == TypeModal::InterManche) {
        return ActionModal::MancheSuivante;
    }
    if (m_typeActif == TypeModal::FinMatch) {
        return (m_indexSelection == 0) ? ActionModal::RejouerMatch : ActionModal::RetourAccueil;
    }
    return ActionModal::Aucune;
}

ActionModal EcransMatch::traiterEvenement(const sf::Event& evenement, const GestionnaireManette& manette, const sf::Vector2f& posSourisLogique) {
    if (m_typeActif == TypeModal::Aucun) {
        return ActionModal::Aucune;
    }

    std::size_t nbOptions = (m_typeActif == TypeModal::InterManche) ? 1 : 2;

    if (evenement.type == sf::Event::KeyPressed) {
        if (evenement.key.code == sf::Keyboard::Escape) {
            if (m_typeActif == TypeModal::QuitterAccueil || m_typeActif == TypeModal::QuitterMatch) {
                return ActionModal::AnnulerNon;
            }
        }
        else if (nbOptions > 1 && (evenement.key.code == sf::Keyboard::Left || evenement.key.code == sf::Keyboard::A ||
            evenement.key.code == sf::Keyboard::Up || evenement.key.code == sf::Keyboard::W ||
            evenement.key.code == sf::Keyboard::Right || evenement.key.code == sf::Keyboard::D ||
            evenement.key.code == sf::Keyboard::Down || evenement.key.code == sf::Keyboard::S)) {
            m_indexSelection = (m_indexSelection == 0) ? 1 : 0;
            m_indexSurvol = -1;
        }
        else if (evenement.key.code == sf::Keyboard::Enter || evenement.key.code == sf::Keyboard::Space) {
            return validerChoixActuel();
        }
    }
    else if (evenement.type == sf::Event::JoystickButtonPressed) {
        unsigned int bouton = evenement.joystickButton.button;
        if (bouton == AppConstants::PS4_BOUTON_CROIX) {
            return validerChoixActuel();
        }
        else if (bouton == AppConstants::PS4_BOUTON_ROND) {
            if (m_typeActif == TypeModal::QuitterAccueil || m_typeActif == TypeModal::QuitterMatch) {
                return ActionModal::AnnulerNon;
            }
        }
    }
    else if (evenement.type == sf::Event::MouseMoved) {
        sf::Vector2f posSouris = (posSourisLogique.x >= 0.0f || posSourisLogique.y >= 0.0f)
            ? posSourisLogique
            : sf::Vector2f(static_cast<float>(evenement.mouseMove.x), static_cast<float>(evenement.mouseMove.y));
        m_indexSurvol = -1;
        for (std::size_t i = 0; i < m_zonesClicBoutons.size(); ++i) {
            if (m_zonesClicBoutons[i].contains(posSouris)) {
                m_indexSurvol = static_cast<int>(i);
                m_indexSelection = i;
                break;
            }
        }
    }
    else if (evenement.type == sf::Event::MouseButtonPressed && evenement.mouseButton.button == sf::Mouse::Left) {
        sf::Vector2f posSouris = (posSourisLogique.x >= 0.0f || posSourisLogique.y >= 0.0f)
            ? posSourisLogique
            : sf::Vector2f(static_cast<float>(evenement.mouseButton.x), static_cast<float>(evenement.mouseButton.y));
        for (std::size_t i = 0; i < m_zonesClicBoutons.size(); ++i) {
            if (m_zonesClicBoutons[i].contains(posSouris)) {
                m_indexSelection = i;
                m_indexSurvol = static_cast<int>(i);
                m_clicMaintenu = true;
                break;
            }
        }
    }
    else if (evenement.type == sf::Event::MouseButtonReleased && evenement.mouseButton.button == sf::Mouse::Left) {
        bool etaitMaintenu = m_clicMaintenu;
        m_clicMaintenu = false;
        if (etaitMaintenu) {
            sf::Vector2f posSouris = (posSourisLogique.x >= 0.0f || posSourisLogique.y >= 0.0f)
                ? posSourisLogique
                : sf::Vector2f(static_cast<float>(evenement.mouseButton.x), static_cast<float>(evenement.mouseButton.y));
            for (std::size_t i = 0; i < m_zonesClicBoutons.size(); ++i) {
                if (m_zonesClicBoutons[i].contains(posSouris) && i == m_indexSelection) {
                    return validerChoixActuel();
                }
            }
        }
    }

    return ActionModal::Aucune;
}

void EcransMatch::mettreAJour(float dt, const GestionnaireManette& manette) {
    if (m_typeActif == TypeModal::Aucun) {
        return;
    }

    if (m_cooldownNavManette > 0.0f) {
        m_cooldownNavManette = std::max(0.0f, m_cooldownNavManette - dt);
    }
    else if (manette.estConnectee() && m_typeActif != TypeModal::InterManche) {
        if (manette.estGaucheMaintenu() || manette.estDroiteMaintenu() ||
            manette.estHautMaintenu() || manette.estBasMaintenu()) {
            m_indexSelection = (m_indexSelection == 0) ? 1 : 0;
            m_indexSurvol = -1;
            m_cooldownNavManette = 0.20f;
        }
    }

    auto animerHeroActif = [&](bool enVie) {
        if (m_heroAffiche == TypeHeros::WaterPriestess) {
            if (enVie) m_animWaterPriestessIdle.mettreAJour(dt);
            else m_animWaterPriestessDeath.mettreAJour(dt);
        }
        else if (m_heroAffiche == TypeHeros::LeafRanger) {
            if (enVie) m_animLeafRangerIdle.mettreAJour(dt);
            else m_animLeafRangerDeath.mettreAJour(dt);
        }
        else if (m_heroAffiche == TypeHeros::Duelliste) {
            if (enVie) m_animDuellisteIdle.mettreAJour(dt);
            else m_animDuellisteDeath.mettreAJour(dt);
        }
        else if (m_heroAffiche == TypeHeros::Guerrier) {
            if (enVie) m_animGuerrierIdle.mettreAJour(dt);
            else m_animGuerrierDeath.mettreAJour(dt);
        }
        else {
            if (enVie) m_animHeroIdle.mettreAJour(dt);
            else m_animHeroDeath.mettreAJour(dt);
        }
        };

    if (m_typeActif == TypeModal::QuitterMatch) {
        animerHeroActif(true);
        if (m_adversaireAffiche == TypeAdversaire::Golem) {
            m_animGolemIdle.mettreAJour(dt);
        }
        else if (m_adversaireAffiche == TypeAdversaire::Necromancien) {
            m_animNecromancienIdle.mettreAJour(dt);
        }
        else if (m_adversaireAffiche == TypeAdversaire::EvilWizard2) {
            m_animWizard2Idle.mettreAJour(dt);
        }
        else if (m_adversaireAffiche == TypeAdversaire::Sorciere) {
            m_animSorciereIdle.mettreAJour(dt);
        }
        else if (m_adversaireAffiche == TypeAdversaire::EvilWizard) {
            m_animWizardIdle.mettreAJour(dt);
        }
        else {
            m_animWormIdle.mettreAJour(dt);
        }
        mettreAJourSprites();
    }
    else if (m_typeActif == TypeModal::InterManche) {
        animerHeroActif(m_heroGagneManche);
        if (m_heroGagneManche) {
            if (m_adversaireAffiche == TypeAdversaire::Golem) {
                m_animGolemDeath.mettreAJour(dt);
            }
            if (m_adversaireAffiche == TypeAdversaire::Necromancien) {
                m_animNecromancienDeath.mettreAJour(dt);
            }
            else if (m_adversaireAffiche == TypeAdversaire::EvilWizard2) {
                m_animWizard2Death.mettreAJour(dt);
            }
            else if (m_adversaireAffiche == TypeAdversaire::Sorciere) {
                m_animSorciereDeath.mettreAJour(dt);
            }
            else if (m_adversaireAffiche == TypeAdversaire::EvilWizard) {
                m_animWizardDeath.mettreAJour(dt);
            }
            else {
                m_animWormDeath.mettreAJour(dt);
            }
        }
        else {
            if (m_adversaireAffiche == TypeAdversaire::Golem) {
                m_animGolemIdle.mettreAJour(dt);
            }
            if (m_adversaireAffiche == TypeAdversaire::Necromancien) {
                m_animNecromancienIdle.mettreAJour(dt);
            }
            else if (m_adversaireAffiche == TypeAdversaire::EvilWizard2) {
                m_animWizard2Idle.mettreAJour(dt);
            }
            else if (m_adversaireAffiche == TypeAdversaire::Sorciere) {
                m_animSorciereIdle.mettreAJour(dt);
            }
            else if (m_adversaireAffiche == TypeAdversaire::EvilWizard) {
                m_animWizardIdle.mettreAJour(dt);
            }
            else {
                m_animWormIdle.mettreAJour(dt);
            }
        }
        mettreAJourSprites();
    }
    else if (m_typeActif == TypeModal::FinMatch) {
        animerHeroActif(m_heroVainqueurMatch);
        mettreAJourSprites();
        mettreAJourParticulesFinMatch(dt);
    }
}

void EcransMatch::mettreAJourSprites() {
    float centreX = static_cast<float>(AppConstants::LARGEUR_FENETRE) / 2.0f;

    auto configurerSpriteHero = [&](bool heroEnVie, float posX, float posY, float multEchelle) {
        if (m_heroAffiche == TypeHeros::WaterPriestess) {
            const Animation& animWater = heroEnVie ? m_animWaterPriestessIdle : m_animWaterPriestessDeath;
            const std::vector<float>& pivotsX = heroEnVie ? m_pivotsWaterPriestessIdleX : m_pivotsWaterPriestessDeathX;
            const std::vector<float>& basY = heroEnVie ? m_basWaterPriestessIdleY : m_basWaterPriestessDeathY;

            m_spriteHero.setTexture(animWater.getTextureActuelle(), true);
            m_spriteHero.setTextureRect(animWater.getRectActuel());
            sf::FloatRect bWater = m_spriteHero.getLocalBounds();
            std::size_t idx = animWater.getIndexActuel();

            float origX = (idx < pivotsX.size()) ? pivotsX[idx] : (bWater.width * 0.5f);
            float origY = (idx < basY.size()) ? basY[idx] : bWater.height;

            m_spriteHero.setOrigin(origX, origY);
            m_spriteHero.setScale(AppConstants::ECHELLE_WATER_PRIESTESS * multEchelle, AppConstants::ECHELLE_WATER_PRIESTESS * multEchelle);
            m_spriteHero.setPosition(posX, posY);
        }
        else if (m_heroAffiche == TypeHeros::LeafRanger) {
            const Animation& animRanger = heroEnVie ? m_animLeafRangerIdle : m_animLeafRangerDeath;
            const std::vector<float>& pivotsX = heroEnVie ? m_pivotsLeafRangerIdleX : m_pivotsLeafRangerDeathX;
            const std::vector<float>& basY = heroEnVie ? m_basLeafRangerIdleY : m_basLeafRangerDeathY;

            m_spriteHero.setTexture(animRanger.getTextureActuelle(), true);
            m_spriteHero.setTextureRect(animRanger.getRectActuel());
            sf::FloatRect bRanger = m_spriteHero.getLocalBounds();
            std::size_t idx = animRanger.getIndexActuel();

            float origX = (idx < pivotsX.size()) ? pivotsX[idx] : (bRanger.width * 0.5f);
            float origY = (idx < basY.size()) ? basY[idx] : bRanger.height;

            m_spriteHero.setOrigin(origX, origY);
            m_spriteHero.setScale(AppConstants::ECHELLE_LEAF_RANGER * multEchelle, AppConstants::ECHELLE_LEAF_RANGER * multEchelle);
            m_spriteHero.setPosition(posX, posY);
        }
        else if (m_heroAffiche == TypeHeros::Duelliste) {
            const Animation& animDuel = heroEnVie ? m_animDuellisteIdle : m_animDuellisteDeath;
            const std::vector<float>& pivotsX = heroEnVie ? m_pivotsDuellisteIdleX : m_pivotsDuellisteDeathX;
            const std::vector<float>& basY = heroEnVie ? m_basDuellisteIdleY : m_basDuellisteDeathY;

            m_spriteHero.setTexture(animDuel.getTextureActuelle(), true);
            m_spriteHero.setTextureRect(animDuel.getRectActuel());
            sf::FloatRect bDuel = m_spriteHero.getLocalBounds();
            std::size_t idx = animDuel.getIndexActuel();

            float origX = (idx < pivotsX.size()) ? pivotsX[idx] : (bDuel.width * 0.5f);
            float origY = (idx < basY.size()) ? basY[idx] : bDuel.height;

            m_spriteHero.setOrigin(origX, origY);
            m_spriteHero.setScale(AppConstants::ECHELLE_DUELLISTE * multEchelle, AppConstants::ECHELLE_DUELLISTE * multEchelle);
            m_spriteHero.setPosition(posX, posY);
        }
        else if (m_heroAffiche == TypeHeros::Guerrier) {
            const Animation& animGuer = heroEnVie ? m_animGuerrierIdle : m_animGuerrierDeath;
            const std::vector<float>& pivotsX = heroEnVie ? m_pivotsGuerrierIdleX : m_pivotsGuerrierDeathX;
            const std::vector<float>& basY = heroEnVie ? m_basGuerrierIdleY : m_basGuerrierDeathY;

            m_spriteHero.setTexture(animGuer.getTextureActuelle(), true);
            m_spriteHero.setTextureRect(animGuer.getRectActuel());
            sf::FloatRect bGuer = m_spriteHero.getLocalBounds();
            std::size_t idx = animGuer.getIndexActuel();

            float origX = (idx < pivotsX.size()) ? pivotsX[idx] : (bGuer.width * 0.5f);
            float origY = (idx < basY.size()) ? basY[idx] : bGuer.height;

            m_spriteHero.setOrigin(origX, origY);
            m_spriteHero.setScale(AppConstants::ECHELLE_GUERRIER * multEchelle, AppConstants::ECHELLE_GUERRIER * multEchelle);
            m_spriteHero.setPosition(posX, posY);
        }
        else {
            const Animation& animHero = heroEnVie ? m_animHeroIdle : m_animHeroDeath;
            m_spriteHero.setTexture(animHero.getTextureActuelle(), true);
            m_spriteHero.setTextureRect(animHero.getRectActuel());
            sf::FloatRect bHero = m_spriteHero.getLocalBounds();
            m_spriteHero.setOrigin(bHero.width / 2.0f, bHero.height);
            m_spriteHero.setScale(AppConstants::ECHELLE_SPRITE * multEchelle, AppConstants::ECHELLE_SPRITE * multEchelle);
            m_spriteHero.setPosition(posX, posY);
        }
        };

    if (m_typeActif == TypeModal::QuitterMatch || m_typeActif == TypeModal::InterManche) {
        bool heroEnVie = (m_typeActif == TypeModal::QuitterMatch) || m_heroGagneManche;
        configurerSpriteHero(heroEnVie, centreX - 145.0f, 415.0f, 1.0f);

        bool adversaireEnVie = (m_typeActif == TypeModal::QuitterMatch) || !m_heroGagneManche;
        if (m_adversaireAffiche == TypeAdversaire::Golem) {
            const Animation& animGolem = adversaireEnVie ? m_animGolemIdle : m_animGolemDeath;
            const std::vector<float>& pivotsX = adversaireEnVie ? m_pivotsGolemIdleX : m_pivotsGolemDeathX;
            const std::vector<float>& basY = adversaireEnVie ? m_basGolemIdleY : m_basGolemDeathY;

            m_spriteAdversaire.setTexture(animGolem.getTextureActuelle(), true);
            m_spriteAdversaire.setTextureRect(animGolem.getRectActuel());
            sf::FloatRect bGolem = m_spriteAdversaire.getLocalBounds();
            std::size_t idx = animGolem.getIndexActuel();

            float origX = (idx < pivotsX.size()) ? pivotsX[idx] : (bGolem.width * 0.5f);
            float origY = (idx < basY.size()) ? basY[idx] : (bGolem.height * 0.78f);

            m_spriteAdversaire.setOrigin(origX, origY);
            m_spriteAdversaire.setScale(-AppConstants::ECHELLE_GOLEM, AppConstants::ECHELLE_GOLEM);
            m_spriteAdversaire.setPosition(centreX + 145.0f, 415.0f);
        }
        else if (m_adversaireAffiche == TypeAdversaire::Necromancien) {
            const Animation& animNecro = adversaireEnVie ? m_animNecromancienIdle : m_animNecromancienDeath;
            const std::vector<float>& pivotsX = adversaireEnVie ? m_pivotsNecromancienIdleX : m_pivotsNecromancienDeathX;
            const std::vector<float>& basY = adversaireEnVie ? m_basNecromancienIdleY : m_basNecromancienDeathY;

            m_spriteAdversaire.setTexture(animNecro.getTextureActuelle(), true);
            m_spriteAdversaire.setTextureRect(animNecro.getRectActuel());
            sf::FloatRect bNecro = m_spriteAdversaire.getLocalBounds();
            std::size_t idx = animNecro.getIndexActuel();

            float origX = (idx < pivotsX.size()) ? pivotsX[idx] : (bNecro.width * 0.5f);
            float origY = (idx < basY.size()) ? basY[idx] : (bNecro.height * 0.78f);

            m_spriteAdversaire.setOrigin(origX, origY);
            m_spriteAdversaire.setScale(-AppConstants::ECHELLE_NECROMANCIEN, AppConstants::ECHELLE_NECROMANCIEN);
            m_spriteAdversaire.setPosition(centreX + 145.0f, 415.0f);
        }
        else if (m_adversaireAffiche == TypeAdversaire::EvilWizard2) {
            const Animation& animWiz2 = adversaireEnVie ? m_animWizard2Idle : m_animWizard2Death;
            const std::vector<float>& pivotsX = adversaireEnVie ? m_pivotsWizard2IdleX : m_pivotsWizard2DeathX;
            const std::vector<float>& basY = adversaireEnVie ? m_basWizard2IdleY : m_basWizard2DeathY;

            m_spriteAdversaire.setTexture(animWiz2.getTextureActuelle(), true);
            m_spriteAdversaire.setTextureRect(animWiz2.getRectActuel());
            sf::FloatRect bWiz2 = m_spriteAdversaire.getLocalBounds();
            std::size_t idx = animWiz2.getIndexActuel();

            float origX = (idx < pivotsX.size()) ? pivotsX[idx] : (bWiz2.width / 2.0f);
            float origY = (idx < basY.size()) ? basY[idx] : bWiz2.height;

            m_spriteAdversaire.setOrigin(origX, origY);
            m_spriteAdversaire.setScale(-AppConstants::ECHELLE_WIZARD2, AppConstants::ECHELLE_WIZARD2);
            m_spriteAdversaire.setPosition(centreX + 145.0f, 415.0f);
        }
        else if (m_adversaireAffiche == TypeAdversaire::Sorciere) {
            const Animation& animSorc = adversaireEnVie ? m_animSorciereIdle : m_animSorciereDeath;
            m_spriteAdversaire.setTexture(animSorc.getTextureActuelle(), true);
            m_spriteAdversaire.setTextureRect(animSorc.getRectActuel());
            sf::FloatRect bSorc = m_spriteAdversaire.getLocalBounds();
            m_spriteAdversaire.setOrigin(bSorc.width / 2.0f, bSorc.height);
            m_spriteAdversaire.setScale(-AppConstants::ECHELLE_SORCIERE, AppConstants::ECHELLE_SORCIERE);
            m_spriteAdversaire.setPosition(centreX + 145.0f, 415.0f + 95.0f);
        }
        else if (m_adversaireAffiche == TypeAdversaire::EvilWizard) {
            const Animation& animWizard = adversaireEnVie ? m_animWizardIdle : m_animWizardDeath;
            m_spriteAdversaire.setTexture(animWizard.getTextureActuelle(), true);
            m_spriteAdversaire.setTextureRect(animWizard.getRectActuel());
            sf::FloatRect bWiz = m_spriteAdversaire.getLocalBounds();
            m_spriteAdversaire.setOrigin(bWiz.width / 2.0f, bWiz.height);
            m_spriteAdversaire.setScale(-AppConstants::ECHELLE_WIZARD, AppConstants::ECHELLE_WIZARD);
            m_spriteAdversaire.setPosition(centreX + 145.0f, 415.0f + AppConstants::OFFSET_SOL_WIZARD_Y);
        }
        else {
            const Animation& animWorm = adversaireEnVie ? m_animWormIdle : m_animWormDeath;
            m_spriteAdversaire.setTexture(animWorm.getTextureActuelle(), true);
            m_spriteAdversaire.setTextureRect(animWorm.getRectActuel());
            sf::FloatRect bWorm = m_spriteAdversaire.getLocalBounds();
            m_spriteAdversaire.setOrigin(bWorm.width / 2.0f, bWorm.height);
            m_spriteAdversaire.setScale(-AppConstants::ECHELLE_WORM, AppConstants::ECHELLE_WORM);
            m_spriteAdversaire.setPosition(centreX + 145.0f, 415.0f + AppConstants::OFFSET_SOL_WORM_Y);
        }
    }
    else if (m_typeActif == TypeModal::FinMatch) {
        configurerSpriteHero(m_heroVainqueurMatch, centreX, 418.0f, 1.15f);
    }
}


void EcransMatch::dessiner(sf::RenderWindow& fenetre, const GestionnaireManette& manette) const {
    if (m_typeActif == TypeModal::Aucun) {
        return;
    }

    const float largeurFenetre = static_cast<float>(AppConstants::LARGEUR_FENETRE);
    const float hauteurFenetre = static_cast<float>(AppConstants::HAUTEUR_FENETRE);
    const float centreX = largeurFenetre * 0.5f;
    const bool uiPixelActive = (m_kitUi != nullptr && m_kitUi->estInitialisee());

    sf::RectangleShape voile = m_voileFond;

    // ========================================================================
    // 1. MODALE "QUITTER L'APPLICATION ?" (ACCUEIL)
    // ========================================================================
    if (m_typeActif == TypeModal::QuitterAccueil) {
        voile.setFillColor(sf::Color(6, 8, 14, 185));
        fenetre.draw(voile);

        const float larg = 560.0f;
        const float haut = 236.0f;
        const float gauche = centreX - larg * 0.5f;
        const float top = (hauteurFenetre - haut) * 0.5f;

        if (uiPixelActive) {
            const sf::FloatRect zonePanneau(gauche, top, larg, haut);
            m_kitUi->dessinerPanneauPierre(fenetre, zonePanneau, 3.0f, true);
            m_kitUi->dessinerOrnementsCoins(fenetre, zonePanneau, 2.8f, 8.0f);

            m_kitUi->dessinerRubanEntete(fenetre, centreX, top - 16.0f, 470.0f, 2.8f);
            m_kitUi->getPoliceTitre().dessinerTexteCentre(
                fenetre,
                "QUITTER L'APPLICATION ?",
                centreX,
                top - 4.0f,
                1.65f,
                sf::Color(255, 232, 135)
            );

            m_kitUi->getPoliceReguliere().dessinerTexteCentre(
                fenetre,
                "Voulez-vous vraiment fermer le jeu ?",
                centreX,
                top + 66.0f,
                1.9f,
                sf::Color(215, 224, 240)
            );

            m_kitUi->dessinerSeparateur(fenetre, centreX, top + 104.0f, 440.0f, 2.3f);

            const std::vector<std::string> libelles = { "OUI, QUITTER", "NON, RESTER" };
            m_zonesClicBoutons.clear();
            for (std::size_t i = 0; i < libelles.size(); ++i) {
                bool sel = (i == m_indexSelection);
                bool survol = (static_cast<int>(i) == m_indexSurvol);
                sf::FloatRect zoneBtn(gauche + 44.0f + static_cast<float>(i) * 246.0f, top + 128.0f, 226.0f, 48.0f);

                EtatBoutonPierre etatBtn = EtatBoutonPierre::Normal;
                if (sel && m_clicMaintenu && survol) etatBtn = EtatBoutonPierre::Pressed;
                else if (survol && !sel) etatBtn = EtatBoutonPierre::Hover;
                else if (sel) etatBtn = EtatBoutonPierre::Focused;

                sf::Color teinteBtn = (i == 0) ? sf::Color(255, 195, 195) : sf::Color(195, 255, 215);
                std::string texteBtn = sel ? ("> " + libelles[i] + " <") : libelles[i];
                m_kitUi->dessinerBoutonLarge(fenetre, zoneBtn, texteBtn, etatBtn, 2.8f, 1.22f, teinteBtn);
                m_zonesClicBoutons.push_back(zoneBtn);
            }
            return;
        }

        // Secours
        sf::RectangleShape panneau = m_panneau;
        panneau.setSize(sf::Vector2f(larg, haut));
        panneau.setPosition(gauche, top);
        fenetre.draw(panneau);

        sf::Text titre = m_titre;
        titre.setCharacterSize(26);
        titre.setString("QUITTER L'APPLICATION ?");
        sf::FloatRect bT = titre.getLocalBounds();
        titre.setPosition((largeurFenetre - bT.width) / 2.0f, top + 28.0f);
        fenetre.draw(titre);

        sf::Text sous = m_sousTitre;
        sous.setCharacterSize(16);
        sous.setString("Voulez-vous vraiment fermer le jeu ?");
        sf::FloatRect bS = sous.getLocalBounds();
        sous.setPosition((largeurFenetre - bS.width) / 2.0f, top + 74.0f);
        fenetre.draw(sous);

        std::vector<std::string> libelles = { "OUI, QUITTER", "NON, RESTER" };
        m_zonesClicBoutons.clear();
        for (std::size_t i = 0; i < libelles.size(); ++i) {
            bool sel = (i == m_indexSelection);
            sf::RectangleShape btn(sf::Vector2f(195.0f, 44.0f));
            btn.setPosition(gauche + 45.0f + static_cast<float>(i) * 235.0f, top + 128.0f);
            btn.setFillColor(sel ? sf::Color(65, 85, 130, 235) : sf::Color(26, 30, 44, 210));
            btn.setOutlineThickness(sel ? 2.0f : 1.0f);
            btn.setOutlineColor(sel ? sf::Color(245, 210, 105) : sf::Color(90, 95, 115));
            fenetre.draw(btn);

            sf::Text txt;
            txt.setFont(m_police);
            txt.setCharacterSize(16);
            txt.setStyle(sf::Text::Bold);
            txt.setFillColor(sel ? sf::Color(255, 240, 165) : sf::Color(205, 210, 225));
            txt.setString(libelles[i]);
            sf::FloatRect bTxt = txt.getLocalBounds();
            txt.setPosition(
                btn.getPosition().x + (195.0f - bTxt.width) / 2.0f - bTxt.left,
                btn.getPosition().y + 11.0f
            );
            fenetre.draw(txt);
            m_zonesClicBoutons.push_back(btn.getGlobalBounds());
        }
        return;
    }

    // ========================================================================
    // 2. PANNEAUX QUITTER MATCH / INTER-MANCHE / FIN DE MATCH
    // ========================================================================
    if (m_typeActif != TypeModal::FinMatch) {
        voile.setFillColor(sf::Color(8, 10, 18, 195));
        fenetre.draw(voile);
    }

    const float larg = 820.0f;
    const float haut = 415.0f;
    const float gauche = centreX - larg * 0.5f;
    const float top = 152.0f;

    std::string nomHeroMaj = "LE CHEVALIER";
    std::string nomHeroTitre = "Chevalier";
    std::string deHeroMaj = "DU CHEVALIER";
    if (m_heroAffiche == TypeHeros::Guerrier) {
        nomHeroMaj = "LE GUERRIER";
        nomHeroTitre = "Guerrier";
        deHeroMaj = "DU GUERRIER";
    }
    else if (m_heroAffiche == TypeHeros::Duelliste) {
        nomHeroMaj = "LA DUELLISTE";
        nomHeroTitre = "Duelliste";
        deHeroMaj = "DE LA DUELLISTE";
    }
    else if (m_heroAffiche == TypeHeros::LeafRanger) {
        nomHeroMaj = "LE LEAF RANGER";
        nomHeroTitre = "Leaf Ranger";
        deHeroMaj = "DU LEAF RANGER";
    }
    else if (m_heroAffiche == TypeHeros::WaterPriestess) {
        nomHeroMaj = "LA WATER PRIESTESS";
        nomHeroTitre = "Water Priestess";
        deHeroMaj = "DE LA WATER PRIESTESS";
    }

    std::string nomEnnemi = "LE FIRE WORM";
    if (m_adversaireAffiche == TypeAdversaire::EvilWizard) {
        nomEnnemi = "L'EVIL WIZARD";
    }
    else if (m_adversaireAffiche == TypeAdversaire::Sorciere) {
        nomEnnemi = "LA SORCIÈRE";
    }
    else if (m_adversaireAffiche == TypeAdversaire::EvilWizard2) {
        nomEnnemi = "LE SORCIER D'OMBRE";
    }
    else if (m_adversaireAffiche == TypeAdversaire::Necromancien) {
        nomEnnemi = "LE NÉCROMANCIEN";
    }
    else if (m_adversaireAffiche == TypeAdversaire::Golem) {
        nomEnnemi = "LE GOLEM ARCANIQUE";
    }

    std::string titreStr;
    std::string sousStr;
    sf::Color couleurTitre(255, 232, 135);
    std::vector<std::string> libellesBoutons;

    if (m_typeActif == TypeModal::QuitterMatch) {
        titreStr = "MATCH EN COURS";
        sousStr = "Souhaitez-vous vraiment quitter la partie en cours ?";
        libellesBoutons = { "OUI, QUITTER", "NON, REPRENDRE" };
    }
    else if (m_typeActif == TypeModal::InterManche) {
        std::string vainqueur = m_heroGagneManche ? nomHeroMaj : nomEnnemi;
        std::string score = std::to_string(m_victoiresHero) + " - " + std::to_string(m_victoiresWorm);
        titreStr = "MANCHE " + std::to_string(m_mancheTerminee) + " REMPORTÉE PAR " + vainqueur;
        sousStr = "Score actuel du Best of 3 :  " + nomHeroTitre + "  " + score + "  Arène";
        libellesBoutons = { "LANCER LA MANCHE " + std::to_string(m_mancheTerminee + 1) };
    }
    else if (m_typeActif == TypeModal::FinMatch) {
        std::string score = std::to_string(m_victoiresHero) + " - " + std::to_string(m_victoiresWorm);
        if (m_heroVainqueurMatch) {
            titreStr = "VICTOIRE " + deHeroMaj + " ! (" + score + ")";
            sousStr = "L'arène s'incline devant son champion !";
        }
        else {
            couleurTitre = sf::Color(245, 115, 115);
            titreStr = "DEFAITE " + deHeroMaj + "... (" + score + ")";
            sousStr = "Les forces de l'arène l'emportent...";
        }
        libellesBoutons = { "REJOUER IMMÉDIATEMENT", "RETOUR À L'ACCUEIL" };
    }

    std::string aideStr = manette.estConnectee()
        ? "Gauche/Droite : Choisir   |   Croix / Entrée : Valider"
        : "Gauche/Droite : Choisir   |   Entrée / Espace : Valider";

    if (uiPixelActive) {
        const sf::FloatRect zonePanneau(gauche, top, larg, haut);
        m_kitUi->dessinerPanneauPierre(fenetre, zonePanneau, 3.0f, true);
        m_kitUi->dessinerOrnementsCoins(fenetre, zonePanneau, 3.0f, 8.0f);

        const sf::FloatRect zoneAreneSprites(centreX - 280.0f, top + 114.0f, 560.0f, 166.0f);
        m_kitUi->dessinerPanneauEncastre(fenetre, zoneAreneSprites, 2.0f, sf::Color(165, 175, 200, 210));

        if (m_typeActif == TypeModal::QuitterMatch || m_typeActif == TypeModal::InterManche) {
            fenetre.draw(m_spriteHero);
            fenetre.draw(m_spriteAdversaire);
        }
        else if (m_typeActif == TypeModal::FinMatch) {
            fenetre.draw(m_spriteHero);

            for (const auto& p : m_particulesFinales) {
                if (p.estPluie) {
                    sf::RectangleShape goutte(sf::Vector2f(2.0f, p.taille));
                    goutte.setRotation(8.0f);
                    goutte.setPosition(p.position);
                    goutte.setFillColor(sf::Color(145, 190, 245, static_cast<sf::Uint8>(p.alpha)));
                    fenetre.draw(goutte);
                }
                else {
                    sf::CircleShape etincelle(p.taille * 0.5f);
                    etincelle.setOrigin(p.taille * 0.5f, p.taille * 0.5f);
                    etincelle.setPosition(p.position);
                    etincelle.setFillColor(sf::Color(255, 225, 115, static_cast<sf::Uint8>(p.alpha)));
                    fenetre.draw(etincelle);
                }
            }
        }

        if (m_typeActif == TypeModal::InterManche) {
            m_kitUi->dessinerBanniereHud(fenetre, TypeBanniereHud::LevelComplete, centreX, top - 44.0f, 2.2f);
        }
        else if (m_typeActif == TypeModal::FinMatch) {
            TypeBanniereHud banniereFin = m_heroVainqueurMatch
                ? TypeBanniereHud::Victory
                : TypeBanniereHud::GameOver;
            m_kitUi->dessinerBanniereHud(fenetre, banniereFin, centreX, top - 46.0f, 2.4f);
        }

        m_kitUi->dessinerRubanEntete(fenetre, centreX, top - 18.0f, 760.0f, 3.0f);
        m_kitUi->getPoliceTitre().dessinerTexteCentre(
            fenetre,
            titreStr,
            centreX,
            top - 5.0f,
            1.72f,
            couleurTitre
        );

        m_kitUi->getPoliceReguliere().dessinerTexteCentre(
            fenetre,
            sousStr,
            centreX,
            top + 68.0f,
            1.9f,
            sf::Color(215, 224, 240)
        );

        m_kitUi->dessinerSeparateur(fenetre, centreX, top + 98.0f, 680.0f, 2.4f);

        m_zonesClicBoutons.clear();
        if (libellesBoutons.size() == 1) {
            sf::FloatRect zoneBtn(centreX - 210.0f, top + 294.0f, 420.0f, 48.0f);
            bool survol = (m_indexSurvol == 0);
            EtatBoutonPierre etatBtn = (m_clicMaintenu && survol)
                ? EtatBoutonPierre::Pressed
                : EtatBoutonPierre::Focused;

            m_kitUi->dessinerBoutonLarge(
                fenetre,
                zoneBtn,
                "> " + libellesBoutons[0] + " <",
                etatBtn,
                3.0f,
                1.32f,
                sf::Color(185, 255, 205)
            );
            m_zonesClicBoutons.push_back(zoneBtn);
        }
        else if (libellesBoutons.size() == 2) {
            const float largBtn = 330.0f;
            const float espacement = 32.0f;
            const float departX = centreX - (largBtn * 2.0f + espacement) * 0.5f;

            for (std::size_t i = 0; i < 2; ++i) {
                bool sel = (i == m_indexSelection);
                bool survol = (static_cast<int>(i) == m_indexSurvol);
                sf::FloatRect zoneBtn(departX + static_cast<float>(i) * (largBtn + espacement), top + 294.0f, largBtn, 48.0f);

                EtatBoutonPierre etatBtn = EtatBoutonPierre::Normal;
                if (sel && m_clicMaintenu && survol) etatBtn = EtatBoutonPierre::Pressed;
                else if (survol && !sel) etatBtn = EtatBoutonPierre::Hover;
                else if (sel) etatBtn = EtatBoutonPierre::Focused;

                sf::Color teinteBtn = sf::Color::White;
                if (m_typeActif == TypeModal::QuitterMatch) {
                    teinteBtn = (i == 0) ? sf::Color(255, 195, 195) : sf::Color(195, 255, 215);
                }
                else if (m_typeActif == TypeModal::FinMatch && i == 0) {
                    teinteBtn = sf::Color(185, 255, 205);
                }

                std::string texteBtn = sel ? ("> " + libellesBoutons[i] + " <") : libellesBoutons[i];
                m_kitUi->dessinerBoutonLarge(fenetre, zoneBtn, texteBtn, etatBtn, 3.0f, 1.25f, teinteBtn);
                m_zonesClicBoutons.push_back(zoneBtn);
            }
        }

        const sf::FloatRect zonePied(centreX - 310.0f, top + haut - 54.0f, 620.0f, 34.0f);
        m_kitUi->dessinerPanneauEncastre(fenetre, zonePied, 2.0f);
        m_kitUi->getPolicePetite().dessinerTexteCentre(
            fenetre,
            aideStr,
            centreX,
            top + haut - 43.0f,
            1.85f,
            sf::Color(180, 195, 220)
        );
        return;
    }

    // Secours si InterfacePixel non initialisée
    sf::RectangleShape panneau = m_panneau;
    panneau.setSize(sf::Vector2f(larg, haut));
    panneau.setPosition(gauche, top);
    fenetre.draw(panneau);

    if (m_typeActif == TypeModal::QuitterMatch || m_typeActif == TypeModal::InterManche) {
        fenetre.draw(m_spriteHero);
        fenetre.draw(m_spriteAdversaire);
    }
    else if (m_typeActif == TypeModal::FinMatch) {
        fenetre.draw(m_spriteHero);

        for (const auto& p : m_particulesFinales) {
            if (p.estPluie) {
                sf::RectangleShape goutte(sf::Vector2f(2.0f, p.taille));
                goutte.setRotation(8.0f);
                goutte.setPosition(p.position);
                goutte.setFillColor(sf::Color(145, 190, 245, static_cast<sf::Uint8>(p.alpha)));
                fenetre.draw(goutte);
            }
            else {
                sf::CircleShape etincelle(p.taille * 0.5f);
                etincelle.setOrigin(p.taille * 0.5f, p.taille * 0.5f);
                etincelle.setPosition(p.position);
                etincelle.setFillColor(sf::Color(255, 225, 115, static_cast<sf::Uint8>(p.alpha)));
                fenetre.draw(etincelle);
            }
        }
    }

    sf::Text titre = m_titre;
    sf::Text sous = m_sousTitre;
    titre.setCharacterSize(28);
    sous.setCharacterSize(17);
    titre.setFillColor(couleurTitre);
    titre.setString(titreStr);
    sous.setString(sousStr);

    sf::FloatRect bTitre = titre.getLocalBounds();
    titre.setPosition((largeurFenetre - bTitre.width) / 2.0f, top + 24.0f);
    fenetre.draw(titre);

    sf::FloatRect bSous = sous.getLocalBounds();
    sous.setPosition((largeurFenetre - bSous.width) / 2.0f, top + 66.0f);
    fenetre.draw(sous);

    m_zonesClicBoutons.clear();
    if (libellesBoutons.size() == 1) {
        float largBtn = 340.0f;
        sf::RectangleShape btn(sf::Vector2f(largBtn, 46.0f));
        btn.setPosition((largeurFenetre - largBtn) / 2.0f, top + 286.0f);
        btn.setFillColor(sf::Color(65, 85, 130, 235));
        btn.setOutlineThickness(2.0f);
        btn.setOutlineColor(sf::Color(245, 210, 105));
        fenetre.draw(btn);

        sf::Text txt;
        txt.setFont(m_police);
        txt.setCharacterSize(17);
        txt.setStyle(sf::Text::Bold);
        txt.setFillColor(sf::Color(255, 240, 165));
        txt.setString(libellesBoutons[0]);
        sf::FloatRect bTxt = txt.getLocalBounds();
        txt.setPosition(
            btn.getPosition().x + (largBtn - bTxt.width) / 2.0f - bTxt.left,
            btn.getPosition().y + 12.0f
        );
        fenetre.draw(txt);
        m_zonesClicBoutons.push_back(btn.getGlobalBounds());
    }
    else if (libellesBoutons.size() == 2) {
        float largBtn = 295.0f;
        float espacement = 36.0f;
        float departX = (largeurFenetre - (largBtn * 2.0f + espacement)) / 2.0f;

        for (std::size_t i = 0; i < 2; ++i) {
            bool sel = (i == m_indexSelection);
            sf::RectangleShape btn(sf::Vector2f(largBtn, 46.0f));
            btn.setPosition(departX + static_cast<float>(i) * (largBtn + espacement), top + 286.0f);
            btn.setFillColor(sel ? sf::Color(65, 85, 130, 235) : sf::Color(26, 30, 44, 210));
            btn.setOutlineThickness(sel ? 2.0f : 1.0f);
            btn.setOutlineColor(sel ? sf::Color(245, 210, 105) : sf::Color(90, 95, 115));
            fenetre.draw(btn);

            sf::Text txt;
            txt.setFont(m_police);
            txt.setCharacterSize(16);
            txt.setStyle(sf::Text::Bold);
            txt.setFillColor(sel ? sf::Color(255, 240, 165) : sf::Color(205, 210, 225));
            txt.setString(libellesBoutons[i]);
            sf::FloatRect bTxt = txt.getLocalBounds();
            txt.setPosition(
                btn.getPosition().x + (largBtn - bTxt.width) / 2.0f - bTxt.left,
                btn.getPosition().y + 12.0f
            );
            fenetre.draw(txt);
            m_zonesClicBoutons.push_back(btn.getGlobalBounds());
        }
    }

    sf::Text aide = m_aide;
    aide.setString(aideStr);
    sf::FloatRect bAide = aide.getLocalBounds();
    aide.setPosition((largeurFenetre - bAide.width) / 2.0f, top + haut - 32.0f);
    fenetre.draw(aide);
}