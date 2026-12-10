#include "Jeu.h"
#include "AppConstants.h"
#include <iostream>
#include <algorithm>
#include <cmath>
#include <cctype>

namespace {
    constexpr float INTERVALLE_INVOCATION_MINION_BOSS = 6.50f;
    constexpr float DELAI_INITIAL_INVOCATION_BOSS = 2.60f;
    constexpr std::size_t NOMBRE_OPTIONS_ECRAN_TITRE = 6;
    constexpr std::size_t NOMBRE_OPTIONS_PREP_SOLO = 8;
    constexpr std::size_t NOMBRE_OPTIONS_PREP_1V1 = 9;

    const std::array<ProtocoleReseau::TypeCombattantReseau, 9> ROSTER_JCJ_COMPLET = {
         ProtocoleReseau::TypeCombattantReseau::HeroKnight,
         ProtocoleReseau::TypeCombattantReseau::Guerrier,
         ProtocoleReseau::TypeCombattantReseau::Duelliste,
         ProtocoleReseau::TypeCombattantReseau::LeafRanger,
         ProtocoleReseau::TypeCombattantReseau::FireWorm,
         ProtocoleReseau::TypeCombattantReseau::EvilWizard,
         ProtocoleReseau::TypeCombattantReseau::Sorciere,
         ProtocoleReseau::TypeCombattantReseau::EvilWizard2,
         ProtocoleReseau::TypeCombattantReseau::Necromancien
    };
}



Jeu::Jeu()
    : m_fenetre(sf::VideoMode(AppConstants::LARGEUR_FENETRE, AppConstants::HAUTEUR_FENETRE), AppConstants::TITRE_FENETRE)
    , m_vueLogique(sf::FloatRect(
        0.0f,
        0.0f,
        static_cast<float>(AppConstants::LARGEUR_FENETRE),
        static_cast<float>(AppConstants::HAUTEUR_FENETRE)
    ))
    , m_heroCourant(nullptr)
    , m_adversaireCourant(nullptr)
    , m_dernierAdversaireAffronte(TypeAdversaire::FireWorm)
    , m_minionAssignationManche(TypeMinionAssignation::Slime)
    , m_invocationsMinionManche(0)
    , m_timerInvocationMinionAuto(DELAI_INITIAL_INVOCATION_BOSS)
    , m_ipSaisieSalon("127.0.0.1")
    , m_portSaisiSalon(ProtocoleReseau::PORT_DEFAUT_JCJ)
    , m_saisieIpActive(false)
    , m_indexSelectionSalon(0)
    , m_indexSurvolSalon(-1)
    , m_clicMaintenuSalon(false)
    , m_posSourisSalon(-1.0f, -1.0f)
    , m_horlogeUiSec(0.0f)
    , m_combattantHoteReseau(ProtocoleReseau::TypeCombattantReseau::HeroKnight)
    , m_combattantClientReseau(ProtocoleReseau::TypeCombattantReseau::FireWorm)
    , m_minionHoteReseau(TypeMinionAssignation::Slime)
    , m_minionClientReseau(TypeMinionAssignation::Rat)
    , m_invocationsHoteReseau(0)
    , m_invocationsClientReseau(0)
    , m_enPauseReseauHote(false)
    , m_tickReseau(0)
    , m_sequenceEntreesClient(0)
    , m_timerEnvoiReseau(0.0f)
    , m_aSnapshotClientValide(false)
    , m_etatMatch(EtatMatch::EcranTitre)
    , m_generateurAleatoire(std::random_device{}())
    , m_mancheActuelle(1)
    , m_victoiresHero(0)
    , m_victoiresAdversaire(0)
    , m_tempsTransitionFin(0.0f)
    , m_heroGagneDerniereManche(true)
    , m_controleHero(true)
    , m_afficherHitboxes(false)
    , m_manetteEtaitConnectee(false)
    , m_manetteJ2EtaitConnectee(false)
    , m_indexSelectionTitre(0)
    , m_indexSurvolTitre(-1)
    , m_clicMaintenuTitre(false)
    , m_indexSelectionPreparation(0)
    , m_indexSurvolPreparation(-1)
    , m_clicMaintenuPreparation(false)
    , m_posSourisPreparation(-1.0f, -1.0f)
    , m_cooldownNavTitreManette(0.0f)
{
    m_fenetre.setFramerateLimit(AppConstants::FPS_LIMITE);
    m_fenetre.setKeyRepeatEnabled(false);
    mettreAJourVueFenetre(AppConstants::LARGEUR_FENETRE, AppConstants::HAUTEUR_FENETRE);

    m_heros[0] = std::make_unique<HeroKnight>();
    m_heros[1] = std::make_unique<Guerrier>();
    m_heros[2] = std::make_unique<Duelliste>();
    m_heros[3] = std::make_unique<LeafRanger>();
    m_heroCourant = m_heros[0].get();

    m_ennemis[0] = std::make_unique<Worm>();
    m_ennemis[1] = std::make_unique<EvilWizard>();
    m_ennemis[2] = std::make_unique<Sorciere>();
    m_ennemis[3] = std::make_unique<EvilWizard2>();
    m_ennemis[4] = std::make_unique<Necromancien>();
    m_adversaireCourant = m_ennemis[0].get();
    m_slimes.reserve(AppConstants::MAX_SLIMES_SIMULTANES);
    m_rats.reserve(AppConstants::MAX_SLIMES_SIMULTANES);
    m_mimics.reserve(AppConstants::MAX_SLIMES_SIMULTANES);
    m_squelettes.reserve(AppConstants::MAX_SLIMES_SIMULTANES);
}



void Jeu::mettreAJourVueFenetre(unsigned int largeurFenetre, unsigned int hauteurFenetre) {
    if (largeurFenetre == 0 || hauteurFenetre == 0) {
        return;
    }

    const float ratioCible = static_cast<float>(AppConstants::LARGEUR_FENETRE) / static_cast<float>(AppConstants::HAUTEUR_FENETRE);
    const float ratioFenetre = static_cast<float>(largeurFenetre) / static_cast<float>(hauteurFenetre);

    float viewportX = 0.0f;
    float viewportY = 0.0f;
    float viewportLarg = 1.0f;
    float viewportHaut = 1.0f;

    if (ratioFenetre > ratioCible) {
        viewportLarg = ratioCible / ratioFenetre;
        viewportX = (1.0f - viewportLarg) * 0.5f;
    }
    else if (ratioFenetre < ratioCible) {
        viewportHaut = ratioFenetre / ratioCible;
        viewportY = (1.0f - viewportHaut) * 0.5f;
    }

    m_vueLogique.setSize(
        static_cast<float>(AppConstants::LARGEUR_FENETRE),
        static_cast<float>(AppConstants::HAUTEUR_FENETRE)
    );
    m_vueLogique.setCenter(
        static_cast<float>(AppConstants::LARGEUR_FENETRE) * 0.5f,
        static_cast<float>(AppConstants::HAUTEUR_FENETRE) * 0.5f
    );
    m_vueLogique.setViewport(sf::FloatRect(viewportX, viewportY, viewportLarg, viewportHaut));
    m_fenetre.setView(m_vueLogique);
}

sf::Vector2f Jeu::convertirSourisVersLogique(int pixelX, int pixelY) const {
    return m_fenetre.mapPixelToCoords(sf::Vector2i(pixelX, pixelY), m_vueLogique);
}

bool Jeu::initialiser() {
    m_manette.initialiser(-1);
    m_manetteJ2.initialiser(m_manette.getJoystickId());
    m_manetteEtaitConnectee = m_manette.estConnectee();
    m_manetteJ2EtaitConnectee = m_manetteJ2.estConnectee();

    initialiserHud();
    m_kitUi.initialiser();
    initialiserEcranTitre();
    m_menuPause.initialiser(m_policeHud, &m_kitUi);
    m_trophees.initialiser(m_policeHud);
    m_audio.initialiser();

    GestionnaireConfig::charger(
        AppConstants::CHEMIN_FICHIER_CONFIG,
        m_audio,
        m_manette,
        m_trophees,
        m_gameplay
    );
    m_manetteJ2.copierBindingsDepuis(m_manette);
    synchroniserDisponibiliteModeJeu();

    if (!m_ecranSortie.initialiser(m_policeHud, &m_kitUi) ||
        !m_ecransMatch.initialiser(m_policeHud, &m_kitUi) ||
        !m_decor.initialiser() ||
        !m_chauveSouris.initialiser(m_policeHud)) {
        return false;
    }

    for (auto& hero : m_heros) {
        if (!hero->initialiser(m_policeHud)) {
            return false;
        }
        hero->definirKitUi(&m_kitUi);
    }

    for (auto& ennemi : m_ennemis) {
        if (!ennemi->initialiser(m_policeHud)) {
            return false;
        }
        ennemi->definirKitUi(&m_kitUi);
    }

    selectionnerHeros(m_gameplay.choixHeros);
    selectionnerAdversaire(TypeAdversaire::FireWorm);
    resoudreAttributionMinionManche();
    m_timerInvocationMinionAuto = DELAI_INITIAL_INVOCATION_BOSS;
    mettreAJourTexteHud();
    mettreAJourScoreHud();
    m_audio.demarrerMusique();
    return true;
}

void Jeu::synchroniserDisponibiliteModeJeu() {
    if (m_gameplay.modeJeu == ModeJeu::EnLigneJcJ) {
        if (!m_reseau.estActif() && m_etatMatch != EtatMatch::SalonEnLigne) {
            m_gameplay.modeJeu = ModeJeu::Solo;
        }
        return;
    }

    if (!m_manette.estConnectee()) {
        m_gameplay.modeJeu = ModeJeu::Solo;
        if (m_etatMatch == EtatMatch::Preparation1v1) {
            m_etatMatch = EtatMatch::EcranTitre;
        }
    }
    else if (m_gameplay.modeJeu == ModeJeu::UnContreUnDeuxManettes && !m_manetteJ2.estConnectee()) {
        m_gameplay.modeJeu = ModeJeu::UnContreUnClavierManette;
    }
}

void Jeu::sauvegarderConfiguration() {
    GestionnaireConfig::sauvegarder(
        AppConstants::CHEMIN_FICHIER_CONFIG,
        m_audio,
        m_manette,
        m_trophees,
        m_gameplay
    );
}

std::string Jeu::getLibelleCombattantReseau(ProtocoleReseau::TypeCombattantReseau type) {
    switch (type) {
    case ProtocoleReseau::TypeCombattantReseau::HeroKnight:   return "Chevalier (Hero Knight)";
    case ProtocoleReseau::TypeCombattantReseau::Guerrier:     return "Guerrier (Lance & Epee)";
    case ProtocoleReseau::TypeCombattantReseau::Duelliste:    return "Duelliste (Lame Cyan)";
    case ProtocoleReseau::TypeCombattantReseau::LeafRanger:   return "Leaf Ranger (Arc & Dague)";
    case ProtocoleReseau::TypeCombattantReseau::FireWorm:     return "Fire Worm (Boss)";
    case ProtocoleReseau::TypeCombattantReseau::EvilWizard:   return "Evil Wizard (Boss)";
    case ProtocoleReseau::TypeCombattantReseau::Sorciere:     return "Sorciere (Boss)";
    case ProtocoleReseau::TypeCombattantReseau::EvilWizard2:  return "Sorcier d'Ombre (Boss)";
    case ProtocoleReseau::TypeCombattantReseau::Necromancien: return "Necromancien (Boss)";
    default:                                                  return "Aucun";
    }
}
std::string Jeu::getLibelleMinionCourt(TypeMinionAssignation type) {
    switch (type) {
    case TypeMinionAssignation::ChauveSouris: return "BAT";
    case TypeMinionAssignation::Rat:          return "RAT";
    case TypeMinionAssignation::Mimic:        return "MIMIC";
    case TypeMinionAssignation::Squelette:    return "SQUELETTE";
    case TypeMinionAssignation::Slime:
    default:                                  return "SLIME";
    }
}

void Jeu::selectionnerHeros(TypeHeros type) {
    for (auto& hero : m_heros) {
        if (hero->getTypeHeros() == type) {
            m_heroCourant = hero.get();
            return;
        }
    }
    m_heroCourant = m_heros[0].get();
}

void Jeu::selectionnerAdversaire(TypeAdversaire type) {
    for (auto& ennemi : m_ennemis) {
        if (ennemi->getTypeAdversaire() == type) {
            m_adversaireCourant = ennemi.get();
            return;
        }
    }
    m_adversaireCourant = m_ennemis[0].get();
}

void Jeu::selectionnerAdversaireDebutMatch() {
    if (m_gameplay.modeJeu != ModeJeu::Solo && m_gameplay.choixBoss1v1 != ChoixBoss1v1::Aleatoire) {
        switch (m_gameplay.choixBoss1v1) {
        case ChoixBoss1v1::FireWorm:
            selectionnerAdversaire(TypeAdversaire::FireWorm);
            return;
        case ChoixBoss1v1::EvilWizard:
            selectionnerAdversaire(TypeAdversaire::EvilWizard);
            return;
        case ChoixBoss1v1::Sorciere:
            selectionnerAdversaire(TypeAdversaire::Sorciere);
            return;
        case ChoixBoss1v1::EvilWizard2:
            selectionnerAdversaire(TypeAdversaire::EvilWizard2);
            return;
        case ChoixBoss1v1::Necromancien:
            selectionnerAdversaire(TypeAdversaire::Necromancien);
            return;
        default:
            break;
        }
    }
    choisirAdversaireAleatoire();
}

TypeMinionAssignation Jeu::getMinionFixePourAdversaire(TypeAdversaire type) const {
    switch (type) {
    case TypeAdversaire::EvilWizard:
        return TypeMinionAssignation::ChauveSouris;
    case TypeAdversaire::FireWorm:
        return TypeMinionAssignation::Slime;
    case TypeAdversaire::EvilWizard2:
        return TypeMinionAssignation::Rat;
    case TypeAdversaire::Necromancien:
        return TypeMinionAssignation::ChauveSouris;
    case TypeAdversaire::Sorciere:
    default:
        return TypeMinionAssignation::Mimic;
    }
}



void Jeu::resoudreAttributionMinionManche() {
    TypeAdversaire typeBoss = m_adversaireCourant->getTypeAdversaire();
    if (m_gameplay.modeMinion == ModeAttributionMinion::Fixe) {
        m_minionAssignationManche = getMinionFixePourAdversaire(typeBoss);
    }
    else {
        const std::array<TypeMinionAssignation, 4> candidats = {
            TypeMinionAssignation::Slime,
            TypeMinionAssignation::ChauveSouris,
            TypeMinionAssignation::Rat,
            TypeMinionAssignation::Mimic
        };
        std::uniform_int_distribution<std::size_t> dist(0, candidats.size() - 1);
        m_minionAssignationManche = candidats[dist(m_generateurAleatoire)];
    }
}



void Jeu::tirerMinionsDistinctsEnLigne() {
    std::array<TypeMinionAssignation, 4> pool = {
        TypeMinionAssignation::ChauveSouris,
        TypeMinionAssignation::Slime,
        TypeMinionAssignation::Rat,
        TypeMinionAssignation::Mimic
    };
    std::shuffle(pool.begin(), pool.end(), m_generateurAleatoire);
    m_minionHoteReseau = pool[0];
    m_minionClientReseau = pool[1];
}



int Jeu::compterMinionsActifsEcran() const {
    int total = 0;
    if (m_chauveSouris.estActive()) {
        total++;
    }
    for (const auto& s : m_slimes) {
        if (s && s->estVivant()) total++;
    }
    for (const auto& r : m_rats) {
        if (r && r->estVivant()) total++;
    }
    for (const auto& m : m_mimics) {
        if (m && m->estVivant()) total++;
    }
    for (const auto& sq : m_squelettes) {
        if (sq && (sq->estVivant() || sq->estEnInvocation())) total++;
    }
    return total;
}

bool Jeu::invoquerMinionEnLignePourJoueur(bool estClient, const sf::Vector2f& positionSol, bool regardeADroite) {
    TypeMinionAssignation espece = estClient ? m_minionClientReseau : m_minionHoteReseau;
    int& compteurInvoc = estClient ? m_invocationsClientReseau : m_invocationsHoteReseau;

    if (espece == TypeMinionAssignation::ChauveSouris) {
        if (m_chauveSouris.estActive()) {
            float cibleX = estClient ? m_heroCourant->getPositionX() : m_adversaireCourant->getPositionX();
            float cibleY = estClient ? m_heroCourant->getPositionY() : m_adversaireCourant->getPositionY();
            if (m_chauveSouris.lancerPique(cibleX, cibleY)) {
                m_audio.jouerSon(IdSon::PiqueChauveSouris);
            }
            return false;
        }

        if (compteurInvoc >= m_gameplay.maxInvocationsManche || compterMinionsActifsEcran() >= m_gameplay.maxMinionsEcran) {
            return false;
        }

        m_chauveSouris.invoquerEnVol(positionSol.x, regardeADroite);
        compteurInvoc++;
        m_audio.jouerSon(IdSon::OndePsychiqueExplosion, 1.15f);
        return true;
    }

    if (compteurInvoc >= m_gameplay.maxInvocationsManche || compterMinionsActifsEcran() >= m_gameplay.maxMinionsEcran) {
        return false;
    }

    if (espece == TypeMinionAssignation::Slime) {
        auto nouveauSlime = std::make_unique<Slime>();
        if (nouveauSlime->initialiser(&m_policeHud)) {
            nouveauSlime->invoquerA(positionSol, regardeADroite);
            m_slimes.push_back(std::move(nouveauSlime));
            compteurInvoc++;
            return true;
        }
    }
    else if (espece == TypeMinionAssignation::Rat) {
        auto nouveauRat = std::make_unique<Rat>();
        if (nouveauRat->initialiser(&m_policeHud)) {
            nouveauRat->faireApparaitreA(positionSol, regardeADroite);
            m_rats.push_back(std::move(nouveauRat));
            compteurInvoc++;
            return true;
        }
    }
    else if (espece == TypeMinionAssignation::Mimic) {
        auto nouveauMimic = std::make_unique<Mimic>();
        if (nouveauMimic->initialiser(&m_policeHud)) {
            nouveauMimic->faireApparaitreA(positionSol, regardeADroite);
            m_mimics.push_back(std::move(nouveauMimic));
            compteurInvoc++;
            return true;
        }
    }
    else if (espece == TypeMinionAssignation::Squelette) {
        auto nouveauSquelette = std::make_unique<Squelette>();
        if (nouveauSquelette->initialiser(&m_policeHud)) {
            nouveauSquelette->invoquerA(positionSol, regardeADroite);
            m_squelettes.push_back(std::move(nouveauSquelette));
            compteurInvoc++;
            return true;
        }
    }

    return false;
}

bool Jeu::invoquerSqueletteAllie(const sf::Vector2f& positionSol, bool regardeADroite) {
    if (compterMinionsActifsEcran() >= m_gameplay.maxMinionsEcran) {
        return false;
    }

    auto nouveauSquelette = std::make_unique<Squelette>();
    if (nouveauSquelette->initialiser(&m_policeHud)) {
        nouveauSquelette->invoquerA(positionSol, regardeADroite);
        m_squelettes.push_back(std::move(nouveauSquelette));
        return true;
    }
    return false;
}



bool Jeu::invoquerMinionAllie(const sf::Vector2f& positionSol, bool regardeADroite) {
    if (m_gameplay.modeJeu == ModeJeu::EnLigneJcJ) {
        return invoquerMinionEnLignePourJoueur(false, positionSol, regardeADroite);
    }

    if (m_minionAssignationManche == TypeMinionAssignation::ChauveSouris) {
        if (m_chauveSouris.estActive()) {
            if (m_chauveSouris.lancerPique(m_heroCourant->getPositionX(), m_heroCourant->getPositionY())) {
                m_audio.jouerSon(IdSon::PiqueChauveSouris);
            }
            return false;
        }

        if (m_invocationsMinionManche >= m_gameplay.maxInvocationsManche) {
            return false;
        }

        if (compterMinionsActifsEcran() >= m_gameplay.maxMinionsEcran) {
            return false;
        }

        m_chauveSouris.invoquerEnVol(positionSol.x, regardeADroite);
        m_invocationsMinionManche++;
        m_audio.jouerSon(IdSon::OndePsychiqueExplosion, 1.15f);
        return true;
    }

    if (m_invocationsMinionManche >= m_gameplay.maxInvocationsManche) {
        return false;
    }

    if (compterMinionsActifsEcran() >= m_gameplay.maxMinionsEcran) {
        return false;
    }

    if (m_minionAssignationManche == TypeMinionAssignation::Slime) {
        auto nouveauSlime = std::make_unique<Slime>();
        if (nouveauSlime->initialiser(&m_policeHud)) {
            nouveauSlime->invoquerA(positionSol, regardeADroite);
            m_slimes.push_back(std::move(nouveauSlime));
            m_invocationsMinionManche++;
            return true;
        }
    }
    else if (m_minionAssignationManche == TypeMinionAssignation::Rat) {
        auto nouveauRat = std::make_unique<Rat>();
        if (nouveauRat->initialiser(&m_policeHud)) {
            nouveauRat->faireApparaitreA(positionSol, regardeADroite);
            m_rats.push_back(std::move(nouveauRat));
            m_invocationsMinionManche++;
            return true;
        }
    }
    else if (m_minionAssignationManche == TypeMinionAssignation::Mimic) {
        auto nouveauMimic = std::make_unique<Mimic>();
        if (nouveauMimic->initialiser(&m_policeHud)) {
            nouveauMimic->faireApparaitreA(positionSol, regardeADroite);
            m_mimics.push_back(std::move(nouveauMimic));
            m_invocationsMinionManche++;
            return true;
        }
    }
    else if (m_minionAssignationManche == TypeMinionAssignation::Squelette) {
        return invoquerSqueletteAllie(positionSol, regardeADroite);
    }

    return false;
}

void Jeu::initialiserHud() {
    if (!m_policeHud.loadFromFile(AppConstants::POLICE_WINDOWS_PRINCIPALE)) {
        if (!m_policeHud.loadFromFile(AppConstants::POLICE_WINDOWS_SECOURS)) {
            std::cerr << "[Avertissement] Impossible de charger une police Windows pour le HUD." << std::endl;
            return;
        }
    }

    m_texteHud.setFont(m_policeHud);
    m_texteHud.setCharacterSize(13);
    m_texteHud.setFillColor(sf::Color(195, 205, 225));
    m_texteHud.setString("[Echap / P / Options] Pause");

    m_fondHud.setSize(sf::Vector2f(0.0f, 0.0f));
    m_fondHud.setFillColor(sf::Color::Transparent);

    m_texteScoreMatch.setFont(m_policeHud);
    m_texteScoreMatch.setCharacterSize(17);
    m_texteScoreMatch.setStyle(sf::Text::Bold);
    m_texteScoreMatch.setFillColor(sf::Color(250, 235, 165));

    m_fondScoreMatch.setFillColor(sf::Color(15, 16, 24, 210));
    m_fondScoreMatch.setOutlineThickness(1.5f);
    m_fondScoreMatch.setOutlineColor(sf::Color(195, 160, 75));

    m_voileFonduFinMatch.setSize(sf::Vector2f(
        static_cast<float>(AppConstants::LARGEUR_FENETRE),
        static_cast<float>(AppConstants::HAUTEUR_FENETRE)
    ));
    m_voileFonduFinMatch.setFillColor(sf::Color(6, 8, 14, 0));

    mettreAJourTexteHud();
    mettreAJourScoreHud();
}

void Jeu::initialiserEcranTitre() {
    m_voileEcranTitre.setSize(sf::Vector2f(
        static_cast<float>(AppConstants::LARGEUR_FENETRE),
        static_cast<float>(AppConstants::HAUTEUR_FENETRE)
    ));
    m_voileEcranTitre.setFillColor(sf::Color(10, 12, 22, 165));

    m_panneauEcranTitre.setSize(sf::Vector2f(780.0f, 530.0f));
    m_panneauEcranTitre.setPosition(
        (static_cast<float>(AppConstants::LARGEUR_FENETRE) - 780.0f) / 2.0f,
        88.0f
    );
    m_panneauEcranTitre.setFillColor(sf::Color(16, 18, 28, 238));
    m_panneauEcranTitre.setOutlineThickness(2.0f);
    m_panneauEcranTitre.setOutlineColor(sf::Color(225, 185, 85));

    m_titrePrincipal.setFont(m_policeHud);
    m_titrePrincipal.setCharacterSize(34);
    m_titrePrincipal.setStyle(sf::Text::Bold);
    m_titrePrincipal.setFillColor(sf::Color(255, 232, 130));
    m_titrePrincipal.setString("HERO KNIGHT  -  DEFI DE L'ARENE");

    sf::FloatRect bTitre = m_titrePrincipal.getLocalBounds();
    m_titrePrincipal.setPosition(
        (static_cast<float>(AppConstants::LARGEUR_FENETRE) - bTitre.width) / 2.0f,
        112.0f
    );

    m_sousTitrePrincipal.setFont(m_policeHud);
    m_sousTitrePrincipal.setCharacterSize(16);
    m_sousTitrePrincipal.setFillColor(sf::Color(200, 210, 230));

    m_inviteDemarrerTitre.setFont(m_policeHud);
    m_inviteDemarrerTitre.setCharacterSize(14);
    m_inviteDemarrerTitre.setFillColor(sf::Color(165, 175, 195));
}


void Jeu::choisirAdversaireAleatoire() {
    std::vector<Ennemi*> disponibles;
    for (auto& ennemi : m_ennemis) {
        TypeAdversaire candidat = ennemi->getTypeAdversaire();
        bool dejaElimine = std::find(m_ennemisElimines.begin(), m_ennemisElimines.end(), candidat) != m_ennemisElimines.end();
        if (!dejaElimine) {
            disponibles.push_back(ennemi.get());
        }
    }

    if (disponibles.empty()) {
        for (auto& ennemi : m_ennemis) {
            disponibles.push_back(ennemi.get());
        }
    }

    std::uniform_int_distribution<std::size_t> dist(0, disponibles.size() - 1);
    m_adversaireCourant = disponibles[dist(m_generateurAleatoire)];
    m_dernierAdversaireAffronte = m_adversaireCourant->getTypeAdversaire();
}



void Jeu::enregistrerEliminationMinion(CategorieTrophee especeMinion, const sf::Vector2f& positionImpact) {
    std::vector<EvenementTrophee> evts = m_trophees.enregistrerEliminationMinion(especeMinion, positionImpact);
    sauvegarderConfiguration();

    bool unPalierDebloque = false;
    for (const auto& evt : evts) {
        if (evt.palierDebloque) {
            unPalierDebloque = true;
            if (evt.categorie == CategorieTrophee::ChauveSouris) {
                m_chauveSouris.declencherAscensionTrophee(positionImpact, evt.palierAtteint);
            }
        }
    }

    if (unPalierDebloque) {
        m_particules.emettre(positionImpact, TypeImpactParticule::EpeeVersEnnemi, 1);
        m_audio.jouerSon(IdSon::TropheeDebloque);
    }
}

void Jeu::mettreAJourScoreHud() {
    auto construirePastilles = [](int victoires) {
        std::string pastilles = "[";
        for (int i = 0; i < AppConstants::MANCHES_POUR_VICTOIRE; ++i) {
            if (i > 0) {
                pastilles += " ";
            }
            pastilles += (i < victoires) ? "*" : "-";
        }
        pastilles += "]";
        return pastilles;
        };

    std::string texteScore;
    if (m_gameplay.modeJeu == ModeJeu::EnLigneJcJ) {
        int restantsHote = std::max(0, m_gameplay.maxInvocationsManche - m_invocationsHoteReseau);
        int restantsClient = std::max(0, m_gameplay.maxInvocationsManche - m_invocationsClientReseau);
        std::string nomHote = getLibelleCombattantReseau(m_combattantHoteReseau) +
            " + " + getLibelleMinionCourt(m_minionHoteReseau) + " (" + std::to_string(restantsHote) + ")";
        std::string nomClient = getLibelleCombattantReseau(m_combattantClientReseau) +
            " + " + getLibelleMinionCourt(m_minionClientReseau) + " (" + std::to_string(restantsClient) + ")";

        texteScore =
            "JCJ EN LIGNE  -  MANCHE " + std::to_string(m_mancheActuelle) + " / 3   |   " +
            nomHote + " " + construirePastilles(m_victoiresHero) + "  " +
            std::to_string(m_victoiresHero) + " - " + std::to_string(m_victoiresAdversaire) +
            "  " + construirePastilles(m_victoiresAdversaire) + " " + nomClient;
    }
    else {
        std::string nomMinion = getLibelleMinionCourt(m_minionAssignationManche);
        int restants = std::max(0, m_gameplay.maxInvocationsManche - m_invocationsMinionManche);
        std::string nomCourtEnnemi = std::string(m_adversaireCourant->getNomAffichage()) +
            " + " + nomMinion + " (" + std::to_string(restants) + "/" + std::to_string(m_gameplay.maxInvocationsManche) + ")";

        std::string nomHeroActif = m_heroCourant ? m_heroCourant->getNomAffichage() : "CHEVALIER";

        texteScore =
            "MANCHE " + std::to_string(m_mancheActuelle) + " / 3   |   " +
            nomHeroActif + " " + construirePastilles(m_victoiresHero) + "  " +
            std::to_string(m_victoiresHero) + " - " + std::to_string(m_victoiresAdversaire) +
            "  " + construirePastilles(m_victoiresAdversaire) + " " + nomCourtEnnemi;
    }

    m_texteScoreMatch.setString(texteScore);

    float largeurFenetre = static_cast<float>(AppConstants::LARGEUR_FENETRE);
    float margeX = 14.0f;
    float largeurBandeau = largeurFenetre - margeX * 2.0f;
    float hauteurBandeau = 74.0f;

    m_fondScoreMatch.setSize(sf::Vector2f(largeurBandeau, hauteurBandeau));
    m_fondScoreMatch.setPosition(margeX, 10.0f);

    sf::FloatRect bounds = m_texteScoreMatch.getLocalBounds();
    m_texteScoreMatch.setPosition(
        margeX + (largeurBandeau - bounds.width) * 0.5f - bounds.left,
        10.0f + (hauteurBandeau - bounds.height) * 0.42f - bounds.top
    );
}

