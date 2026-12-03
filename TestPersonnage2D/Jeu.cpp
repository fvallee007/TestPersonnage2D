#include "Jeu.h"
#include "AppConstants.h"
#include <iostream>
#include <algorithm>
#include <cmath>

namespace {
    constexpr float INTERVALLE_INVOCATION_MINION_BOSS = 6.50f;
    constexpr float DELAI_INITIAL_INVOCATION_BOSS = 2.60f;
}

Jeu::Jeu()
    : m_fenetre(sf::VideoMode(AppConstants::LARGEUR_FENETRE, AppConstants::HAUTEUR_FENETRE), AppConstants::TITRE_FENETRE)
    , m_adversaireCourant(nullptr)
    , m_modeAttributionMinion(ModeAttributionMinion::Fixe)
    , m_minionAssignationManche(TypeMinionAssignation::Slime)
    , m_timerInvocationMinionAuto(DELAI_INITIAL_INVOCATION_BOSS)
    , m_etatMatch(EtatMatch::EcranTitre)
    , m_generateurAleatoire(std::random_device{}())
    , m_mancheActuelle(1)
    , m_victoiresHero(0)
    , m_victoiresAdversaire(0)
    , m_tempsTransitionFin(0.0f)
    , m_heroGagneDerniereManche(true)
    , m_controleHero(true)
    , m_iaEnnemiActive(true)
    , m_afficherHitboxes(false)
    , m_manetteEtaitConnectee(false)
{
    m_fenetre.setFramerateLimit(AppConstants::FPS_LIMITE);
    m_fenetre.setKeyRepeatEnabled(false);

    m_ennemis[0] = std::make_unique<Worm>();
    m_ennemis[1] = std::make_unique<EvilWizard>();
    m_ennemis[2] = std::make_unique<Sorciere>();
    m_ennemis[3] = std::make_unique<EvilWizard2>();
    m_adversaireCourant = m_ennemis[0].get();
    m_slimes.reserve(AppConstants::MAX_SLIMES_SIMULTANES);
    m_rats.reserve(AppConstants::MAX_SLIMES_SIMULTANES);
    m_mimics.reserve(AppConstants::MAX_SLIMES_SIMULTANES);
}

