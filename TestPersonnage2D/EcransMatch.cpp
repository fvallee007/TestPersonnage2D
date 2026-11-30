#include "EcransMatch.h"
#include "AppConstants.h"
#include <algorithm>
#include <cmath>

EcransMatch::EcransMatch()
    : m_typeActif(TypeModal::Aucun)
    , m_adversaireAffiche(TypeAdversaire::FireWorm)
    , m_indexSelection(0)
    , m_cooldownNavManette(0.0f)
    , m_heroGagneManche(true)
    , m_heroVainqueurMatch(true)
    , m_mancheTerminee(1)
    , m_victoiresHero(0)
    , m_victoiresWorm(0)
    , m_generateur(std::random_device{}())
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

bool EcransMatch::initialiser(const sf::Font& police) {
    m_police = police;

    if (!m_animHeroIdle.charger(
        AppConstants::CHEMIN_IDLE, AppConstants::NB_PLANS_IDLE, AppConstants::DUREE_PLAN_IDLE, true)) {
        return false;
    }

    if (!m_animHeroDeath.charger(
        AppConstants::CHEMIN_DEATH, AppConstants::NB_PLANS_DEATH, AppConstants::DUREE_PLAN_DEATH, false)) {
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

    calculerPivotsPieds(AppConstants::CHEMIN_WIZARD2_IDLE, AppConstants::NB_PLANS_WIZARD2_IDLE, m_pivotsWizard2IdleX, m_basWizard2IdleY);
    calculerPivotsPieds(AppConstants::CHEMIN_WIZARD2_DEATH, AppConstants::NB_PLANS_WIZARD2_DEATH, m_pivotsWizard2DeathX, m_basWizard2DeathY);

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
    m_particulesFinales.clear();
}

void EcransMatch::ouvrirConfirmationQuitterAccueil() {
    m_typeActif = TypeModal::QuitterAccueil;
    m_indexSelection = 1;
    m_cooldownNavManette = 0.18f;
}

bool EcransMatch::estConfirmationQuitterAccueilOuverte() const {
    return m_typeActif == TypeModal::QuitterAccueil;
}

void EcransMatch::ouvrirConfirmationQuitterMatch(TypeAdversaire adversaireActif) {
    m_typeActif = TypeModal::QuitterMatch;
    m_adversaireAffiche = adversaireActif;
    m_indexSelection = 1;
    m_cooldownNavManette = 0.18f;
    m_animHeroIdle.reinitialiser();
    m_animWormIdle.reinitialiser();
    m_animWizardIdle.reinitialiser();
    m_animSorciereIdle.reinitialiser();
    m_animWizard2Idle.reinitialiser();
    mettreAJourSprites();
}

bool EcransMatch::estConfirmationQuitterMatchOuverte() const {
    return m_typeActif == TypeModal::QuitterMatch;
}

void EcransMatch::ouvrirPanneauInterManche(TypeAdversaire adversaireManche, bool heroGagneManche, int mancheTerminee, int victoiresHero, int victoiresWorm) {
    m_typeActif = TypeModal::InterManche;
    m_adversaireAffiche = adversaireManche;
    m_indexSelection = 0;
    m_cooldownNavManette = 0.25f;
    m_heroGagneManche = heroGagneManche;
    m_mancheTerminee = mancheTerminee;
    m_victoiresHero = victoiresHero;
    m_victoiresWorm = victoiresWorm;

    m_animHeroIdle.reinitialiser();
    m_animHeroDeath.reinitialiser();
    m_animWormIdle.reinitialiser();
    m_animWormDeath.reinitialiser();
    m_animWizardIdle.reinitialiser();
    m_animWizardDeath.reinitialiser();
    m_animSorciereIdle.reinitialiser();
    m_animSorciereDeath.reinitialiser();
    m_animWizard2Idle.reinitialiser();
    m_animWizard2Death.reinitialiser();
    mettreAJourSprites();
}

bool EcransMatch::estPanneauInterMancheOuvert() const {
    return m_typeActif == TypeModal::InterManche;
}

void EcransMatch::ouvrirPanneauFinMatch(TypeAdversaire dernierAdversaire, bool heroVainqueurMatch, int victoiresHero, int victoiresWorm) {
    m_typeActif = TypeModal::FinMatch;
    m_adversaireAffiche = dernierAdversaire;
    m_indexSelection = 0;
    m_cooldownNavManette = 0.25f;
    m_heroVainqueurMatch = heroVainqueurMatch;
    m_victoiresHero = victoiresHero;
    m_victoiresWorm = victoiresWorm;

    m_animHeroIdle.reinitialiser();
    m_animHeroDeath.reinitialiser();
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

ActionModal EcransMatch::traiterEvenement(const sf::Event& evenement, const GestionnaireManette& manette) {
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
    else if (evenement.type == sf::Event::MouseButtonPressed && evenement.mouseButton.button == sf::Mouse::Left) {
        sf::Vector2f posSouris(static_cast<float>(evenement.mouseButton.x), static_cast<float>(evenement.mouseButton.y));
        for (std::size_t i = 0; i < m_zonesClicBoutons.size(); ++i) {
            if (m_zonesClicBoutons[i].contains(posSouris)) {
                m_indexSelection = i;
                return validerChoixActuel();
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
            m_cooldownNavManette = 0.20f;
        }
    }

    if (m_typeActif == TypeModal::QuitterMatch) {
        m_animHeroIdle.mettreAJour(dt);
        if (m_adversaireAffiche == TypeAdversaire::EvilWizard2) {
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
        if (m_heroGagneManche) {
            m_animHeroIdle.mettreAJour(dt);
            if (m_adversaireAffiche == TypeAdversaire::EvilWizard2) {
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
            m_animHeroDeath.mettreAJour(dt);
            if (m_adversaireAffiche == TypeAdversaire::EvilWizard2) {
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
        if (m_heroVainqueurMatch) {
            m_animHeroIdle.mettreAJour(dt);
        }
        else {
            m_animHeroDeath.mettreAJour(dt);
        }
        mettreAJourSprites();
        mettreAJourParticulesFinMatch(dt);
    }
}

void EcransMatch::mettreAJourSprites() {
    float centreX = static_cast<float>(AppConstants::LARGEUR_FENETRE) / 2.0f;

    if (m_typeActif == TypeModal::QuitterMatch || m_typeActif == TypeModal::InterManche) {
        bool heroEnVie = (m_typeActif == TypeModal::QuitterMatch) || m_heroGagneManche;
        const Animation& animHero = heroEnVie ? m_animHeroIdle : m_animHeroDeath;
        m_spriteHero.setTexture(animHero.getTextureActuelle());
        m_spriteHero.setTextureRect(animHero.getRectActuel());
        sf::FloatRect bHero = m_spriteHero.getLocalBounds();
        m_spriteHero.setOrigin(bHero.width / 2.0f, bHero.height);
        m_spriteHero.setScale(AppConstants::ECHELLE_SPRITE, AppConstants::ECHELLE_SPRITE);
        m_spriteHero.setPosition(centreX - 145.0f, 415.0f);

        bool adversaireEnVie = (m_typeActif == TypeModal::QuitterMatch) || !m_heroGagneManche;
        if (m_adversaireAffiche == TypeAdversaire::EvilWizard2) {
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
        const Animation& animHero = m_heroVainqueurMatch ? m_animHeroIdle : m_animHeroDeath;
        m_spriteHero.setTexture(animHero.getTextureActuelle());
        m_spriteHero.setTextureRect(animHero.getRectActuel());
        sf::FloatRect bHero = m_spriteHero.getLocalBounds();
        m_spriteHero.setOrigin(bHero.width / 2.0f, bHero.height);
        m_spriteHero.setScale(AppConstants::ECHELLE_SPRITE * 1.15f, AppConstants::ECHELLE_SPRITE * 1.15f);
        m_spriteHero.setPosition(centreX, 418.0f);
    }
}

void EcransMatch::dessiner(sf::RenderWindow& fenetre, const GestionnaireManette& manette) const {
    if (m_typeActif == TypeModal::Aucun) {
        return;
    }

    float largeurFenetre = static_cast<float>(AppConstants::LARGEUR_FENETRE);
    float hauteurFenetre = static_cast<float>(AppConstants::HAUTEUR_FENETRE);

    sf::RectangleShape voile = m_voileFond;
    sf::RectangleShape panneau = m_panneau;

    if (m_typeActif == TypeModal::QuitterAccueil) {
        voile.setFillColor(sf::Color(6, 8, 14, 185));
        fenetre.draw(voile);

        float larg = 520.0f;
        float haut = 220.0f;
        float gauche = (largeurFenetre - larg) / 2.0f;
        float top = (hauteurFenetre - haut) / 2.0f;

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

    if (m_typeActif != TypeModal::FinMatch) {
        voile.setFillColor(sf::Color(8, 10, 18, 195));
        fenetre.draw(voile);
    }

    float larg = 780.0f;
    float haut = 390.0f;
    float gauche = (largeurFenetre - larg) / 2.0f;
    float top = 165.0f;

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

    std::string nomEnnemi = "LE FIRE WORM";
    if (m_adversaireAffiche == TypeAdversaire::EvilWizard) {
        nomEnnemi = "L'EVIL WIZARD";
    }
    else if (m_adversaireAffiche == TypeAdversaire::Sorciere) {
        nomEnnemi = "LA SORCIERE";
    }
    else if (m_adversaireAffiche == TypeAdversaire::EvilWizard2) {
        nomEnnemi = "LE SORCIER D'OMBRE";
    }
    std::vector<std::string> libellesBoutons;

    if (m_typeActif == TypeModal::QuitterMatch) {
        titre.setString("MATCH EN COURS");
        sous.setString("Souhaitez-vous vraiment quitter la partie en cours ?");
        libellesBoutons = { "OUI, QUITTER", "NON, REPRENDRE" };
    }
    else if (m_typeActif == TypeModal::InterManche) {
        std::string vainqueur = m_heroGagneManche ? "LE CHEVALIER" : nomEnnemi;
        std::string score = std::to_string(m_victoiresHero) + " - " + std::to_string(m_victoiresWorm);
        titre.setString("MANCHE " + std::to_string(m_mancheTerminee) + " REMPORTEE PAR " + vainqueur);
        sous.setString("Score actuel du Best of 3 :  Chevalier  " + score + "  Arene");
        libellesBoutons = { "LANCER LA MANCHE " + std::to_string(m_mancheTerminee + 1) };
    }
    else if (m_typeActif == TypeModal::FinMatch) {
        std::string score = std::to_string(m_victoiresHero) + " - " + std::to_string(m_victoiresWorm);
        if (m_heroVainqueurMatch) {
            titre.setString("VICTOIRE DU CHEVALIER ! (" + score + ")");
            sous.setString("L'arene s'incline devant son champion !");
        }
        else {
            titre.setFillColor(sf::Color(235, 115, 115));
            titre.setString("DEFAITE DU CHEVALIER... (" + score + ")");
            sous.setString("Les forces de l'arene l'emportent...");
        }
        libellesBoutons = { "REJOUER IMMEDIATEMENT", "RETOUR A L'ACCUEIL" };
    }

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
    aide.setString(manette.estConnectee()
        ? "Gauche/Droite : Choisir   |   Croix / Entree : Valider"
        : "Gauche/Droite : Choisir   |   Entree / Espace : Valider");
    sf::FloatRect bAide = aide.getLocalBounds();
    aide.setPosition((largeurFenetre - bAide.width) / 2.0f, top + haut - 32.0f);
    fenetre.draw(aide);
}