void Jeu::mettreAJourTexteHud() {
    bool manetteActive = m_manette.estConnectee();
    bool manetteJ2Active = m_manetteJ2.estConnectee();

    std::string etatManettesAccueil = "Manette 1 : " + std::string(manetteActive ? "OK" : "Absente") +
        "  |  Manette 2 : " + std::string(manetteJ2Active ? "OK" : "Absente");
    m_sousTitrePrincipal.setString("BEST OF 3  -  " + etatManettesAccueil);
    sf::FloatRect bSousTitre = m_sousTitrePrincipal.getLocalBounds();
    m_sousTitrePrincipal.setPosition(
        (static_cast<float>(AppConstants::LARGEUR_FENETRE) - bSousTitre.width) / 2.0f,
        158.0f
    );

    if (manetteActive) {
        m_inviteDemarrerTitre.setString("Haut/Bas : Choisir   |   Croix / Entree : Valider   |   Rond / Echap : Quitter");
    }
    else {
        m_inviteDemarrerTitre.setString("Haut/Bas : Choisir   |   Entree / Espace : Valider   |   Echap : Quitter");
    }
    sf::FloatRect bInvite = m_inviteDemarrerTitre.getLocalBounds();
    m_inviteDemarrerTitre.setPosition(
        (static_cast<float>(AppConstants::LARGEUR_FENETRE) - bInvite.width) / 2.0f,
        584.0f
    );

    if (m_gameplay.modeJeu == ModeJeu::EnLigneJcJ) {
        bool estHote = (m_reseau.getRole() == RoleReseauJcj::Hote);
        m_texteHud.setString(estHote ? "[Echap / P] Pause" : "Hôte contrôle la pause");
    }
    else if (manetteActive) {
        m_texteHud.setString("[Echap / P / Options] Pause");
    }
    else {
        m_texteHud.setString("[Echap / P] Pause");
    }
}

void Jeu::ouvrirSalonEnLigne() {
    m_gameplay.modeJeu = ModeJeu::EnLigneJcJ;
    m_indexSelectionSalon = 0;
    m_indexSurvolSalon = -1;
    m_clicMaintenuSalon = false;
    m_saisieIpActive = false;
    m_messageNotificationSalon = "Choisissez Hote ou Client, puis selectionnez un combattant distinct";
    m_combattantHoteReseau = ProtocoleReseau::encoderHeros(m_gameplay.choixHeros);
    m_combattantClientReseau = ProtocoleReseau::TypeCombattantReseau::FireWorm;
    if (m_combattantClientReseau == m_combattantHoteReseau) {
        m_combattantClientReseau = ProtocoleReseau::TypeCombattantReseau::Guerrier;
    }
    tirerMinionsDistinctsEnLigne();
    m_enPauseReseauHote = false;
    m_aSnapshotClientValide = false;
    m_etatMatch = EtatMatch::SalonEnLigne;
    m_audio.jouerSon(IdSon::ParadeBouclier);
}

void Jeu::fermerSalonEnLigneEtRetourTitre() {
    m_reseau.fermerConnexion(true);
    m_enPauseReseauHote = false;
    m_saisieIpActive = false;
    m_gameplay.modeJeu = ModeJeu::Solo;
    synchroniserDisponibiliteModeJeu();
    retournerEcranTitre();
}

void Jeu::appliquerArenePourManche(int numeroManche) {
    TypeArene areneCible = TypeArene::RempartsCite;

    if (m_gameplay.choixArene == ChoixArene::RempartsCite) {
        areneCible = TypeArene::RempartsCite;
    }
    else if (m_gameplay.choixArene == ChoixArene::CrypteDonjon) {
        areneCible = TypeArene::CrypteDonjon;
    }
    else if (m_gameplay.choixArene == ChoixArene::CimesRocheuses) {
        areneCible = TypeArene::CimesRocheuses;
    }
    else if (m_gameplay.choixArene == ChoixArene::ForetSombre) {
        areneCible = TypeArene::ForetSombre;
    }
    else if (m_gameplay.choixArene == ChoixArene::GouffreRocheux) {
        areneCible = TypeArene::GouffreRocheux;
    }
    else if (m_gameplay.choixArene == ChoixArene::Aleatoire) {
        std::uniform_int_distribution<int> dist(0, 4);
        int tirage = dist(m_generateurAleatoire);
        if (tirage == 0) {
            areneCible = TypeArene::RempartsCite;
        }
        else if (tirage == 1) {
            areneCible = TypeArene::CrypteDonjon;
        }
        else if (tirage == 2) {
            areneCible = TypeArene::CimesRocheuses;
        }
        else if (tirage == 3) {
            areneCible = TypeArene::ForetSombre;
        }
        else {
            areneCible = TypeArene::GouffreRocheux;
        }
    }
    else {
        if (numeroManche == 1) {
            areneCible = TypeArene::RempartsCite;
        }
        else if (numeroManche == 2) {
            areneCible = TypeArene::CrypteDonjon;
        }
        else {
            areneCible = TypeArene::CimesRocheuses;
        }
    }

    if (m_decor.getTypeAreneActive() != areneCible) {
        m_decor.chargerArene(areneCible);
    }
}


void Jeu::demarrerMatchEnLigneAutoritaire() {
    m_ecransMatch.fermerTout();
    m_menuPause.fermer();
    m_victoiresHero = 0;
    m_victoiresAdversaire = 0;
    m_mancheActuelle = 1;
    m_invocationsHoteReseau = 0;
    m_invocationsClientReseau = 0;
    m_enPauseReseauHote = false;
    m_tickReseau = 0;
    m_sequenceEntreesClient = 0;
    m_timerEnvoiReseau = 0.0f;
    m_tempsTransitionFin = 0.0f;
    m_voileFonduFinMatch.setFillColor(sf::Color(6, 8, 14, 0));

    appliquerArenePourManche(1);

    if (ProtocoleReseau::estCombattantHeros(m_combattantHoteReseau)) {
        selectionnerHeros(ProtocoleReseau::decoderVersHeros(m_combattantHoteReseau));
    }
    else if (ProtocoleReseau::estCombattantHeros(m_combattantClientReseau)) {
        selectionnerHeros(ProtocoleReseau::decoderVersHeros(m_combattantClientReseau));
    }

    if (!ProtocoleReseau::estCombattantHeros(m_combattantClientReseau)) {
        selectionnerAdversaire(ProtocoleReseau::decoderVersAdversaire(m_combattantClientReseau));
    }
    else if (!ProtocoleReseau::estCombattantHeros(m_combattantHoteReseau)) {
        selectionnerAdversaire(ProtocoleReseau::decoderVersAdversaire(m_combattantHoteReseau));
    }
    m_dernierAdversaireAffronte = m_adversaireCourant->getTypeAdversaire();

    m_projectiles.clear();
    m_slimes.clear();
    m_rats.clear();
    m_mimics.clear();
    m_squelettes.clear();
    m_particules.vider();

    for (auto& hero : m_heros) {
        hero->reinitialiserCombat();
    }
    for (auto& ennemi : m_ennemis) {
        ennemi->reinitialiserCombat();
    }
    m_chauveSouris.placerEnAttente();

    m_etatMatch = EtatMatch::EnCombat;
    mettreAJourScoreHud();
    mettreAJourTexteHud();
}


void Jeu::ajusterOptionSalonEnLigne(int direction) {
    bool estHote = (m_reseau.getRole() == RoleReseauJcj::Hote);
    bool estClient = (m_reseau.getRole() == RoleReseauJcj::Client);

    auto cyclerCombattantSansDoublon = [&](ProtocoleReseau::TypeCombattantReseau& cible, ProtocoleReseau::TypeCombattantReseau interdit) {
        auto it = std::find(ROSTER_JCJ_COMPLET.begin(), ROSTER_JCJ_COMPLET.end(), cible);
        int idx = (it != ROSTER_JCJ_COMPLET.end()) ? static_cast<int>(std::distance(ROSTER_JCJ_COMPLET.begin(), it)) : 0;
        const int totalCombattants = static_cast<int>(ROSTER_JCJ_COMPLET.size());
        for (int step = 1; step <= totalCombattants; ++step) {
            int suivant = (idx + direction * step) % totalCombattants;
            if (suivant < 0) suivant += totalCombattants;
            if (ROSTER_JCJ_COMPLET[suivant] != interdit) {
                cible = ROSTER_JCJ_COMPLET[suivant];
                break;
            }
        }
        };

    if (m_indexSelectionSalon == 2) {
        if (estClient) {
            cyclerCombattantSansDoublon(m_combattantClientReseau, m_combattantHoteReseau);
            m_reseau.envoyerSelectionCombattant(m_combattantClientReseau);
        }
        else {
            cyclerCombattantSansDoublon(m_combattantHoteReseau, m_combattantClientReseau);
            if (estHote) {
                m_reseau.envoyerSelectionCombattant(m_combattantHoteReseau);
            }
        }
        m_audio.jouerSon(IdSon::ParadeBouclier);
    }
    else if (m_indexSelectionSalon == 3 && !estClient) {
        tirerMinionsDistinctsEnLigne();
        if (estHote) {
            m_reseau.envoyerAttributionMinions(
                m_minionHoteReseau,
                m_minionClientReseau,
                m_gameplay.maxMinionsEcran,
                m_gameplay.maxInvocationsManche
            );
        }
        m_audio.jouerSon(IdSon::ParadeBouclier);
    }
    else if (m_indexSelectionSalon == 4 && !estClient) {
        m_gameplay.maxMinionsEcran = std::clamp(
            m_gameplay.maxMinionsEcran + direction,
            AppConstants::MIN_MINIONS_SIMULTANES,
            AppConstants::MAX_MINIONS_SIMULTANES_CONFIG
        );
        if (estHote) {
            m_reseau.envoyerAttributionMinions(
                m_minionHoteReseau,
                m_minionClientReseau,
                m_gameplay.maxMinionsEcran,
                m_gameplay.maxInvocationsManche
            );
        }
        m_audio.jouerSon(IdSon::ParadeBouclier);
    }
    else if (m_indexSelectionSalon == 5 && !estClient) {
        m_gameplay.maxInvocationsManche = std::clamp(
            m_gameplay.maxInvocationsManche + direction,
            AppConstants::MIN_INVOCATIONS_MANCHE,
            AppConstants::MAX_INVOCATIONS_MANCHE
        );
        if (estHote) {
            m_reseau.envoyerAttributionMinions(
                m_minionHoteReseau,
                m_minionClientReseau,
                m_gameplay.maxMinionsEcran,
                m_gameplay.maxInvocationsManche
            );
        }
        m_audio.jouerSon(IdSon::ParadeBouclier);
    }
}

void Jeu::validerOptionSalonEnLigne() {
    m_clicMaintenuSalon = false;
    if (m_indexSelectionSalon == 0) {
        if (m_reseau.demarrerHote(m_portSaisiSalon)) {
            tirerMinionsDistinctsEnLigne();
            m_messageNotificationSalon = "Salon Hôte ouvert sur " + GestionnaireReseau::getAdresseLocale() + ":" + std::to_string(m_portSaisiSalon);
            m_audio.jouerSon(IdSon::ParadeBouclier);
        }
        else {
            m_messageNotificationSalon = m_reseau.getDernierStatut();
        }
    }
    else if (m_indexSelectionSalon == 1) {
        if (m_reseau.connecterAuServeur(m_ipSaisieSalon, m_portSaisiSalon)) {
            m_messageNotificationSalon = m_reseau.getDernierStatut();
            m_reseau.envoyerSelectionCombattant(m_combattantClientReseau);
            m_audio.jouerSon(IdSon::ParadeBouclier);
        }
        else {
            m_messageNotificationSalon = m_reseau.getDernierStatut();
        }
    }
    else if (m_indexSelectionSalon >= 2 && m_indexSelectionSalon <= 5) {
        ajusterOptionSalonEnLigne(1);
    }
    else if (m_indexSelectionSalon == 6) {
        if (m_reseau.getRole() == RoleReseauJcj::Hote && m_reseau.estPairConnecte()) {
            tirerMinionsDistinctsEnLigne();
            m_reseau.envoyerSelectionCombattant(m_combattantHoteReseau);
            m_reseau.envoyerAttributionMinions(
                m_minionHoteReseau,
                m_minionClientReseau,
                m_gameplay.maxMinionsEcran,
                m_gameplay.maxInvocationsManche
            );
            m_reseau.envoyerDemarrerMatch();
            demarrerMatchEnLigneAutoritaire();
        }
        else if (m_reseau.getRole() == RoleReseauJcj::Client) {
            m_messageNotificationSalon = "En attente du lancement par l'Hôte...";
        }
        else {
            m_messageNotificationSalon = "Connectez d'abord les 2 joueurs (Hôte + Client)";
        }
    }
    else {
        fermerSalonEnLigneEtRetourTitre();
    }
}

void Jeu::traiterEvenementsSalonEnLigne(const sf::Event& evenement, const sf::Vector2f& posSourisLogique) {
    constexpr std::size_t NB_OPTIONS_SALON = 8;

    if (evenement.type == sf::Event::TextEntered && m_saisieIpActive) {
        sf::Uint32 u = evenement.text.unicode;
        if (u == 8) {
            if (!m_ipSaisieSalon.empty()) {
                m_ipSaisieSalon.pop_back();
            }
        }
        else if ((u >= '0' && u <= '9') || u == '.') {
            if (m_ipSaisieSalon.size() < 15) {
                m_ipSaisieSalon.push_back(static_cast<char>(u));
            }
        }
        return;
    }

    if (evenement.type == sf::Event::KeyPressed) {
        if (m_saisieIpActive) {
            if (evenement.key.code == sf::Keyboard::Enter || evenement.key.code == sf::Keyboard::Escape) {
                m_saisieIpActive = false;
            }
            return;
        }

        if (evenement.key.code == sf::Keyboard::Up || evenement.key.code == sf::Keyboard::W) {
            m_indexSelectionSalon = (m_indexSelectionSalon == 0) ? (NB_OPTIONS_SALON - 1) : (m_indexSelectionSalon - 1);
            m_indexSurvolSalon = -1;
        }
        else if (evenement.key.code == sf::Keyboard::Down || evenement.key.code == sf::Keyboard::S) {
            m_indexSelectionSalon = (m_indexSelectionSalon + 1) % NB_OPTIONS_SALON;
            m_indexSurvolSalon = -1;
        }
        else if (evenement.key.code == sf::Keyboard::Left || evenement.key.code == sf::Keyboard::A) {
            ajusterOptionSalonEnLigne(-1);
        }
        else if (evenement.key.code == sf::Keyboard::Right || evenement.key.code == sf::Keyboard::D) {
            ajusterOptionSalonEnLigne(1);
        }
        else if (evenement.key.code == sf::Keyboard::Tab && m_indexSelectionSalon == 1) {
            m_saisieIpActive = !m_saisieIpActive;
        }
        else if (evenement.key.code == sf::Keyboard::Enter || evenement.key.code == sf::Keyboard::Space) {
            validerOptionSalonEnLigne();
        }
        else if (evenement.key.code == sf::Keyboard::Escape) {
            fermerSalonEnLigneEtRetourTitre();
        }
    }
    else if (evenement.type == sf::Event::JoystickButtonPressed) {
        unsigned int btn = evenement.joystickButton.button;
        if (btn == AppConstants::PS4_BOUTON_CROIX) {
            validerOptionSalonEnLigne();
        }
        else if (btn == AppConstants::PS4_BOUTON_ROND) {
            fermerSalonEnLigneEtRetourTitre();
        }
    }
    else if (evenement.type == sf::Event::MouseMoved) {
        m_posSourisSalon = posSourisLogique;
        m_indexSurvolSalon = -1;
        for (std::size_t i = 0; i < m_zonesClicSalon.size(); ++i) {
            if (m_zonesClicSalon[i].contains(m_posSourisSalon)) {
                m_indexSurvolSalon = static_cast<int>(i);
                if (!m_saisieIpActive) {
                    m_indexSelectionSalon = i;
                }
                break;
            }
        }
    }
    else if (evenement.type == sf::Event::MouseButtonPressed && evenement.mouseButton.button == sf::Mouse::Left) {
        sf::Vector2f posSouris = posSourisLogique;
        m_posSourisSalon = posSouris;
        m_saisieIpActive = false;

        for (std::size_t i = 0; i < m_zonesClicSalon.size(); ++i) {
            if (m_zonesClicSalon[i].contains(posSouris)) {
                m_indexSelectionSalon = i;
                m_indexSurvolSalon = static_cast<int>(i);
                m_clicMaintenuSalon = true;

                if (i == 1) {
                    if (m_zoneChampIpSalon.contains(posSouris)) {
                        m_saisieIpActive = true;
                        m_clicMaintenuSalon = false;
                    }
                }
                else if (i == 4) {
                    if (m_zonesStepperSalonMaxEcran.zoneMoins.contains(posSouris)) {
                        ajusterOptionSalonEnLigne(-1);
                    }
                    else if (m_zonesStepperSalonMaxEcran.zonePlus.contains(posSouris)) {
                        ajusterOptionSalonEnLigne(1);
                    }
                    else {
                        float milieuX = m_zonesClicSalon[i].left + m_zonesClicSalon[i].width * 0.65f;
                        ajusterOptionSalonEnLigne(posSouris.x < milieuX ? -1 : 1);
                    }
                }
                else if (i == 5) {
                    if (m_zonesStepperSalonMaxManche.zoneMoins.contains(posSouris)) {
                        ajusterOptionSalonEnLigne(-1);
                    }
                    else if (m_zonesStepperSalonMaxManche.zonePlus.contains(posSouris)) {
                        ajusterOptionSalonEnLigne(1);
                    }
                    else {
                        float milieuX = m_zonesClicSalon[i].left + m_zonesClicSalon[i].width * 0.65f;
                        ajusterOptionSalonEnLigne(posSouris.x < milieuX ? -1 : 1);
                    }
                }
                else if (i == 2 || i == 3) {
                    float milieuX = m_zonesClicSalon[i].left + m_zonesClicSalon[i].width * 0.65f;
                    ajusterOptionSalonEnLigne(posSouris.x < milieuX ? -1 : 1);
                }
                break;
            }
        }
    }
    else if (evenement.type == sf::Event::MouseButtonReleased && evenement.mouseButton.button == sf::Mouse::Left) {
        bool etaitMaintenu = m_clicMaintenuSalon;
        m_clicMaintenuSalon = false;
        if (etaitMaintenu) {
            sf::Vector2f posSouris = posSourisLogique;
            if ((m_indexSelectionSalon == 0 || m_indexSelectionSalon == 1 || m_indexSelectionSalon >= 6) &&
                m_indexSelectionSalon < m_zonesClicSalon.size() &&
                m_zonesClicSalon[m_indexSelectionSalon].contains(posSouris)) {
                validerOptionSalonEnLigne();
            }
        }
    }
}