bool Jeu::initialiser() {
    m_manette.initialiser();
    m_manetteEtaitConnectee = m_manette.estConnectee();
    initialiserHud();
    initialiserEcranTitre();
    m_menuPause.initialiser(m_policeHud);
    m_trophees.initialiser(m_policeHud);
    m_audio.initialiser();

    GestionnaireConfig::charger(AppConstants::CHEMIN_FICHIER_CONFIG, m_audio, m_manette, m_trophees, m_modeAttributionMinion);

    if (!m_ecranSortie.initialiser(m_policeHud) ||
        !m_ecransMatch.initialiser(m_policeHud) ||
        !m_decor.initialiser() ||
        !m_hero.initialiser(m_policeHud) ||
        !m_chauveSouris.initialiser(m_policeHud)) {
        return false;
    }

    for (auto& ennemi : m_ennemis) {
        if (!ennemi->initialiser(m_policeHud)) {
            return false;
        }
    }

    selectionnerAdversaire(TypeAdversaire::FireWorm);
    resoudreAttributionMinionManche();
    m_timerInvocationMinionAuto = DELAI_INITIAL_INVOCATION_BOSS;
    mettreAJourTexteHud();
    mettreAJourScoreHud();
    m_audio.demarrerMusique();
    return true;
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

TypeMinionAssignation Jeu::getMinionFixePourAdversaire(TypeAdversaire type) const {
    switch (type) {
    case TypeAdversaire::EvilWizard:
        return TypeMinionAssignation::ChauveSouris;
    case TypeAdversaire::FireWorm:
        return TypeMinionAssignation::Slime;
    case TypeAdversaire::EvilWizard2:
        return TypeMinionAssignation::Rat;
    case TypeAdversaire::Sorciere:
    default:
        return TypeMinionAssignation::Mimic;
    }
}

void Jeu::resoudreAttributionMinionManche() {
    TypeAdversaire typeBoss = m_adversaireCourant->getTypeAdversaire();
    if (m_modeAttributionMinion == ModeAttributionMinion::Fixe) {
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

void Jeu::invoquerMinionAllie(const sf::Vector2f& positionSol, bool regardeADroite) {
    if (m_minionAssignationManche == TypeMinionAssignation::Slime) {
        if (static_cast<int>(m_slimes.size()) < AppConstants::MAX_SLIMES_SIMULTANES) {
            auto nouveauSlime = std::make_unique<Slime>();
            if (nouveauSlime->initialiser(&m_policeHud)) {
                nouveauSlime->invoquerA(positionSol, regardeADroite);
                m_slimes.push_back(std::move(nouveauSlime));
            }
        }
    }
    else if (m_minionAssignationManche == TypeMinionAssignation::Rat) {
        if (static_cast<int>(m_rats.size()) < AppConstants::MAX_SLIMES_SIMULTANES) {
            auto nouveauRat = std::make_unique<Rat>();
            if (nouveauRat->initialiser(&m_policeHud)) {
                nouveauRat->faireApparaitreA(positionSol, regardeADroite);
                m_rats.push_back(std::move(nouveauRat));
            }
        }
    }
    else if (m_minionAssignationManche == TypeMinionAssignation::Mimic) {
        if (static_cast<int>(m_mimics.size()) < AppConstants::MAX_SLIMES_SIMULTANES) {
            auto nouveauMimic = std::make_unique<Mimic>();
            if (nouveauMimic->initialiser(&m_policeHud)) {
                nouveauMimic->faireApparaitreA(positionSol, regardeADroite);
                m_mimics.push_back(std::move(nouveauMimic));
            }
        }
    }
    else if (m_minionAssignationManche == TypeMinionAssignation::ChauveSouris) {
        if (!m_chauveSouris.estActive() && !m_chauveSouris.estEnAttenteRespawn()) {
            m_chauveSouris.reinitialiserCombat();
        }
    }
}

void Jeu::initialiserHud() {
    if (!m_policeHud.loadFromFile(AppConstants::POLICE_WINDOWS_PRINCIPALE)) {
        if (!m_policeHud.loadFromFile(AppConstants::POLICE_WINDOWS_SECOURS)) {
            std::cerr << "[Avertissement] Impossible de charger une police Windows pour le HUD." << std::endl;
            return;
        }
    }

    m_texteHud.setFont(m_policeHud);
    m_texteHud.setCharacterSize(15);
    m_texteHud.setFillColor(sf::Color(230, 230, 235));
    m_texteHud.setLineSpacing(1.30f);
    m_texteHud.setPosition(22.0f, 18.0f);

    m_fondHud.setPosition(14.0f, 12.0f);
    m_fondHud.setFillColor(sf::Color(15, 15, 20, 195));
    m_fondHud.setOutlineThickness(1.0f);
    m_fondHud.setOutlineColor(sf::Color(80, 80, 95));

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

    m_panneauEcranTitre.setSize(sf::Vector2f(780.0f, 290.0f));
    m_panneauEcranTitre.setPosition(
        (static_cast<float>(AppConstants::LARGEUR_FENETRE) - 780.0f) / 2.0f,
        155.0f
    );
    m_panneauEcranTitre.setFillColor(sf::Color(16, 18, 28, 235));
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
        190.0f
    );

    m_sousTitrePrincipal.setFont(m_policeHud);
    m_sousTitrePrincipal.setCharacterSize(17);
    m_sousTitrePrincipal.setFillColor(sf::Color(200, 210, 230));
    m_sousTitrePrincipal.setString("BEST OF 3  -  ADVERSAIRE ALEATOIRE A CHAQUE MANCHE");

    sf::FloatRect bSousTitre = m_sousTitrePrincipal.getLocalBounds();
    m_sousTitrePrincipal.setPosition(
        (static_cast<float>(AppConstants::LARGEUR_FENETRE) - bSousTitre.width) / 2.0f,
        250.0f
    );

    m_inviteDemarrerTitre.setFont(m_policeHud);
    m_inviteDemarrerTitre.setCharacterSize(18);
    m_inviteDemarrerTitre.setFillColor(sf::Color(145, 225, 175));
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
}

void Jeu::enregistrerEliminationMinion(CategorieTrophee especeMinion, const sf::Vector2f& positionImpact) {
    std::vector<EvenementTrophee> evts = m_trophees.enregistrerEliminationMinion(especeMinion, positionImpact);
    GestionnaireConfig::sauvegarder(AppConstants::CHEMIN_FICHIER_CONFIG, m_audio, m_manette, m_trophees, m_modeAttributionMinion);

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

    std::string nomMinion = "SLIME";
    if (m_minionAssignationManche == TypeMinionAssignation::ChauveSouris) nomMinion = "BAT";
    else if (m_minionAssignationManche == TypeMinionAssignation::Rat) nomMinion = "RAT";
    else if (m_minionAssignationManche == TypeMinionAssignation::Mimic) nomMinion = "MIMIC";

    std::string nomCourtEnnemi = std::string(m_adversaireCourant->getNomAffichage()) + " + " + nomMinion;

    std::string texteScore =
        "MANCHE " + std::to_string(m_mancheActuelle) + " / 3\n" +
        "CHEVALIER " + construirePastilles(m_victoiresHero) + "  " +
        std::to_string(m_victoiresHero) + " - " + std::to_string(m_victoiresAdversaire) +
        "  " + construirePastilles(m_victoiresAdversaire) + " " + nomCourtEnnemi;

    m_texteScoreMatch.setString(texteScore);
    sf::FloatRect bounds = m_texteScoreMatch.getLocalBounds();

    float largeurBoite = bounds.width + 32.0f;
    float hauteurBoite = bounds.height + 22.0f;
    float posXBoite = static_cast<float>(AppConstants::LARGEUR_FENETRE) - largeurBoite - 16.0f;
    float posYBoite = 12.0f;

    m_fondScoreMatch.setSize(sf::Vector2f(largeurBoite, hauteurBoite));
    m_fondScoreMatch.setPosition(posXBoite, posYBoite);
    m_texteScoreMatch.setPosition(posXBoite + 16.0f, posYBoite + 8.0f);
}

void Jeu::mettreAJourTexteHud() {
    std::string etatIa = m_iaEnnemiActive ? "ON" : "OFF";
    bool manetteActive = m_manette.estConnectee();

    if (manetteActive) {
        m_inviteDemarrerTitre.setString(
            "Appuyez sur CROIX ou ENTREE pour commencer le duel\n"
            "               Echap / Rond : Quitter"
        );
    }
    else {
        m_inviteDemarrerTitre.setString(
            "Appuyez sur ENTREE ou ESPACE pour commencer le duel\n"
            "                  Echap : Quitter"
        );
    }
    sf::FloatRect bInvite = m_inviteDemarrerTitre.getLocalBounds();
    m_inviteDemarrerTitre.setPosition(
        (static_cast<float>(AppConstants::LARGEUR_FENETRE) - bInvite.width) / 2.0f,
        325.0f
    );

    if (m_controleHero) {
        if (manetteActive) {
            std::string btnSaut = GestionnaireManette::getNomBoutonPS4(m_manette.getBoutonPourAction(ActionManette::Sauter));
            std::string btnRoulade = GestionnaireManette::getNomBoutonPS4(m_manette.getBoutonPourAction(ActionManette::Roulade));
            std::string btnAtt1 = GestionnaireManette::getNomBoutonPS4(m_manette.getBoutonPourAction(ActionManette::Attaque1));
            std::string btnAtt2 = GestionnaireManette::getNomBoutonPS4(m_manette.getBoutonPourAction(ActionManette::Attaque2));
            std::string btnAtt3 = GestionnaireManette::getNomBoutonPS4(m_manette.getBoutonPourAction(ActionManette::Attaque3));
            std::string btnTab = GestionnaireManette::getNomBoutonPS4(m_manette.getBoutonPourAction(ActionManette::ChangerPersonnage));

            m_texteHud.setString(
                "PERSONNAGE : CHEVALIER [MANETTE PS4] (" + btnTab + " / Tab)\n"
                "  Marcher   : Stick Gauche / Croix dir. (Descendre : Bas)\n"
                "  Courir    : Maintenir R2 + Deplacement\n"
                "  Roulade   : " + btnRoulade + " (Esquive + Stun au contact)\n"
                "  Sauter    : " + btnSaut + " | Garde : Maintenir L2\n"
                "  Attaques  : " + btnAtt1 + " (15) | " + btnAtt2 + " (20) | " + btnAtt3 + " (30)\n"
                "  IA Ennemi [" + etatIa + "] : I | Hitboxes : F1 | Pause : Options / Echap"
            );
        }
        else {
            m_texteHud.setString(
                "PERSONNAGE ACTIF : CHEVALIER (Tab pour changer)\n"
                "  Marcher   : Fleches Gauche/Droite ou A / D\n"
                "  Courir    : Maintenir Shift + Deplacement\n"
                "  Roulade   : E / Ctrl Gauche (Esquive + Stun au contact)\n"
                "  Sauter    : Espace / Haut / W (Descendre : Bas / S)\n"
                "  Attaque 1 : J / Touche 1 / Clic Gauche (15 PV)\n"
                "  Attaque 2 : K / Touche 2 (20 PV)\n"
                "  Attaque 3 : L / Touche 3 / Entree (30 PV)\n"
                "  Garde     : Maintenir C ou Clic Droit\n"
                "  IA Ennemi [" + etatIa + "] : I | Hitboxes : F1 | Pause : Echap / P"
            );
        }
    }
    else {
        TypeAdversaire typeActif = m_adversaireCourant->getTypeAdversaire();
        if (typeActif == TypeAdversaire::EvilWizard2) {
            m_texteHud.setString(
                "PERSONNAGE ACTIF : SORCIER D'OMBRE (Tab pour changer)\n"
                "  Course / Saut  : Fleches / A D (Espace : Sauter, Bas : Descendre)\n"
                "  Spectre Ombre  : J / Touche 1 / Carre / Clic Gauche (18 PV)\n"
                "  Faucheuse      : K / Touche 2 / Triangle / Clic Droit (24 PV)\n"
                "  Subir Degat    : H / Touche 3 | Hitboxes : F1 | Pause : Echap"
            );
        }
        else if (typeActif == TypeAdversaire::Sorciere) {
            m_texteHud.setString(
                "PERSONNAGE ACTIF : SORCIERE (Tab pour changer)\n"
                "  Deplacement    : Fleches / A D (Shift : Courir, Espace : Sauter)\n"
                "  Orbe Arcanique : J / Touche 1 / Carre / Clic Gauche (16 PV)\n"
                "  Faille Foudre  : K / Touche 2 / Triangle / Clic Droit (22 PV)\n"
                "  Subir Degat    : H / Touche 3 | Hitboxes : F1 | Pause : Echap"
            );
        }
        else if (typeActif == TypeAdversaire::EvilWizard) {
            m_texteHud.setString(
                "PERSONNAGE ACTIF : EVIL WIZARD + BAT (Tab pour changer)\n"
                "  Levitation     : Fleches / A W S D ou Stick Gauche\n"
                "  Torrent Flamme : J / Touche 1 / Carre / Clic Gauche (18 PV)\n"
                "  Attraction Mag : K / Touche 2 / Triangle / Clic Droit\n"
                "  Pique Bat      : B | Subir Degat : H / Touche 3 | Pause : Echap"
            );
        }
        else if (manetteActive) {
            std::string btnAtt1 = GestionnaireManette::getNomBoutonPS4(m_manette.getBoutonPourAction(ActionManette::Attaque1));
            std::string btnAtt2 = GestionnaireManette::getNomBoutonPS4(m_manette.getBoutonPourAction(ActionManette::Attaque2));
            std::string btnDegat = GestionnaireManette::getNomBoutonPS4(m_manette.getBoutonPourAction(ActionManette::SubirDegatTest));
            std::string btnTab = GestionnaireManette::getNomBoutonPS4(m_manette.getBoutonPourAction(ActionManette::ChangerPersonnage));

            m_texteHud.setString(
                "PERSONNAGE : FIRE WORM + MINIONS [MANETTE PS4] (" + btnTab + " / Tab)\n"
                "  Marcher        : Stick Gauche / Croix directionnelle\n"
                "  Attaque Feu    : " + btnAtt1 + " / J / Clic Gauche (20 PV)\n"
                "  Aura Psychique : " + btnAtt2 + " / K / Clic Droit (5 PV + Stun 2s)\n"
                "  Invoquer Minion: B | Subir Degat : " + btnDegat + " / H | Pause : Options"
            );
        }
        else {
            m_texteHud.setString(
                "PERSONNAGE ACTIF : FIRE WORM + MINIONS (Tab pour changer)\n"
                "  Marcher        : Fleches Gauche/Droite ou A / D\n"
                "  Attaque Feu    : J / Touche 1 / Entree / Clic Gauche (20 PV)\n"
                "  Aura Psychique : K / Touche 2 / Clic Droit (5 PV + Stun 2s)\n"
                "  Invoquer Minion: B | Subir Degat : H / Touche 3\n"
                "  Mort / Relever : M | Hitboxes : F1 | Pause : Echap / P"
            );
        }
    }

    sf::FloatRect limitesTexte = m_texteHud.getGlobalBounds();
    m_fondHud.setSize(sf::Vector2f(limitesTexte.width + 28.0f, limitesTexte.height + 24.0f));
}

void Jeu::gererFinDeMancheSiNecessaire() {
    if (m_etatMatch != EtatMatch::EnCombat) {
        return;
    }

    bool ennemiMort = m_adversaireCourant->estMort();
    if (!m_hero.estMort() && !ennemiMort) {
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
            GestionnaireConfig::sauvegarder(AppConstants::CHEMIN_FICHIER_CONFIG, m_audio, m_manette, m_trophees, m_modeAttributionMinion);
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
    m_ecransMatch.fermerTout();
    m_victoiresHero = 0;
    m_victoiresAdversaire = 0;
    m_mancheActuelle = 1;
    m_tempsTransitionFin = 0.0f;
    m_timerInvocationMinionAuto = DELAI_INITIAL_INVOCATION_BOSS;
    m_voileFonduFinMatch.setFillColor(sf::Color(6, 8, 14, 0));
    m_etatMatch = EtatMatch::EnCombat;

    m_ennemisElimines.clear();
    choisirAdversaireAleatoire();
    resoudreAttributionMinionManche();

    m_projectiles.clear();
    m_slimes.clear();
    m_rats.clear();
    m_mimics.clear();
    m_particules.vider();
    m_hero.reinitialiserCombat();
    for (auto& ennemi : m_ennemis) {
        ennemi->reinitialiserCombat();
    }
    m_chauveSouris.reinitialiserCombat();
    mettreAJourScoreHud();
    mettreAJourTexteHud();
}

void Jeu::demarrerMancheSuivante() {
    m_ecransMatch.fermerTout();
    m_mancheActuelle++;
    m_tempsTransitionFin = 0.0f;
    m_timerInvocationMinionAuto = DELAI_INITIAL_INVOCATION_BOSS;
    m_etatMatch = EtatMatch::EnCombat;

    if (m_heroGagneDerniereManche) {
        choisirAdversaireAleatoire();
    }
    resoudreAttributionMinionManche();

    m_projectiles.clear();
    m_slimes.clear();
    m_rats.clear();
    m_mimics.clear();
    m_particules.vider();
    m_hero.reinitialiserCombat();
    for (auto& ennemi : m_ennemis) {
        ennemi->reinitialiserCombat();
    }
    m_chauveSouris.reinitialiserCombat();
    mettreAJourScoreHud();
    mettreAJourTexteHud();
}

void Jeu::retournerEcranTitre() {
    m_ecransMatch.fermerTout();
    m_menuPause.fermer();
    m_victoiresHero = 0;
    m_victoiresAdversaire = 0;
    m_mancheActuelle = 1;
    m_tempsTransitionFin = 0.0f;
    m_timerInvocationMinionAuto = DELAI_INITIAL_INVOCATION_BOSS;
    m_voileFonduFinMatch.setFillColor(sf::Color(6, 8, 14, 0));
    m_ennemisElimines.clear();
    selectionnerAdversaire(TypeAdversaire::FireWorm);
    resoudreAttributionMinionManche();
    m_projectiles.clear();
    m_slimes.clear();
    m_rats.clear();
    m_mimics.clear();
    m_particules.vider();
    m_hero.reinitialiserCombat();
    for (auto& ennemi : m_ennemis) {
        ennemi->reinitialiserCombat();
    }
    m_chauveSouris.reinitialiserCombat();
    mettreAJourScoreHud();
    mettreAJourTexteHud();
    m_etatMatch = EtatMatch::EcranTitre;
}

void Jeu::declencherFermetureDouce() {
    if (m_etatMatch == EtatMatch::EcranSortie) {
        return;
    }

    GestionnaireConfig::sauvegarder(AppConstants::CHEMIN_FICHIER_CONFIG, m_audio, m_manette, m_trophees, m_modeAttributionMinion);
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
    else if (ennemiMort && !m_hero.estMort()) {
        issue = IssueSortieMatch::VictoireHero;
    }
    else if (m_hero.estMort() && !ennemiMort) {
        issue = IssueSortieMatch::VictoireAdversaire;
    }

    m_etatMatch = EtatMatch::EcranSortie;
    m_ecranSortie.demarrer(issue, m_adversaireCourant->getTypeAdversaire(), m_audio.getVolumeMusique());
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
    sf::Event evenement;
    while (m_fenetre.pollEvent(evenement)) {
        TypeAdversaire typeActif = m_adversaireCourant->getTypeAdversaire();

        if (evenement.type == sf::Event::Closed) {
            if (m_etatMatch == EtatMatch::EcranSortie) {
                m_fenetre.close();
            }
            else if (m_etatMatch == EtatMatch::EnCombat || m_etatMatch == EtatMatch::TransitionFinManche || m_etatMatch == EtatMatch::FinManche) {
                if (!m_ecransMatch.estConfirmationQuitterMatchOuverte()) {
                    m_menuPause.fermer();
                    m_ecransMatch.ouvrirConfirmationQuitterMatch(typeActif);
                }
            }
            else {
                declencherFermetureDouce();
            }
            continue;
        }

        if (m_etatMatch == EtatMatch::EcranSortie) {
            if (m_ecranSortie.traiterEvenement(evenement, m_manette)) {
                m_fenetre.close();
            }
            continue;
        }

        if (evenement.type == sf::Event::JoystickConnected || evenement.type == sf::Event::JoystickDisconnected) {
            m_manette.traiterConnexion(evenement);
            m_manetteEtaitConnectee = m_manette.estConnectee();
            mettreAJourTexteHud();
        }

        if (m_ecransMatch.estConfirmationQuitterAccueilOuverte()) {
            ActionModal act = m_ecransMatch.traiterEvenement(evenement, m_manette);
            if (act == ActionModal::ConfirmerOui) {
                declencherFermetureDouce();
            }
            else if (act == ActionModal::AnnulerNon) {
                m_ecransMatch.fermerTout();
            }
            continue;
        }

        if (m_ecransMatch.estConfirmationQuitterMatchOuverte()) {
            ActionModal act = m_ecransMatch.traiterEvenement(evenement, m_manette);
            if (act == ActionModal::ConfirmerOui) {
                declencherFermetureDouce();
            }
            else if (act == ActionModal::AnnulerNon) {
                m_ecransMatch.fermerTout();
            }
            continue;
        }

        if (m_ecransMatch.estPanneauInterMancheOuvert()) {
            ActionModal act = m_ecransMatch.traiterEvenement(evenement, m_manette);
            if (act == ActionModal::MancheSuivante) {
                demarrerMancheSuivante();
            }
            continue;
        }

        if (m_ecransMatch.estPanneauFinMatchOuvert()) {
            ActionModal act = m_ecransMatch.traiterEvenement(evenement, m_manette);
            if (act == ActionModal::RejouerMatch) {
                demarrerNouveauMatch();
            }
            else if (act == ActionModal::RetourAccueil) {
                retournerEcranTitre();
            }
            continue;
        }

        if (m_menuPause.estOuvert()) {
            ModeAttributionMinion modeAvant = m_modeAttributionMinion;
            ResultatMenuPause resultat = m_menuPause.traiterEvenement(evenement, m_audio, m_manette, m_modeAttributionMinion);
            if (m_modeAttributionMinion != modeAvant) {
                resoudreAttributionMinionManche();
                mettreAJourScoreHud();
                GestionnaireConfig::sauvegarder(AppConstants::CHEMIN_FICHIER_CONFIG, m_audio, m_manette, m_trophees, m_modeAttributionMinion);
            }

            if (resultat == ResultatMenuPause::ReprendreDuel) {
                GestionnaireConfig::sauvegarder(AppConstants::CHEMIN_FICHIER_CONFIG, m_audio, m_manette, m_trophees, m_modeAttributionMinion);
                mettreAJourTexteHud();
            }
            else if (resultat == ResultatMenuPause::RecommencerDuel) {
                GestionnaireConfig::sauvegarder(AppConstants::CHEMIN_FICHIER_CONFIG, m_audio, m_manette, m_trophees, m_modeAttributionMinion);
                mettreAJourTexteHud();
                demarrerNouveauMatch();
            }
            else if (resultat == ResultatMenuPause::RetourEcranTitre) {
                GestionnaireConfig::sauvegarder(AppConstants::CHEMIN_FICHIER_CONFIG, m_audio, m_manette, m_trophees, m_modeAttributionMinion);
                retournerEcranTitre();
            }
            else if (resultat == ResultatMenuPause::QuitterJeu) {
                GestionnaireConfig::sauvegarder(AppConstants::CHEMIN_FICHIER_CONFIG, m_audio, m_manette, m_trophees, m_modeAttributionMinion);
                m_menuPause.fermer();
                m_ecransMatch.ouvrirConfirmationQuitterMatch(typeActif);
            }
            continue;
        }

        if (m_etatMatch == EtatMatch::EcranTitre) {
            if (evenement.type == sf::Event::KeyPressed) {
                if (evenement.key.code == sf::Keyboard::Enter || evenement.key.code == sf::Keyboard::Space) {
                    demarrerNouveauMatch();
                }
                else if (evenement.key.code == sf::Keyboard::Escape) {
                    m_ecransMatch.ouvrirConfirmationQuitterAccueil();
                }
            }
            else if (evenement.type == sf::Event::JoystickButtonPressed) {
                unsigned int bouton = evenement.joystickButton.button;
                if (bouton == AppConstants::PS4_BOUTON_CROIX) {
                    demarrerNouveauMatch();
                }
                else if (bouton == AppConstants::PS4_BOUTON_ROND) {
                    m_ecransMatch.ouvrirConfirmationQuitterAccueil();
                }
            }
            continue;
        }

        if (m_etatMatch != EtatMatch::EnCombat) {
            continue;
        }

        if (evenement.type == sf::Event::JoystickButtonPressed) {
            ActionManette action = m_manette.traduireBoutonPresse(evenement);
            if (action == ActionManette::Pause) {
                m_menuPause.ouvrir();
                continue;
            }
            if (action == ActionManette::ChangerPersonnage) {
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
            if (evenement.key.code == sf::Keyboard::I) {
                m_iaEnnemiActive = !m_iaEnnemiActive;
                mettreAJourTexteHud();
                continue;
            }
            if (evenement.key.code == sf::Keyboard::Tab) {
                m_controleHero = !m_controleHero;
                mettreAJourTexteHud();
                continue;
            }
        }

        if (m_controleHero) {
            if (evenement.type == sf::Event::JoystickButtonPressed) {
                ActionManette action = m_manette.traduireBoutonPresse(evenement);
                if (action == ActionManette::Sauter) {
                    if (m_hero.sauter()) {
                        m_audio.jouerSon(IdSon::SautHero);
                    }
                }
                else if (action == ActionManette::Roulade) {
                    bool etaitEnRoulade = m_hero.estEnRoulade();
                    m_hero.rouler(m_manette);
                    if (!etaitEnRoulade && m_hero.estEnRoulade()) {
                        m_audio.jouerSon(IdSon::RouladeEsquive);
                    }
                }
                else if (action == ActionManette::Attaque1) {
                    int ancienDegat = m_hero.getDegatsAttaqueActive();
                    m_hero.attaquer(1);
                    if (ancienDegat == 0 && m_hero.getDegatsAttaqueActive() == AppConstants::DEGATS_ATTAQUE1) {
                        m_audio.jouerSon(IdSon::EpeeAttaque1);
                    }
                }
                else if (action == ActionManette::Attaque2) {
                    int ancienDegat = m_hero.getDegatsAttaqueActive();
                    m_hero.attaquer(2);
                    if (ancienDegat == 0 && m_hero.getDegatsAttaqueActive() == AppConstants::DEGATS_ATTAQUE2) {
                        m_audio.jouerSon(IdSon::EpeeAttaque2);
                    }
                }
                else if (action == ActionManette::Attaque3) {
                    int ancienDegat = m_hero.getDegatsAttaqueActive();
                    m_hero.attaquer(3);
                    if (ancienDegat == 0 && m_hero.getDegatsAttaqueActive() == AppConstants::DEGATS_ATTAQUE3) {
                        m_audio.jouerSon(IdSon::EpeeAttaque3);
                    }
                }
            }
            else if (evenement.type == sf::Event::KeyPressed) {
                if (evenement.key.code == sf::Keyboard::Space || evenement.key.code == sf::Keyboard::Up || evenement.key.code == sf::Keyboard::W) {
                    if (m_hero.sauter()) {
                        m_audio.jouerSon(IdSon::SautHero);
                    }
                }
                else if (evenement.key.code == sf::Keyboard::E || evenement.key.code == sf::Keyboard::LControl) {
                    bool etaitEnRoulade = m_hero.estEnRoulade();
                    m_hero.rouler(m_manette);
                    if (!etaitEnRoulade && m_hero.estEnRoulade()) {
                        m_audio.jouerSon(IdSon::RouladeEsquive);
                    }
                }
                else if (evenement.key.code == sf::Keyboard::J || evenement.key.code == sf::Keyboard::Num1 || evenement.key.code == sf::Keyboard::Numpad1) {
                    int ancienDegat = m_hero.getDegatsAttaqueActive();
                    m_hero.attaquer(1);
                    if (ancienDegat == 0 && m_hero.getDegatsAttaqueActive() == AppConstants::DEGATS_ATTAQUE1) {
                        m_audio.jouerSon(IdSon::EpeeAttaque1);
                    }
                }
                else if (evenement.key.code == sf::Keyboard::K || evenement.key.code == sf::Keyboard::Num2 || evenement.key.code == sf::Keyboard::Numpad2) {
                    int ancienDegat = m_hero.getDegatsAttaqueActive();
                    m_hero.attaquer(2);
                    if (ancienDegat == 0 && m_hero.getDegatsAttaqueActive() == AppConstants::DEGATS_ATTAQUE2) {
                        m_audio.jouerSon(IdSon::EpeeAttaque2);
                    }
                }
                else if (evenement.key.code == sf::Keyboard::L || evenement.key.code == sf::Keyboard::Num3 || evenement.key.code == sf::Keyboard::Numpad3 || evenement.key.code == sf::Keyboard::Enter) {
                    int ancienDegat = m_hero.getDegatsAttaqueActive();
                    m_hero.attaquer(3);
                    if (ancienDegat == 0 && m_hero.getDegatsAttaqueActive() == AppConstants::DEGATS_ATTAQUE3) {
                        m_audio.jouerSon(IdSon::EpeeAttaque3);
                    }
                }
            }
            else if (evenement.type == sf::Event::MouseButtonPressed && evenement.mouseButton.button == sf::Mouse::Left) {
                int ancienDegat = m_hero.getDegatsAttaqueActive();
                m_hero.attaquer(1);
                if (ancienDegat == 0 && m_hero.getDegatsAttaqueActive() == AppConstants::DEGATS_ATTAQUE1) {
                    m_audio.jouerSon(IdSon::EpeeAttaque1);
                }
            }
        }
        else {
            ContexteCibleEnnemi contexteCible;
            contexteCible.positionX = m_hero.getPositionX();
            contexteCible.positionY = m_hero.getPositionY();
            contexteCible.estMort = m_hero.estMort();

            if (evenement.type == sf::Event::KeyPressed && evenement.key.code == sf::Keyboard::B) {
                if (m_minionAssignationManche == TypeMinionAssignation::ChauveSouris) {
                    if (m_chauveSouris.lancerPique(m_hero.getPositionX(), m_hero.getPositionY())) {
                        m_audio.jouerSon(IdSon::PiqueChauveSouris);
                    }
                }
                else {
                    invoquerMinionAllie(sf::Vector2f(m_adversaireCourant->getPositionX(), AppConstants::POSITION_SOL_Y),
                        m_hero.getPositionX() >= m_adversaireCourant->getPositionX());
                }
            }

            m_adversaireCourant->traiterEvenementControle(evenement, contexteCible, m_manette, m_audio);
            gererFinDeMancheSiNecessaire();
        }
    }
}

void Jeu::mettreAJour(float dt) {
    m_trophees.mettreAJour(dt);

    if (m_etatMatch == EtatMatch::EcranSortie) {
        if (m_ecranSortie.mettreAJour(dt, m_audio)) {
            m_fenetre.close();
        }
        return;
    }

    bool manetteConnecteeMaintenant = m_manette.estConnectee();
    if (manetteConnecteeMaintenant != m_manetteEtaitConnectee) {
        m_manetteEtaitConnectee = manetteConnecteeMaintenant;
        mettreAJourTexteHud();
    }

    if (m_menuPause.estOuvert()) {
        ModeAttributionMinion modeAvant = m_modeAttributionMinion;
        m_menuPause.mettreAJour(dt, m_audio, m_manette, m_modeAttributionMinion);
        if (m_modeAttributionMinion != modeAvant) {
            resoudreAttributionMinionManche();
            mettreAJourScoreHud();
            GestionnaireConfig::sauvegarder(AppConstants::CHEMIN_FICHIER_CONFIG, m_audio, m_manette, m_trophees, m_modeAttributionMinion);
        }
        return;
    }

    if (m_ecransMatch.estConfirmationQuitterMatchOuverte() ||
        m_ecransMatch.estPanneauInterMancheOuvert() ||
        m_ecransMatch.estPanneauFinMatchOuvert()) {
        m_ecransMatch.mettreAJour(dt, m_manette);
        return;
    }

    if (m_etatMatch == EtatMatch::EcranTitre) {
        m_ecransMatch.mettreAJour(dt, m_manette);
        m_decor.mettreAJour(dt);
        ContexteCibleEnnemi cibleRepos;
        cibleRepos.positionX = m_hero.getPositionX();
        cibleRepos.positionY = m_hero.getPositionY();
        m_hero.mettreAJour(dt, false, m_decor.getHitboxPlateformeRepli(), m_manette);
        m_adversaireCourant->mettreAJour(dt, false, cibleRepos, false, m_decor.getHitboxPlateformeRepli(), m_manette, m_audio);
        return;
    }

    bool combatInteractif = (m_etatMatch == EtatMatch::EnCombat);

    float ancienYHero = m_hero.getPositionY();
    bool etaitEnAirHero = (ancienYHero < AppConstants::POSITION_SOL_Y - 1.0f) && !m_hero.estSurPlateforme();

    m_decor.mettreAJour(dt);
    m_hero.mettreAJour(dt, combatInteractif && m_controleHero, m_decor.getHitboxPlateformeRepli(), m_manette);

    bool estPoseHero = (m_hero.getPositionY() >= AppConstants::POSITION_SOL_Y - 0.5f) || m_hero.estSurPlateforme();
    if (etaitEnAirHero && estPoseHero) {
        m_audio.jouerSon(IdSon::AtterrissageHero);
    }

    sf::FloatRect hurtboxHero = m_hero.getHurtbox();
    ContexteCibleEnnemi contexteCible;
    contexteCible.positionX = m_hero.getPositionX();
    contexteCible.positionY = m_hero.getPositionY();
    contexteCible.centreHurtboxY = hurtboxHero.top + hurtboxHero.height / 2.0f;
    contexteCible.estMort = m_hero.estMort();
    contexteCible.estEtourdi = m_hero.estEtourdi();
    contexteCible.estEnGarde = m_hero.estEnGardeActive();
    contexteCible.estSurPlateforme = m_hero.estSurPlateforme();

    m_adversaireCourant->mettreAJour(
        dt,
        combatInteractif && !m_controleHero,
        contexteCible,
        combatInteractif && m_iaEnnemiActive,
        m_decor.getHitboxPlateformeRepli(),
        m_manette,
        m_audio
    );

    if (m_minionAssignationManche == TypeMinionAssignation::ChauveSouris) {
        bool batEnAttaqueAvant = m_chauveSouris.aUneAttaqueActive();
        bool bossEnCanalisationOuStun = m_adversaireCourant->estChampMagnetiqueActif() || m_adversaireCourant->estEtourdi();
        m_chauveSouris.mettreAJour(
            dt,
            contexteCible,
            bossEnCanalisationOuStun,
            m_adversaireCourant->estMort(),
            combatInteractif && m_iaEnnemiActive
        );
        if (combatInteractif && !batEnAttaqueAvant && m_chauveSouris.aUneAttaqueActive()) {
            m_audio.jouerSon(IdSon::PiqueChauveSouris);
        }
    }

    if (combatInteractif && !m_adversaireCourant->estMort() && m_iaEnnemiActive) {
        bool invocationDeclenchee = false;
        sf::Vector2f posInvocation(m_adversaireCourant->getPositionX(), AppConstants::POSITION_SOL_Y);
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
                float dir = dirInvocation ? 1.0f : -1.0f;
                posInvocation = sf::Vector2f(m_adversaireCourant->getPositionX() + dir * 78.0f, AppConstants::POSITION_SOL_Y);
                invocationDeclenchee = true;
            }
        }

        if (invocationDeclenchee) {
            invoquerMinionAllie(posInvocation, dirInvocation);
        }
    }

    for (auto& slime : m_slimes) {
        if (!slime) {
            continue;
        }
        bool slimeEnAttaqueAvant = slime->aUneAttaqueActive();
        slime->mettreAJour(dt, sf::Vector2f(contexteCible.positionX, contexteCible.positionY), contexteCible.estMort, m_particules, &m_audio);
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
        rat->mettreAJour(dt, sf::Vector2f(contexteCible.positionX, contexteCible.positionY), contexteCible.estMort, m_particules, &m_audio);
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
        mimic->mettreAJour(dt, sf::Vector2f(contexteCible.positionX, contexteCible.positionY), contexteCible.estMort, m_particules, &m_audio);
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

    if (combatInteractif) {
        EmissionProjectileEnnemi emissionProj;
        if (m_adversaireCourant->verifierEtRecupererProjectile(emissionProj)) {
            Projectile proj;
            TypeProjectile typeProj = emissionProj.estOrbeSorciere
                ? TypeProjectile::OrbeArcaniqueSorciere
                : TypeProjectile::BouleDeFeuWorm;
            if (proj.initialiser(emissionProj.positionDepart, emissionProj.directionNormalisee, typeProj)) {
                m_projectiles.push_back(std::move(proj));
                m_audio.jouerSon(emissionProj.sonTir);
            }
        }

        EmissionZoneEnnemi emissionZone;
        if (m_adversaireCourant->verifierEtRecupererZone(emissionZone)) {
            m_particules.emettre(emissionZone.centre, TypeImpactParticule::OndePsychique, 0);
            m_audio.jouerSon(emissionZone.sonExplosion);

            if (!m_hero.estMort() && !m_hero.estEnRoulade()) {
                bool vientDeLaDroite = (emissionZone.centre.x >= m_hero.getPositionX());
                if (emissionZone.estOndePsychiqueWorm) {
                    float centreHeroX = hurtboxHero.left + hurtboxHero.width / 2.0f;
                    float centreHeroY = hurtboxHero.top + hurtboxHero.height / 2.0f;
                    float dx = centreHeroX - emissionZone.centre.x;
                    float dy = centreHeroY - emissionZone.centre.y;
                    if (std::sqrt(dx * dx + dy * dy) <= emissionZone.rayon) {
                        if (m_hero.recevoirOndePsychique(emissionZone.centre.x, emissionZone.degats, emissionZone.dureeStun)) {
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
                    float dx = std::abs(m_hero.getPositionX() - emissionZone.centre.x);
                    float dy = std::abs(m_hero.getPositionY() - emissionZone.centre.y);
                    if (dx <= emissionZone.rayon && dy <= 52.0f) {
                        sf::Vector2f pointImpact(m_hero.getPositionX(), m_hero.getPositionY() - 36.0f);
                        if (m_hero.recevoirImpactProjectile(vientDeLaDroite, emissionZone.degats)) {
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

        if (m_adversaireCourant->estChampMagnetiqueActif() && !m_hero.estMort()) {
            float dx = m_adversaireCourant->getPositionX() - m_hero.getPositionX();
            float dy = m_adversaireCourant->getPositionY() - m_hero.getPositionY();
            if (std::sqrt(dx * dx + dy * dy) <= m_adversaireCourant->getRayonChampMagnetique()) {
                m_hero.appliquerAttractionMagnetique(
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
            m_ecransMatch.ouvrirPanneauFinMatch(m_adversaireCourant->getTypeAdversaire(), heroVainqueurMatch, m_victoiresHero, m_victoiresAdversaire);
        }
    }
}

void Jeu::gererCollisions() {
    if (m_etatMatch != EtatMatch::EnCombat) {
        return;
    }

    bool vieModifiee = false;
    std::vector<sf::FloatRect> hurtboxesEnnemi = m_adversaireCourant->getHurtboxes();

    if (m_hero.peutEtourdirParRoulade() && !m_adversaireCourant->estMort()) {
        sf::FloatRect hurtboxHero = m_hero.getHurtbox();
        for (const sf::FloatRect& hb : hurtboxesEnnemi) {
            sf::FloatRect zoneContact;
            if (hurtboxHero.intersects(hb, zoneContact)) {
                m_hero.marquerImpactRouladeEffectue();
                if (m_adversaireCourant->recevoirImpactRoulade(AppConstants::DUREE_STUN_ROULADE_SUR_WORM)) {
                    sf::Vector2f pointContact(zoneContact.left + zoneContact.width / 2.0f, zoneContact.top + zoneContact.height / 2.0f);
                    int dirImpact = (pointContact.x >= m_hero.getPositionX()) ? 1 : -1;
                    m_particules.emettre(pointContact, TypeImpactParticule::Etourdissement, dirImpact);
                    m_audio.jouerSon(IdSon::StunWormRoulade);
                }
                break;
            }
        }
    }

    if (m_hero.aUneAttaqueActive()) {
        sf::FloatRect hitboxEpee = m_hero.getHitboxAttaque();
        bool coupConsomme = false;

        if (!m_adversaireCourant->estMort()) {
            for (const sf::FloatRect& hb : hurtboxesEnnemi) {
                sf::FloatRect zoneTouchee;
                if (hitboxEpee.intersects(hb, zoneTouchee)) {
                    int degats = m_hero.getDegatsAttaqueActive();
                    int intensite = (degats >= AppConstants::DEGATS_ATTAQUE3) ? 3 : ((degats >= AppConstants::DEGATS_ATTAQUE2) ? 2 : 1);
                    float pitchImpact = (intensite == 3) ? 0.85f : ((intensite == 2) ? 0.96f : 1.08f);
                    sf::Vector2f pointImpact(zoneTouchee.left + zoneTouchee.width / 2.0f, zoneTouchee.top + zoneTouchee.height / 2.0f);
                    int dirImpact = (pointImpact.x >= m_hero.getPositionX()) ? 1 : -1;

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
                int degats = m_hero.getDegatsAttaqueActive();
                sf::Vector2f pointImpact(zoneToucheeBat.left + zoneToucheeBat.width / 2.0f, zoneToucheeBat.top + zoneToucheeBat.height / 2.0f);
                int dirImpact = (pointImpact.x >= m_hero.getPositionX()) ? 1 : -1;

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
                int degats = m_hero.getDegatsAttaqueActive();
                sf::Vector2f pointImpact(zoneToucheeSlime.left + zoneToucheeSlime.width / 2.0f, zoneToucheeSlime.top + zoneToucheeSlime.height / 2.0f);
                int dirImpact = (pointImpact.x >= m_hero.getPositionX()) ? 1 : -1;

                m_particules.emettre(pointImpact, TypeImpactParticule::EpeeVersEnnemi, dirImpact);
                m_audio.jouerSon(IdSon::ImpactEpeeChair, 1.24f);
                sf::Vector2f posSlimeAvantMort = slime->getPosition();
                slime->subirDegats(degats, &m_audio);
                if (!slime->estVivant()) {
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
                int degats = m_hero.getDegatsAttaqueActive();
                sf::Vector2f pointImpact(zoneToucheeRat.left + zoneToucheeRat.width / 2.0f, zoneToucheeRat.top + zoneToucheeRat.height / 2.0f);
                int dirImpact = (pointImpact.x >= m_hero.getPositionX()) ? 1 : -1;

                m_particules.emettre(pointImpact, TypeImpactParticule::EpeeVersEnnemi, dirImpact);
                m_audio.jouerSon(IdSon::ImpactEpeeChair, 1.28f);
                sf::Vector2f posRatAvantMort = rat->getPosition();
                rat->subirDegats(degats, &m_audio);
                if (!rat->estVivant()) {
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
                int degats = m_hero.getDegatsAttaqueActive();
                sf::Vector2f pointImpact(zoneToucheeMimic.left + zoneToucheeMimic.width / 2.0f, zoneToucheeMimic.top + zoneToucheeMimic.height / 2.0f);
                int dirImpact = (pointImpact.x >= m_hero.getPositionX()) ? 1 : -1;

                m_particules.emettre(pointImpact, TypeImpactParticule::EpeeVersEnnemi, dirImpact);
                m_audio.jouerSon(IdSon::ImpactEpeeChair, 1.12f);
                sf::Vector2f posMimicAvantMort = mimic->getPosition();
                mimic->subirDegats(degats, &m_audio);
                if (!mimic->estVivant()) {
                    enregistrerEliminationMinion(CategorieTrophee::Mimic, posMimicAvantMort);
                }
                coupConsomme = true;
                break;
            }
        }

        if (coupConsomme) {
            m_hero.marquerCoupPorte();
        }
    }

    if (m_adversaireCourant->aUneAttaqueMeleeActive() && !m_hero.estMort() && !m_hero.estEnRoulade()) {
        sf::FloatRect zoneImpact;
        if (m_adversaireCourant->getHitboxMelee().intersects(m_hero.getHurtbox(), zoneImpact)) {
            m_adversaireCourant->marquerMeleeDejaTouchee();
            sf::Vector2f pointImpact(zoneImpact.left + zoneImpact.width / 2.0f, zoneImpact.top + zoneImpact.height / 2.0f);
            bool vientDeLaDroite = (m_adversaireCourant->getPositionX() >= m_hero.getPositionX());
            int dirImpact = vientDeLaDroite ? -1 : 1;
            TypeImpactParticule typeImpact = (m_adversaireCourant->getTypeAdversaire() == TypeAdversaire::EvilWizard2)
                ? TypeImpactParticule::ParadeBouclier
                : TypeImpactParticule::FeuVersHero;

            if (m_hero.recevoirImpactProjectile(vientDeLaDroite, m_adversaireCourant->getDegatsMelee())) {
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

    if (m_chauveSouris.aUneAttaqueActive() && !m_hero.estMort() && !m_hero.estEnRoulade()) {
        sf::FloatRect zoneImpact;
        if (m_chauveSouris.getHitboxAttaque().intersects(m_hero.getHurtbox(), zoneImpact)) {
            m_chauveSouris.marquerAttaqueCommeTouchee();
            sf::Vector2f pointImpact(zoneImpact.left + zoneImpact.width / 2.0f, zoneImpact.top + zoneImpact.height / 2.0f);
            bool vientDeLaDroite = (m_chauveSouris.getPosition().x >= m_hero.getPositionX());

            if (m_hero.recevoirImpactProjectile(vientDeLaDroite, AppConstants::DEGATS_MORSURE_CHAUVE_SOURIS)) {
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

    if (!m_hero.estMort() && !m_hero.estEnRoulade()) {
        for (auto& slime : m_slimes) {
            if (!slime || !slime->aUneAttaqueActive() || !slime->estVivant()) {
                continue;
            }
            sf::FloatRect zoneImpact;
            if (slime->getHitboxAttaque().intersects(m_hero.getHurtbox(), zoneImpact)) {
                slime->marquerAttaqueCommeTouchee();
                sf::Vector2f pointImpact(zoneImpact.left + zoneImpact.width / 2.0f, zoneImpact.top + zoneImpact.height / 2.0f);
                bool vientDeLaDroite = (slime->getPosition().x >= m_hero.getPositionX());

                if (m_hero.recevoirImpactProjectile(vientDeLaDroite, AppConstants::DEGATS_ATTAQUE_SLIME)) {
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
            if (rat->getHitboxAttaque().intersects(m_hero.getHurtbox(), zoneImpact)) {
                rat->marquerAttaqueCommeTouchee();
                sf::Vector2f pointImpact(zoneImpact.left + zoneImpact.width / 2.0f, zoneImpact.top + zoneImpact.height / 2.0f);
                bool vientDeLaDroite = (rat->getPosition().x >= m_hero.getPositionX());

                if (m_hero.recevoirImpactProjectile(vientDeLaDroite, AppConstants::DEGATS_MORSURE_RAT)) {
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
            if (mimic->getHitboxAttaque().intersects(m_hero.getHurtbox(), zoneImpact)) {
                mimic->marquerAttaqueCommeTouchee();
                sf::Vector2f pointImpact(zoneImpact.left + zoneImpact.width / 2.0f, zoneImpact.top + zoneImpact.height / 2.0f);
                bool vientDeLaDroite = (mimic->getPosition().x >= m_hero.getPositionX());

                if (m_hero.recevoirImpactProjectile(vientDeLaDroite, AppConstants::DEGATS_ATTAQUE_MIMIC)) {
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

        sf::FloatRect hurtboxHero = m_hero.getHurtbox();
        for (auto& proj : m_projectiles) {
            sf::FloatRect zoneImpact;
            if (!proj.estEnExplosion() && proj.getHitbox().intersects(hurtboxHero, zoneImpact)) {
                proj.declencherExplosion();
                m_audio.jouerSon(IdSon::ExplosionBouleDeFeu, proj.getType() == TypeProjectile::OrbeArcaniqueSorciere ? 1.25f : 1.0f);

                sf::Vector2f pointImpact(zoneImpact.left + zoneImpact.width / 2.0f, zoneImpact.top + zoneImpact.height / 2.0f);
                bool vientDeLaDroite = !proj.vaVersLaDroite();
                TypeImpactParticule typeImpact = (proj.getType() == TypeProjectile::OrbeArcaniqueSorciere)
                    ? TypeImpactParticule::ParadeBouclier
                    : TypeImpactParticule::FeuVersHero;

                if (m_hero.recevoirImpactProjectile(vientDeLaDroite, proj.getDegats())) {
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

void Jeu::rendre() {
    m_fenetre.clear(sf::Color(12, 14, 24));

    m_decor.dessiner(m_fenetre, m_afficherHitboxes);
    m_hero.dessiner(m_fenetre, m_afficherHitboxes);

    m_adversaireCourant->dessiner(m_fenetre, m_afficherHitboxes);
    if (m_minionAssignationManche == TypeMinionAssignation::ChauveSouris) {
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

    if (m_etatMatch == EtatMatch::EcranTitre) {
        m_fenetre.draw(m_voileEcranTitre);
        m_fenetre.draw(m_panneauEcranTitre);
        m_fenetre.draw(m_titrePrincipal);
        m_fenetre.draw(m_sousTitrePrincipal);
        m_fenetre.draw(m_inviteDemarrerTitre);
    }
    else {
        m_fenetre.draw(m_fondHud);
        m_fenetre.draw(m_texteHud);

        m_fenetre.draw(m_fondScoreMatch);
        m_fenetre.draw(m_texteScoreMatch);

        if (m_etatMatch == EtatMatch::FonduFinMatch || m_etatMatch == EtatMatch::FinMatch) {
            m_fenetre.draw(m_voileFonduFinMatch);
        }
    }

    if (m_menuPause.estOuvert()) {
        m_menuPause.dessiner(m_fenetre, m_audio, m_manette, m_trophees, m_modeAttributionMinion);
    }

    m_ecransMatch.dessiner(m_fenetre, m_manette);

    m_fenetre.display();
}