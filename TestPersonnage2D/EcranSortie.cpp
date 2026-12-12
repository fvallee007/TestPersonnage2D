#include "EcranSortie.h"
#include "AppConstants.h"
#include <algorithm>
#include <string>

EcranSortie::EcranSortie()
    : m_actif(false)
    , m_issue(IssueSortieMatch::AucunResultat)
    , m_hero(TypeHeros::HeroKnight)
    , m_adversaire(TypeAdversaire::FireWorm)
    , m_tempsEcoule(0.0f)
    , m_dureeTotale(AppConstants::DUREE_ECRAN_SORTIE)
    , m_volumeMusiqueInitial(AppConstants::VOLUME_MUSIQUE_DEFAUT)
    , m_kitUi(nullptr)
{
}



void EcranSortie::calculerPivotsPieds(const std::string& cheminFichier, int nbPlans, std::vector<float>& outPivotsX, std::vector<float>& outBasPiedsY) {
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

void EcranSortie::calculerPivotsGrille(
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

bool EcranSortie::initialiser(const sf::Font& police, const InterfacePixel* kitUi) {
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

    m_voileFond.setSize(sf::Vector2f(
        static_cast<float>(AppConstants::LARGEUR_FENETRE),
        static_cast<float>(AppConstants::HAUTEUR_FENETRE)
    ));
    m_voileFond.setFillColor(sf::Color(8, 10, 18, 190));

    float largeurPanneau = 760.0f;
    float hauteurPanneau = 360.0f;
    float gauchePanneau = (static_cast<float>(AppConstants::LARGEUR_FENETRE) - largeurPanneau) / 2.0f;
    float hautPanneau = (static_cast<float>(AppConstants::HAUTEUR_FENETRE) - hauteurPanneau) / 2.0f;

    m_panneauCentral.setSize(sf::Vector2f(largeurPanneau, hauteurPanneau));
    m_panneauCentral.setPosition(gauchePanneau, hautPanneau);
    m_panneauCentral.setFillColor(sf::Color(15, 17, 27, 245));
    m_panneauCentral.setOutlineThickness(2.0f);
    m_panneauCentral.setOutlineColor(sf::Color(220, 185, 85));

    m_titreSortie.setFont(police);
    m_titreSortie.setCharacterSize(32);
    m_titreSortie.setStyle(sf::Text::Bold);
    m_titreSortie.setFillColor(sf::Color(255, 232, 135));
    m_titreSortie.setString("MERCI D'AVOIR JOUE !");

    sf::FloatRect bTitre = m_titreSortie.getLocalBounds();
    m_titreSortie.setPosition(
        (static_cast<float>(AppConstants::LARGEUR_FENETRE) - bTitre.width) / 2.0f,
        hautPanneau + 24.0f
    );

    m_sousTitreBilan.setFont(police);
    m_sousTitreBilan.setCharacterSize(17);
    m_sousTitreBilan.setFillColor(sf::Color(210, 220, 235));

    m_texteSauvegarde.setFont(police);
    m_texteSauvegarde.setCharacterSize(15);
    m_texteSauvegarde.setFillColor(sf::Color(135, 225, 165));
    m_texteSauvegarde.setString("Reglages audio et manette sauvegardes dans config.cfg");

    sf::FloatRect bSauv = m_texteSauvegarde.getLocalBounds();
    m_texteSauvegarde.setPosition(
        (static_cast<float>(AppConstants::LARGEUR_FENETRE) - bSauv.width) / 2.0f,
        hautPanneau + hauteurPanneau - 82.0f
    );

    float largeurBarre = 460.0f;
    float gaucheBarre = (static_cast<float>(AppConstants::LARGEUR_FENETRE) - largeurBarre) / 2.0f;
    float hautBarre = hautPanneau + hauteurPanneau - 50.0f;

    m_fondBarreProgression.setSize(sf::Vector2f(largeurBarre, 8.0f));
    m_fondBarreProgression.setPosition(gaucheBarre, hautBarre);
    m_fondBarreProgression.setFillColor(sf::Color(28, 32, 46));
    m_fondBarreProgression.setOutlineThickness(1.0f);
    m_fondBarreProgression.setOutlineColor(sf::Color(110, 100, 75));

    m_barreProgression.setSize(sf::Vector2f(largeurBarre, 8.0f));
    m_barreProgression.setPosition(gaucheBarre, hautBarre);
    m_barreProgression.setFillColor(sf::Color(235, 195, 85));

    m_textePasser.setFont(police);
    m_textePasser.setCharacterSize(13);
    m_textePasser.setFillColor(sf::Color(160, 170, 190));
    m_textePasser.setString("Entree / Croix : Fermer immediatement");

    sf::FloatRect bPasser = m_textePasser.getLocalBounds();
    m_textePasser.setPosition(
        (static_cast<float>(AppConstants::LARGEUR_FENETRE) - bPasser.width) / 2.0f,
        hautPanneau + hauteurPanneau - 28.0f
    );

    return true;
}



void EcranSortie::demarrer(IssueSortieMatch issue, TypeHeros heroActif, TypeAdversaire adversaireActif, float volumeMusiqueInitial) {
    m_actif = true;
    m_issue = issue;
    m_hero = heroActif;
    m_adversaire = adversaireActif;
    m_tempsEcoule = 0.0f;
    m_dureeTotale = AppConstants::DUREE_ECRAN_SORTIE;
    m_volumeMusiqueInitial = volumeMusiqueInitial;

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

    sf::FloatRect boundsPanneau = m_panneauCentral.getGlobalBounds();
    std::string nomHero = "Le Chevalier";
    std::string suffixeVictoire = "victorieux";
    if (m_hero == TypeHeros::Guerrier) {
        nomHero = "Le Guerrier";
    }
    else if (m_hero == TypeHeros::Duelliste) {
        nomHero = "La Duelliste";
        suffixeVictoire = "victorieuse";
    }
    else if (m_hero == TypeHeros::LeafRanger) {
        nomHero = "Le Leaf Ranger";
    }
    else if (m_hero == TypeHeros::WaterPriestess) {
        nomHero = "La Water Priestess";
        suffixeVictoire = "victorieuse";
    }

    std::string nomAdversaire = "Le Fire Worm";
    std::string nomAdversaireAccent = "Le Fire Worm";
    if (m_adversaire == TypeAdversaire::EvilWizard) {
        nomAdversaire = "Le Evil Wizard";
        nomAdversaireAccent = "Le Evil Wizard";
    }
    else if (m_adversaire == TypeAdversaire::Sorciere) {
        nomAdversaire = "La Sorciere";
        nomAdversaireAccent = "La Sorcière";
    }
    else if (m_adversaire == TypeAdversaire::EvilWizard2) {
        nomAdversaire = "Le Sorcier d'Ombre";
        nomAdversaireAccent = "Le Sorcier d'Ombre";
    }
    else if (m_adversaire == TypeAdversaire::Necromancien) {
        nomAdversaire = "Le Necromancien";
        nomAdversaireAccent = "Le Nécromancien";
    }
    else if (m_adversaire == TypeAdversaire::Golem) {
        nomAdversaire = "Le Golem de Pierre";
        nomAdversaireAccent = "Le Golem de Pierre";
    }

    if (m_issue == IssueSortieMatch::VictoireHero) {
        m_sousTitreBilan.setString(nomHero + " quitte l'arene " + suffixeVictoire + " !");
        m_texteBilanPixel = nomHero + " quitte l'arène " + suffixeVictoire + " !";
    }
    else if (m_issue == IssueSortieMatch::VictoireAdversaire) {
        m_sousTitreBilan.setString(nomAdversaire + " regne sur l'arene !");
        m_texteBilanPixel = nomAdversaireAccent + " règne sur l'arène !";
    }
    else {
        m_sousTitreBilan.setString("Treve dans l'arene - A bientot pour un prochain duel !");
        m_texteBilanPixel = "Trêve dans l'arène - À bientôt pour un prochain duel !";
    }

    sf::FloatRect bSousTitre = m_sousTitreBilan.getLocalBounds();
    m_sousTitreBilan.setPosition(
        (static_cast<float>(AppConstants::LARGEUR_FENETRE) - bSousTitre.width) / 2.0f,
        boundsPanneau.top + 68.0f
    );

    mettreAJourSprites();
}

bool EcranSortie::traiterEvenement(const sf::Event& evenement, const GestionnaireManette& manette) {
    if (!m_actif) {
        return false;
    }

    if (evenement.type == sf::Event::KeyPressed) {
        if (evenement.key.code == sf::Keyboard::Enter ||
            evenement.key.code == sf::Keyboard::Space ||
            evenement.key.code == sf::Keyboard::Escape) {
            return true;
        }
    }
    else if (evenement.type == sf::Event::JoystickButtonPressed) {
        unsigned int bouton = evenement.joystickButton.button;
        if (bouton == AppConstants::PS4_BOUTON_CROIX ||
            bouton == manette.getBoutonPourAction(ActionManette::Pause)) {
            return true;
        }
    }

    return false;
}

bool EcranSortie::mettreAJour(float dt, GestionnaireAudio& audio) {
    if (!m_actif) {
        return false;
    }

    m_tempsEcoule += dt;
    float progression = std::clamp(m_tempsEcoule / m_dureeTotale, 0.0f, 1.0f);

    bool heroEnVie = (m_issue != IssueSortieMatch::VictoireAdversaire);
    if (m_hero == TypeHeros::WaterPriestess) {
        if (heroEnVie) m_animWaterPriestessIdle.mettreAJour(dt);
        else m_animWaterPriestessDeath.mettreAJour(dt);
    }
    else if (m_hero == TypeHeros::LeafRanger) {
        if (heroEnVie) m_animLeafRangerIdle.mettreAJour(dt);
        else m_animLeafRangerDeath.mettreAJour(dt);
    }
    else if (m_hero == TypeHeros::Duelliste) {
        if (heroEnVie) m_animDuellisteIdle.mettreAJour(dt);
        else m_animDuellisteDeath.mettreAJour(dt);
    }
    else if (m_hero == TypeHeros::Guerrier) {
        if (heroEnVie) m_animGuerrierIdle.mettreAJour(dt);
        else m_animGuerrierDeath.mettreAJour(dt);
    }
    else {
        if (heroEnVie) m_animHeroIdle.mettreAJour(dt);
        else m_animHeroDeath.mettreAJour(dt);
    }

    if (m_issue == IssueSortieMatch::VictoireHero) {

        if (m_adversaire == TypeAdversaire::Golem) {
            m_animGolemDeath.mettreAJour(dt);
        }

        if (m_adversaire == TypeAdversaire::Necromancien) {
            m_animNecromancienDeath.mettreAJour(dt);
        }
        else if (m_adversaire == TypeAdversaire::EvilWizard2) {
            m_animWizard2Death.mettreAJour(dt);
        }
        else if (m_adversaire == TypeAdversaire::Sorciere) {
            m_animSorciereDeath.mettreAJour(dt);
        }
        else if (m_adversaire == TypeAdversaire::EvilWizard) {
            m_animWizardDeath.mettreAJour(dt);
        }
        else {
            m_animWormDeath.mettreAJour(dt);
        }
    }
    else {
        if (m_adversaire == TypeAdversaire::Golem) {
            m_animGolemIdle.mettreAJour(dt);
        }
        if (m_adversaire == TypeAdversaire::Necromancien) {
            m_animNecromancienIdle.mettreAJour(dt);
        }
        else if (m_adversaire == TypeAdversaire::EvilWizard2) {
            m_animWizard2Idle.mettreAJour(dt);
        }
        else if (m_adversaire == TypeAdversaire::Sorciere) {
            m_animSorciereIdle.mettreAJour(dt);
        }
        else if (m_adversaire == TypeAdversaire::EvilWizard) {
            m_animWizardIdle.mettreAJour(dt);
        }
        else {
            m_animWormIdle.mettreAJour(dt);
        }
    }

    mettreAJourSprites();

    sf::Uint8 alphaVoile = static_cast<sf::Uint8>(180.0f + 75.0f * progression);
    m_voileFond.setFillColor(sf::Color(6, 8, 14, alphaVoile));

    float largeurMaxBarre = m_fondBarreProgression.getSize().x;
    m_barreProgression.setSize(sf::Vector2f(largeurMaxBarre * progression, m_fondBarreProgression.getSize().y));

    float volumeCourant = m_volumeMusiqueInitial * (1.0f - progression);
    audio.setVolumeMusique(volumeCourant);

    return m_tempsEcoule >= m_dureeTotale;
}


void EcranSortie::mettreAJourSprites() {
    sf::FloatRect boundsPanneau = m_panneauCentral.getGlobalBounds();
    float centreX = static_cast<float>(AppConstants::LARGEUR_FENETRE) / 2.0f;
    bool heroEnVie = (m_issue != IssueSortieMatch::VictoireAdversaire);

    if (m_hero == TypeHeros::WaterPriestess) {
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
        m_spriteHero.setScale(AppConstants::ECHELLE_WATER_PRIESTESS, AppConstants::ECHELLE_WATER_PRIESTESS);
        m_spriteHero.setPosition(centreX - 140.0f, boundsPanneau.top + 245.0f);
    }
    else if (m_hero == TypeHeros::LeafRanger) {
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
        m_spriteHero.setScale(AppConstants::ECHELLE_LEAF_RANGER, AppConstants::ECHELLE_LEAF_RANGER);
        m_spriteHero.setPosition(centreX - 140.0f, boundsPanneau.top + 245.0f);
    }
    else if (m_hero == TypeHeros::Duelliste) {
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
        m_spriteHero.setScale(AppConstants::ECHELLE_DUELLISTE, AppConstants::ECHELLE_DUELLISTE);
        m_spriteHero.setPosition(centreX - 140.0f, boundsPanneau.top + 245.0f);
    }
    else if (m_hero == TypeHeros::Guerrier) {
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
        m_spriteHero.setScale(AppConstants::ECHELLE_GUERRIER, AppConstants::ECHELLE_GUERRIER);
        m_spriteHero.setPosition(centreX - 140.0f, boundsPanneau.top + 245.0f);
    }
    else {
        const Animation& animHero = heroEnVie ? m_animHeroIdle : m_animHeroDeath;
        m_spriteHero.setTexture(animHero.getTextureActuelle(), true);
        m_spriteHero.setTextureRect(animHero.getRectActuel());
        sf::FloatRect bHero = m_spriteHero.getLocalBounds();
        m_spriteHero.setOrigin(bHero.width / 2.0f, bHero.height);
        m_spriteHero.setScale(AppConstants::ECHELLE_SPRITE, AppConstants::ECHELLE_SPRITE);
        m_spriteHero.setPosition(centreX - 140.0f, boundsPanneau.top + 245.0f);
    }

    if (m_adversaire == TypeAdversaire::Necromancien) {
        bool adversaireEnVie = (m_issue != IssueSortieMatch::VictoireHero);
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
        m_spriteAdversaire.setPosition(centreX + 140.0f, boundsPanneau.top + 245.0f);
    }
    else if (m_adversaire == TypeAdversaire::EvilWizard2) {
        bool adversaireEnVie = (m_issue != IssueSortieMatch::VictoireHero);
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
        m_spriteAdversaire.setPosition(centreX + 140.0f, boundsPanneau.top + 245.0f);
    }
    else if (m_adversaire == TypeAdversaire::Sorciere) {
        const Animation& animSorc = (m_issue == IssueSortieMatch::VictoireHero) ? m_animSorciereDeath : m_animSorciereIdle;
        m_spriteAdversaire.setTexture(animSorc.getTextureActuelle(), true);
        m_spriteAdversaire.setTextureRect(animSorc.getRectActuel());
        sf::FloatRect bSorc = m_spriteAdversaire.getLocalBounds();
        m_spriteAdversaire.setOrigin(bSorc.width / 2.0f, bSorc.height);
        m_spriteAdversaire.setScale(-AppConstants::ECHELLE_SORCIERE, AppConstants::ECHELLE_SORCIERE);
        m_spriteAdversaire.setPosition(centreX + 140.0f, boundsPanneau.top + 245.0f + 95.0f);
    }
    else if (m_adversaire == TypeAdversaire::EvilWizard) {
        const Animation& animWiz = (m_issue == IssueSortieMatch::VictoireHero) ? m_animWizardDeath : m_animWizardIdle;
        m_spriteAdversaire.setTexture(animWiz.getTextureActuelle(), true);
        m_spriteAdversaire.setTextureRect(animWiz.getRectActuel());
        sf::FloatRect bWiz = m_spriteAdversaire.getLocalBounds();
        m_spriteAdversaire.setOrigin(bWiz.width / 2.0f, bWiz.height);
        m_spriteAdversaire.setScale(-AppConstants::ECHELLE_WIZARD, AppConstants::ECHELLE_WIZARD);
        m_spriteAdversaire.setPosition(centreX + 140.0f, boundsPanneau.top + 245.0f + AppConstants::OFFSET_SOL_WIZARD_Y);
    }
    else {
        const Animation& animWorm = (m_issue == IssueSortieMatch::VictoireHero) ? m_animWormDeath : m_animWormIdle;
        m_spriteAdversaire.setTexture(animWorm.getTextureActuelle(), true);
        m_spriteAdversaire.setTextureRect(animWorm.getRectActuel());
        sf::FloatRect bWorm = m_spriteAdversaire.getLocalBounds();
        m_spriteAdversaire.setOrigin(bWorm.width / 2.0f, bWorm.height);
        m_spriteAdversaire.setScale(-AppConstants::ECHELLE_WORM, AppConstants::ECHELLE_WORM);
        m_spriteAdversaire.setPosition(centreX + 140.0f, boundsPanneau.top + 245.0f + AppConstants::OFFSET_SOL_WORM_Y);
    }
}



void EcranSortie::dessiner(sf::RenderWindow& fenetre) const {
    if (!m_actif) {
        return;
    }

    fenetre.draw(m_voileFond);

    if (m_kitUi != nullptr && m_kitUi->estInitialisee()) {
        const float centreX = static_cast<float>(AppConstants::LARGEUR_FENETRE) * 0.5f;
        sf::FloatRect boundsPanneau = m_panneauCentral.getGlobalBounds();
        const sf::FloatRect zonePanneau(centreX - 400.0f, boundsPanneau.top - 12.0f, 800.0f, 386.0f);

        m_kitUi->dessinerPanneauPierre(fenetre, zonePanneau, 3.0f, true);
        m_kitUi->dessinerOrnementsCoins(fenetre, zonePanneau, 3.0f, 8.0f);

        // Cartouche encastré pour la scène des deux combattants
        const sf::FloatRect zoneSprites(centreX - 270.0f, boundsPanneau.top + 106.0f, 540.0f, 154.0f);
        m_kitUi->dessinerPanneauEncastre(fenetre, zoneSprites, 2.0f, sf::Color(165, 175, 200, 210));

        fenetre.draw(m_spriteHero);
        fenetre.draw(m_spriteAdversaire);

        // Ruban d'en-tête + sous-titre + séparateur
        m_kitUi->dessinerRubanEntete(fenetre, centreX, zonePanneau.top - 18.0f, 680.0f, 3.0f);
        m_kitUi->getPoliceTitre().dessinerTexteCentre(
            fenetre,
            "MERCI D'AVOIR JOUÉ !",
            centreX,
            zonePanneau.top - 5.0f,
            1.82f,
            sf::Color(255, 232, 135)
        );

        m_kitUi->getPoliceReguliere().dessinerTexteCentre(
            fenetre,
            m_texteBilanPixel,
            centreX,
            boundsPanneau.top + 64.0f,
            1.88f,
            sf::Color(215, 224, 240)
        );

        m_kitUi->dessinerSeparateur(fenetre, centreX, boundsPanneau.top + 92.0f, 640.0f, 2.4f);

        // Message de sauvegarde + jauge Stone de progression
        m_kitUi->getPoliceReguliere().dessinerTexteCentre(
            fenetre,
            "Réglages audio et manette sauvegardés dans config.cfg",
            centreX,
            boundsPanneau.top + 270.0f,
            1.75f,
            sf::Color(145, 235, 175)
        );

        float progression = std::clamp(m_tempsEcoule / m_dureeTotale, 0.0f, 1.0f);
        m_kitUi->dessinerSlider(
            fenetre,
            centreX + 240.0f,
            boundsPanneau.top + 312.0f,
            480.0f,
            progression,
            false,
            false,
            false,
            2.2f
        );

        m_kitUi->getPolicePetite().dessinerTexteCentre(
            fenetre,
            "Entrée / Croix : Fermer immédiatement",
            centreX,
            boundsPanneau.top + 338.0f,
            1.85f,
            sf::Color(175, 185, 210)
        );
        return;
    }

    // Secours si InterfacePixel non initialisée
    fenetre.draw(m_panneauCentral);

    fenetre.draw(m_spriteHero);
    fenetre.draw(m_spriteAdversaire);

    fenetre.draw(m_titreSortie);
    fenetre.draw(m_sousTitreBilan);
    fenetre.draw(m_texteSauvegarde);
    fenetre.draw(m_fondBarreProgression);
    fenetre.draw(m_barreProgression);
    fenetre.draw(m_textePasser);
}