void Jeu::dessinerSalonEnLigne() {
    m_fenetre.draw(m_voileEcranTitre);

    const float centreX = static_cast<float>(AppConstants::LARGEUR_FENETRE) * 0.5f;

    if (m_kitUi.estInitialisee()) {
        const sf::FloatRect zonePanneau(centreX - 455.0f, 52.0f, 910.0f, 616.0f);
        m_kitUi.dessinerPanneauPierre(m_fenetre, zonePanneau, 3.0f, true);
        m_kitUi.dessinerOrnementsCoins(m_fenetre, zonePanneau, 3.0f, 8.0f);

        if (!m_reseau.estPairConnecte() || m_reseau.getRole() == RoleReseauJcj::Client) {
            m_kitUi.dessinerBanniereHud(m_fenetre, TypeBanniereHud::Loading, centreX, 16.0f, 1.85f);
        }

        m_kitUi.dessinerRubanEntete(m_fenetre, centreX, 32.0f, 820.0f, 3.1f);
        m_kitUi.getPoliceTitre().dessinerTexteCentre(
            m_fenetre,
            "SALON EN LIGNE JCJ  -  IP DIRECTE",
            centreX,
            46.0f,
            1.85f,
            sf::Color(145, 225, 255)
        );

        m_kitUi.dessinerSeparateur(m_fenetre, centreX, 118.0f, 760.0f, 2.5f);

        std::string texteStatut = "Statut : " + m_reseau.getDernierStatut() + "  |  " + m_messageNotificationSalon;
        m_kitUi.getPoliceReguliere().dessinerTexteCentre(
            m_fenetre,
            texteStatut,
            centreX,
            135.0f,
            1.75f,
            m_reseau.estPairConnecte() ? sf::Color(140, 255, 165) : sf::Color(255, 215, 125)
        );

        m_kitUi.dessinerSeparateur(m_fenetre, centreX, 162.0f, 760.0f, 2.5f);

        bool estClient = (m_reseau.getRole() == RoleReseauJcj::Client);
        ProtocoleReseau::TypeCombattantReseau monCombattant = estClient ? m_combattantClientReseau : m_combattantHoteReseau;
        ProtocoleReseau::TypeCombattantReseau autreCombattant = estClient ? m_combattantHoteReseau : m_combattantClientReseau;
        TypeMinionAssignation monMinion = estClient ? m_minionClientReseau : m_minionHoteReseau;
        TypeMinionAssignation autreMinion = estClient ? m_minionHoteReseau : m_minionClientReseau;

        m_zonesClicSalon.clear();
        const float gaucheContenu = zonePanneau.left + 42.0f;
        const float largeurContenu = zonePanneau.width - 84.0f;
        const float droiteContenu = gaucheContenu + largeurContenu;
        float posY = 178.0f;
        const float hauteurLigne = 41.0f;
        const float espacementLigne = 4.0f;

        {
            bool estSel = (m_indexSelectionSalon == 0);
            bool estSurvol = (m_indexSurvolSalon == 0);
            sf::FloatRect zoneLigne(gaucheContenu, posY, largeurContenu, hauteurLigne);
            m_kitUi.dessinerLigneOption(m_fenetre, zoneLigne, estSel, estSurvol, 2.0f);

            float posYTexte = posY + (hauteurLigne - 14.0f * 1.85f) * 0.5f;
            m_kitUi.getPoliceReguliere().dessinerTexte(
                m_fenetre,
                (estSel ? "> " : "  ") + std::string("1. Créer une partie (Hôte)"),
                gaucheContenu + 16.0f,
                posYTexte,
                1.85f,
                estSel ? sf::Color(255, 240, 165) : sf::Color(220, 226, 240)
            );

            std::string ipLocaleStr = "IP Locale : " + GestionnaireReseau::getAdresseLocale() + ":" + std::to_string(m_portSaisiSalon);
            m_kitUi.getPoliceReguliere().dessinerTexteDroite(
                m_fenetre,
                ipLocaleStr,
                droiteContenu - 18.0f,
                posYTexte,
                1.8f,
                sf::Color(145, 225, 255)
            );

            m_zonesClicSalon.push_back(zoneLigne);
            posY += hauteurLigne + espacementLigne;
        }

        {
            bool estSel = (m_indexSelectionSalon == 1);
            bool estSurvol = (m_indexSurvolSalon == 1);
            sf::FloatRect zoneLigne(gaucheContenu, posY, largeurContenu, hauteurLigne);
            m_kitUi.dessinerLigneOption(m_fenetre, zoneLigne, estSel, estSurvol, 2.0f);

            float posYTexte = posY + (hauteurLigne - 14.0f * 1.85f) * 0.5f;
            m_kitUi.getPoliceReguliere().dessinerTexte(
                m_fenetre,
                (estSel ? "> " : "  ") + std::string("2. Rejoindre une partie"),
                gaucheContenu + 16.0f,
                posYTexte,
                1.85f,
                estSel ? sf::Color(255, 240, 165) : sf::Color(220, 226, 240)
            );

            m_zoneChampIpSalon = m_kitUi.dessinerChampTexte(
                m_fenetre,
                droiteContenu - 16.0f,
                posY + hauteurLigne * 0.5f,
                235.0f,
                32.0f,
                m_ipSaisieSalon,
                m_saisieIpActive,
                false,
                false,
                m_horlogeUiSec,
                2.0f
            );

            m_kitUi.getPolicePetite().dessinerTexteDroite(
                m_fenetre,
                m_saisieIpActive ? "Entrée : valider IP" : "IP Hôte (Tab/Clic) :",
                m_zoneChampIpSalon.left - 12.0f,
                posY + (hauteurLigne - 11.0f * 1.75f) * 0.5f,
                1.75f,
                m_saisieIpActive ? sf::Color(150, 240, 255) : sf::Color(175, 190, 215)
            );

            m_zonesClicSalon.push_back(zoneLigne);
            posY += hauteurLigne + espacementLigne;
        }

        {
            bool estSel = (m_indexSelectionSalon == 2);
            bool estSurvol = (m_indexSurvolSalon == 2);
            sf::FloatRect zoneLigne(gaucheContenu, posY, largeurContenu, hauteurLigne);
            m_kitUi.dessinerLigneOption(m_fenetre, zoneLigne, estSel, estSurvol, 2.0f);

            float posYTexte = posY + (hauteurLigne - 14.0f * 1.85f) * 0.5f;
            m_kitUi.getPoliceReguliere().dessinerTexte(
                m_fenetre,
                (estSel ? "> " : "  ") + std::string("3. Mon Combattant"),
                gaucheContenu + 16.0f,
                posYTexte,
                1.85f,
                estSel ? sf::Color(255, 240, 165) : sf::Color(220, 226, 240)
            );

            std::string valeurCombattant = "< " + getLibelleCombattantReseau(monCombattant) + " >  (vs " + getLibelleCombattantReseau(autreCombattant) + ")";
            m_kitUi.getPoliceReguliere().dessinerTexteDroite(
                m_fenetre,
                valeurCombattant,
                droiteContenu - 18.0f,
                posYTexte,
                1.75f,
                estSel ? sf::Color(150, 235, 255) : sf::Color(190, 205, 230)
            );

            m_zonesClicSalon.push_back(zoneLigne);
            posY += hauteurLigne + espacementLigne;
        }

        {
            bool estSel = (m_indexSelectionSalon == 3);
            bool estSurvol = (m_indexSurvolSalon == 3);
            sf::FloatRect zoneLigne(gaucheContenu, posY, largeurContenu, hauteurLigne);
            m_kitUi.dessinerLigneOption(m_fenetre, zoneLigne, estSel, estSurvol, 2.0f);

            float posYTexte = posY + (hauteurLigne - 14.0f * 1.85f) * 0.5f;
            m_kitUi.getPoliceReguliere().dessinerTexte(
                m_fenetre,
                (estSel ? "> " : "  ") + std::string("4. Minions Aléatoires"),
                gaucheContenu + 16.0f,
                posYTexte,
                1.85f,
                estSel ? sf::Color(255, 240, 165) : sf::Color(220, 226, 240)
            );

            std::string valeurMinions = "Moi [" + getLibelleMinionCourt(monMinion) + "]  vs  Adversaire [" + getLibelleMinionCourt(autreMinion) + "]";
            m_kitUi.getPoliceReguliere().dessinerTexteDroite(
                m_fenetre,
                valeurMinions,
                droiteContenu - 18.0f,
                posYTexte,
                1.8f,
                estSel ? sf::Color(150, 235, 255) : sf::Color(190, 205, 230)
            );

            m_zonesClicSalon.push_back(zoneLigne);
            posY += hauteurLigne + espacementLigne;
        }

        {
            bool estSel = (m_indexSelectionSalon == 4);
            bool estSurvol = (m_indexSurvolSalon == 4);
            sf::FloatRect zoneLigne(gaucheContenu, posY, largeurContenu, hauteurLigne);
            m_kitUi.dessinerLigneOption(m_fenetre, zoneLigne, estSel, estSurvol, 2.0f);

            float posYTexte = posY + (hauteurLigne - 14.0f * 1.85f) * 0.5f;
            m_kitUi.getPoliceReguliere().dessinerTexte(
                m_fenetre,
                (estSel ? "> " : "  ") + std::string("5. Max Minions à l'écran"),
                gaucheContenu + 16.0f,
                posYTexte,
                1.85f,
                estSel ? sf::Color(255, 240, 165) : sf::Color(220, 226, 240)
            );

            bool survolMoins = estSurvol && m_zonesStepperSalonMaxEcran.zoneMoins.contains(m_posSourisSalon);
            bool survolPlus = estSurvol && m_zonesStepperSalonMaxEcran.zonePlus.contains(m_posSourisSalon);

            m_zonesStepperSalonMaxEcran = m_kitUi.dessinerStepper(
                m_fenetre,
                droiteContenu - 18.0f,
                posY + hauteurLigne * 0.5f,
                m_gameplay.maxMinionsEcran,
                AppConstants::MIN_MINIONS_SIMULTANES,
                AppConstants::MAX_MINIONS_SIMULTANES_CONFIG,
                survolMoins,
                survolPlus,
                m_clicMaintenuSalon && survolMoins,
                m_clicMaintenuSalon && survolPlus,
                2.2f
            );

            m_zonesClicSalon.push_back(zoneLigne);
            posY += hauteurLigne + espacementLigne;
        }

        {
            bool estSel = (m_indexSelectionSalon == 5);
            bool estSurvol = (m_indexSurvolSalon == 5);
            sf::FloatRect zoneLigne(gaucheContenu, posY, largeurContenu, hauteurLigne);
            m_kitUi.dessinerLigneOption(m_fenetre, zoneLigne, estSel, estSurvol, 2.0f);

            float posYTexte = posY + (hauteurLigne - 14.0f * 1.85f) * 0.5f;
            m_kitUi.getPoliceReguliere().dessinerTexte(
                m_fenetre,
                (estSel ? "> " : "  ") + std::string("6. Max Minions / manche"),
                gaucheContenu + 16.0f,
                posYTexte,
                1.85f,
                estSel ? sf::Color(255, 240, 165) : sf::Color(220, 226, 240)
            );

            bool survolMoins = estSurvol && m_zonesStepperSalonMaxManche.zoneMoins.contains(m_posSourisSalon);
            bool survolPlus = estSurvol && m_zonesStepperSalonMaxManche.zonePlus.contains(m_posSourisSalon);

            m_zonesStepperSalonMaxManche = m_kitUi.dessinerStepper(
                m_fenetre,
                droiteContenu - 18.0f,
                posY + hauteurLigne * 0.5f,
                m_gameplay.maxInvocationsManche,
                AppConstants::MIN_INVOCATIONS_MANCHE,
                AppConstants::MAX_INVOCATIONS_MANCHE,
                survolMoins,
                survolPlus,
                m_clicMaintenuSalon && survolMoins,
                m_clicMaintenuSalon && survolPlus,
                2.2f
            );

            m_zonesClicSalon.push_back(zoneLigne);
            posY += hauteurLigne + espacementLigne;
        }

        posY += 4.0f;

        {
            bool estSel = (m_indexSelectionSalon == 6);
            bool estSurvol = (m_indexSurvolSalon == 6);
            bool pret = (m_reseau.getRole() == RoleReseauJcj::Hote && m_reseau.estPairConnecte());
            sf::FloatRect zoneBtnLancer(centreX - 310.0f, posY, 620.0f, 44.0f);

            EtatBoutonPierre etatBtn = EtatBoutonPierre::Normal;
            if (!pret && estClient) etatBtn = EtatBoutonPierre::Disabled;
            else if (estSel && m_clicMaintenuSalon && estSurvol) etatBtn = EtatBoutonPierre::Pressed;
            else if (estSurvol && !estSel) etatBtn = EtatBoutonPierre::Hover;
            else if (estSel) etatBtn = EtatBoutonPierre::Focused;

            std::string libelleLancer = estClient
                ? "EN ATTENTE DU LANCEMENT PAR L'HÔTE..."
                : "LANCER LE MATCH JCJ EN LIGNE (BEST OF 3)";
            if (estSel && !estClient) {
                libelleLancer = "> " + libelleLancer + " <";
            }

            m_kitUi.dessinerBoutonLarge(
                m_fenetre,
                zoneBtnLancer,
                libelleLancer,
                etatBtn,
                3.0f,
                1.30f,
                pret ? sf::Color(175, 255, 200) : sf::Color::White
            );
            m_zonesClicSalon.push_back(zoneBtnLancer);
            posY += 50.0f;
        }

        {
            bool estSel = (m_indexSelectionSalon == 7);
            bool estSurvol = (m_indexSurvolSalon == 7);
            sf::FloatRect zoneBtnRetour(centreX - 240.0f, posY, 480.0f, 38.0f);

            EtatBoutonPierre etatBtn = EtatBoutonPierre::Normal;
            if (estSel && m_clicMaintenuSalon && estSurvol) etatBtn = EtatBoutonPierre::Pressed;
            else if (estSurvol && !estSel) etatBtn = EtatBoutonPierre::Hover;
            else if (estSel) etatBtn = EtatBoutonPierre::Focused;

            std::string libelleRetour = estSel ? "> QUITTER LE SALON ET REVENIR À L'ACCUEIL <" : "QUITTER LE SALON ET REVENIR À L'ACCUEIL";
            m_kitUi.dessinerBoutonLarge(
                m_fenetre,
                zoneBtnRetour,
                libelleRetour,
                etatBtn,
                2.5f,
                1.12f
            );
            m_zonesClicSalon.push_back(zoneBtnRetour);
        }

        const sf::FloatRect zonePied(centreX - 390.0f, 616.0f, 780.0f, 36.0f);
        m_kitUi.dessinerPanneauEncastre(m_fenetre, zonePied, 2.0f);
        m_kitUi.getPolicePetite().dessinerTexteCentre(
            m_fenetre,
            "Haut/Bas : Naviguer | Gauche/Droite : Changer | Tab : Saisir IP | Entrée : Valider | Échap : Accueil",
            centreX,
            628.0f,
            1.85f,
            sf::Color(180, 195, 220)
        );
        return;
    }

    sf::RectangleShape panneau(sf::Vector2f(840.0f, 560.0f));
    panneau.setPosition(
        (static_cast<float>(AppConstants::LARGEUR_FENETRE) - 840.0f) / 2.0f,
        74.0f
    );
    panneau.setFillColor(sf::Color(16, 18, 28, 244));
    panneau.setOutlineThickness(2.0f);
    panneau.setOutlineColor(sf::Color(95, 195, 255));
    m_fenetre.draw(panneau);

    float gaucheContenu = panneau.getPosition().x + 40.0f;
    float largeurContenu = panneau.getSize().x - 80.0f;

    sf::Text titre;
    titre.setFont(m_policeHud);
    titre.setCharacterSize(27);
    titre.setStyle(sf::Text::Bold);
    titre.setFillColor(sf::Color(145, 220, 255));
    titre.setString("SALON EN LIGNE JCJ  -  IP DIRECTE (8 COMBATTANTS SANS DOUBLON)");
    titre.setPosition(gaucheContenu, panneau.getPosition().y + 18.0f);
    m_fenetre.draw(titre);

    sf::Text statutReseau;
    statutReseau.setFont(m_policeHud);
    statutReseau.setCharacterSize(15);
    statutReseau.setFillColor(m_reseau.estPairConnecte() ? sf::Color(140, 255, 165) : sf::Color(255, 215, 125));
    statutReseau.setString("Statut : " + m_reseau.getDernierStatut() + "  |  " + m_messageNotificationSalon);
    statutReseau.setPosition(gaucheContenu, panneau.getPosition().y + 52.0f);
    m_fenetre.draw(statutReseau);

    bool estClient = (m_reseau.getRole() == RoleReseauJcj::Client);
    ProtocoleReseau::TypeCombattantReseau monCombattant = estClient ? m_combattantClientReseau : m_combattantHoteReseau;
    ProtocoleReseau::TypeCombattantReseau autreCombattant = estClient ? m_combattantHoteReseau : m_combattantClientReseau;
    TypeMinionAssignation monMinion = estClient ? m_minionClientReseau : m_minionHoteReseau;
    TypeMinionAssignation autreMinion = estClient ? m_minionHoteReseau : m_minionClientReseau;

    std::string ipAffichee = m_saisieIpActive ? (m_ipSaisieSalon + "_") : m_ipSaisieSalon;

    std::vector<std::string> lignes = {
        "1. CREER UNE PARTIE (HOTE)  [IP Locale : " + GestionnaireReseau::getAdresseLocale() + ":" + std::to_string(m_portSaisiSalon) + "]",
        "2. REJOINDRE UNE PARTIE     [IP Hote : " + ipAffichee + "  (Tab/Clic pour editer)]",
        "3. Mon Combattant           : < " + getLibelleCombattantReseau(monCombattant) + " >  (Adversaire : " + getLibelleCombattantReseau(autreCombattant) + ")",
        "4. Minions Aleatoires       : Moi [" + getLibelleMinionCourt(monMinion) + "]  vs  Adversaire [" + getLibelleMinionCourt(autreMinion) + "]  (Sans doublon)",
        "5. Max Minions a l'ecran    : < " + std::to_string(m_gameplay.maxMinionsEcran) + " simultane(s) >",
        "6. Max Minions / manche     : < " + std::to_string(m_gameplay.maxInvocationsManche) + " par manche >",
        estClient ? "7. EN ATTENTE DU LANCEMENT PAR L'HOTE..." : "7. LANCER LE MATCH JCJ EN LIGNE (BEST OF 3)",
        "< Quitter le salon et revenir a l'accueil"
    };

    m_zonesClicSalon.clear();
    float posY = panneau.getPosition().y + 88.0f;
    float hauteurLigne = 44.0f;

    for (std::size_t i = 0; i < lignes.size(); ++i) {
        bool estSel = (i == m_indexSelectionSalon);
        bool estBoutonLancer = (i == 6);

        sf::RectangleShape fond(sf::Vector2f(largeurContenu, hauteurLigne - 4.0f));
        fond.setPosition(gaucheContenu, posY);

        if (estBoutonLancer) {
            bool pret = (m_reseau.getRole() == RoleReseauJcj::Hote && m_reseau.estPairConnecte());
            fond.setFillColor(pret ? sf::Color(48, 125, 82, 235) : sf::Color(35, 45, 62, 200));
            fond.setOutlineThickness(estSel ? 2.0f : 1.2f);
            fond.setOutlineColor(pret ? sf::Color(150, 255, 175) : sf::Color(110, 125, 150));
        }
        else if (estSel) {
            fond.setFillColor(sf::Color(50, 78, 122, 230));
            fond.setOutlineThickness(1.5f);
            fond.setOutlineColor(sf::Color(145, 220, 255));
        }
        else {
            fond.setFillColor(sf::Color(26, 30, 44, 180));
        }
        m_fenetre.draw(fond);

        sf::Text txt;
        txt.setFont(m_policeHud);
        txt.setCharacterSize(16);
        txt.setFillColor(estSel ? sf::Color(255, 245, 175) : sf::Color(220, 225, 235));
        txt.setString((estSel ? "> " : "  ") + lignes[i]);
        txt.setPosition(gaucheContenu + 14.0f, posY + 10.0f);
        m_fenetre.draw(txt);

        m_zonesClicSalon.push_back(fond.getGlobalBounds());
        posY += hauteurLigne;
    }

    sf::Text aide;
    aide.setFont(m_policeHud);
    aide.setCharacterSize(14);
    aide.setFillColor(sf::Color(165, 180, 200));
    aide.setString("Haut/Bas : Naviguer | Gauche/Droite : Changer combattant | Tab : Saisir IP | Entree : Valider | Echap : Accueil");
    aide.setPosition(gaucheContenu, panneau.getPosition().y + panneau.getSize().y - 28.0f);
    m_fenetre.draw(aide);
}

ProtocoleReseau::PaquetEntreesClient Jeu::capturerEntreesLocalesPourClient() {
    ProtocoleReseau::PaquetEntreesClient pkt;
    pkt.sequence = ++m_sequenceEntreesClient;

    if (!m_fenetre.hasFocus()) {
        return pkt;
    }

    pkt.gauche = sf::Keyboard::isKeyPressed(sf::Keyboard::Left) || sf::Keyboard::isKeyPressed(sf::Keyboard::A) || m_manette.estGaucheMaintenu();
    pkt.droite = sf::Keyboard::isKeyPressed(sf::Keyboard::Right) || sf::Keyboard::isKeyPressed(sf::Keyboard::D) || m_manette.estDroiteMaintenu();
    pkt.haut = sf::Keyboard::isKeyPressed(sf::Keyboard::Up) || sf::Keyboard::isKeyPressed(sf::Keyboard::W) || m_manette.estHautMaintenu();
    pkt.bas = sf::Keyboard::isKeyPressed(sf::Keyboard::Down) || sf::Keyboard::isKeyPressed(sf::Keyboard::S) || m_manette.estBasMaintenu();
    pkt.courir = sf::Keyboard::isKeyPressed(sf::Keyboard::LShift) || sf::Keyboard::isKeyPressed(sf::Keyboard::RShift) || m_manette.estCourseMaintenue();
    pkt.sauterPresse = sf::Keyboard::isKeyPressed(sf::Keyboard::Space) || sf::Keyboard::isKeyPressed(sf::Keyboard::Up) || sf::Keyboard::isKeyPressed(sf::Keyboard::W) ||
        (m_manette.estConnectee() && sf::Joystick::isButtonPressed(m_manette.getJoystickId(), m_manette.getBoutonPourAction(ActionManette::Sauter)));
    pkt.esquivePresse = sf::Keyboard::isKeyPressed(sf::Keyboard::E) || sf::Keyboard::isKeyPressed(sf::Keyboard::LControl) ||
        (m_manette.estConnectee() && sf::Joystick::isButtonPressed(m_manette.getJoystickId(), m_manette.getBoutonPourAction(ActionManette::Roulade)));
    pkt.gardeMaintenue = sf::Keyboard::isKeyPressed(sf::Keyboard::C) || sf::Mouse::isButtonPressed(sf::Mouse::Right) || m_manette.estGardeMaintenue();
    pkt.attaque1Presse = sf::Keyboard::isKeyPressed(sf::Keyboard::J) || sf::Keyboard::isKeyPressed(sf::Keyboard::Num1) || sf::Keyboard::isKeyPressed(sf::Keyboard::Numpad1) ||
        (m_manette.estConnectee() && sf::Joystick::isButtonPressed(m_manette.getJoystickId(), m_manette.getBoutonPourAction(ActionManette::Attaque1)));
    pkt.attaque2Presse = sf::Keyboard::isKeyPressed(sf::Keyboard::K) || sf::Keyboard::isKeyPressed(sf::Keyboard::Num2) || sf::Keyboard::isKeyPressed(sf::Keyboard::Numpad2) ||
        (m_manette.estConnectee() && sf::Joystick::isButtonPressed(m_manette.getJoystickId(), m_manette.getBoutonPourAction(ActionManette::Attaque2)));
    pkt.attaque3Presse = sf::Keyboard::isKeyPressed(sf::Keyboard::L) || sf::Keyboard::isKeyPressed(sf::Keyboard::Num3) || sf::Keyboard::isKeyPressed(sf::Keyboard::Numpad3) ||
        (m_manette.estConnectee() && sf::Joystick::isButtonPressed(m_manette.getJoystickId(), m_manette.getBoutonPourAction(ActionManette::Attaque3)));
    pkt.invoquerMinionPresse = sf::Keyboard::isKeyPressed(sf::Keyboard::B) ||
        (m_manette.estConnectee() && sf::Joystick::isButtonPressed(m_manette.getJoystickId(), m_manette.getBoutonPourAction(ActionManette::SubirDegatTest)));
    return pkt;
}

ProtocoleReseau::SnapshotEtatJeu Jeu::construireSnapshotHote() {
    ProtocoleReseau::SnapshotEtatJeu snap;
    snap.tick = ++m_tickReseau;
    snap.etatMatch = m_etatMatch;
    snap.enPauseHote = m_enPauseReseauHote;
    snap.mancheActuelle = m_mancheActuelle;
    snap.victoiresHote = m_victoiresHero;
    snap.victoiresClient = m_victoiresAdversaire;
    snap.minionHote = m_minionHoteReseau;
    snap.minionClient = m_minionClientReseau;
    snap.invocationsRestantesHote = std::max(0, m_gameplay.maxInvocationsManche - m_invocationsHoteReseau);
    snap.invocationsRestantesClient = std::max(0, m_gameplay.maxInvocationsManche - m_invocationsClientReseau);
    snap.typeArene = m_decor.getTypeAreneActive();

    snap.combattantHote.type = m_combattantHoteReseau;
    snap.combattantHote.position = sf::Vector2f(m_heroCourant->getPositionX(), m_heroCourant->getPositionY());
    snap.combattantHote.velocite = m_heroCourant->getVelocite();
    snap.combattantHote.regardeADroite = m_heroCourant->getRegardeADroite();
    snap.combattantHote.estAuSol = m_heroCourant->getEstAuSol();
    snap.combattantHote.surPlateforme = m_heroCourant->estSurPlateforme();
    snap.combattantHote.indexEtatAnim = static_cast<int>(m_heroCourant->getEtat());
    snap.combattantHote.pointsDeVie = m_heroCourant->getPointsDeVie();
    snap.combattantHote.pointsDeVieMax = m_heroCourant->getPointsDeVieMax();
    snap.combattantHote.endurance = m_heroCourant->getEndurance();
    snap.combattantHote.enduranceMax = m_heroCourant->getEnduranceMax();
    snap.combattantHote.estMort = m_heroCourant->estMort();
    snap.combattantHote.estEtourdi = m_heroCourant->estEtourdi();
    snap.combattantHote.estEnGarde = m_heroCourant->estEnGardeActive();
    snap.combattantHote.estEnRoulade = m_heroCourant->estEnRoulade();

    snap.combattantClient.type = m_combattantClientReseau;
    snap.combattantClient.position = sf::Vector2f(m_adversaireCourant->getPositionX(), m_adversaireCourant->getPositionY());
    snap.combattantClient.velocite = m_adversaireCourant->getVelocite();
    snap.combattantClient.regardeADroite = m_adversaireCourant->getRegardeADroite();
    snap.combattantClient.pointsDeVie = m_adversaireCourant->getPointsDeVie();
    snap.combattantClient.pointsDeVieMax = m_adversaireCourant->getPointsDeVieMax();
    snap.combattantClient.estMort = m_adversaireCourant->estMort();
    snap.combattantClient.estEtourdi = m_adversaireCourant->estEtourdi();
    snap.combattantClient.champMagnetiqueActif = m_adversaireCourant->estChampMagnetiqueActif();

    for (const auto& p : m_projectiles) {
        if (!p.estDetruit()) {
            ProtocoleReseau::EtatProjectileReseau ep;
            ep.position = p.getPosition();
            ep.direction = p.getDirection();
            ep.typeProjectile = p.getType();
            ep.enExplosion = p.estEnExplosion();
            ep.indexPlan = p.getIndexPlan();
            snap.projectiles.push_back(ep);
        }
    }

    if (m_chauveSouris.estActive()) {
        ProtocoleReseau::EtatMinionReseau em;
        em.espece = TypeMinionAssignation::ChauveSouris;
        em.appartientAuClient = (m_minionClientReseau == TypeMinionAssignation::ChauveSouris);
        em.actif = true;
        em.position = m_chauveSouris.getPosition();
        em.pointsDeVie = m_chauveSouris.getPointsDeVie();
        em.pointsDeVieMax = m_chauveSouris.getPointsDeVieMax();
        snap.minions.push_back(em);
    }

    for (const auto& s : m_slimes) {
        if (s && !s->estTermine()) {
            ProtocoleReseau::EtatMinionReseau em;
            em.espece = TypeMinionAssignation::Slime;
            em.appartientAuClient = (m_minionClientReseau == TypeMinionAssignation::Slime);
            em.actif = s->estVivant();
            em.position = s->getPosition();
            em.regardeADroite = s->getRegardeADroite();
            em.indexEtat = s->getIndexEtatReseau();
            em.pointsDeVie = s->getPointsDeVie();
            em.pointsDeVieMax = s->getPointsDeVieMax();
            snap.minions.push_back(em);
        }
    }

    for (const auto& r : m_rats) {
        if (r && !r->estTermine()) {
            ProtocoleReseau::EtatMinionReseau em;
            em.espece = TypeMinionAssignation::Rat;
            em.appartientAuClient = (m_minionClientReseau == TypeMinionAssignation::Rat);
            em.actif = r->estVivant();
            em.position = r->getPosition();
            em.regardeADroite = r->getRegardeADroite();
            em.indexEtat = r->getIndexEtatReseau();
            em.pointsDeVie = r->getPointsDeVie();
            em.pointsDeVieMax = r->getPointsDeVieMax();
            snap.minions.push_back(em);
        }
    }

    for (const auto& m : m_mimics) {
        if (m && !m->estTermine()) {
            ProtocoleReseau::EtatMinionReseau em;
            em.espece = TypeMinionAssignation::Mimic;
            em.appartientAuClient = (m_minionClientReseau == TypeMinionAssignation::Mimic);
            em.actif = m->estVivant();
            em.position = m->getPosition();
            em.regardeADroite = m->getRegardeADroite();
            em.indexEtat = m->getIndexEtatReseau();
            em.drapeauSecondaire = m->utiliseAttaque2Reseau();
            em.pointsDeVie = m->getPointsDeVie();
            em.pointsDeVieMax = m->getPointsDeVieMax();
            snap.minions.push_back(em);
        }
    }

    for (const auto& sq : m_squelettes) {
        if (sq && !sq->estTermine()) {
            ProtocoleReseau::EtatMinionReseau em;
            em.espece = TypeMinionAssignation::Squelette;
            em.appartientAuClient = true;
            em.actif = sq->estVivant();
            em.position = sq->getPosition();
            em.regardeADroite = sq->getRegardeADroite();
            em.indexEtat = sq->getIndexEtatReseau();
            em.pointsDeVie = sq->getPointsDeVie();
            em.pointsDeVieMax = sq->getPointsDeVieMax();
            snap.minions.push_back(em);
        }
    }

    snap.evenements = m_evenementsVisuelsTick;
    m_evenementsVisuelsTick.clear();
    return snap;
}


void Jeu::appliquerSnapshotClient(const ProtocoleReseau::SnapshotEtatJeu& snapshot) {
    m_dernierSnapshotRecu = snapshot;
    m_aSnapshotClientValide = true;
    m_enPauseReseauHote = snapshot.enPauseHote;
    m_mancheActuelle = snapshot.mancheActuelle;
    m_victoiresHero = snapshot.victoiresHote;
    m_victoiresAdversaire = snapshot.victoiresClient;
    m_minionHoteReseau = snapshot.minionHote;
    m_minionClientReseau = snapshot.minionClient;
    m_invocationsHoteReseau = std::max(0, m_gameplay.maxInvocationsManche - snapshot.invocationsRestantesHote);
    m_invocationsClientReseau = std::max(0, m_gameplay.maxInvocationsManche - snapshot.invocationsRestantesClient);
    m_combattantHoteReseau = snapshot.combattantHote.type;
    m_combattantClientReseau = snapshot.combattantClient.type;

    if (m_decor.getTypeAreneActive() != snapshot.typeArene) {
        m_decor.chargerArene(snapshot.typeArene);
    }

    if (ProtocoleReseau::estCombattantHeros(m_combattantHoteReseau)) {
        selectionnerHeros(ProtocoleReseau::decoderVersHeros(m_combattantHoteReseau));
    }
    if (!ProtocoleReseau::estCombattantHeros(m_combattantClientReseau)) {
        selectionnerAdversaire(ProtocoleReseau::decoderVersAdversaire(m_combattantClientReseau));
    }

    if (m_heroCourant) {
        m_heroCourant->appliquerEtatReseau(
            snapshot.combattantHote.position,
            snapshot.combattantHote.velocite,
            snapshot.combattantHote.regardeADroite,
            snapshot.combattantHote.estAuSol,
            snapshot.combattantHote.surPlateforme,
            snapshot.combattantHote.indexEtatAnim,
            snapshot.combattantHote.pointsDeVie,
            snapshot.combattantHote.pointsDeVieMax,
            snapshot.combattantHote.endurance,
            snapshot.combattantHote.enduranceMax,
            ProtocoleReseau::INTERVALLE_ENVOI_UDP_SEC
        );
    }

    if (m_adversaireCourant) {
        m_adversaireCourant->appliquerEtatReseau(
            snapshot.combattantClient.position,
            snapshot.combattantClient.velocite,
            snapshot.combattantClient.regardeADroite,
            snapshot.combattantClient.pointsDeVie,
            snapshot.combattantClient.pointsDeVieMax,
            ProtocoleReseau::INTERVALLE_ENVOI_UDP_SEC
        );
    }

    m_projectiles.clear();
    for (const auto& ep : snapshot.projectiles) {
        Projectile p;
        if (p.initialiser(ep.position, ep.direction, ep.typeProjectile)) {
            p.appliquerEtatReseau(ep.position, ep.direction, ep.enExplosion);
            m_projectiles.push_back(std::move(p));
        }
    }

    std::size_t idxSlime = 0;
    std::size_t idxRat = 0;
    std::size_t idxMimic = 0;
    std::size_t idxSquelette = 0;

    for (const auto& em : snapshot.minions) {
        if (em.espece == TypeMinionAssignation::Slime) {
            if (idxSlime >= m_slimes.size()) {
                auto s = std::make_unique<Slime>();
                if (s->initialiser(&m_policeHud)) {
                    m_slimes.push_back(std::move(s));
                }
            }
            if (idxSlime < m_slimes.size() && m_slimes[idxSlime]) {
                m_slimes[idxSlime]->appliquerEtatReseau(
                    em.position, em.regardeADroite, em.indexEtat,
                    em.pointsDeVie, em.pointsDeVieMax,
                    ProtocoleReseau::INTERVALLE_ENVOI_UDP_SEC
                );
                idxSlime++;
            }
        }
        else if (em.espece == TypeMinionAssignation::Rat) {
            if (idxRat >= m_rats.size()) {
                auto r = std::make_unique<Rat>();
                if (r->initialiser(&m_policeHud)) {
                    m_rats.push_back(std::move(r));
                }
            }
            if (idxRat < m_rats.size() && m_rats[idxRat]) {
                m_rats[idxRat]->appliquerEtatReseau(
                    em.position, em.regardeADroite, em.indexEtat,
                    em.pointsDeVie, em.pointsDeVieMax,
                    ProtocoleReseau::INTERVALLE_ENVOI_UDP_SEC
                );
                idxRat++;
            }
        }
        else if (em.espece == TypeMinionAssignation::Mimic) {
            if (idxMimic >= m_mimics.size()) {
                auto m = std::make_unique<Mimic>();
                if (m->initialiser(&m_policeHud)) {
                    m_mimics.push_back(std::move(m));
                }
            }
            if (idxMimic < m_mimics.size() && m_mimics[idxMimic]) {
                m_mimics[idxMimic]->appliquerEtatReseau(
                    em.position, em.regardeADroite, em.indexEtat, em.drapeauSecondaire,
                    em.pointsDeVie, em.pointsDeVieMax,
                    ProtocoleReseau::INTERVALLE_ENVOI_UDP_SEC
                );
                idxMimic++;
            }
        }
        else if (em.espece == TypeMinionAssignation::Squelette) {
            if (idxSquelette >= m_squelettes.size()) {
                auto sq = std::make_unique<Squelette>();
                if (sq->initialiser(&m_policeHud)) {
                    m_squelettes.push_back(std::move(sq));
                }
            }
            if (idxSquelette < m_squelettes.size() && m_squelettes[idxSquelette]) {
                m_squelettes[idxSquelette]->appliquerEtatReseau(
                    em.position, em.regardeADroite, em.indexEtat,
                    em.pointsDeVie, em.pointsDeVieMax,
                    ProtocoleReseau::INTERVALLE_ENVOI_UDP_SEC
                );
                idxSquelette++;
            }
        }
    }

    m_slimes.resize(idxSlime);
    m_rats.resize(idxRat);
    m_mimics.resize(idxMimic);
    m_squelettes.resize(idxSquelette);

    for (const auto& ev : snapshot.evenements) {
        if (ev.jouerSon) {
            m_audio.jouerSon(ev.idSon, ev.pitchSon);
        }
        if (ev.emettreParticules) {
            m_particules.emettre(ev.positionParticules, ev.typeParticule, ev.directionParticule);
        }
    }

    mettreAJourScoreHud();
}



void Jeu::synchroniserReseau(float dt) {
    if (!m_reseau.estActif()) {
        return;
    }

    m_reseau.mettreAJourReseau(dt);

    if (m_reseau.aDeconnexionRecente()) {
        m_reseau.consommerDeconnexionRecente();
        m_menuPause.fermer();
        m_ecransMatch.fermerTout();
        m_enPauseReseauHote = false;
        m_messageNotificationSalon = m_reseau.getDernierStatut();
        m_etatMatch = EtatMatch::SalonEnLigne;
        return;
    }

    EvenementTcpRecu evtTcp;
    while (m_reseau.recupererProchainEvenementTcp(evtTcp)) {
        switch (evtTcp.type) {
        case ProtocoleReseau::TypeMessageTcp::BonjourSalon:
            m_messageNotificationSalon = "Les 2 joueurs sont dans le salon !";
            if (m_reseau.getRole() == RoleReseauJcj::Hote) {
                m_reseau.envoyerSelectionCombattant(m_combattantHoteReseau);
                m_reseau.envoyerAttributionMinions(
                    m_minionHoteReseau,
                    m_minionClientReseau,
                    m_gameplay.maxMinionsEcran,
                    m_gameplay.maxInvocationsManche
                );
            }
            break;

        case ProtocoleReseau::TypeMessageTcp::SelectionCombattant:
            if (m_reseau.getRole() == RoleReseauJcj::Hote) {
                if (evtTcp.combattant != m_combattantHoteReseau) {
                    m_combattantClientReseau = evtTcp.combattant;
                }
                else {
                    ajusterOptionSalonEnLigne(1);
                }
            }
            else if (m_reseau.getRole() == RoleReseauJcj::Client) {
                m_combattantHoteReseau = evtTcp.combattant;
                if (m_combattantClientReseau == m_combattantHoteReseau) {
                    ajusterOptionSalonEnLigne(1);
                }
            }
            break;

        case ProtocoleReseau::TypeMessageTcp::AttributionMinions:
            m_minionHoteReseau = evtTcp.minionHote;
            m_minionClientReseau = evtTcp.minionClient;
            m_gameplay.maxMinionsEcran = evtTcp.maxMinionsEcran;
            m_gameplay.maxInvocationsManche = evtTcp.maxInvocationsManche;
            break;

        case ProtocoleReseau::TypeMessageTcp::DemarrerMatch:
            demarrerMatchEnLigneAutoritaire();
            break;

        case ProtocoleReseau::TypeMessageTcp::EtatPauseHote:
            m_enPauseReseauHote = evtTcp.booleenEtat;
            break;

        case ProtocoleReseau::TypeMessageTcp::RetourSalon:
            m_menuPause.fermer();
            m_ecransMatch.fermerTout();
            m_enPauseReseauHote = false;
            m_etatMatch = EtatMatch::SalonEnLigne;
            break;

        case ProtocoleReseau::TypeMessageTcp::DeconnexionVolontaire:
            break;
        }
    }

    if (m_etatMatch == EtatMatch::EnCombat || m_etatMatch == EtatMatch::TransitionFinManche || m_etatMatch == EtatMatch::FinManche) {
        m_timerEnvoiReseau += dt;
        if (m_reseau.getRole() == RoleReseauJcj::Client) {
            if (m_timerEnvoiReseau >= ProtocoleReseau::INTERVALLE_ENVOI_UDP_SEC) {
                m_timerEnvoiReseau = 0.0f;
                ProtocoleReseau::PaquetEntreesClient pkt = capturerEntreesLocalesPourClient();
                m_reseau.envoyerEntreesClient(pkt);
            }
            ProtocoleReseau::SnapshotEtatJeu snap;
            if (m_reseau.recevoirDernierSnapshot(snap)) {
                appliquerSnapshotClient(snap);
            }
        }
        else if (m_reseau.getRole() == RoleReseauJcj::Hote) {
            ProtocoleReseau::PaquetEntreesClient entreesRecues;
            if (m_reseau.recevoirDernieresEntreesClient(entreesRecues)) {
                m_entreesClientPrecedentes = m_entreesClientCourantes;
                m_entreesClientCourantes = entreesRecues;

                if (m_entreesClientCourantes.invoquerMinionPresse && !m_entreesClientPrecedentes.invoquerMinionPresse && !m_adversaireCourant->estMort()) {
                    bool versDroite = (m_heroCourant->getPositionX() >= m_adversaireCourant->getPositionX());
                    sf::Vector2f posSpawn = calculerPositionInvocationDevantMaitre(
                        m_adversaireCourant->getPositionX(),
                        m_adversaireCourant->getPositionY(),
                        versDroite,
                        72.0f
                    );
                    if (invoquerMinionEnLignePourJoueur(true, posSpawn, versDroite)) {
                        mettreAJourScoreHud();
                    }
                }
            }

            if (m_timerEnvoiReseau >= ProtocoleReseau::INTERVALLE_ENVOI_UDP_SEC) {
                m_timerEnvoiReseau = 0.0f;
                ProtocoleReseau::SnapshotEtatJeu snap = construireSnapshotHote();
                m_reseau.envoyerSnapshot(snap);
            }
        }
    }
}

void Jeu::gererFinDeMancheSiNecessaire() {
    if (m_etatMatch != EtatMatch::EnCombat) {
        return;
    }

    bool ennemiMort = m_adversaireCourant->estMort();
    if (!m_heroCourant->estMort() && !ennemiMort) {
        return;
    }

    TypeAdversaire typeActif = m_adversaireCourant->getTypeAdversaire();

    if (ennemiMort) {
        m_chauveSouris.forcerChuteFinManche();
        for (auto& slime : m_slimes) {
            if (slime) {
                slime->tuerInstantane(&m_audio);
            }
        }
        for (auto& rat : m_rats) {
            if (rat) {
                rat->tuerInstantane(&m_audio);
            }
        }
        for (auto& mimic : m_mimics) {
            if (mimic) {
                mimic->tuerInstantane(&m_audio);
            }
        }
        for (auto& squelette : m_squelettes) {
            if (squelette) {
                squelette->tuerInstantane(&m_audio);
            }
        }
    }

    m_audio.jouerSon(IdSon::FinDuel);

    m_heroGagneDerniereManche = ennemiMort;
    if (m_heroGagneDerniereManche) {
        m_victoiresHero++;
        if (std::find(m_ennemisElimines.begin(), m_ennemisElimines.end(), typeActif) == m_ennemisElimines.end()) {
            m_ennemisElimines.push_back(typeActif);
        }
    }
    else {
        m_victoiresAdversaire++;
    }

    mettreAJourScoreHud();
    m_tempsTransitionFin = 0.0f;

    if (m_victoiresHero >= AppConstants::MANCHES_POUR_VICTOIRE || m_victoiresAdversaire >= AppConstants::MANCHES_POUR_VICTOIRE) {
        if (m_victoiresHero >= AppConstants::MANCHES_POUR_VICTOIRE) {
            EvenementTrophee evtMatch = m_trophees.enregistrerProgression(CategorieTrophee::VictoiresMatch, 1);
            sauvegarderConfiguration();
            if (evtMatch.palierDebloque) {
                m_audio.jouerSon(IdSon::TropheeDebloque);
            }
        }
        m_voileFonduFinMatch.setFillColor(sf::Color(6, 8, 14, 0));
        m_etatMatch = EtatMatch::FonduFinMatch;
    }
    else {
        m_etatMatch = EtatMatch::TransitionFinManche;
    }
}


void Jeu::demarrerNouveauMatch() {
    if (m_gameplay.modeJeu == ModeJeu::EnLigneJcJ) {
        if (m_reseau.getRole() == RoleReseauJcj::Hote) {
            tirerMinionsDistinctsEnLigne();
            m_reseau.envoyerAttributionMinions(
                m_minionHoteReseau,
                m_minionClientReseau,
                m_gameplay.maxMinionsEcran,
                m_gameplay.maxInvocationsManche
            );
            m_reseau.envoyerDemarrerMatch();
            demarrerMatchEnLigneAutoritaire();
        }
        return;
    }

    m_ecransMatch.fermerTout();
    m_victoiresHero = 0;
    m_victoiresAdversaire = 0;
    m_mancheActuelle = 1;
    m_invocationsMinionManche = 0;
    m_tempsTransitionFin = 0.0f;
    m_timerInvocationMinionAuto = DELAI_INITIAL_INVOCATION_BOSS;
    m_voileFonduFinMatch.setFillColor(sf::Color(6, 8, 14, 0));
    m_etatMatch = EtatMatch::EnCombat;

    appliquerArenePourManche(1);

    selectionnerHeros(m_gameplay.choixHeros);
    m_ennemisElimines.clear();
    selectionnerAdversaireDebutMatch();
    m_dernierAdversaireAffronte = m_adversaireCourant->getTypeAdversaire();
    resoudreAttributionMinionManche();

    m_projectiles.clear();
    m_slimes.clear();
    m_rats.clear();
    m_mimics.clear();
    m_squelettes.clear();
    m_particules.vider();
    for (auto& hero : m_heros) {
        hero->reinitialiserCombat();
    }
    for (auto& ennemi : m_ennemis) {
        ennemi->reinitialiserCombat();
    }
    m_chauveSouris.placerEnAttente();
    mettreAJourScoreHud();
    mettreAJourTexteHud();
}


void Jeu::demarrerMancheSuivante() {
    m_ecransMatch.fermerTout();
    m_mancheActuelle++;
    m_invocationsMinionManche = 0;
    m_invocationsHoteReseau = 0;
    m_invocationsClientReseau = 0;
    m_tempsTransitionFin = 0.0f;
    m_timerInvocationMinionAuto = DELAI_INITIAL_INVOCATION_BOSS;
    m_etatMatch = EtatMatch::EnCombat;

    appliquerArenePourManche(m_mancheActuelle);

    if (m_gameplay.modeJeu == ModeJeu::EnLigneJcJ) {
        if (m_reseau.getRole() == RoleReseauJcj::Hote) {
            tirerMinionsDistinctsEnLigne();
            m_reseau.envoyerAttributionMinions(
                m_minionHoteReseau,
                m_minionClientReseau,
                m_gameplay.maxMinionsEcran,
                m_gameplay.maxInvocationsManche
            );
        }
    }
    else {
        if (m_gameplay.modeJeu == ModeJeu::Solo && m_heroGagneDerniereManche) {
            choisirAdversaireAleatoire();
        }
        resoudreAttributionMinionManche();
    }

    m_projectiles.clear();
    m_slimes.clear();
    m_rats.clear();
    m_mimics.clear();
    m_squelettes.clear();
    m_particules.vider();
    m_heroCourant->reinitialiserCombat();
    for (auto& ennemi : m_ennemis) {
        ennemi->reinitialiserCombat();
    }
    m_chauveSouris.placerEnAttente();
    mettreAJourScoreHud();
    mettreAJourTexteHud();
}

void Jeu::retournerEcranTitre() {
    if (m_reseau.estActif()) {
        m_reseau.fermerConnexion(true);
    }
    m_enPauseReseauHote = false;
    m_ecransMatch.fermerTout();
    m_menuPause.fermer();
    m_victoiresHero = 0;
    m_victoiresAdversaire = 0;
    m_mancheActuelle = 1;
    m_invocationsMinionManche = 0;
    m_tempsTransitionFin = 0.0f;
    m_timerInvocationMinionAuto = DELAI_INITIAL_INVOCATION_BOSS;
    m_voileFonduFinMatch.setFillColor(sf::Color(6, 8, 14, 0));
    m_ennemisElimines.clear();
    if (m_decor.getTypeAreneActive() != TypeArene::RempartsCite) {
        m_decor.chargerArene(TypeArene::RempartsCite);
    }
    selectionnerHeros(m_gameplay.choixHeros);
    selectionnerAdversaire(TypeAdversaire::FireWorm);
    resoudreAttributionMinionManche();
    m_projectiles.clear();
    m_slimes.clear();
    m_rats.clear();
    m_mimics.clear();
    m_squelettes.clear();
    m_particules.vider();
    for (auto& hero : m_heros) {
        hero->reinitialiserCombat();
    }
    for (auto& ennemi : m_ennemis) {
        ennemi->reinitialiserCombat();
    }
    m_chauveSouris.placerEnAttente();
    mettreAJourScoreHud();
    mettreAJourTexteHud();
    m_etatMatch = EtatMatch::EcranTitre;
}

void Jeu::declencherFermetureDouce() {
    if (m_etatMatch == EtatMatch::EcranSortie) {
        return;
    }

    if (m_reseau.estActif()) {
        m_reseau.fermerConnexion(true);
    }

    sauvegarderConfiguration();
    m_menuPause.fermer();
    m_ecransMatch.fermerTout();

    bool ennemiMort = m_adversaireCourant->estMort();
    IssueSortieMatch issue = IssueSortieMatch::AucunResultat;
    if (m_victoiresHero > m_victoiresAdversaire) {
        issue = IssueSortieMatch::VictoireHero;
    }
    else if (m_victoiresAdversaire > m_victoiresHero) {
        issue = IssueSortieMatch::VictoireAdversaire;
    }
    else if (ennemiMort && !m_heroCourant->estMort()) {
        issue = IssueSortieMatch::VictoireHero;
    }
    else if (m_heroCourant->estMort() && !ennemiMort) {
        issue = IssueSortieMatch::VictoireAdversaire;
    }

    TypeAdversaire adversaireSortie = (m_etatMatch == EtatMatch::EcranTitre || m_etatMatch == EtatMatch::PreparationSolo || m_etatMatch == EtatMatch::Preparation1v1 || m_etatMatch == EtatMatch::SalonEnLigne)
        ? m_dernierAdversaireAffronte
        : m_adversaireCourant->getTypeAdversaire();

    m_etatMatch = EtatMatch::EcranSortie;
    m_ecranSortie.demarrer(issue, m_heroCourant->getTypeHeros(), adversaireSortie, m_audio.getVolumeMusique());
}



void Jeu::ouvrirPreparationSolo() {
    m_gameplay.modeJeu = ModeJeu::Solo;
    m_indexSelectionPreparation = 0;
    m_indexSurvolPreparation = -1;
    m_clicMaintenuPreparation = false;
    m_cooldownNavTitreManette = 0.18f;
    m_etatMatch = EtatMatch::PreparationSolo;
    selectionnerHeros(m_gameplay.choixHeros);
    sauvegarderConfiguration();
    m_audio.jouerSon(IdSon::ParadeBouclier);
}


sf::Vector2f Jeu::calculerPositionInvocationDevantMaitre(float maitreX, float maitreY, bool regardeADroite, float decalageDevant) const {
    float dir = regardeADroite ? 1.0f : -1.0f;
    float spawnX = maitreX + dir * decalageDevant;
    float spawnY = maitreY;
    float minX = 70.0f;
    float maxX = static_cast<float>(AppConstants::LARGEUR_FENETRE) - 70.0f;
    bool surPlateforme = false;

    // Si le maître est sur une plateforme, borner le minion sur cette même plateforme
    for (const auto& plat : m_decor.getPlateformes()) {
        if (std::abs(maitreY - plat.top) <= 8.0f &&
            maitreX >= plat.left - 10.0f && maitreX <= plat.left + plat.width + 10.0f) {
            minX = plat.left + 26.0f;
            maxX = plat.left + plat.width - 26.0f;
            spawnY = plat.top;
            surPlateforme = true;
            break;
        }
    }

    if (!surPlateforme) {
        spawnY = AppConstants::POSITION_SOL_Y;
    }

    if (minX <= maxX) {
        spawnX = std::clamp(spawnX, minX, maxX);
    }
    else {
        spawnX = (minX + maxX) * 0.5f;
    }

    // Éviter l'empilement dès l'apparition si un minion terrestre occupe déjà cette zone
    auto estPositionOccupee = [&](float testX) -> bool {
        const float seuilEspacement = 46.0f;
        for (const auto& s : m_slimes) {
            if (s && (s->estVivant() || s->estEnInvocation()) &&
                std::abs(s->getPosition().y - spawnY) <= 24.0f &&
                std::abs(s->getPosition().x - testX) < seuilEspacement) {
                return true;
            }
        }
        for (const auto& r : m_rats) {
            if (r && r->estVivant() &&
                std::abs(r->getPosition().y - spawnY) <= 24.0f &&
                std::abs(r->getPosition().x - testX) < seuilEspacement) {
                return true;
            }
        }
        for (const auto& m : m_mimics) {
            if (m && m->estVivant() &&
                std::abs(m->getPosition().y - spawnY) <= 24.0f &&
                std::abs(m->getPosition().x - testX) < seuilEspacement) {
                return true;
            }
        }
        for (const auto& sq : m_squelettes) {
            if (sq && (sq->estVivant() || sq->estEnInvocation()) &&
                std::abs(sq->getPosition().y - spawnY) <= 24.0f &&
                std::abs(sq->getPosition().x - testX) < seuilEspacement) {
                return true;
            }
        }
        return false;
        };

    const float decalagesTest[] = { 0.0f, 52.0f * dir, -52.0f * dir, 104.0f * dir, -104.0f * dir };
    for (float offset : decalagesTest) {
        float candidatX = (minX <= maxX) ? std::clamp(spawnX + offset, minX, maxX) : spawnX;
        if (!estPositionOccupee(candidatX)) {
            spawnX = candidatX;
            break;
        }
    }

    return sf::Vector2f(spawnX, spawnY);
}



void Jeu::ouvrirPreparation1v1() {
    if (!m_manette.estConnectee()) {
        return;
    }

    if (m_gameplay.modeJeu == ModeJeu::Solo || m_gameplay.modeJeu == ModeJeu::EnLigneJcJ) {
        m_gameplay.modeJeu = m_manetteJ2.estConnectee()
            ? ModeJeu::UnContreUnDeuxManettes
            : ModeJeu::UnContreUnClavierManette;
    }
    else if (m_gameplay.modeJeu == ModeJeu::UnContreUnDeuxManettes && !m_manetteJ2.estConnectee()) {
        m_gameplay.modeJeu = ModeJeu::UnContreUnClavierManette;
    }

    m_indexSelectionPreparation = 0;
    m_indexSurvolPreparation = -1;
    m_clicMaintenuPreparation = false;
    m_cooldownNavTitreManette = 0.18f;
    m_etatMatch = EtatMatch::Preparation1v1;
    selectionnerHeros(m_gameplay.choixHeros);
    sauvegarderConfiguration();
    m_audio.jouerSon(IdSon::ParadeBouclier);
}

void Jeu::ajusterOptionPreparation(int direction) {
    if (m_etatMatch == EtatMatch::PreparationSolo) {
        if (m_indexSelectionPreparation == 0) {
            int val = (static_cast<int>(m_gameplay.choixHeros) + direction) % 4;
            if (val < 0) {
                val += 4;
            }
            m_gameplay.choixHeros = static_cast<TypeHeros>(val);
            selectionnerHeros(m_gameplay.choixHeros);
        }
        else if (m_indexSelectionPreparation == 1) {
            int val = (static_cast<int>(m_gameplay.choixArene) + direction) % 7;
            if (val < 0) {
                val += 7;
            }
            m_gameplay.choixArene = static_cast<ChoixArene>(val);
        }
        else if (m_indexSelectionPreparation == 2) {
            m_gameplay.iaEnnemiActive = !m_gameplay.iaEnnemiActive;
        }
        else if (m_indexSelectionPreparation == 3) {
            m_gameplay.modeMinion = (m_gameplay.modeMinion == ModeAttributionMinion::Fixe)
                ? ModeAttributionMinion::Aleatoire
                : ModeAttributionMinion::Fixe;
        }
        else if (m_indexSelectionPreparation == 4) {
            m_gameplay.maxMinionsEcran = std::clamp(
                m_gameplay.maxMinionsEcran + direction,
                AppConstants::MIN_MINIONS_SIMULTANES,
                AppConstants::MAX_MINIONS_SIMULTANES_CONFIG
            );
        }
        else if (m_indexSelectionPreparation == 5) {
            m_gameplay.maxInvocationsManche = std::clamp(
                m_gameplay.maxInvocationsManche + direction,
                AppConstants::MIN_INVOCATIONS_MANCHE,
                AppConstants::MAX_INVOCATIONS_MANCHE
            );
        }
        else {
            return;
        }
    }
    else if (m_etatMatch == EtatMatch::Preparation1v1) {
        if (m_indexSelectionPreparation == 0) {
            int val = (static_cast<int>(m_gameplay.choixHeros) + direction) % 4;
            if (val < 0) {
                val += 4;
            }
            m_gameplay.choixHeros = static_cast<TypeHeros>(val);
            selectionnerHeros(m_gameplay.choixHeros);
        }
        else if (m_indexSelectionPreparation == 1) {
            if (m_manette.estConnectee() && m_manetteJ2.estConnectee()) {
                m_gameplay.modeJeu = (m_gameplay.modeJeu == ModeJeu::UnContreUnClavierManette)
                    ? ModeJeu::UnContreUnDeuxManettes
                    : ModeJeu::UnContreUnClavierManette;
            }
            else if (m_manette.estConnectee()) {
                m_gameplay.modeJeu = ModeJeu::UnContreUnClavierManette;
            }
        }
        else if (m_indexSelectionPreparation == 2) {
            int val = (static_cast<int>(m_gameplay.choixBoss1v1) + direction) % 6;
            if (val < 0) {
                val += 6;
            }
            m_gameplay.choixBoss1v1 = static_cast<ChoixBoss1v1>(val);
        }
        else if (m_indexSelectionPreparation == 3) {
            int val = (static_cast<int>(m_gameplay.choixArene) + direction) % 7;
            if (val < 0) {
                val += 7;
            }
            m_gameplay.choixArene = static_cast<ChoixArene>(val);
        }
        else if (m_indexSelectionPreparation == 4) {
            m_gameplay.modeMinion = (m_gameplay.modeMinion == ModeAttributionMinion::Fixe)
                ? ModeAttributionMinion::Aleatoire
                : ModeAttributionMinion::Fixe;
        }
        else if (m_indexSelectionPreparation == 5) {
            m_gameplay.maxMinionsEcran = std::clamp(
                m_gameplay.maxMinionsEcran + direction,
                AppConstants::MIN_MINIONS_SIMULTANES,
                AppConstants::MAX_MINIONS_SIMULTANES_CONFIG
            );
        }
        else if (m_indexSelectionPreparation == 6) {
            m_gameplay.maxInvocationsManche = std::clamp(
                m_gameplay.maxInvocationsManche + direction,
                AppConstants::MIN_INVOCATIONS_MANCHE,
                AppConstants::MAX_INVOCATIONS_MANCHE
            );
        }
        else {
            return;
        }
    }
    else {
        return;
    }

    resoudreAttributionMinionManche();
    mettreAJourScoreHud();
    mettreAJourTexteHud();
    sauvegarderConfiguration();
    m_audio.jouerSon(IdSon::ParadeBouclier);
}
void Jeu::validerOptionPreparation() {
    m_clicMaintenuPreparation = false;
    if (m_etatMatch == EtatMatch::PreparationSolo) {
        if (m_indexSelectionPreparation <= 5) {
            ajusterOptionPreparation(1);
        }
        else if (m_indexSelectionPreparation == 6) {
            sauvegarderConfiguration();
            demarrerNouveauMatch();
        }
        else {
            m_etatMatch = EtatMatch::EcranTitre;
        }
    }
    else if (m_etatMatch == EtatMatch::Preparation1v1) {
        if (m_indexSelectionPreparation <= 6) {
            ajusterOptionPreparation(1);
        }
        else if (m_indexSelectionPreparation == 7) {
            sauvegarderConfiguration();
            demarrerNouveauMatch();
        }
        else {
            m_etatMatch = EtatMatch::EcranTitre;
        }
    }
}

void Jeu::validerOptionMenuTitre() {
    m_clicMaintenuTitre = false;
    if (m_indexSelectionTitre == 0) {
        ouvrirPreparationSolo();
    }
    else if (m_indexSelectionTitre == 1) {
        ouvrirPreparation1v1();
    }
    else if (m_indexSelectionTitre == 2) {
        ouvrirSalonEnLigne();
    }
    else if (m_indexSelectionTitre == 3) {
        m_menuPause.ouvrirTropheesTitre();
    }
    else if (m_indexSelectionTitre == 4) {
        m_menuPause.ouvrirParametresTitre();
    }
    else {
        m_ecransMatch.ouvrirConfirmationQuitterAccueil();
    }
}

void Jeu::executer() {
    sf::Clock horloge;

    while (m_fenetre.isOpen()) {
        float dt = std::min(horloge.restart().asSeconds(), 0.05f);

        traiterEvenements();
        mettreAJour(dt);
        rendre();
    }
}

void Jeu::traiterEvenements() {
    bool fenetreActive = m_fenetre.hasFocus();
    m_manette.setFenetreActive(fenetreActive);
    m_manetteJ2.setFenetreActive(fenetreActive);

    sf::Event evenement;
    while (m_fenetre.pollEvent(evenement)) {
        TypeHeros heroActif = m_heroCourant->getTypeHeros();
        TypeAdversaire typeActif = m_adversaireCourant->getTypeAdversaire();

        if (evenement.type == sf::Event::Resized) {
            mettreAJourVueFenetre(evenement.size.width, evenement.size.height);
            continue;
        }

        if (evenement.type == sf::Event::Closed) {
            if (m_etatMatch == EtatMatch::EcranSortie) {
                m_fenetre.close();
            }
            else if (m_etatMatch == EtatMatch::EnCombat || m_etatMatch == EtatMatch::TransitionFinManche || m_etatMatch == EtatMatch::FinManche) {
                if (!m_ecransMatch.estConfirmationQuitterMatchOuverte()) {
                    m_menuPause.fermer();
                    m_ecransMatch.ouvrirConfirmationQuitterMatch(heroActif, typeActif);
                }
            }
            else {
                declencherFermetureDouce();
            }
            continue;
        }

        sf::Vector2f posSourisLogique(-1.0f, -1.0f);
        if (evenement.type == sf::Event::MouseMoved) {
            posSourisLogique = convertirSourisVersLogique(evenement.mouseMove.x, evenement.mouseMove.y);
        }
        else if (evenement.type == sf::Event::MouseButtonPressed || evenement.type == sf::Event::MouseButtonReleased) {
            posSourisLogique = convertirSourisVersLogique(evenement.mouseButton.x, evenement.mouseButton.y);
        }

        if (m_etatMatch == EtatMatch::EcranSortie) {
            if (m_ecranSortie.traiterEvenement(evenement, m_manette)) {
                m_fenetre.close();
            }
            continue;
        }

        if (evenement.type == sf::Event::JoystickConnected || evenement.type == sf::Event::JoystickDisconnected) {
            m_manette.traiterConnexion(evenement, m_manetteJ2.getJoystickId());
            m_manetteJ2.traiterConnexion(evenement, m_manette.getJoystickId());
            m_manetteJ2.copierBindingsDepuis(m_manette);
            m_manetteEtaitConnectee = m_manette.estConnectee();
            m_manetteJ2EtaitConnectee = m_manetteJ2.estConnectee();

            ModeJeu modeAvant = m_gameplay.modeJeu;
            synchroniserDisponibiliteModeJeu();
            if (m_gameplay.modeJeu != modeAvant) {
                sauvegarderConfiguration();
            }
            mettreAJourTexteHud();
        }

        if (m_ecransMatch.estConfirmationQuitterAccueilOuverte()) {
            ActionModal act = m_ecransMatch.traiterEvenement(evenement, m_manette, posSourisLogique);
            if (act == ActionModal::ConfirmerOui) {
                declencherFermetureDouce();
            }
            else if (act == ActionModal::AnnulerNon) {
                m_ecransMatch.fermerTout();
            }
            continue;
        }

        if (m_ecransMatch.estConfirmationQuitterMatchOuverte()) {
            ActionModal act = m_ecransMatch.traiterEvenement(evenement, m_manette, posSourisLogique);
            if (act == ActionModal::ConfirmerOui) {
                declencherFermetureDouce();
            }
            else if (act == ActionModal::AnnulerNon) {
                m_ecransMatch.fermerTout();
            }
            continue;
        }

        if (m_ecransMatch.estPanneauInterMancheOuvert()) {
            ActionModal act = m_ecransMatch.traiterEvenement(evenement, m_manette, posSourisLogique);
            if (act == ActionModal::MancheSuivante) {
                demarrerMancheSuivante();
            }
            continue;
        }

        if (m_ecransMatch.estPanneauFinMatchOuvert()) {
            ActionModal act = m_ecransMatch.traiterEvenement(evenement, m_manette, posSourisLogique);
            if (act == ActionModal::RejouerMatch) {
                demarrerNouveauMatch();
            }
            else if (act == ActionModal::RetourAccueil) {
                retournerEcranTitre();
            }
            continue;
        }

        if (m_menuPause.estOuvert()) {
            ModeAttributionMinion modeMinionAvant = m_gameplay.modeMinion;
            ModeJeu modeJeuAvant = m_gameplay.modeJeu;
            bool iaAvant = m_gameplay.iaEnnemiActive;
            int maxEcranAvant = m_gameplay.maxMinionsEcran;
            int maxMancheAvant = m_gameplay.maxInvocationsManche;
            ChoixBoss1v1 bossAvant = m_gameplay.choixBoss1v1;
            TypeHeros herosAvant = m_gameplay.choixHeros;
            ChoixArene areneAvant = m_gameplay.choixArene;
            bool etaitParametresTitre = m_menuPause.estModeParametresTitre();

            ResultatMenuPause resultat = m_menuPause.traiterEvenement(
                evenement,
                m_audio,
                m_manette,
                m_manetteJ2,
                m_gameplay,
                posSourisLogique
            );
            m_manetteJ2.copierBindingsDepuis(m_manette);

            bool modifie = (m_gameplay.modeMinion != modeMinionAvant) ||
                (m_gameplay.modeJeu != modeJeuAvant) ||
                (m_gameplay.iaEnnemiActive != iaAvant) ||
                (m_gameplay.maxMinionsEcran != maxEcranAvant) ||
                (m_gameplay.maxInvocationsManche != maxMancheAvant) ||
                (m_gameplay.choixBoss1v1 != bossAvant) ||
                (m_gameplay.choixHeros != herosAvant) ||
                (m_gameplay.choixArene != areneAvant);

            if (modifie) {
                if (m_gameplay.choixHeros != herosAvant && etaitParametresTitre) {
                    selectionnerHeros(m_gameplay.choixHeros);
                }
                if (m_gameplay.modeMinion != modeMinionAvant) {
                    resoudreAttributionMinionManche();
                }
                mettreAJourScoreHud();
                mettreAJourTexteHud();
                sauvegarderConfiguration();
            }

            if (resultat == ResultatMenuPause::ReprendreDuel) {
                if (m_gameplay.modeJeu == ModeJeu::EnLigneJcJ && m_reseau.getRole() == RoleReseauJcj::Hote) {
                    m_enPauseReseauHote = false;
                    m_reseau.envoyerEtatPauseHote(false);
                }
                sauvegarderConfiguration();
                mettreAJourTexteHud();
            }
            else if (resultat == ResultatMenuPause::RecommencerDuel) {
                if (m_gameplay.modeJeu == ModeJeu::EnLigneJcJ && m_reseau.getRole() == RoleReseauJcj::Hote) {
                    m_enPauseReseauHote = false;
                    m_reseau.envoyerEtatPauseHote(false);
                }
                sauvegarderConfiguration();
                mettreAJourTexteHud();
                demarrerNouveauMatch();
            }
            else if (resultat == ResultatMenuPause::RetourEcranTitre) {
                sauvegarderConfiguration();
                if (etaitParametresTitre) {
                    mettreAJourTexteHud();
                }
                else {
                    retournerEcranTitre();
                }
            }
            else if (resultat == ResultatMenuPause::QuitterJeu) {
                sauvegarderConfiguration();
                m_menuPause.fermer();
                m_ecransMatch.ouvrirConfirmationQuitterMatch(heroActif, typeActif);
            }
            continue;
        }

        if (m_etatMatch == EtatMatch::SalonEnLigne) {
            traiterEvenementsSalonEnLigne(evenement, posSourisLogique);
            continue;
        }

        if (m_etatMatch == EtatMatch::PreparationSolo || m_etatMatch == EtatMatch::Preparation1v1) {
            bool estSolo = (m_etatMatch == EtatMatch::PreparationSolo);
            std::size_t nbOpts = estSolo ? NOMBRE_OPTIONS_PREP_SOLO : NOMBRE_OPTIONS_PREP_1V1;
            std::size_t idxMaxEcran = estSolo ? 4 : 5;
            std::size_t idxMaxManche = estSolo ? 5 : 6;
            std::size_t idxValider = estSolo ? 6 : 7;

            if (evenement.type == sf::Event::KeyPressed) {
                if (evenement.key.code == sf::Keyboard::Up || evenement.key.code == sf::Keyboard::W) {
                    m_indexSelectionPreparation = (m_indexSelectionPreparation == 0) ? (nbOpts - 1) : (m_indexSelectionPreparation - 1);
                    m_indexSurvolPreparation = -1;
                }
                else if (evenement.key.code == sf::Keyboard::Down || evenement.key.code == sf::Keyboard::S) {
                    m_indexSelectionPreparation = (m_indexSelectionPreparation + 1) % nbOpts;
                    m_indexSurvolPreparation = -1;
                }
                else if (evenement.key.code == sf::Keyboard::Left || evenement.key.code == sf::Keyboard::A) {
                    ajusterOptionPreparation(-1);
                }
                else if (evenement.key.code == sf::Keyboard::Right || evenement.key.code == sf::Keyboard::D) {
                    ajusterOptionPreparation(1);
                }
                else if (evenement.key.code == sf::Keyboard::Enter || evenement.key.code == sf::Keyboard::Space) {
                    validerOptionPreparation();
                }
                else if (evenement.key.code == sf::Keyboard::Escape) {
                    m_etatMatch = EtatMatch::EcranTitre;
                }
            }
            else if (evenement.type == sf::Event::JoystickButtonPressed) {
                unsigned int bouton = evenement.joystickButton.button;
                if (bouton == AppConstants::PS4_BOUTON_CROIX) {
                    validerOptionPreparation();
                }
                else if (bouton == AppConstants::PS4_BOUTON_ROND) {
                    m_etatMatch = EtatMatch::EcranTitre;
                }
            }
            else if (evenement.type == sf::Event::MouseMoved) {
                m_posSourisPreparation = posSourisLogique;
                m_indexSurvolPreparation = -1;
                for (std::size_t i = 0; i < m_zonesClicPreparation.size(); ++i) {
                    if (m_zonesClicPreparation[i].contains(m_posSourisPreparation)) {
                        m_indexSurvolPreparation = static_cast<int>(i);
                        m_indexSelectionPreparation = i;
                        break;
                    }
                }
            }
            else if (evenement.type == sf::Event::MouseButtonPressed && evenement.mouseButton.button == sf::Mouse::Left) {
                sf::Vector2f posSouris = posSourisLogique;
                m_posSourisPreparation = posSouris;
                for (std::size_t i = 0; i < m_zonesClicPreparation.size(); ++i) {
                    if (m_zonesClicPreparation[i].contains(posSouris)) {
                        m_indexSelectionPreparation = i;
                        m_indexSurvolPreparation = static_cast<int>(i);
                        m_clicMaintenuPreparation = true;

                        if (i == idxMaxEcran) {
                            if (m_zonesStepperMaxEcran.zoneMoins.contains(posSouris)) {
                                ajusterOptionPreparation(-1);
                            }
                            else if (m_zonesStepperMaxEcran.zonePlus.contains(posSouris)) {
                                ajusterOptionPreparation(1);
                            }
                            else {
                                float milieuX = m_zonesClicPreparation[i].left + m_zonesClicPreparation[i].width * 0.65f;
                                ajusterOptionPreparation(posSouris.x < milieuX ? -1 : 1);
                            }
                        }
                        else if (i == idxMaxManche) {
                            if (m_zonesStepperMaxManche.zoneMoins.contains(posSouris)) {
                                ajusterOptionPreparation(-1);
                            }
                            else if (m_zonesStepperMaxManche.zonePlus.contains(posSouris)) {
                                ajusterOptionPreparation(1);
                            }
                            else {
                                float milieuX = m_zonesClicPreparation[i].left + m_zonesClicPreparation[i].width * 0.65f;
                                ajusterOptionPreparation(posSouris.x < milieuX ? -1 : 1);
                            }
                        }
                        else if (i < idxValider) {
                            float milieuX = m_zonesClicPreparation[i].left + m_zonesClicPreparation[i].width * 0.65f;
                            ajusterOptionPreparation(posSouris.x < milieuX ? -1 : 1);
                        }
                        break;
                    }
                }
            }
            else if (evenement.type == sf::Event::MouseButtonReleased && evenement.mouseButton.button == sf::Mouse::Left) {
                bool etaitMaintenu = m_clicMaintenuPreparation;
                m_clicMaintenuPreparation = false;
                if (etaitMaintenu) {
                    sf::Vector2f posSouris = posSourisLogique;
                    if (m_indexSelectionPreparation >= idxValider &&
                        m_indexSelectionPreparation < m_zonesClicPreparation.size() &&
                        m_zonesClicPreparation[m_indexSelectionPreparation].contains(posSouris)) {
                        validerOptionPreparation();
                    }
                }
            }
            continue;
        }

        if (m_etatMatch == EtatMatch::EcranTitre) {
            if (evenement.type == sf::Event::KeyPressed) {
                if (evenement.key.code == sf::Keyboard::Up || evenement.key.code == sf::Keyboard::W) {
                    m_indexSelectionTitre = (m_indexSelectionTitre == 0)
                        ? (NOMBRE_OPTIONS_ECRAN_TITRE - 1)
                        : (m_indexSelectionTitre - 1);
                    m_indexSurvolTitre = -1;
                }
                else if (evenement.key.code == sf::Keyboard::Down || evenement.key.code == sf::Keyboard::S) {
                    m_indexSelectionTitre = (m_indexSelectionTitre + 1) % NOMBRE_OPTIONS_ECRAN_TITRE;
                    m_indexSurvolTitre = -1;
                }
                else if (evenement.key.code == sf::Keyboard::Enter || evenement.key.code == sf::Keyboard::Space) {
                    validerOptionMenuTitre();
                }
                else if (evenement.key.code == sf::Keyboard::Escape) {
                    m_ecransMatch.ouvrirConfirmationQuitterAccueil();
                }
            }
            else if (evenement.type == sf::Event::JoystickButtonPressed) {
                unsigned int bouton = evenement.joystickButton.button;
                if (bouton == AppConstants::PS4_BOUTON_CROIX) {
                    validerOptionMenuTitre();
                }
                else if (bouton == AppConstants::PS4_BOUTON_ROND) {
                    m_ecransMatch.ouvrirConfirmationQuitterAccueil();
                }
            }
            else if (evenement.type == sf::Event::MouseMoved) {
                sf::Vector2f posSouris = posSourisLogique;
                m_indexSurvolTitre = -1;
                for (std::size_t i = 0; i < m_zonesClicTitre.size(); ++i) {
                    if (m_zonesClicTitre[i].contains(posSouris)) {
                        m_indexSurvolTitre = static_cast<int>(i);
                        m_indexSelectionTitre = i;
                        break;
                    }
                }
            }
            else if (evenement.type == sf::Event::MouseButtonPressed && evenement.mouseButton.button == sf::Mouse::Left) {
                sf::Vector2f posSouris = posSourisLogique;
                for (std::size_t i = 0; i < m_zonesClicTitre.size(); ++i) {
                    if (m_zonesClicTitre[i].contains(posSouris)) {
                        m_indexSelectionTitre = i;
                        m_indexSurvolTitre = static_cast<int>(i);
                        m_clicMaintenuTitre = true;
                        break;
                    }
                }
            }
            else if (evenement.type == sf::Event::MouseButtonReleased && evenement.mouseButton.button == sf::Mouse::Left) {
                bool etaitMaintenu = m_clicMaintenuTitre;
                m_clicMaintenuTitre = false;
                if (etaitMaintenu) {
                    sf::Vector2f posSouris = posSourisLogique;
                    for (std::size_t i = 0; i < m_zonesClicTitre.size(); ++i) {
                        if (m_zonesClicTitre[i].contains(posSouris) && i == m_indexSelectionTitre) {
                            validerOptionMenuTitre();
                            break;
                        }
                    }
                }
            }
            continue;
        }

        if (m_etatMatch != EtatMatch::EnCombat || !fenetreActive) {
            continue;
        }

        if (m_gameplay.modeJeu == ModeJeu::EnLigneJcJ) {
            bool estHote = (m_reseau.getRole() == RoleReseauJcj::Hote);
            if (evenement.type == sf::Event::KeyPressed) {
                if (evenement.key.code == sf::Keyboard::Escape || evenement.key.code == sf::Keyboard::P) {
                    if (estHote) {
                        m_enPauseReseauHote = true;
                        m_reseau.envoyerEtatPauseHote(true);
                        m_menuPause.ouvrir();
                    }
                    continue;
                }
                if (evenement.key.code == sf::Keyboard::F1) {
                    m_afficherHitboxes = !m_afficherHitboxes;
                    continue;
                }
            }
            else if (evenement.type == sf::Event::JoystickButtonPressed) {
                ActionManette actM1 = m_manette.traduireBoutonPresse(evenement);
                if (actM1 == ActionManette::Pause && estHote) {
                    m_enPauseReseauHote = true;
                    m_reseau.envoyerEtatPauseHote(true);
                    m_menuPause.ouvrir();
                    continue;
                }
            }

            if (!estHote) {
                continue;
            }
        }

        if (m_gameplay.modeJeu != ModeJeu::EnLigneJcJ) {
            if (evenement.type == sf::Event::JoystickButtonPressed) {
                ActionManette actM1 = m_manette.traduireBoutonPresse(evenement);
                ActionManette actM2 = m_manetteJ2.traduireBoutonPresse(evenement);
                if (actM1 == ActionManette::Pause || actM2 == ActionManette::Pause) {
                    m_menuPause.ouvrir();
                    continue;
                }
                if (m_gameplay.modeJeu == ModeJeu::Solo && actM1 == ActionManette::ChangerPersonnage) {
                    m_controleHero = !m_controleHero;
                    mettreAJourTexteHud();
                    continue;
                }
            }
            else if (evenement.type == sf::Event::KeyPressed) {
                if (evenement.key.code == sf::Keyboard::Escape || evenement.key.code == sf::Keyboard::P) {
                    m_menuPause.ouvrir();
                    continue;
                }
                if (evenement.key.code == sf::Keyboard::R) {
                    demarrerNouveauMatch();
                    continue;
                }
                if (evenement.key.code == sf::Keyboard::F1) {
                    m_afficherHitboxes = !m_afficherHitboxes;
                    continue;
                }
                if (m_gameplay.modeJeu == ModeJeu::Solo && evenement.key.code == sf::Keyboard::I) {
                    m_gameplay.iaEnnemiActive = !m_gameplay.iaEnnemiActive;
                    sauvegarderConfiguration();
                    mettreAJourTexteHud();
                    continue;
                }
                if (m_gameplay.modeJeu == ModeJeu::Solo && evenement.key.code == sf::Keyboard::Tab) {
                    m_controleHero = !m_controleHero;
                    mettreAJourTexteHud();
                    continue;
                }
            }
        }

        bool enLigneHote = (m_gameplay.modeJeu == ModeJeu::EnLigneJcJ && m_reseau.getRole() == RoleReseauJcj::Hote);
        bool heroPilotable = (enLigneHote && fenetreActive) || (m_gameplay.modeJeu != ModeJeu::Solo) || m_controleHero;
        bool ennemiPilotable = (!enLigneHote) && ((m_gameplay.modeJeu != ModeJeu::Solo) || !m_controleHero);

        SourceControle sourceHero = SourceControle::ClavierEtManette;
        SourceControle sourceEnnemi = SourceControle::ClavierEtManette;
        const GestionnaireManette* manetteHero = &m_manette;
        const GestionnaireManette* manetteEnnemi = &m_manette;

        if (m_gameplay.modeJeu == ModeJeu::UnContreUnClavierManette) {
            sourceHero = SourceControle::ClavierUniquement;
            sourceEnnemi = SourceControle::ManetteUniquement;
            manetteEnnemi = &m_manette;
        }
        else if (m_gameplay.modeJeu == ModeJeu::UnContreUnDeuxManettes) {
            sourceHero = SourceControle::ManetteUniquement;
            sourceEnnemi = SourceControle::ManetteUniquement;
            manetteHero = &m_manette;
            manetteEnnemi = &m_manetteJ2;
        }

        if (heroPilotable) {
            bool clavierHeroAutorise = (sourceHero != SourceControle::ManetteUniquement);
            bool manetteHeroAutorisee = (sourceHero != SourceControle::ClavierUniquement);

            if (enLigneHote && !m_heroCourant->estMort()) {
                bool demandeMinionHote = false;
                if (clavierHeroAutorise && evenement.type == sf::Event::KeyPressed && evenement.key.code == sf::Keyboard::B) {
                    demandeMinionHote = true;
                }
                else if (manetteHeroAutorisee && evenement.type == sf::Event::JoystickButtonPressed &&
                    manetteHero->traduireBoutonPresse(evenement) == ActionManette::SubirDegatTest) {
                    demandeMinionHote = true;
                }
                if (demandeMinionHote) {
                    bool versDroite = (m_adversaireCourant->getPositionX() >= m_heroCourant->getPositionX());
                    sf::Vector2f posSpawn = calculerPositionInvocationDevantMaitre(
                        m_heroCourant->getPositionX(),
                        m_heroCourant->getPositionY(),
                        versDroite,
                        72.0f
                    );
                    if (invoquerMinionEnLignePourJoueur(false, posSpawn, versDroite)) {
                        mettreAJourScoreHud();
                    }
                }
            }

            if (manetteHeroAutorisee && evenement.type == sf::Event::JoystickButtonPressed) {
                ActionManette action = manetteHero->traduireBoutonPresse(evenement);
                if (action == ActionManette::Sauter) {
                    if (m_heroCourant->sauter()) {
                        m_audio.jouerSon(IdSon::SautHero);
                    }
                }
                else if (action == ActionManette::Roulade) {
                    bool etaitEnRoulade = m_heroCourant->estEnRoulade();
                    m_heroCourant->rouler(*manetteHero, sourceHero);
                    if (!etaitEnRoulade && m_heroCourant->estEnRoulade()) {
                        m_audio.jouerSon(IdSon::RouladeEsquive);
                    }
                }
                else if (action == ActionManette::Attaque1) {
                    int ancienDegat = m_heroCourant->getDegatsAttaqueActive();
                    m_heroCourant->attaquer(1);
                    if (ancienDegat == 0 && m_heroCourant->getDegatsAttaqueActive() > 0) {
                        m_audio.jouerSon(IdSon::EpeeAttaque1);
                    }
                }
                else if (action == ActionManette::Attaque2) {
                    int ancienDegat = m_heroCourant->getDegatsAttaqueActive();
                    m_heroCourant->attaquer(2);
                    if (ancienDegat == 0 && m_heroCourant->getDegatsAttaqueActive() > 0) {
                        m_audio.jouerSon(IdSon::EpeeAttaque2);
                    }
                }
                else if (action == ActionManette::Attaque3) {
                    int ancienDegat = m_heroCourant->getDegatsAttaqueActive();
                    m_heroCourant->attaquer(3);
                    if (ancienDegat == 0 && m_heroCourant->getDegatsAttaqueActive() > 0) {
                        m_audio.jouerSon(IdSon::EpeeAttaque3);
                    }
                }
            }
            else if (clavierHeroAutorise && evenement.type == sf::Event::KeyPressed) {
                if (evenement.key.code == sf::Keyboard::Space || evenement.key.code == sf::Keyboard::Up || evenement.key.code == sf::Keyboard::W) {
                    if (m_heroCourant->sauter()) {
                        m_audio.jouerSon(IdSon::SautHero);
                    }
                }
                else if (evenement.key.code == sf::Keyboard::E || evenement.key.code == sf::Keyboard::LControl) {
                    bool etaitEnRoulade = m_heroCourant->estEnRoulade();
                    m_heroCourant->rouler(*manetteHero, sourceHero);
                    if (!etaitEnRoulade && m_heroCourant->estEnRoulade()) {
                        m_audio.jouerSon(IdSon::RouladeEsquive);
                    }
                }
                else if (evenement.key.code == sf::Keyboard::J || evenement.key.code == sf::Keyboard::Num1 || evenement.key.code == sf::Keyboard::Numpad1) {
                    int ancienDegat = m_heroCourant->getDegatsAttaqueActive();
                    m_heroCourant->attaquer(1);
                    if (ancienDegat == 0 && m_heroCourant->getDegatsAttaqueActive() > 0) {
                        m_audio.jouerSon(IdSon::EpeeAttaque1);
                    }
                }
                else if (evenement.key.code == sf::Keyboard::K || evenement.key.code == sf::Keyboard::Num2 || evenement.key.code == sf::Keyboard::Numpad2) {
                    int ancienDegat = m_heroCourant->getDegatsAttaqueActive();
                    m_heroCourant->attaquer(2);
                    if (ancienDegat == 0 && m_heroCourant->getDegatsAttaqueActive() > 0) {
                        m_audio.jouerSon(IdSon::EpeeAttaque2);
                    }
                }
                else if (evenement.key.code == sf::Keyboard::L || evenement.key.code == sf::Keyboard::Num3 || evenement.key.code == sf::Keyboard::Numpad3 || evenement.key.code == sf::Keyboard::Enter) {
                    int ancienDegat = m_heroCourant->getDegatsAttaqueActive();
                    m_heroCourant->attaquer(3);
                    if (ancienDegat == 0 && m_heroCourant->getDegatsAttaqueActive() > 0) {
                        m_audio.jouerSon(IdSon::EpeeAttaque3);
                    }
                }
            }
            else if (clavierHeroAutorise && evenement.type == sf::Event::MouseButtonPressed && evenement.mouseButton.button == sf::Mouse::Left) {
                int ancienDegat = m_heroCourant->getDegatsAttaqueActive();
                m_heroCourant->attaquer(1);
                if (ancienDegat == 0 && m_heroCourant->getDegatsAttaqueActive() > 0) {
                    m_audio.jouerSon(IdSon::EpeeAttaque1);
                }
            }
        }

        if (ennemiPilotable) {
            ContexteCibleEnnemi contexteCible;
            contexteCible.positionX = m_heroCourant->getPositionX();
            contexteCible.positionY = m_heroCourant->getPositionY();
            contexteCible.estMort = m_heroCourant->estMort();

            bool demandeMinion = false;
            if (sourceEnnemi != SourceControle::ManetteUniquement && evenement.type == sf::Event::KeyPressed && evenement.key.code == sf::Keyboard::B) {
                demandeMinion = true;
            }
            else if (sourceEnnemi != SourceControle::ClavierUniquement && evenement.type == sf::Event::JoystickButtonPressed) {
                if (manetteEnnemi->traduireBoutonPresse(evenement) == ActionManette::SubirDegatTest) {
                    demandeMinion = true;
                }
            }

            if (demandeMinion && !m_adversaireCourant->estMort()) {
                bool versDroite = (m_heroCourant->getPositionX() >= m_adversaireCourant->getPositionX());
                sf::Vector2f posSpawn = calculerPositionInvocationDevantMaitre(
                    m_adversaireCourant->getPositionX(),
                    m_adversaireCourant->getPositionY(),
                    versDroite,
                    72.0f
                );
                if (invoquerMinionAllie(posSpawn, versDroite)) {
                    m_audio.jouerSon(IdSon::OndePsychiqueExplosion, 1.15f);
                    mettreAJourScoreHud();
                }
            }

            m_adversaireCourant->traiterEvenementControle(evenement, contexteCible, *manetteEnnemi, m_audio, sourceEnnemi);
            gererFinDeMancheSiNecessaire();
        }
    }
}



void Jeu::mettreAJour(float dt) {
    m_horlogeUiSec += dt;

    bool fenetreActive = m_fenetre.hasFocus();
    m_manette.setFenetreActive(fenetreActive);
    m_manetteJ2.setFenetreActive(fenetreActive);

    m_trophees.mettreAJour(dt);
    synchroniserReseau(dt);

    if (m_etatMatch == EtatMatch::EcranSortie) {
        if (m_ecranSortie.mettreAJour(dt, m_audio)) {
            m_fenetre.close();
        }
        return;
    }

    if (m_gameplay.modeJeu == ModeJeu::EnLigneJcJ && m_enPauseReseauHote) {
        return;
    }

    bool manetteConnecteeMaintenant = m_manette.estConnectee();
    bool manetteJ2ConnecteeMaintenant = m_manetteJ2.estConnectee();
    if (manetteConnecteeMaintenant != m_manetteEtaitConnectee || manetteJ2ConnecteeMaintenant != m_manetteJ2EtaitConnectee) {
        m_manetteEtaitConnectee = manetteConnecteeMaintenant;
        m_manetteJ2EtaitConnectee = manetteJ2ConnecteeMaintenant;
        ModeJeu modeAvant = m_gameplay.modeJeu;
        synchroniserDisponibiliteModeJeu();
        if (m_gameplay.modeJeu != modeAvant) {
            sauvegarderConfiguration();
        }
        mettreAJourTexteHud();
    }

    if (m_menuPause.estOuvert()) {
        ModeAttributionMinion modeMinionAvant = m_gameplay.modeMinion;
        ModeJeu modeJeuAvant = m_gameplay.modeJeu;
        bool iaAvant = m_gameplay.iaEnnemiActive;
        int maxEcranAvant = m_gameplay.maxMinionsEcran;
        int maxMancheAvant = m_gameplay.maxInvocationsManche;
        ChoixBoss1v1 bossAvant = m_gameplay.choixBoss1v1;
        TypeHeros herosAvant = m_gameplay.choixHeros;
        ChoixArene areneAvant = m_gameplay.choixArene;

        m_menuPause.mettreAJour(
            dt,
            m_audio,
            m_manette,
            m_manetteJ2,
            m_gameplay
        );
        m_manetteJ2.copierBindingsDepuis(m_manette);

        bool modifie = (m_gameplay.modeMinion != modeMinionAvant) ||
            (m_gameplay.modeJeu != modeJeuAvant) ||
            (m_gameplay.iaEnnemiActive != iaAvant) ||
            (m_gameplay.maxMinionsEcran != maxEcranAvant) ||
            (m_gameplay.maxInvocationsManche != maxMancheAvant) ||
            (m_gameplay.choixBoss1v1 != bossAvant) ||
            (m_gameplay.choixHeros != herosAvant) ||
            (m_gameplay.choixArene != areneAvant);

        if (modifie) {
            if (m_gameplay.choixHeros != herosAvant && m_menuPause.estModeParametresTitre()) {
                selectionnerHeros(m_gameplay.choixHeros);
            }
            if (m_gameplay.modeMinion != modeMinionAvant) {
                resoudreAttributionMinionManche();
            }
            mettreAJourScoreHud();
            mettreAJourTexteHud();
            sauvegarderConfiguration();
        }
        return;
    }

    if (m_ecransMatch.estConfirmationQuitterMatchOuverte() ||
        m_ecransMatch.estPanneauInterMancheOuvert() ||
        m_ecransMatch.estPanneauFinMatchOuvert()) {
        m_ecransMatch.mettreAJour(dt, m_manette);
        return;
    }

    if (m_etatMatch == EtatMatch::SalonEnLigne) {
        m_decor.mettreAJour(dt);
        return;
    }

    if (m_etatMatch == EtatMatch::PreparationSolo || m_etatMatch == EtatMatch::Preparation1v1) {
        std::size_t nbOpts = (m_etatMatch == EtatMatch::PreparationSolo) ? NOMBRE_OPTIONS_PREP_SOLO : NOMBRE_OPTIONS_PREP_1V1;
        if (m_cooldownNavTitreManette > 0.0f) {
            m_cooldownNavTitreManette = std::max(0.0f, m_cooldownNavTitreManette - dt);
        }
        else if (m_manette.estConnectee()) {
            if (m_manette.estHautMaintenu()) {
                m_indexSelectionPreparation = (m_indexSelectionPreparation == 0) ? (nbOpts - 1) : (m_indexSelectionPreparation - 1);
                m_indexSurvolPreparation = -1;
                m_cooldownNavTitreManette = 0.17f;
            }
            else if (m_manette.estBasMaintenu()) {
                m_indexSelectionPreparation = (m_indexSelectionPreparation + 1) % nbOpts;
                m_indexSurvolPreparation = -1;
                m_cooldownNavTitreManette = 0.17f;
            }
            else if (m_manette.estGaucheMaintenu()) {
                ajusterOptionPreparation(-1);
                m_cooldownNavTitreManette = 0.16f;
            }
            else if (m_manette.estDroiteMaintenu()) {
                ajusterOptionPreparation(1);
                m_cooldownNavTitreManette = 0.16f;
            }
        }

        m_decor.mettreAJour(dt);
        ContexteCibleEnnemi cibleRepos;
        cibleRepos.positionX = m_heroCourant->getPositionX();
        cibleRepos.positionY = m_heroCourant->getPositionY();
        m_heroCourant->mettreAJour(dt, false, m_decor.getPlateformes(), m_manette);
        m_adversaireCourant->mettreAJour(dt, false, cibleRepos, false, m_decor.getPlateformes(), m_manette, m_audio);
        return;
    }

    if (m_etatMatch == EtatMatch::EcranTitre) {
        if (m_cooldownNavTitreManette > 0.0f) {
            m_cooldownNavTitreManette = std::max(0.0f, m_cooldownNavTitreManette - dt);
        }
        else if (!m_ecransMatch.estConfirmationQuitterAccueilOuverte() && m_manette.estConnectee()) {
            if (m_manette.estHautMaintenu()) {
                m_indexSelectionTitre = (m_indexSelectionTitre == 0)
                    ? (NOMBRE_OPTIONS_ECRAN_TITRE - 1)
                    : (m_indexSelectionTitre - 1);
                m_indexSurvolTitre = -1;
                m_cooldownNavTitreManette = 0.18f;
            }
            else if (m_manette.estBasMaintenu()) {
                m_indexSelectionTitre = (m_indexSelectionTitre + 1) % NOMBRE_OPTIONS_ECRAN_TITRE;
                m_indexSurvolTitre = -1;
                m_cooldownNavTitreManette = 0.18f;
            }
        }

        m_ecransMatch.mettreAJour(dt, m_manette);
        m_decor.mettreAJour(dt);
        ContexteCibleEnnemi cibleRepos;
        cibleRepos.positionX = m_heroCourant->getPositionX();
        cibleRepos.positionY = m_heroCourant->getPositionY();
        m_heroCourant->mettreAJour(dt, false, m_decor.getPlateformes(), m_manette);
        m_adversaireCourant->mettreAJour(dt, false, cibleRepos, false, m_decor.getPlateformes(), m_manette, m_audio);
        return;
    }

    if (m_gameplay.modeJeu == ModeJeu::EnLigneJcJ && m_reseau.getRole() == RoleReseauJcj::Client) {
        m_decor.mettreAJour(dt);
        m_particules.mettreAJour(dt);
        for (auto& proj : m_projectiles) {
            proj.mettreAJour(dt);
        }
        ContexteCibleEnnemi cibleRepos;
        cibleRepos.positionX = m_heroCourant->getPositionX();
        cibleRepos.positionY = m_heroCourant->getPositionY();
        m_adversaireCourant->mettreAJour(dt, false, cibleRepos, false, m_decor.getPlateformes(), m_manette, m_audio);
        return;
    }

    bool combatInteractif = (m_etatMatch == EtatMatch::EnCombat);
    bool enLigneHote = (m_gameplay.modeJeu == ModeJeu::EnLigneJcJ && m_reseau.getRole() == RoleReseauJcj::Hote);
    bool modeUnContreUn = (m_gameplay.modeJeu != ModeJeu::Solo) && !enLigneHote;
    bool heroPilotable = fenetreActive && (enLigneHote || modeUnContreUn || m_controleHero);
    bool ennemiPilotable = fenetreActive && (!enLigneHote) && (modeUnContreUn || !m_controleHero);
    bool iaEffective = (!modeUnContreUn) && (!enLigneHote) && m_gameplay.iaEnnemiActive;

    SourceControle sourceHero = SourceControle::ClavierEtManette;
    SourceControle sourceEnnemi = SourceControle::ClavierEtManette;
    const GestionnaireManette* manetteHero = &m_manette;
    const GestionnaireManette* manetteEnnemi = &m_manette;

    if (m_gameplay.modeJeu == ModeJeu::UnContreUnClavierManette) {
        sourceHero = SourceControle::ClavierUniquement;
        sourceEnnemi = SourceControle::ManetteUniquement;
        manetteEnnemi = &m_manette;
    }
    else if (m_gameplay.modeJeu == ModeJeu::UnContreUnDeuxManettes) {
        sourceHero = SourceControle::ManetteUniquement;
        sourceEnnemi = SourceControle::ManetteUniquement;
        manetteHero = &m_manette;
        manetteEnnemi = &m_manetteJ2;
    }

    float ancienYHero = m_heroCourant->getPositionY();
    bool etaitEnAirHero = (ancienYHero < AppConstants::POSITION_SOL_Y - 1.0f) && !m_heroCourant->estSurPlateforme();

    m_decor.mettreAJour(dt);
    m_heroCourant->mettreAJour(
        dt,
        combatInteractif && heroPilotable,
        m_decor.getPlateformes(),
        *manetteHero,
        sourceHero
    );

    bool estPoseHero = (m_heroCourant->getPositionY() >= AppConstants::POSITION_SOL_Y - 0.5f) || m_heroCourant->estSurPlateforme();
    if (etaitEnAirHero && estPoseHero) {
        m_audio.jouerSon(IdSon::AtterrissageHero);
    }

    sf::FloatRect hurtboxHero = m_heroCourant->getHurtbox();
    ContexteCibleEnnemi contexteCible;
    contexteCible.positionX = m_heroCourant->getPositionX();
    contexteCible.positionY = m_heroCourant->getPositionY();
    contexteCible.centreHurtboxY = hurtboxHero.top + hurtboxHero.height / 2.0f;
    contexteCible.estMort = m_heroCourant->estMort();
    contexteCible.estEtourdi = m_heroCourant->estEtourdi();
    contexteCible.estEnGarde = m_heroCourant->estEnGardeActive();
    contexteCible.estSurPlateforme = m_heroCourant->estSurPlateforme();

    if (enLigneHote && combatInteractif) {
        EntreesReseauCombattant entClient;
        entClient.actif = true;
        entClient.gauche = m_entreesClientCourantes.gauche;
        entClient.droite = m_entreesClientCourantes.droite;
        entClient.haut = m_entreesClientCourantes.haut;
        entClient.bas = m_entreesClientCourantes.bas;
        entClient.courir = m_entreesClientCourantes.courir;
        entClient.garde = m_entreesClientCourantes.gardeMaintenue;
        m_adversaireCourant->definirEntreesReseau(entClient);

        if (m_entreesClientCourantes.attaque1Presse && !m_entreesClientPrecedentes.attaque1Presse) {
            sf::Event ev;
            ev.type = sf::Event::KeyPressed;
            ev.key.code = sf::Keyboard::Num1;
            m_adversaireCourant->traiterEvenementControle(ev, contexteCible, m_manette, m_audio, SourceControle::ClavierUniquement);
        }
        if (m_entreesClientCourantes.attaque2Presse && !m_entreesClientPrecedentes.attaque2Presse) {
            sf::Event ev;
            ev.type = sf::Event::KeyPressed;
            ev.key.code = sf::Keyboard::Num2;
            m_adversaireCourant->traiterEvenementControle(ev, contexteCible, m_manette, m_audio, SourceControle::ClavierUniquement);
        }
        if (m_entreesClientCourantes.sauterPresse && !m_entreesClientPrecedentes.sauterPresse) {
            sf::Event ev;
            ev.type = sf::Event::KeyPressed;
            ev.key.code = sf::Keyboard::Space;
            m_adversaireCourant->traiterEvenementControle(ev, contexteCible, m_manette, m_audio, SourceControle::ClavierUniquement);
        }

        float dirDeplClient = 0.0f;
        if (m_entreesClientCourantes.gauche && !m_entreesClientCourantes.droite) {
            dirDeplClient = -1.0f;
        }
        else if (m_entreesClientCourantes.droite && !m_entreesClientCourantes.gauche) {
            dirDeplClient = 1.0f;
        }

        if (dirDeplClient != 0.0f && !m_adversaireCourant->estMort() && !m_adversaireCourant->estEtourdi()) {
            float vitesse = m_entreesClientCourantes.courir ? 280.0f : 185.0f;
            sf::Vector2f posActuelle(m_adversaireCourant->getPositionX(), m_adversaireCourant->getPositionY());
            posActuelle.x = std::clamp(posActuelle.x + dirDeplClient * vitesse * dt, 70.0f, static_cast<float>(AppConstants::LARGEUR_FENETRE) - 70.0f);
            m_adversaireCourant->appliquerEtatReseau(
                posActuelle,
                sf::Vector2f(dirDeplClient * vitesse, m_adversaireCourant->getVelocite().y),
                dirDeplClient > 0.0f,
                m_adversaireCourant->getPointsDeVie(),
                m_adversaireCourant->getPointsDeVieMax(),
                dt
            );
        }
    }
    else {
        m_adversaireCourant->definirEntreesReseau(EntreesReseauCombattant{});
    }

    m_adversaireCourant->mettreAJour(
        dt,
        combatInteractif && ennemiPilotable,
        contexteCible,
        combatInteractif && iaEffective,
        m_decor.getPlateformes(),
        *manetteEnnemi,
        m_audio,
        sourceEnnemi
    );

    if (auto* evilWizard = dynamic_cast<EvilWizard*>(m_adversaireCourant)) {
        sf::Vector2f posPiedsWizard(evilWizard->getPositionX(), evilWizard->getPositionY() - 6.0f);
        if (evilWizard->verifierEtConsommerImpulsionLevitation()) {
            m_particules.emettre(posPiedsWizard, TypeImpactParticule::LevitationWizard, 0);
        }
        if (combatInteractif && evilWizard->estEnLevitationActive()) {
            m_particules.emettreTraineeLevitationWizard(posPiedsWizard);
        }
    }

    bool chauveSourisActiveCeMatch = (m_gameplay.modeJeu == ModeJeu::EnLigneJcJ)
        ? (m_minionHoteReseau == TypeMinionAssignation::ChauveSouris || m_minionClientReseau == TypeMinionAssignation::ChauveSouris)
        : (m_minionAssignationManche == TypeMinionAssignation::ChauveSouris);

    if (chauveSourisActiveCeMatch) {
        bool batEnAttaqueAvant = m_chauveSouris.aUneAttaqueActive();
        bool bossEnCanalisationOuStun = m_adversaireCourant->estChampMagnetiqueActif() || m_adversaireCourant->estEtourdi();
        m_chauveSouris.mettreAJour(
            dt,
            contexteCible,
            bossEnCanalisationOuStun,
            m_adversaireCourant->estMort(),
            combatInteractif
        );
        if (combatInteractif && !batEnAttaqueAvant && m_chauveSouris.aUneAttaqueActive()) {
            m_audio.jouerSon(IdSon::PiqueChauveSouris);
        }
    }

    // Invocation dédiée du Nécromancien (Attack2) : fait surgir un Squelette à hache devant son maître (sol ou plateforme)
    if (combatInteractif && !m_adversaireCourant->estMort()) {
        if (auto* necromancien = dynamic_cast<Necromancien*>(m_adversaireCourant)) {
            sf::Vector2f posSquelette(m_adversaireCourant->getPositionX(), m_adversaireCourant->getPositionY());
            bool dirSquelette = (contexteCible.positionX >= m_adversaireCourant->getPositionX());
            if (necromancien->verifierEtRecupererInvocationSquelette(posSquelette, dirSquelette)) {
                sf::Vector2f posSpawnSquelette = calculerPositionInvocationDevantMaitre(
                    m_adversaireCourant->getPositionX(),
                    m_adversaireCourant->getPositionY(),
                    dirSquelette,
                    68.0f
                );
                invoquerSqueletteAllie(posSpawnSquelette, dirSquelette);
            }
        }
    }

    if (combatInteractif && !m_adversaireCourant->estMort() && iaEffective && !ennemiPilotable) {
        bool invocationDeclenchee = false;
        sf::Vector2f posInvocation(m_adversaireCourant->getPositionX(), m_adversaireCourant->getPositionY());
        bool dirInvocation = (contexteCible.positionX >= m_adversaireCourant->getPositionX());

        if (auto* worm = dynamic_cast<Worm*>(m_adversaireCourant)) {
            if (worm->verifierEtRecupererInvocationSlime(posInvocation, dirInvocation)) {
                invocationDeclenchee = true;
            }
        }
        else {
            m_timerInvocationMinionAuto -= dt;
            if (m_timerInvocationMinionAuto <= 0.0f) {
                m_timerInvocationMinionAuto = INTERVALLE_INVOCATION_MINION_BOSS;
                invocationDeclenchee = true;
            }
        }

        if (invocationDeclenchee) {
            sf::Vector2f posSpawnMinion = calculerPositionInvocationDevantMaitre(
                m_adversaireCourant->getPositionX(),
                m_adversaireCourant->getPositionY(),
                dirInvocation,
                74.0f
            );
            if (invoquerMinionAllie(posSpawnMinion, dirInvocation)) {
                mettreAJourScoreHud();
            }
        }
    }

    const auto& plateformesArene = m_decor.getPlateformes();

    for (auto& slime : m_slimes) {
        if (!slime) {
            continue;
        }
        bool slimeEnAttaqueAvant = slime->aUneAttaqueActive();
        slime->mettreAJour(dt, sf::Vector2f(contexteCible.positionX, contexteCible.positionY), contexteCible.estMort, plateformesArene, m_particules, &m_audio);
        if (combatInteractif && !slimeEnAttaqueAvant && slime->aUneAttaqueActive()) {
            m_audio.jouerSon(IdSon::PiqueChauveSouris, 0.78f);
        }
    }
    m_slimes.erase(
        std::remove_if(m_slimes.begin(), m_slimes.end(), [](const std::unique_ptr<Slime>& s) {
            return !s || s->estTermine();
            }),
        m_slimes.end()
    );

    for (auto& rat : m_rats) {
        if (!rat) {
            continue;
        }
        bool ratEnAttaqueAvant = rat->aUneAttaqueActive();
        rat->mettreAJour(dt, sf::Vector2f(contexteCible.positionX, contexteCible.positionY), contexteCible.estMort, plateformesArene, m_particules, &m_audio);
        if (combatInteractif && !ratEnAttaqueAvant && rat->aUneAttaqueActive()) {
            m_audio.jouerSon(IdSon::PiqueChauveSouris, 1.25f);
        }
    }
    m_rats.erase(
        std::remove_if(m_rats.begin(), m_rats.end(), [](const std::unique_ptr<Rat>& r) {
            return !r || r->estTermine();
            }),
        m_rats.end()
    );

    for (auto& mimic : m_mimics) {
        if (!mimic) {
            continue;
        }
        bool mimicEnAttaqueAvant = mimic->aUneAttaqueActive();
        mimic->mettreAJour(dt, sf::Vector2f(contexteCible.positionX, contexteCible.positionY), contexteCible.estMort, plateformesArene, m_particules, &m_audio);
        if (combatInteractif && !mimicEnAttaqueAvant && mimic->aUneAttaqueActive()) {
            m_audio.jouerSon(IdSon::PiqueChauveSouris, 0.90f);
        }
    }
    m_mimics.erase(
        std::remove_if(m_mimics.begin(), m_mimics.end(), [](const std::unique_ptr<Mimic>& m) {
            return !m || m->estTermine();
            }),
        m_mimics.end()
    );

    for (auto& squelette : m_squelettes) {
        if (!squelette) {
            continue;
        }
        squelette->mettreAJour(dt, sf::Vector2f(contexteCible.positionX, contexteCible.positionY), contexteCible.estMort, plateformesArene, m_particules, &m_audio);
    }
    appliquerRepulsionMinionsTerrestres(dt);
    m_squelettes.erase(
        std::remove_if(m_squelettes.begin(), m_squelettes.end(), [](const std::unique_ptr<Squelette>& sq) {
            return !sq || sq->estTermine();
            }),
        m_squelettes.end()
    );

    if (combatInteractif) {
        m_heroCourant->definirPositionCibleCombat(m_adversaireCourant->getPositionX(), m_adversaireCourant->getPositionY());

        EmissionProjectileHeros emissionHeros;
        if (m_heroCourant->verifierEtRecupererProjectile(emissionHeros)) {
            Projectile proj;
            TypeProjectile typeProj = emissionHeros.estVoleeFleches
                ? TypeProjectile::VoleeFlechesLeafRanger
                : TypeProjectile::FlecheLeafRanger;
            if (proj.initialiser(emissionHeros.positionDepart, emissionHeros.directionNormalisee, typeProj)) {
                m_projectiles.push_back(std::move(proj));
                m_audio.jouerSon(IdSon::PiqueChauveSouris, emissionHeros.estVoleeFleches ? 1.15f : 1.45f);
            }
        }

        EmissionProjectileEnnemi emissionProj;
        if (m_adversaireCourant->verifierEtRecupererProjectile(emissionProj)) {
            Projectile proj;
            TypeProjectile typeProj = emissionProj.estOrbeNecromancien
                ? TypeProjectile::OrbeNecromancien
                : (emissionProj.estOrbeSorciere ? TypeProjectile::OrbeArcaniqueSorciere : TypeProjectile::BouleDeFeuWorm);
            if (proj.initialiser(emissionProj.positionDepart, emissionProj.directionNormalisee, typeProj)) {
                m_projectiles.push_back(std::move(proj));
                m_audio.jouerSon(emissionProj.sonTir);
            }
        }

        EmissionZoneEnnemi emissionZone;
        if (m_adversaireCourant->verifierEtRecupererZone(emissionZone)) {
            m_particules.emettre(emissionZone.centre, TypeImpactParticule::OndePsychique, 0);
            m_audio.jouerSon(emissionZone.sonExplosion);

            if (!m_heroCourant->estMort() && !m_heroCourant->estEnRoulade()) {
                bool vientDeLaDroite = (emissionZone.centre.x >= m_heroCourant->getPositionX());
                if (emissionZone.estOndePsychiqueWorm) {
                    float centreHeroX = hurtboxHero.left + hurtboxHero.width / 2.0f;
                    float centreHeroY = hurtboxHero.top + hurtboxHero.height / 2.0f;
                    float dx = centreHeroX - emissionZone.centre.x;
                    float dy = centreHeroY - emissionZone.centre.y;
                    if (std::sqrt(dx * dx + dy * dy) <= emissionZone.rayon) {
                        if (m_heroCourant->recevoirOndePsychique(emissionZone.centre.x, emissionZone.degats, emissionZone.dureeStun)) {
                            m_audio.jouerSon(IdSon::BlessureHero);
                            gererFinDeMancheSiNecessaire();
                        }
                        else {
                            m_particules.emettre(sf::Vector2f(centreHeroX, centreHeroY), TypeImpactParticule::ParadeBouclier, vientDeLaDroite ? -1 : 1);
                            m_audio.jouerSon(IdSon::ParadeBouclier);
                        }
                    }
                }
                else {
                    float dx = std::abs(m_heroCourant->getPositionX() - emissionZone.centre.x);
                    float dy = std::abs(m_heroCourant->getPositionY() - emissionZone.centre.y);
                    if (dx <= emissionZone.rayon && dy <= 52.0f) {
                        sf::Vector2f pointImpact(m_heroCourant->getPositionX(), m_heroCourant->getPositionY() - 36.0f);
                        if (m_heroCourant->recevoirImpactProjectile(vientDeLaDroite, emissionZone.degats)) {
                            m_particules.emettre(pointImpact, TypeImpactParticule::ParadeBouclier, vientDeLaDroite ? 1 : -1);
                            m_audio.jouerSon(IdSon::BlessureHero);
                            gererFinDeMancheSiNecessaire();
                        }
                        else {
                            m_particules.emettre(pointImpact, TypeImpactParticule::ParadeBouclier, vientDeLaDroite ? -1 : 1);
                            m_audio.jouerSon(IdSon::ParadeBouclier);
                        }
                    }
                }
            }
        }

        if (m_adversaireCourant->estChampMagnetiqueActif() && !m_heroCourant->estMort()) {
            float dx = m_adversaireCourant->getPositionX() - m_heroCourant->getPositionX();
            float dy = m_adversaireCourant->getPositionY() - m_heroCourant->getPositionY();
            if (std::sqrt(dx * dx + dy * dy) <= m_adversaireCourant->getRayonChampMagnetique()) {
                m_heroCourant->appliquerAttractionMagnetique(
                    m_adversaireCourant->getPositionX(),
                    m_adversaireCourant->getForceChampMagnetique(),
                    dt
                );
            }
        }
    }

    for (auto& proj : m_projectiles) {
        bool etaitEnExplosion = proj.estEnExplosion();
        proj.mettreAJour(dt);
        if (!etaitEnExplosion && proj.estEnExplosion()) {
            m_audio.jouerSon(IdSon::ExplosionBouleDeFeu, 0.92f);
        }
    }

    gererCollisions();
    m_particules.mettreAJour(dt);

    m_projectiles.erase(
        std::remove_if(m_projectiles.begin(), m_projectiles.end(),
            [](const Projectile& p) { return p.estDetruit(); }),
        m_projectiles.end()
    );

    if (m_etatMatch == EtatMatch::TransitionFinManche) {
        m_tempsTransitionFin += dt;
        if (m_tempsTransitionFin >= AppConstants::DUREE_DELAI_PANNEAU_FIN_MANCHE) {
            m_etatMatch = EtatMatch::FinManche;
            m_ecransMatch.ouvrirPanneauInterManche(
                m_heroCourant->getTypeHeros(),
                m_adversaireCourant->getTypeAdversaire(),
                m_heroGagneDerniereManche,
                m_mancheActuelle,
                m_victoiresHero,
                m_victoiresAdversaire
            );
        }
    }
    else if (m_etatMatch == EtatMatch::FonduFinMatch) {
        m_tempsTransitionFin += dt;
        float progression = std::clamp(m_tempsTransitionFin / AppConstants::DUREE_FONDU_FIN_MATCH, 0.0f, 1.0f);
        sf::Uint8 alphaFondu = static_cast<sf::Uint8>(215.0f * progression);
        m_voileFonduFinMatch.setFillColor(sf::Color(6, 8, 14, alphaFondu));

        if (m_tempsTransitionFin >= AppConstants::DUREE_FONDU_FIN_MATCH) {
            m_etatMatch = EtatMatch::FinMatch;
            bool heroVainqueurMatch = (m_victoiresHero >= AppConstants::MANCHES_POUR_VICTOIRE);
            m_ecransMatch.ouvrirPanneauFinMatch(
                m_heroCourant->getTypeHeros(),
                m_adversaireCourant->getTypeAdversaire(),
                heroVainqueurMatch,
                m_victoiresHero,
                m_victoiresAdversaire
            );
        }
    }
}

void Jeu::gererCollisions() {
    if (m_etatMatch != EtatMatch::EnCombat) {
        return;
    }

    bool vieModifiee = false;
    const auto& plateformesArene = m_decor.getPlateformes();
    std::vector<sf::FloatRect> hurtboxesEnnemi = m_adversaireCourant->getHurtboxes();

    if (m_heroCourant->estEnRoulade()) {
        sf::FloatRect hurtboxHero = m_heroCourant->getHurtbox();
        float dirRoulade = m_heroCourant->getRegardeADroite() ? 1.0f : -1.0f;

        auto bousculerMinionEnRoulade = [&](Minion& minion) {
            if (!minion.estVivant()) {
                return;
            }
            if (hurtboxHero.intersects(minion.getHurtbox())) {
                minion.appliquerReculHorizontal(dirRoulade * 12.0f, plateformesArene);
            }
            };

        for (auto& slime : m_slimes) { if (slime) bousculerMinionEnRoulade(*slime); }
        for (auto& rat : m_rats) { if (rat) bousculerMinionEnRoulade(*rat); }
        for (auto& mimic : m_mimics) { if (mimic) bousculerMinionEnRoulade(*mimic); }
        for (auto& squelette : m_squelettes) { if (squelette) bousculerMinionEnRoulade(*squelette); }
    }

    if (m_heroCourant->peutEtourdirParRoulade() && !m_adversaireCourant->estMort()) {
        sf::FloatRect hurtboxHero = m_heroCourant->getHurtbox();
        for (const sf::FloatRect& hb : hurtboxesEnnemi) {
            sf::FloatRect zoneContact;
            if (hurtboxHero.intersects(hb, zoneContact)) {
                m_heroCourant->marquerImpactRouladeEffectue();
                if (m_adversaireCourant->recevoirImpactRoulade(AppConstants::DUREE_STUN_ROULADE_SUR_WORM)) {
                    sf::Vector2f pointContact(zoneContact.left + zoneContact.width / 2.0f, zoneContact.top + zoneContact.height / 2.0f);
                    int dirImpact = (pointContact.x >= m_heroCourant->getPositionX()) ? 1 : -1;
                    m_particules.emettre(pointContact, TypeImpactParticule::Etourdissement, dirImpact);
                    m_audio.jouerSon(IdSon::StunWormRoulade);
                }
                break;
            }
        }
    }

    if (m_heroCourant->aUneAttaqueActive()) {
        sf::FloatRect hitboxEpee = m_heroCourant->getHitboxAttaque();
        bool coupConsomme = false;
        int degats = m_heroCourant->getDegatsAttaqueActive();
        int intensite = (degats >= AppConstants::DEGATS_ATTAQUE3) ? 3 : ((degats >= AppConstants::DEGATS_ATTAQUE2) ? 2 : 1);
        float reculMinion = (intensite == 3) ? 38.0f : ((intensite == 2) ? 26.0f : 18.0f);

        if (!m_adversaireCourant->estMort()) {
            for (const sf::FloatRect& hb : hurtboxesEnnemi) {
                sf::FloatRect zoneTouchee;
                if (hitboxEpee.intersects(hb, zoneTouchee)) {
                    float pitchImpact = (intensite == 3) ? 0.85f : ((intensite == 2) ? 0.96f : 1.08f);
                    sf::Vector2f pointImpact(zoneTouchee.left + zoneTouchee.width / 2.0f, zoneTouchee.top + zoneTouchee.height / 2.0f);
                    int dirImpact = (pointImpact.x >= m_heroCourant->getPositionX()) ? 1 : -1;

                    m_particules.emettre(pointImpact, TypeImpactParticule::EpeeVersEnnemi, dirImpact);
                    m_audio.jouerSon(IdSon::ImpactEpeeChair, pitchImpact);
                    m_adversaireCourant->subirDegat(degats);
                    coupConsomme = true;
                    vieModifiee = true;
                    break;
                }
            }
        }

        if (m_chauveSouris.estActive()) {
            sf::FloatRect zoneToucheeBat;
            if (hitboxEpee.intersects(m_chauveSouris.getHurtbox(), zoneToucheeBat)) {
                sf::Vector2f pointImpact(zoneToucheeBat.left + zoneToucheeBat.width / 2.0f, zoneToucheeBat.top + zoneToucheeBat.height / 2.0f);
                int dirImpact = (pointImpact.x >= m_heroCourant->getPositionX()) ? 1 : -1;

                m_particules.emettre(pointImpact, TypeImpactParticule::EpeeVersEnnemi, dirImpact);
                m_audio.jouerSon(IdSon::ImpactEpeeChair, 1.18f);
                sf::Vector2f posBatAvantMort = m_chauveSouris.getPosition();
                if (m_chauveSouris.subirDegat(degats)) {
                    enregistrerEliminationMinion(CategorieTrophee::ChauveSouris, posBatAvantMort);
                }
                coupConsomme = true;
            }
        }

        for (auto& slime : m_slimes) {
            if (!slime || !slime->estVivant()) {
                continue;
            }
            sf::FloatRect zoneToucheeSlime;
            if (hitboxEpee.intersects(slime->getHurtbox(), zoneToucheeSlime)) {
                sf::Vector2f pointImpact(zoneToucheeSlime.left + zoneToucheeSlime.width / 2.0f, zoneToucheeSlime.top + zoneToucheeSlime.height / 2.0f);
                int dirImpact = (pointImpact.x >= m_heroCourant->getPositionX()) ? 1 : -1;

                m_particules.emettre(pointImpact, TypeImpactParticule::EpeeVersEnnemi, dirImpact);
                m_audio.jouerSon(IdSon::ImpactEpeeChair, 1.24f);
                sf::Vector2f posSlimeAvantMort = slime->getPosition();
                slime->subirDegats(degats, &m_audio);
                if (slime->estVivant()) {
                    slime->appliquerReculHorizontal(static_cast<float>(dirImpact) * reculMinion, plateformesArene);
                }
                else {
                    enregistrerEliminationMinion(CategorieTrophee::Slime, posSlimeAvantMort);
                }
                coupConsomme = true;
                break;
            }
        }

        for (auto& rat : m_rats) {
            if (!rat || !rat->estVivant()) {
                continue;
            }
            sf::FloatRect zoneToucheeRat;
            if (hitboxEpee.intersects(rat->getHurtbox(), zoneToucheeRat)) {
                sf::Vector2f pointImpact(zoneToucheeRat.left + zoneToucheeRat.width / 2.0f, zoneToucheeRat.top + zoneToucheeRat.height / 2.0f);
                int dirImpact = (pointImpact.x >= m_heroCourant->getPositionX()) ? 1 : -1;

                m_particules.emettre(pointImpact, TypeImpactParticule::EpeeVersEnnemi, dirImpact);
                m_audio.jouerSon(IdSon::ImpactEpeeChair, 1.28f);
                sf::Vector2f posRatAvantMort = rat->getPosition();
                rat->subirDegats(degats, &m_audio);
                if (rat->estVivant()) {
                    rat->appliquerReculHorizontal(static_cast<float>(dirImpact) * (reculMinion * 1.25f), plateformesArene);
                }
                else {
                    enregistrerEliminationMinion(CategorieTrophee::Rat, posRatAvantMort);
                }
                coupConsomme = true;
                break;
            }
        }

        for (auto& mimic : m_mimics) {
            if (!mimic || !mimic->estVivant()) {
                continue;
            }
            sf::FloatRect zoneToucheeMimic;
            if (hitboxEpee.intersects(mimic->getHurtbox(), zoneToucheeMimic)) {
                sf::Vector2f pointImpact(zoneToucheeMimic.left + zoneToucheeMimic.width / 2.0f, zoneToucheeMimic.top + zoneToucheeMimic.height / 2.0f);
                int dirImpact = (pointImpact.x >= m_heroCourant->getPositionX()) ? 1 : -1;

                m_particules.emettre(pointImpact, TypeImpactParticule::EpeeVersEnnemi, dirImpact);
                m_audio.jouerSon(IdSon::ImpactEpeeChair, 1.12f);
                sf::Vector2f posMimicAvantMort = mimic->getPosition();
                mimic->subirDegats(degats, &m_audio);
                if (mimic->estVivant()) {
                    mimic->appliquerReculHorizontal(static_cast<float>(dirImpact) * (reculMinion * 0.85f), plateformesArene);
                }
                else {
                    enregistrerEliminationMinion(CategorieTrophee::Mimic, posMimicAvantMort);
                }
                coupConsomme = true;
                break;
            }
        }

        for (auto& squelette : m_squelettes) {
            if (!squelette || !squelette->estVivant()) {
                continue;
            }
            sf::FloatRect zoneToucheeSquelette;
            if (hitboxEpee.intersects(squelette->getHurtbox(), zoneToucheeSquelette)) {
                sf::Vector2f pointImpact(zoneToucheeSquelette.left + zoneToucheeSquelette.width / 2.0f, zoneToucheeSquelette.top + zoneToucheeSquelette.height / 2.0f);
                int dirImpact = (pointImpact.x >= m_heroCourant->getPositionX()) ? 1 : -1;

                sf::Vector2f posSqAvantMort = squelette->getPosition();
                squelette->subirDegats(degats, &m_audio);
                if (squelette->estVivant()) {
                    if (squelette->estEnParade()) {
                        m_particules.emettre(pointImpact, TypeImpactParticule::ParadeBouclier, dirImpact);
                    }
                    else {
                        m_particules.emettre(pointImpact, TypeImpactParticule::EpeeVersEnnemi, dirImpact);
                        squelette->appliquerReculHorizontal(static_cast<float>(dirImpact) * reculMinion, plateformesArene);
                    }
                }
                else {
                    m_particules.emettre(pointImpact, TypeImpactParticule::EpeeVersEnnemi, dirImpact);
                    enregistrerEliminationMinion(CategorieTrophee::Squelette, posSqAvantMort);
                }
                coupConsomme = true;
                break;
            }
        }

        if (coupConsomme) {
            m_heroCourant->marquerCoupPorte();
        }
    }

    // Collisions des flèches du Héros (Leaf Ranger) contre le Boss et ses Minions
    for (auto& proj : m_projectiles) {
        if (proj.estEnExplosion() || !proj.estProjectileHeros()) {
            continue;
        }

        sf::FloatRect hbProj = proj.getHitbox();
        if (hbProj.width <= 0.0f || hbProj.height <= 0.0f) {
            continue;
        }

        bool aTouche = false;
        bool aCentreHorizontalCible = false;
        float centreHorizontalCible = 0.0f;
        int dirImpact = proj.vaVersLaDroite() ? 1 : -1;
        float reculFleche = 16.0f;

        if (!m_adversaireCourant->estMort()) {
            for (const sf::FloatRect& hb : hurtboxesEnnemi) {
                sf::FloatRect zoneImpact;
                if (hbProj.intersects(hb, zoneImpact)) {
                    sf::Vector2f pointImpact(zoneImpact.left + zoneImpact.width / 2.0f, zoneImpact.top + zoneImpact.height / 2.0f);
                    m_particules.emettre(pointImpact, TypeImpactParticule::EpeeVersEnnemi, dirImpact);
                    m_audio.jouerSon(IdSon::ImpactEpeeChair, 1.15f);
                    m_adversaireCourant->subirDegat(proj.getDegats());
                    aTouche = true;
                    vieModifiee = true;
                    centreHorizontalCible = hb.left + hb.width * 0.5f;
                    aCentreHorizontalCible = true;
                    break;
                }
            }
        }

        if ((!aTouche || proj.getType() == TypeProjectile::VoleeFlechesLeafRanger) && m_chauveSouris.estActive()) {
            sf::FloatRect hbBat = m_chauveSouris.getHurtbox();
            sf::FloatRect zoneImpact;
            if (hbProj.intersects(hbBat, zoneImpact)) {
                sf::Vector2f pointImpact(zoneImpact.left + zoneImpact.width / 2.0f, zoneImpact.top + zoneImpact.height / 2.0f);
                m_particules.emettre(pointImpact, TypeImpactParticule::EpeeVersEnnemi, dirImpact);
                m_audio.jouerSon(IdSon::ImpactEpeeChair, 1.25f);
                sf::Vector2f posBat = m_chauveSouris.getPosition();
                if (m_chauveSouris.subirDegat(proj.getDegats())) {
                    enregistrerEliminationMinion(CategorieTrophee::ChauveSouris, posBat);
                }
                if (!aCentreHorizontalCible) {
                    centreHorizontalCible = hbBat.left + hbBat.width * 0.5f;
                    aCentreHorizontalCible = true;
                }
                aTouche = true;
            }
        }

        if (!aTouche || proj.getType() == TypeProjectile::VoleeFlechesLeafRanger) {
            for (auto& slime : m_slimes) {
                if (slime && slime->estVivant()) {
                    sf::FloatRect hbSlime = slime->getHurtbox();
                    if (hbProj.intersects(hbSlime)) {
                        sf::Vector2f pos = slime->getPosition();
                        m_particules.emettre(pos, TypeImpactParticule::EpeeVersEnnemi, dirImpact);
                        slime->subirDegats(proj.getDegats(), &m_audio);
                        if (slime->estVivant()) {
                            slime->appliquerReculHorizontal(static_cast<float>(dirImpact) * reculFleche, plateformesArene);
                        }
                        else {
                            enregistrerEliminationMinion(CategorieTrophee::Slime, pos);
                        }
                        if (!aCentreHorizontalCible) {
                            centreHorizontalCible = hbSlime.left + hbSlime.width * 0.5f;
                            aCentreHorizontalCible = true;
                        }
                        aTouche = true;
                        if (proj.getType() != TypeProjectile::VoleeFlechesLeafRanger) break;
                    }
                }
            }
        }

        if (!aTouche || proj.getType() == TypeProjectile::VoleeFlechesLeafRanger) {
            for (auto& rat : m_rats) {
                if (rat && rat->estVivant()) {
                    sf::FloatRect hbRat = rat->getHurtbox();
                    if (hbProj.intersects(hbRat)) {
                        sf::Vector2f pos = rat->getPosition();
                        m_particules.emettre(pos, TypeImpactParticule::EpeeVersEnnemi, dirImpact);
                        rat->subirDegats(proj.getDegats(), &m_audio);
                        if (rat->estVivant()) {
                            rat->appliquerReculHorizontal(static_cast<float>(dirImpact) * (reculFleche * 1.25f), plateformesArene);
                        }
                        else {
                            enregistrerEliminationMinion(CategorieTrophee::Rat, pos);
                        }
                        if (!aCentreHorizontalCible) {
                            centreHorizontalCible = hbRat.left + hbRat.width * 0.5f;
                            aCentreHorizontalCible = true;
                        }
                        aTouche = true;
                        if (proj.getType() != TypeProjectile::VoleeFlechesLeafRanger) break;
                    }
                }
            }
        }

        if (!aTouche || proj.getType() == TypeProjectile::VoleeFlechesLeafRanger) {
            for (auto& mimic : m_mimics) {
                if (mimic && mimic->estVivant()) {
                    sf::FloatRect hbMimic = mimic->getHurtbox();
                    if (hbProj.intersects(hbMimic)) {
                        sf::Vector2f pos = mimic->getPosition();
                        m_particules.emettre(pos, TypeImpactParticule::EpeeVersEnnemi, dirImpact);
                        mimic->subirDegats(proj.getDegats(), &m_audio);
                        if (mimic->estVivant()) {
                            mimic->appliquerReculHorizontal(static_cast<float>(dirImpact) * (reculFleche * 0.85f), plateformesArene);
                        }
                        else {
                            enregistrerEliminationMinion(CategorieTrophee::Mimic, pos);
                        }
                        if (!aCentreHorizontalCible) {
                            centreHorizontalCible = hbMimic.left + hbMimic.width * 0.5f;
                            aCentreHorizontalCible = true;
                        }
                        aTouche = true;
                        if (proj.getType() != TypeProjectile::VoleeFlechesLeafRanger) break;
                    }
                }
            }
        }

        if (!aTouche || proj.getType() == TypeProjectile::VoleeFlechesLeafRanger) {
            for (auto& squelette : m_squelettes) {
                if (squelette && squelette->estVivant()) {
                    sf::FloatRect hbSq = squelette->getHurtbox();
                    if (hbProj.intersects(hbSq)) {
                        sf::Vector2f pos = squelette->getPosition();
                        squelette->subirDegats(proj.getDegats(), &m_audio);
                        if (squelette->estVivant()) {
                            if (squelette->estEnParade()) {
                                m_particules.emettre(pos, TypeImpactParticule::ParadeBouclier, dirImpact);
                            }
                            else {
                                m_particules.emettre(pos, TypeImpactParticule::EpeeVersEnnemi, dirImpact);
                                squelette->appliquerReculHorizontal(static_cast<float>(dirImpact) * reculFleche, plateformesArene);
                            }
                        }
                        else {
                            m_particules.emettre(pos, TypeImpactParticule::EpeeVersEnnemi, dirImpact);
                            enregistrerEliminationMinion(CategorieTrophee::Squelette, pos);
                        }
                        if (!aCentreHorizontalCible) {
                            centreHorizontalCible = hbSq.left + hbSq.width * 0.5f;
                            aCentreHorizontalCible = true;
                        }
                        aTouche = true;
                        if (proj.getType() != TypeProjectile::VoleeFlechesLeafRanger) break;
                    }
                }
            }
        }

        if (aTouche) {
            if (proj.getType() == TypeProjectile::FlecheLeafRanger && aCentreHorizontalCible) {
                proj.setPositionX(centreHorizontalCible);
            }
            proj.declencherExplosion();
        }
    }

    if (m_adversaireCourant->aUneAttaqueMeleeActive() && !m_heroCourant->estMort() && !m_heroCourant->estEnRoulade()) {
        sf::FloatRect zoneImpact;
        if (m_adversaireCourant->getHitboxMelee().intersects(m_heroCourant->getHurtbox(), zoneImpact)) {
            m_adversaireCourant->marquerMeleeDejaTouchee();
            sf::Vector2f pointImpact(zoneImpact.left + zoneImpact.width / 2.0f, zoneImpact.top + zoneImpact.height / 2.0f);
            bool vientDeLaDroite = (m_adversaireCourant->getPositionX() >= m_heroCourant->getPositionX());
            int dirImpact = vientDeLaDroite ? -1 : 1;
            TypeImpactParticule typeImpact = (m_adversaireCourant->getTypeAdversaire() == TypeAdversaire::EvilWizard2)
                ? TypeImpactParticule::ParadeBouclier
                : TypeImpactParticule::FeuVersHero;

            if (m_heroCourant->recevoirImpactProjectile(vientDeLaDroite, m_adversaireCourant->getDegatsMelee())) {
                m_particules.emettre(pointImpact, typeImpact, dirImpact);
                m_audio.jouerSon(IdSon::BlessureHero);
                vieModifiee = true;
            }
            else {
                m_particules.emettre(pointImpact, TypeImpactParticule::ParadeBouclier, vientDeLaDroite ? 1 : -1);
                m_audio.jouerSon(IdSon::ParadeBouclier);
            }
        }
    }

    if (m_chauveSouris.aUneAttaqueActive() && !m_heroCourant->estMort() && !m_heroCourant->estEnRoulade()) {
        sf::FloatRect zoneImpact;
        if (m_chauveSouris.getHitboxAttaque().intersects(m_heroCourant->getHurtbox(), zoneImpact)) {
            m_chauveSouris.marquerAttaqueCommeTouchee();
            sf::Vector2f pointImpact(zoneImpact.left + zoneImpact.width / 2.0f, zoneImpact.top + zoneImpact.height / 2.0f);
            bool vientDeLaDroite = (m_chauveSouris.getPosition().x >= m_heroCourant->getPositionX());

            if (m_heroCourant->recevoirImpactProjectile(vientDeLaDroite, AppConstants::DEGATS_MORSURE_CHAUVE_SOURIS)) {
                m_particules.emettre(pointImpact, TypeImpactParticule::FeuVersHero, vientDeLaDroite ? -1 : 1);
                m_audio.jouerSon(IdSon::BlessureHero, 1.15f);
                vieModifiee = true;
            }
            else {
                m_particules.emettre(pointImpact, TypeImpactParticule::ParadeBouclier, vientDeLaDroite ? 1 : -1);
                m_audio.jouerSon(IdSon::ParadeBouclier);
            }
        }
    }

    if (!m_heroCourant->estMort() && !m_heroCourant->estEnRoulade()) {
        for (auto& slime : m_slimes) {
            if (!slime || !slime->aUneAttaqueActive() || !slime->estVivant()) {
                continue;
            }
            sf::FloatRect zoneImpact;
            if (slime->getHitboxAttaque().intersects(m_heroCourant->getHurtbox(), zoneImpact)) {
                slime->marquerAttaqueCommeTouchee();
                sf::Vector2f pointImpact(zoneImpact.left + zoneImpact.width / 2.0f, zoneImpact.top + zoneImpact.height / 2.0f);
                bool vientDeLaDroite = (slime->getPosition().x >= m_heroCourant->getPositionX());

                if (m_heroCourant->recevoirImpactProjectile(vientDeLaDroite, AppConstants::DEGATS_ATTAQUE_SLIME)) {
                    m_particules.emettre(pointImpact, TypeImpactParticule::FeuVersHero, vientDeLaDroite ? -1 : 1);
                    m_audio.jouerSon(IdSon::BlessureHero, 1.12f);
                    vieModifiee = true;
                }
                else {
                    m_particules.emettre(pointImpact, TypeImpactParticule::ParadeBouclier, vientDeLaDroite ? 1 : -1);
                    m_audio.jouerSon(IdSon::ParadeBouclier);
                }
            }
        }

        for (auto& rat : m_rats) {
            if (!rat || !rat->aUneAttaqueActive() || !rat->estVivant()) {
                continue;
            }
            sf::FloatRect zoneImpact;
            if (rat->getHitboxAttaque().intersects(m_heroCourant->getHurtbox(), zoneImpact)) {
                rat->marquerAttaqueCommeTouchee();
                sf::Vector2f pointImpact(zoneImpact.left + zoneImpact.width / 2.0f, zoneImpact.top + zoneImpact.height / 2.0f);
                bool vientDeLaDroite = (rat->getPosition().x >= m_heroCourant->getPositionX());

                if (m_heroCourant->recevoirImpactProjectile(vientDeLaDroite, AppConstants::DEGATS_MORSURE_RAT)) {
                    m_particules.emettre(pointImpact, TypeImpactParticule::FeuVersHero, vientDeLaDroite ? -1 : 1);
                    m_audio.jouerSon(IdSon::BlessureHero, 1.18f);
                    vieModifiee = true;
                }
                else {
                    m_particules.emettre(pointImpact, TypeImpactParticule::ParadeBouclier, vientDeLaDroite ? 1 : -1);
                    m_audio.jouerSon(IdSon::ParadeBouclier);
                }
            }
        }

        for (auto& mimic : m_mimics) {
            if (!mimic || !mimic->aUneAttaqueActive() || !mimic->estVivant()) {
                continue;
            }
            sf::FloatRect zoneImpact;
            if (mimic->getHitboxAttaque().intersects(m_heroCourant->getHurtbox(), zoneImpact)) {
                mimic->marquerAttaqueCommeTouchee();
                sf::Vector2f pointImpact(zoneImpact.left + zoneImpact.width / 2.0f, zoneImpact.top + zoneImpact.height / 2.0f);
                bool vientDeLaDroite = (mimic->getPosition().x >= m_heroCourant->getPositionX());

                if (m_heroCourant->recevoirImpactProjectile(vientDeLaDroite, AppConstants::DEGATS_ATTAQUE_MIMIC)) {
                    m_particules.emettre(pointImpact, TypeImpactParticule::FeuVersHero, vientDeLaDroite ? -1 : 1);
                    m_audio.jouerSon(IdSon::BlessureHero, 1.05f);
                    vieModifiee = true;
                }
                else {
                    m_particules.emettre(pointImpact, TypeImpactParticule::ParadeBouclier, vientDeLaDroite ? 1 : -1);
                    m_audio.jouerSon(IdSon::ParadeBouclier);
                }
            }
        }

        for (auto& squelette : m_squelettes) {
            if (!squelette || !squelette->aUneAttaqueActive() || !squelette->estVivant()) {
                continue;
            }
            sf::FloatRect zoneImpact;
            if (squelette->getHitboxAttaque().intersects(m_heroCourant->getHurtbox(), zoneImpact)) {
                squelette->marquerAttaqueCommeTouchee();
                sf::Vector2f pointImpact(zoneImpact.left + zoneImpact.width / 2.0f, zoneImpact.top + zoneImpact.height / 2.0f);
                bool vientDeLaDroite = (squelette->getPosition().x >= m_heroCourant->getPositionX());

                if (m_heroCourant->recevoirImpactProjectile(vientDeLaDroite, AppConstants::DEGATS_HACHE_SQUELETTE)) {
                    m_particules.emettre(pointImpact, TypeImpactParticule::FeuVersHero, vientDeLaDroite ? -1 : 1);
                    m_audio.jouerSon(IdSon::BlessureHero, 0.95f);
                    vieModifiee = true;
                }
                else {
                    m_particules.emettre(pointImpact, TypeImpactParticule::ParadeBouclier, vientDeLaDroite ? 1 : -1);
                    m_audio.jouerSon(IdSon::ParadeBouclier);
                }
            }
        }

        sf::FloatRect hurtboxHero = m_heroCourant->getHurtbox();
        for (auto& proj : m_projectiles) {
            if (proj.estEnExplosion() || proj.estProjectileHeros()) {
                continue;
            }
            sf::FloatRect zoneImpact;
            if (proj.getHitbox().intersects(hurtboxHero, zoneImpact)) {
                proj.declencherExplosion();
                bool estOrbe = (proj.getType() == TypeProjectile::OrbeArcaniqueSorciere || proj.getType() == TypeProjectile::OrbeNecromancien);
                m_audio.jouerSon(IdSon::ExplosionBouleDeFeu, estOrbe ? 1.25f : 1.0f);

                sf::Vector2f pointImpact(zoneImpact.left + zoneImpact.width / 2.0f, zoneImpact.top + zoneImpact.height / 2.0f);
                bool vientDeLaDroite = !proj.vaVersLaDroite();
                TypeImpactParticule typeImpact = estOrbe
                    ? TypeImpactParticule::ParadeBouclier
                    : TypeImpactParticule::FeuVersHero;

                if (m_heroCourant->recevoirImpactProjectile(vientDeLaDroite, proj.getDegats())) {
                    m_particules.emettre(pointImpact, typeImpact, vientDeLaDroite ? -1 : 1);
                    m_audio.jouerSon(IdSon::BlessureHero);
                    vieModifiee = true;
                }
                else {
                    m_particules.emettre(pointImpact, TypeImpactParticule::ParadeBouclier, vientDeLaDroite ? 1 : -1);
                    m_audio.jouerSon(IdSon::ParadeBouclier);
                }
            }
        }
    }

    if (vieModifiee) {
        gererFinDeMancheSiNecessaire();
    }
}

void Jeu::dessinerEcranPreparation() {
    m_fenetre.draw(m_voileEcranTitre);

    bool estSolo = (m_etatMatch == EtatMatch::PreparationSolo);
    const float centreX = static_cast<float>(AppConstants::LARGEUR_FENETRE) * 0.5f;

    if (m_kitUi.estInitialisee()) {
        const sf::FloatRect zonePanneau(centreX - 420.0f, 44.0f, 840.0f, 632.0f);
        m_kitUi.dessinerPanneauPierre(m_fenetre, zonePanneau, 3.0f, true);
        m_kitUi.dessinerOrnementsCoins(m_fenetre, zonePanneau, 3.0f, 8.0f);

        m_kitUi.dessinerRubanEntete(m_fenetre, centreX, 24.0f, 740.0f, 3.1f);
        m_kitUi.getPoliceTitre().dessinerTexteCentre(
            m_fenetre,
            estSolo ? "DUEL SOLO  -  PRÉPARATION" : "DUEL 1C1 LOCAL  -  PRÉPARATION",
            centreX,
            38.0f,
            1.9f,
            sf::Color(255, 232, 130)
        );

        m_kitUi.dessinerSeparateur(m_fenetre, centreX, 110.0f, 680.0f, 2.5f);

        std::string texteSousTitre;
        if (estSolo) {
            texteSousTitre = "Configurez votre Héros, l'Arène et vos paramètres avant le combat";
        }
        else {
            texteSousTitre = "Héros J1 vs Boss J2 (3 manches)   |   Manette 1 : " +
                std::string(m_manette.estConnectee() ? "OK" : "Absente") +
                "   |   Manette 2 : " +
                std::string(m_manetteJ2.estConnectee() ? "OK" : "Absente");
        }
        m_kitUi.getPoliceReguliere().dessinerTexteCentre(
            m_fenetre,
            texteSousTitre,
            centreX,
            126.0f,
            1.80f,
            sf::Color(205, 220, 240)
        );

        m_kitUi.dessinerSeparateur(m_fenetre, centreX, 152.0f, 680.0f, 2.5f);

        std::string texteMinion = (m_gameplay.modeMinion == ModeAttributionMinion::Aleatoire)
            ? "Aléatoire (Manche/Boss)"
            : "Fixe (Par Boss)";

        m_zonesClicPreparation.clear();
        const float gaucheContenu = zonePanneau.left + 44.0f;
        const float largeurContenu = zonePanneau.width - 88.0f;
        const float droiteContenu = gaucheContenu + largeurContenu;
        float posY = 166.0f;
        const float hauteurLigne = estSolo ? 41.0f : 37.0f;
        const float espacementLigne = estSolo ? 5.0f : 3.0f;

        auto dessinerOptionCyclique = [&](std::size_t idx, const std::string& libelle, const std::string& valeur) {
            bool estSel = (idx == m_indexSelectionPreparation);
            bool estSurvol = (static_cast<int>(idx) == m_indexSurvolPreparation);
            sf::FloatRect zoneLigne(gaucheContenu, posY, largeurContenu, hauteurLigne);

            m_kitUi.dessinerLigneOption(m_fenetre, zoneLigne, estSel, estSurvol, 2.0f);

            float posYTexte = posY + (hauteurLigne - 14.0f * 1.85f) * 0.5f;
            m_kitUi.getPoliceReguliere().dessinerTexte(
                m_fenetre,
                (estSel ? "> " : "  ") + libelle,
                gaucheContenu + 16.0f,
                posYTexte,
                1.85f,
                estSel ? sf::Color(255, 240, 165) : sf::Color(220, 226, 240)
            );

            m_kitUi.getPoliceReguliere().dessinerTexteDroite(
                m_fenetre,
                "< " + valeur + " >",
                droiteContenu - 18.0f,
                posYTexte,
                1.85f,
                estSel ? sf::Color(150, 235, 255) : sf::Color(190, 205, 230)
            );

            m_zonesClicPreparation.push_back(zoneLigne);
            posY += hauteurLigne + espacementLigne;
            };

        auto dessinerOptionToggle = [&](std::size_t idx, const std::string& libelle, bool etatActif) {
            bool estSel = (idx == m_indexSelectionPreparation);
            bool estSurvol = (static_cast<int>(idx) == m_indexSurvolPreparation);
            sf::FloatRect zoneLigne(gaucheContenu, posY, largeurContenu, hauteurLigne);

            m_kitUi.dessinerLigneOption(m_fenetre, zoneLigne, estSel, estSurvol, 2.0f);

            float posYTexte = posY + (hauteurLigne - 14.0f * 1.85f) * 0.5f;
            m_kitUi.getPoliceReguliere().dessinerTexte(
                m_fenetre,
                (estSel ? "> " : "  ") + libelle,
                gaucheContenu + 16.0f,
                posYTexte,
                1.85f,
                estSel ? sf::Color(255, 240, 165) : sf::Color(220, 226, 240)
            );

            sf::FloatRect zoneToggle = m_kitUi.dessinerToggle(
                m_fenetre,
                droiteContenu - 18.0f,
                posY + hauteurLigne * 0.5f,
                etatActif,
                estSurvol || estSel,
                false,
                2.3f
            );

            m_kitUi.getPoliceReguliere().dessinerTexteDroite(
                m_fenetre,
                etatActif ? "ACTIVÉE" : "DÉSACTIVÉE",
                zoneToggle.left - 14.0f,
                posYTexte,
                1.80f,
                etatActif ? sf::Color(145, 245, 185) : sf::Color(175, 180, 195)
            );

            m_zonesClicPreparation.push_back(zoneLigne);
            posY += hauteurLigne + espacementLigne;
            };

        auto dessinerOptionStepper = [&](std::size_t idx, const std::string& libelle, int valeur, int valMin, int valMax, ZonesClicStepper& outZones) {
            bool estSel = (idx == m_indexSelectionPreparation);
            bool estSurvol = (static_cast<int>(idx) == m_indexSurvolPreparation);
            sf::FloatRect zoneLigne(gaucheContenu, posY, largeurContenu, hauteurLigne);

            m_kitUi.dessinerLigneOption(m_fenetre, zoneLigne, estSel, estSurvol, 2.0f);

            float posYTexte = posY + (hauteurLigne - 14.0f * 1.85f) * 0.5f;
            m_kitUi.getPoliceReguliere().dessinerTexte(
                m_fenetre,
                (estSel ? "> " : "  ") + libelle,
                gaucheContenu + 16.0f,
                posYTexte,
                1.85f,
                estSel ? sf::Color(255, 240, 165) : sf::Color(220, 226, 240)
            );

            bool survolMoins = estSurvol && m_zonesStepperMaxEcran.zoneMoins.contains(m_posSourisPreparation);
            bool survolPlus = estSurvol && m_zonesStepperMaxEcran.zonePlus.contains(m_posSourisPreparation);
            if (&outZones == &m_zonesStepperMaxManche) {
                survolMoins = estSurvol && m_zonesStepperMaxManche.zoneMoins.contains(m_posSourisPreparation);
                survolPlus = estSurvol && m_zonesStepperMaxManche.zonePlus.contains(m_posSourisPreparation);
            }

            outZones = m_kitUi.dessinerStepper(
                m_fenetre,
                droiteContenu - 18.0f,
                posY + hauteurLigne * 0.5f,
                valeur,
                valMin,
                valMax,
                survolMoins,
                survolPlus,
                m_clicMaintenuPreparation && survolMoins,
                m_clicMaintenuPreparation && survolPlus,
                2.1f
            );

            m_zonesClicPreparation.push_back(zoneLigne);
            posY += hauteurLigne + espacementLigne;
            };

        std::size_t idxValider = estSolo ? 6 : 7;
        std::size_t idxRetour = estSolo ? 7 : 8;

        if (estSolo) {
            dessinerOptionCyclique(0, "Héros Joueur 1", MenuPause::getLibelleChoixHeros(m_gameplay.choixHeros));
            dessinerOptionCyclique(1, "Arène du Duel", MenuPause::getLibelleChoixArene(m_gameplay.choixArene));
            dessinerOptionToggle(2, "IA de l'Ennemi", m_gameplay.iaEnnemiActive);
            dessinerOptionCyclique(3, "Attribution Minions", texteMinion);
            dessinerOptionStepper(
                4,
                "Max Minions à l'écran",
                m_gameplay.maxMinionsEcran,
                AppConstants::MIN_MINIONS_SIMULTANES,
                AppConstants::MAX_MINIONS_SIMULTANES_CONFIG,
                m_zonesStepperMaxEcran
            );
            dessinerOptionStepper(
                5,
                "Max Minions / manche",
                m_gameplay.maxInvocationsManche,
                AppConstants::MIN_INVOCATIONS_MANCHE,
                AppConstants::MAX_INVOCATIONS_MANCHE,
                m_zonesStepperMaxManche
            );
        }
        else {
            std::string labelControles1v1 = (m_manette.estConnectee() && m_manetteJ2.estConnectee())
                ? MenuPause::getLibelleModeJeu(m_gameplay.modeJeu)
                : (MenuPause::getLibelleModeJeu(m_gameplay.modeJeu) + " (1 manette)");

            dessinerOptionCyclique(0, "Héros Joueur 1", MenuPause::getLibelleChoixHeros(m_gameplay.choixHeros));
            dessinerOptionCyclique(1, "Contrôles J1 / J2", labelControles1v1);
            dessinerOptionCyclique(2, "Boss 1c1 (3 manches)", MenuPause::getLibelleChoixBoss(m_gameplay.choixBoss1v1));
            dessinerOptionCyclique(3, "Arène du Duel", MenuPause::getLibelleChoixArene(m_gameplay.choixArene));
            dessinerOptionCyclique(4, "Attribution Minions", texteMinion);
            dessinerOptionStepper(
                5,
                "Max Minions à l'écran",
                m_gameplay.maxMinionsEcran,
                AppConstants::MIN_MINIONS_SIMULTANES,
                AppConstants::MAX_MINIONS_SIMULTANES_CONFIG,
                m_zonesStepperMaxEcran
            );
            dessinerOptionStepper(
                6,
                "Max Minions / manche",
                m_gameplay.maxInvocationsManche,
                AppConstants::MIN_INVOCATIONS_MANCHE,
                AppConstants::MAX_INVOCATIONS_MANCHE,
                m_zonesStepperMaxManche
            );
        }

        posY += 4.0f;

        {
            bool estSel = (idxValider == m_indexSelectionPreparation);
            bool estSurvol = (static_cast<int>(idxValider) == m_indexSurvolPreparation);
            sf::FloatRect zoneBtnValider(centreX - 270.0f, posY, 540.0f, 42.0f);

            EtatBoutonPierre etatBtn = EtatBoutonPierre::Normal;
            if (estSel && m_clicMaintenuPreparation && estSurvol) etatBtn = EtatBoutonPierre::Pressed;
            else if (estSurvol && !estSel) etatBtn = EtatBoutonPierre::Hover;
            else if (estSel) etatBtn = EtatBoutonPierre::Focused;

            std::string libelleLancer = estSolo ? "VALIDER ET LANCER LE DUEL" : "VALIDER ET LANCER LE DUEL 1C1";
            if (estSel) {
                libelleLancer = "> " + libelleLancer + " <";
            }
            m_kitUi.dessinerBoutonLarge(
                m_fenetre,
                zoneBtnValider,
                libelleLancer,
                etatBtn,
                3.0f,
                1.32f,
                sf::Color(185, 255, 205)
            );
            m_zonesClicPreparation.push_back(zoneBtnValider);
            posY += 46.0f;
        }

        {
            bool estSel = (idxRetour == m_indexSelectionPreparation);
            bool estSurvol = (static_cast<int>(idxRetour) == m_indexSurvolPreparation);
            sf::FloatRect zoneBtnRetour(centreX - 230.0f, posY, 460.0f, 36.0f);

            EtatBoutonPierre etatBtn = EtatBoutonPierre::Normal;
            if (estSel && m_clicMaintenuPreparation && estSurvol) etatBtn = EtatBoutonPierre::Pressed;
            else if (estSurvol && !estSel) etatBtn = EtatBoutonPierre::Hover;
            else if (estSel) etatBtn = EtatBoutonPierre::Focused;

            std::string libelleRetour = estSel ? "> RETOUR À L'ÉCRAN D'ACCUEIL <" : "RETOUR À L'ÉCRAN D'ACCUEIL";
            m_kitUi.dessinerBoutonLarge(
                m_fenetre,
                zoneBtnRetour,
                libelleRetour,
                etatBtn,
                2.5f,
                1.12f
            );
            m_zonesClicPreparation.push_back(zoneBtnRetour);
        }

        const sf::FloatRect zonePied(centreX - 360.0f, 622.0f, 720.0f, 34.0f);
        m_kitUi.dessinerPanneauEncastre(m_fenetre, zonePied, 2.0f);
        m_kitUi.getPolicePetite().dessinerTexteCentre(
            m_fenetre,
            "Haut/Bas : Choisir  |  Gauche/Droite : Modifier  |  Entrée/Croix : Valider  |  Échap/Rond : Accueil",
            centreX,
            633.0f,
            1.85f,
            sf::Color(180, 195, 220)
        );
        return;
    }

    sf::RectangleShape panneau(sf::Vector2f(780.0f, 560.0f));
    panneau.setPosition(
        (static_cast<float>(AppConstants::LARGEUR_FENETRE) - 780.0f) / 2.0f,
        74.0f
    );
    panneau.setFillColor(sf::Color(16, 18, 28, 242));
    panneau.setOutlineThickness(2.0f);
    panneau.setOutlineColor(sf::Color(225, 185, 85));
    m_fenetre.draw(panneau);

    float gaucheContenu = panneau.getPosition().x + 44.0f;
    float largeurContenu = panneau.getSize().x - 88.0f;

    sf::Text titre;
    titre.setFont(m_policeHud);
    titre.setCharacterSize(28);
    titre.setStyle(sf::Text::Bold);
    titre.setFillColor(sf::Color(255, 232, 130));
    titre.setString(estSolo ? "CONFIGURATION DU DUEL  -  JEU SOLO" : "CONFIGURATION DU DUEL  -  JEU 1C1 LOCAL");
    titre.setPosition(gaucheContenu, panneau.getPosition().y + 20.0f);
    m_fenetre.draw(titre);

    sf::Text sousTitre;
    sousTitre.setFont(m_policeHud);
    sousTitre.setCharacterSize(15);
    sousTitre.setFillColor(sf::Color(185, 195, 215));
    if (estSolo) {
        sousTitre.setString("Selectionnez votre Heros, l'Arene et vos parametres avant d'entrer dans le combat");
    }
    else {
        std::string statutManettes = "Manette 1 : " + std::string(m_manette.estConnectee() ? "OK" : "Absente") +
            "  |  Manette 2 : " + std::string(m_manetteJ2.estConnectee() ? "OK" : "Absente");
        sousTitre.setString("Selection du Heros J1 et du Boss J2 (3 manches)  -  " + statutManettes);
    }
    sousTitre.setPosition(gaucheContenu, panneau.getPosition().y + 56.0f);
    m_fenetre.draw(sousTitre);

    std::string texteMinion = (m_gameplay.modeMinion == ModeAttributionMinion::Aleatoire)
        ? "Aleatoire (Manche/Boss)"
        : "Fixe (Par Boss)";

    std::vector<std::string> lignes;
    std::size_t indexBoutonValider = 0;

    if (estSolo) {
        std::string labelIa = m_gameplay.iaEnnemiActive ? "< Activee (ON) >" : "< Desactivee (OFF) >";
        lignes = {
            "Heros Joueur 1       : < " + MenuPause::getLibelleChoixHeros(m_gameplay.choixHeros) + " >",
            "Arene du Duel        : < " + MenuPause::getLibelleChoixArene(m_gameplay.choixArene) + " >",
            "IA de l'Ennemi       : " + labelIa,
            "Attribution Minions  : < " + texteMinion + " >",
            "Max Minions a l'ecran: < " + std::to_string(m_gameplay.maxMinionsEcran) + " simultane(s) >",
            "Max Minions / manche : < " + std::to_string(m_gameplay.maxInvocationsManche) + " par manche >",
            "VALIDER ET LANCER LE DUEL",
            "< Retour a l'ecran d'accueil"
        };
        indexBoutonValider = 6;
    }
    else {
        std::string labelControles1v1 = (m_manette.estConnectee() && m_manetteJ2.estConnectee())
            ? ("< " + MenuPause::getLibelleModeJeu(m_gameplay.modeJeu) + " >")
            : ("[" + MenuPause::getLibelleModeJeu(m_gameplay.modeJeu) + "] (1 manette)");

        lignes = {
            "Heros Joueur 1       : < " + MenuPause::getLibelleChoixHeros(m_gameplay.choixHeros) + " >",
            "Controles J1 / J2    : " + labelControles1v1,
            "Boss 1c1 (3 manches) : < " + MenuPause::getLibelleChoixBoss(m_gameplay.choixBoss1v1) + " >",
            "Arene du Duel        : < " + MenuPause::getLibelleChoixArene(m_gameplay.choixArene) + " >",
            "Attribution Minions  : < " + texteMinion + " >",
            "Max Minions a l'ecran: < " + std::to_string(m_gameplay.maxMinionsEcran) + " simultane(s) >",
            "Max Minions / manche : < " + std::to_string(m_gameplay.maxInvocationsManche) + " par manche >",
            "VALIDER ET LANCER LE DUEL 1C1",
            "< Retour a l'ecran d'accueil"
        };
        indexBoutonValider = 7;
    }

    m_zonesClicPreparation.clear();
    float posY = panneau.getPosition().y + 92.0f;
    float hauteurLigne = estSolo ? 42.0f : 39.0f;

    for (std::size_t i = 0; i < lignes.size(); ++i) {
        bool estSel = (i == m_indexSelectionPreparation);
        bool estBoutonLancer = (i == indexBoutonValider);

        sf::RectangleShape fond(sf::Vector2f(largeurContenu, hauteurLigne - 4.0f));
        fond.setPosition(gaucheContenu, posY);

        if (estBoutonLancer) {
            fond.setFillColor(estSel ? sf::Color(48, 118, 72, 235) : sf::Color(28, 72, 46, 210));
            fond.setOutlineThickness(estSel ? 2.0f : 1.2f);
            fond.setOutlineColor(estSel ? sf::Color(150, 255, 175) : sf::Color(85, 165, 110));
        }
        else if (estSel) {
            fond.setFillColor(sf::Color(55, 75, 115, 225));
            fond.setOutlineThickness(1.5f);
            fond.setOutlineColor(sf::Color(245, 210, 105));
        }
        else {
            fond.setFillColor(sf::Color(26, 30, 44, 175));
        }
        m_fenetre.draw(fond);

        sf::Text txt;
        txt.setFont(m_policeHud);
        txt.setCharacterSize(17);
        if (estBoutonLancer) {
            txt.setStyle(sf::Text::Bold);
            txt.setFillColor(estSel ? sf::Color(215, 255, 220) : sf::Color(165, 235, 180));
        }
        else {
            txt.setFillColor(estSel ? sf::Color(255, 240, 165) : sf::Color(220, 225, 235));
        }
        txt.setString((estSel ? "> " : "  ") + lignes[i]);
        txt.setPosition(gaucheContenu + 14.0f, posY + (hauteurLigne - 22.0f) * 0.42f);
        m_fenetre.draw(txt);

        m_zonesClicPreparation.push_back(fond.getGlobalBounds());
        posY += hauteurLigne;
    }

    sf::Text aide;
    aide.setFont(m_policeHud);
    aide.setCharacterSize(14);
    aide.setFillColor(sf::Color(165, 175, 195));
    aide.setString("Haut/Bas : Choisir  |  Gauche/Droite : Modifier  |  Entree/Croix : Valider  |  Echap/Rond : Accueil");
    aide.setPosition(gaucheContenu, panneau.getPosition().y + panneau.getSize().y - 28.0f);
    m_fenetre.draw(aide);
}

void Jeu::rendre() {
    m_fenetre.clear(sf::Color(12, 14, 24));
    m_fenetre.setView(m_vueLogique);

    m_decor.dessiner(m_fenetre, m_afficherHitboxes);
    m_heroCourant->dessiner(m_fenetre, m_afficherHitboxes);

    m_adversaireCourant->dessiner(m_fenetre, m_afficherHitboxes);
    bool dessinerBat = (m_gameplay.modeJeu == ModeJeu::EnLigneJcJ)
        ? (m_minionHoteReseau == TypeMinionAssignation::ChauveSouris || m_minionClientReseau == TypeMinionAssignation::ChauveSouris)
        : (m_minionAssignationManche == TypeMinionAssignation::ChauveSouris);
    if (dessinerBat) {
        m_chauveSouris.dessiner(m_fenetre, m_afficherHitboxes);
    }

    auto dessinerMinionsSol = [&](const auto& listeMinions) {
        for (const auto& minion : listeMinions) {
            if (!minion) {
                continue;
            }
            minion->dessiner(m_fenetre);
            if (m_afficherHitboxes && minion->estVivant()) {
                sf::FloatRect hb = minion->getHurtbox();
                sf::RectangleShape boiteHb(sf::Vector2f(hb.width, hb.height));
                boiteHb.setPosition(hb.left, hb.top);
                boiteHb.setFillColor(sf::Color(110, 255, 110, 55));
                boiteHb.setOutlineColor(sf::Color::Green);
                boiteHb.setOutlineThickness(2.0f);
                m_fenetre.draw(boiteHb);

                sf::FloatRect atk = minion->getHitboxAttaque();
                if (atk.width > 0.0f && atk.height > 0.0f) {
                    sf::RectangleShape boiteAtk(sf::Vector2f(atk.width, atk.height));
                    boiteAtk.setPosition(atk.left, atk.top);
                    boiteAtk.setFillColor(sf::Color(220, 255, 70, 55));
                    boiteAtk.setOutlineColor(sf::Color::Yellow);
                    boiteAtk.setOutlineThickness(2.0f);
                    m_fenetre.draw(boiteAtk);
                }
            }
        }
        };

    dessinerMinionsSol(m_slimes);
    dessinerMinionsSol(m_rats);
    dessinerMinionsSol(m_mimics);
    dessinerMinionsSol(m_squelettes);

    for (const auto& proj : m_projectiles) {
        proj.dessiner(m_fenetre, m_afficherHitboxes);
    }

    m_particules.dessiner(m_fenetre);
    m_trophees.dessinerNotifications(m_fenetre);

    if (m_etatMatch == EtatMatch::EcranSortie) {
        m_ecranSortie.dessiner(m_fenetre);
        m_fenetre.display();
        return;
    }

    if (m_etatMatch == EtatMatch::SalonEnLigne) {
        dessinerSalonEnLigne();
    }
    else if (m_etatMatch == EtatMatch::PreparationSolo || m_etatMatch == EtatMatch::Preparation1v1) {
        dessinerEcranPreparation();
    }
    else if (m_etatMatch == EtatMatch::EcranTitre) {
        m_fenetre.draw(m_voileEcranTitre);

        const float centreX = static_cast<float>(AppConstants::LARGEUR_FENETRE) * 0.5f;
        const sf::FloatRect zonePanneau(
            centreX - 410.0f,
            66.0f,
            820.0f,
            584.0f
        );

        if (m_kitUi.estInitialisee()) {
            m_kitUi.dessinerPanneauPierre(m_fenetre, zonePanneau, 3.0f, true);
            m_kitUi.dessinerOrnementsCoins(m_fenetre, zonePanneau, 3.0f, 8.0f);

            m_kitUi.dessinerCadreTitrePierre(m_fenetre, centreX, 34.0f, 720.0f, 78.0f);
            m_kitUi.getPoliceTitre().dessinerTexteCentre(
                m_fenetre,
                "HERO KNIGHT  -  DÉFI DE L'ARÈNE",
                centreX,
                60.0f,
                2.0f,
                sf::Color(255, 232, 130)
            );

            m_kitUi.dessinerSeparateur(m_fenetre, centreX, 134.0f, 640.0f, 2.5f);

            bool manetteActive = m_manette.estConnectee();
            bool manetteJ2Active = m_manetteJ2.estConnectee();
            std::string texteStatutManettes = "BEST OF 3   |   Manette 1 : " +
                std::string(manetteActive ? "OK" : "Absente") +
                "   |   Manette 2 : " +
                std::string(manetteJ2Active ? "OK" : "Absente");

            m_kitUi.getPoliceReguliere().dessinerTexteCentre(
                m_fenetre,
                texteStatutManettes,
                centreX,
                156.0f,
                2.0f,
                sf::Color(205, 220, 240)
            );

            m_kitUi.dessinerSeparateur(m_fenetre, centreX, 186.0f, 640.0f, 2.5f);

            bool unContreUnDisponible = manetteActive;
            const std::array<std::string, NOMBRE_OPTIONS_ECRAN_TITRE> optionsTitre = {
                "JEU SOLO",
                unContreUnDisponible ? "JEU 1C1 LOCAL" : "JEU 1C1 LOCAL [Manette requise]",
                "JEU EN LIGNE (JCJ)",
                "TROPHÉES & RÉUSSITES",
                "PARAMÈTRES",
                "QUITTER LE JEU"
            };

            m_zonesClicTitre.clear();
            const float largBtn = 540.0f;
            const float hautBtn = 48.0f;
            const float posXBtn = centreX - largBtn * 0.5f;
            float posYBtn = 212.0f;

            for (std::size_t i = 0; i < optionsTitre.size(); ++i) {
                bool estSel = (i == m_indexSelectionTitre);
                bool estSurvol = (static_cast<int>(i) == m_indexSurvolTitre);
                bool estVerrouille = (i == 1 && !unContreUnDisponible);

                sf::FloatRect zoneBtn(posXBtn, posYBtn, largBtn, hautBtn);
                EtatBoutonPierre etatBtn = EtatBoutonPierre::Normal;

                if (estVerrouille) {
                    etatBtn = EtatBoutonPierre::Disabled;
                }
                else if (estSel && m_clicMaintenuTitre && estSurvol) {
                    etatBtn = EtatBoutonPierre::Pressed;
                }
                else if (estSurvol && !estSel) {
                    etatBtn = EtatBoutonPierre::Hover;
                }
                else if (estSel) {
                    etatBtn = EtatBoutonPierre::Focused;
                }

                std::string libelleBtn = estSel ? ("> " + optionsTitre[i] + " <") : optionsTitre[i];
                m_kitUi.dessinerBoutonLarge(m_fenetre, zoneBtn, libelleBtn, etatBtn, 3.0f, 1.45f);

                m_zonesClicTitre.push_back(zoneBtn);
                posYBtn += 56.0f;
            }

            const sf::FloatRect zonePied(centreX - 350.0f, 562.0f, 700.0f, 44.0f);
            m_kitUi.dessinerPanneauEncastre(m_fenetre, zonePied, 2.0f);

            std::string texteAide = manetteActive
                ? "Haut/Bas : Choisir   |   Croix / Entrée : Valider   |   Rond / Échap : Quitter"
                : "Haut/Bas : Choisir   |   Entrée / Espace : Valider   |   Échap : Quitter";

            m_kitUi.getPolicePetite().dessinerTexteCentre(
                m_fenetre,
                texteAide,
                centreX,
                577.0f,
                2.0f,
                sf::Color(180, 195, 220)
            );

            m_kitUi.dessinerInviteClignotanteTitre(
                m_fenetre,
                centreX,
                628.0f,
                m_horlogeUiSec,
                manetteActive,
                2.0f
            );
        }
        else {
            m_fenetre.draw(m_panneauEcranTitre);
            m_fenetre.draw(m_titrePrincipal);
            m_fenetre.draw(m_sousTitrePrincipal);

            bool unContreUnDisponible = m_manette.estConnectee();
            const std::array<std::string, NOMBRE_OPTIONS_ECRAN_TITRE> optionsTitre = {
                "JEU SOLO",
                unContreUnDisponible ? "JEU 1C1 LOCAL" : "JEU 1C1 LOCAL [Manette requise]",
                "JEU EN LIGNE (JCJ)",
                "TROPHEES & REUSSITES",
                "PARAMETRES",
                "QUITTER LE JEU"
            };

            m_zonesClicTitre.clear();
            float largBtn = 480.0f;
            float hautBtn = 42.0f;
            float posXBtn = (static_cast<float>(AppConstants::LARGEUR_FENETRE) - largBtn) / 2.0f;
            float posYBtn = 200.0f;

            for (std::size_t i = 0; i < optionsTitre.size(); ++i) {
                bool estSel = (i == m_indexSelectionTitre);
                bool estVerrouille = (i == 1 && !unContreUnDisponible);

                sf::RectangleShape btn(sf::Vector2f(largBtn, hautBtn));
                btn.setPosition(posXBtn, posYBtn);
                btn.setFillColor(estSel ? sf::Color(65, 85, 130, 235) : sf::Color(26, 30, 44, 210));
                btn.setOutlineThickness(estSel ? 2.0f : 1.0f);
                btn.setOutlineColor(estSel ? sf::Color(245, 210, 105) : sf::Color(90, 95, 115));
                m_fenetre.draw(btn);

                sf::Text txt;
                txt.setFont(m_policeHud);
                txt.setCharacterSize(17);
                txt.setStyle(sf::Text::Bold);
                if (estVerrouille) {
                    txt.setFillColor(estSel ? sf::Color(175, 170, 150) : sf::Color(135, 140, 155));
                }
                else {
                    txt.setFillColor(estSel ? sf::Color(255, 240, 165) : sf::Color(210, 215, 230));
                }
                txt.setString((estSel ? "> " : "  ") + optionsTitre[i]);
                sf::FloatRect bTxt = txt.getLocalBounds();
                txt.setPosition(
                    posXBtn + (largBtn - bTxt.width) / 2.0f - bTxt.left,
                    posYBtn + 9.0f
                );
                m_fenetre.draw(txt);

                m_zonesClicTitre.push_back(btn.getGlobalBounds());
                posYBtn += 50.0f;
            }

            m_fenetre.draw(m_inviteDemarrerTitre);
        }
    }
    else {
        if (m_kitUi.estInitialisee()) {
            const float largeurFenetre = static_cast<float>(AppConstants::LARGEUR_FENETRE);
            const float margeX = 14.0f;
            const float largScore = largeurFenetre - margeX * 2.0f;
            const float hautScore = 74.0f;
            const sf::FloatRect zoneScore(margeX, 10.0f, largScore, hautScore);
            const float centreScoreX = zoneScore.left + zoneScore.width * 0.5f;

            m_kitUi.dessinerPanneauPierre(m_fenetre, zoneScore, 2.2f, true);
            m_kitUi.dessinerOrnementsCoins(m_fenetre, zoneScore, 2.0f, 6.0f);

            auto construirePastilles = [](int victoires) {
                std::string pastilles = "[";
                for (int i = 0; i < AppConstants::MANCHES_POUR_VICTOIRE; ++i) {
                    if (i > 0) {
                        pastilles += " ";
                    }
                    pastilles += (i < victoires) ? "*" : "-";
                }
                pastilles += "]";
                return pastilles;
                };

            std::string titreManche = (m_gameplay.modeJeu == ModeJeu::EnLigneJcJ)
                ? ("JCJ EN LIGNE   -   MANCHE " + std::to_string(m_mancheActuelle) + " / 3")
                : ("MANCHE " + std::to_string(m_mancheActuelle) + " / 3   -   " + m_decor.getNomAreneActive());

            m_kitUi.getPoliceReguliere().dessinerTexteCentre(
                m_fenetre,
                titreManche,
                centreScoreX,
                zoneScore.top + 10.0f,
                1.60f,
                sf::Color(255, 232, 135)
            );

            std::string scoreChiffres = std::to_string(m_victoiresHero) + "-" + std::to_string(m_victoiresAdversaire);
            m_kitUi.dessinerChiffresHud(
                m_fenetre,
                scoreChiffres,
                centreScoreX,
                zoneScore.top + 44.0f,
                CouleurChiffresHud::Or,
                2.15f
            );

            std::string nomGauche = (m_gameplay.modeJeu == ModeJeu::EnLigneJcJ)
                ? getLibelleCombattantReseau(m_combattantHoteReseau)
                : (m_heroCourant ? m_heroCourant->getNomAffichage() : "CHEVALIER");
            std::string etiquetteGauche = (m_gameplay.modeJeu == ModeJeu::EnLigneJcJ) ? "J1 (HÔTE)" : "JOUEUR 1";

            m_kitUi.getPoliceReguliere().dessinerTexte(
                m_fenetre,
                nomGauche + "   " + construirePastilles(m_victoiresHero),
                zoneScore.left + 26.0f,
                zoneScore.top + 14.0f,
                1.75f,
                sf::Color(150, 240, 190)
            );
            m_kitUi.getPolicePetite().dessinerTexte(
                m_fenetre,
                etiquetteGauche,
                zoneScore.left + 26.0f,
                zoneScore.top + 43.0f,
                1.55f,
                sf::Color(175, 200, 195)
            );

            std::string nomAdversaire = (m_gameplay.modeJeu == ModeJeu::EnLigneJcJ)
                ? getLibelleCombattantReseau(m_combattantClientReseau)
                : m_adversaireCourant->getNomAffichage();
            int restants = std::max(0, m_gameplay.maxInvocationsManche - m_invocationsMinionManche);
            std::string infoMinionDroite = (m_gameplay.modeJeu == ModeJeu::EnLigneJcJ)
                ? ("+ " + getLibelleMinionCourt(m_minionClientReseau))
                : ("+ " + getLibelleMinionCourt(m_minionAssignationManche) + " (" + std::to_string(restants) + "/" + std::to_string(m_gameplay.maxInvocationsManche) + ")");

            m_kitUi.getPoliceReguliere().dessinerTexteDroite(
                m_fenetre,
                construirePastilles(m_victoiresAdversaire) + "   " + nomAdversaire + "  " + infoMinionDroite,
                zoneScore.left + zoneScore.width - 26.0f,
                zoneScore.top + 14.0f,
                1.75f,
                sf::Color(250, 175, 155)
            );
            m_kitUi.getPolicePetite().dessinerTexteDroite(
                m_fenetre,
                m_texteHud.getString().toAnsiString(),
                zoneScore.left + zoneScore.width - 26.0f,
                zoneScore.top + 43.0f,
                1.45f,
                sf::Color(175, 185, 205)
            );
        }
        else {
            m_fenetre.draw(m_fondScoreMatch);
            m_fenetre.draw(m_texteScoreMatch);
        }

        if (m_gameplay.modeJeu == ModeJeu::EnLigneJcJ && m_enPauseReseauHote && !m_menuPause.estOuvert()) {
            const float centreX = static_cast<float>(AppConstants::LARGEUR_FENETRE) * 0.5f;
            if (m_kitUi.estInitialisee()) {
                sf::FloatRect bandeauPause(centreX - 280.0f, 315.0f, 560.0f, 82.0f);
                m_kitUi.dessinerPanneauPierre(m_fenetre, bandeauPause, 3.0f, true);
                m_kitUi.dessinerOrnementsCoins(m_fenetre, bandeauPause, 2.8f, 8.0f);
                m_kitUi.dessinerBanniereHud(m_fenetre, TypeBanniereHud::Paused, centreX, 302.0f, 2.1f);
                m_kitUi.getPoliceTitre().dessinerTexteCentre(
                    m_fenetre,
                    "PARTIE MISE EN PAUSE PAR L'HÔTE",
                    centreX,
                    346.0f,
                    1.5f,
                    sf::Color(255, 235, 145)
                );
            }
            else {
                sf::RectangleShape bandeauPause(sf::Vector2f(540.0f, 70.0f));
                bandeauPause.setPosition((static_cast<float>(AppConstants::LARGEUR_FENETRE) - 540.0f) / 2.0f, 320.0f);
                bandeauPause.setFillColor(sf::Color(16, 20, 32, 235));
                bandeauPause.setOutlineThickness(2.0f);
                bandeauPause.setOutlineColor(sf::Color(245, 210, 105));
                m_fenetre.draw(bandeauPause);

                sf::Text txtPause;
                txtPause.setFont(m_policeHud);
                txtPause.setCharacterSize(20);
                txtPause.setStyle(sf::Text::Bold);
                txtPause.setFillColor(sf::Color(255, 235, 145));
                txtPause.setString("PARTIE MISE EN PAUSE PAR L'HOTE");
                sf::FloatRect bp = txtPause.getLocalBounds();
                txtPause.setPosition((static_cast<float>(AppConstants::LARGEUR_FENETRE) - bp.width) / 2.0f, 342.0f);
                m_fenetre.draw(txtPause);
            }
        }

        if (m_etatMatch == EtatMatch::FonduFinMatch || m_etatMatch == EtatMatch::FinMatch) {
            m_fenetre.draw(m_voileFonduFinMatch);
        }
    }

    if (m_menuPause.estOuvert()) {
        m_menuPause.dessiner(
            m_fenetre,
            m_audio,
            m_manette,
            m_manetteJ2,
            m_trophees,
            m_gameplay
        );
    }

    m_ecransMatch.dessiner(m_fenetre, m_manette);

    m_fenetre.display();
}


void Jeu::appliquerRepulsionMinionsTerrestres(float dt) {
    std::vector<Minion*> actifs;
    actifs.reserve(m_slimes.size() + m_rats.size() + m_mimics.size() + m_squelettes.size());

    for (auto& s : m_slimes) {
        if (s && s->estVivant()) actifs.push_back(s.get());
    }
    for (auto& r : m_rats) {
        if (r && r->estVivant()) actifs.push_back(r.get());
    }
    for (auto& m : m_mimics) {
        if (m && m->estVivant()) actifs.push_back(m.get());
    }
    for (auto& sq : m_squelettes) {
        if (sq && sq->estVivant()) actifs.push_back(sq.get());
    }

    if (actifs.size() < 2) {
        return;
    }

    const auto& plateformes = m_decor.getPlateformes();
    const float distanceMin = 54.0f;
    const float forceRepulsion = 195.0f;

    for (std::size_t i = 0; i < actifs.size(); ++i) {
        for (std::size_t j = i + 1; j < actifs.size(); ++j) {
            actifs[i]->appliquerRepulsionAvec(*actifs[j], distanceMin, forceRepulsion, dt, plateformes);
        }
    }
}