#include "ControleurSalonEnLigne.h"
#include "AppConstants.h"
#include <algorithm>
#include <iterator>

const std::array<ProtocoleReseau::TypeCombattantReseau, 11> ControleurSalonEnLigne::ROSTER_JCJ_COMPLET = {
    ProtocoleReseau::TypeCombattantReseau::HeroKnight,
    ProtocoleReseau::TypeCombattantReseau::Guerrier,
    ProtocoleReseau::TypeCombattantReseau::Duelliste,
    ProtocoleReseau::TypeCombattantReseau::LeafRanger,
    ProtocoleReseau::TypeCombattantReseau::WaterPriestess,
    ProtocoleReseau::TypeCombattantReseau::FireWorm,
    ProtocoleReseau::TypeCombattantReseau::EvilWizard,
    ProtocoleReseau::TypeCombattantReseau::Sorciere,
    ProtocoleReseau::TypeCombattantReseau::EvilWizard2,
    ProtocoleReseau::TypeCombattantReseau::Necromancien,
    ProtocoleReseau::TypeCombattantReseau::Golem
};

ControleurSalonEnLigne::ControleurSalonEnLigne()
    : m_ipSaisieSalon("127.0.0.1")
    , m_portSaisiSalon(ProtocoleReseau::PORT_DEFAUT_JCJ)
    , m_combattantHoteReseau(ProtocoleReseau::TypeCombattantReseau::HeroKnight)
    , m_combattantClientReseau(ProtocoleReseau::TypeCombattantReseau::FireWorm)
    , m_minionHoteReseau(TypeMinionAssignation::Slime)
    , m_minionClientReseau(TypeMinionAssignation::Rat)
{
}

bool ControleurSalonEnLigne::initialiser() {
    return m_apercuSalonEnLigne.initialiser();
}

void ControleurSalonEnLigne::mettreAJour(float dt) {
    m_apercuSalonEnLigne.mettreAJour(dt);
}

void ControleurSalonEnLigne::resoudreDoublonCombattant(
    ProtocoleReseau::TypeCombattantReseau& cible,
    ProtocoleReseau::TypeCombattantReseau interdit,
    int direction) const
{
    auto it = std::find(ROSTER_JCJ_COMPLET.begin(), ROSTER_JCJ_COMPLET.end(), cible);
    int idx = (it != ROSTER_JCJ_COMPLET.end()) ? static_cast<int>(std::distance(ROSTER_JCJ_COMPLET.begin(), it)) : 0;
    const int totalCombattants = static_cast<int>(ROSTER_JCJ_COMPLET.size());
    int dir = (direction >= 0) ? 1 : -1;

    for (int step = 1; step <= totalCombattants; ++step) {
        int suivant = (idx + dir * step) % totalCombattants;
        if (suivant < 0) suivant += totalCombattants;
        if (ROSTER_JCJ_COMPLET[suivant] != interdit) {
            cible = ROSTER_JCJ_COMPLET[suivant];
            break;
        }
    }
}

void ControleurSalonEnLigne::ouvrir(
    ParametresGameplay& gameplay,
    GestionnaireMatch& match,
    std::mt19937& rng,
    GestionnaireAudio& audio)
{
    gameplay.modeJeu = ModeJeu::EnLigneJcJ;
    m_messageNotificationSalon = "Choisissez Hote ou Client, puis selectionnez un combattant distinct";
    m_menuSalonEnLigne.reinitialiserOuverture(m_messageNotificationSalon);
    m_combattantHoteReseau = ProtocoleReseau::encoderHeros(gameplay.choixHeros);
    m_combattantClientReseau = ProtocoleReseau::TypeCombattantReseau::FireWorm;
    if (m_combattantClientReseau == m_combattantHoteReseau) {
        m_combattantClientReseau = ProtocoleReseau::TypeCombattantReseau::Guerrier;
    }
    match.tirerMinionsDistinctsEnLigne(rng, m_minionHoteReseau, m_minionClientReseau);
    audio.jouerSon(IdSon::ParadeBouclier);
}

void ControleurSalonEnLigne::fermerEtDeconnecter(
    GestionnaireReseau& reseau,
    ParametresGameplay& gameplay)
{
    reseau.fermerConnexion(true);
    m_menuSalonEnLigne.setSaisieIpActive(false);
    gameplay.modeJeu = ModeJeu::Solo;
}

ResultatSalonEnLigne ControleurSalonEnLigne::traiterEvenement(
    const sf::Event& evenement,
    const sf::Vector2f& posSourisLogique,
    GestionnaireReseau& reseau,
    GestionnaireMatch& match,
    ParametresGameplay& gameplay,
    std::mt19937& rng,
    GestionnaireAudio& audio)
{
    bool estHote = (reseau.getRole() == RoleReseauJcj::Hote);
    bool estClient = (reseau.getRole() == RoleReseauJcj::Client);
    int direction = 0;

    ActionMenuSalonEnLigne action = m_menuSalonEnLigne.traiterEvenement(
        evenement,
        posSourisLogique,
        estClient,
        m_ipSaisieSalon,
        direction
    );

    if (action == ActionMenuSalonEnLigne::Aucune) {
        return ResultatSalonEnLigne::Aucun;
    }

    switch (action) {
    case ActionMenuSalonEnLigne::DemarrerHote:
        if (reseau.demarrerHote(m_portSaisiSalon)) {
            match.tirerMinionsDistinctsEnLigne(rng, m_minionHoteReseau, m_minionClientReseau);
            m_messageNotificationSalon = "Salon Hôte ouvert sur " + GestionnaireReseau::getAdresseLocale() + ":" + std::to_string(m_portSaisiSalon);
            audio.jouerSon(IdSon::ParadeBouclier);
        }
        else {
            m_messageNotificationSalon = reseau.getDernierStatut();
        }
        break;

    case ActionMenuSalonEnLigne::ConnecterClient:
        if (reseau.connecterAuServeur(m_ipSaisieSalon, m_portSaisiSalon)) {
            m_messageNotificationSalon = reseau.getDernierStatut();
            reseau.envoyerSelectionCombattant(m_combattantClientReseau);
            audio.jouerSon(IdSon::ParadeBouclier);
        }
        else {
            m_messageNotificationSalon = reseau.getDernierStatut();
        }
        break;

    case ActionMenuSalonEnLigne::CyclerCombattant:
        if (estClient) {
            resoudreDoublonCombattant(m_combattantClientReseau, m_combattantHoteReseau, direction);
            reseau.envoyerSelectionCombattant(m_combattantClientReseau);
        }
        else {
            resoudreDoublonCombattant(m_combattantHoteReseau, m_combattantClientReseau, direction);
            if (estHote) {
                reseau.envoyerSelectionCombattant(m_combattantHoteReseau);
            }
        }
        audio.jouerSon(IdSon::ParadeBouclier);
        break;

    case ActionMenuSalonEnLigne::TirerMinionsDistincts:
        if (!estClient) {
            match.tirerMinionsDistinctsEnLigne(rng, m_minionHoteReseau, m_minionClientReseau);
            if (estHote) {
                reseau.envoyerAttributionMinions(
                    m_minionHoteReseau,
                    m_minionClientReseau,
                    gameplay.maxMinionsEcran,
                    gameplay.maxInvocationsManche
                );
            }
            audio.jouerSon(IdSon::ParadeBouclier);
        }
        break;

    case ActionMenuSalonEnLigne::ModifierMaxMinionsEcran:
        if (!estClient) {
            gameplay.maxMinionsEcran = std::clamp(
                gameplay.maxMinionsEcran + direction,
                AppConstants::MIN_MINIONS_SIMULTANES,
                AppConstants::MAX_MINIONS_SIMULTANES_CONFIG
            );
            if (estHote) {
                reseau.envoyerAttributionMinions(
                    m_minionHoteReseau,
                    m_minionClientReseau,
                    gameplay.maxMinionsEcran,
                    gameplay.maxInvocationsManche
                );
            }
            audio.jouerSon(IdSon::ParadeBouclier);
        }
        break;

    case ActionMenuSalonEnLigne::ModifierMaxInvocationsManche:
        if (!estClient) {
            gameplay.maxInvocationsManche = std::clamp(
                gameplay.maxInvocationsManche + direction,
                AppConstants::MIN_INVOCATIONS_MANCHE,
                AppConstants::MAX_INVOCATIONS_MANCHE
            );
            if (estHote) {
                reseau.envoyerAttributionMinions(
                    m_minionHoteReseau,
                    m_minionClientReseau,
                    gameplay.maxMinionsEcran,
                    gameplay.maxInvocationsManche
                );
            }
            audio.jouerSon(IdSon::ParadeBouclier);
        }
        break;

    case ActionMenuSalonEnLigne::LancerMatchEnLigne:
        if (reseau.getRole() == RoleReseauJcj::Hote && reseau.estPairConnecte()) {
            match.tirerMinionsDistinctsEnLigne(rng, m_minionHoteReseau, m_minionClientReseau);
            reseau.envoyerSelectionCombattant(m_combattantHoteReseau);
            reseau.envoyerAttributionMinions(
                m_minionHoteReseau,
                m_minionClientReseau,
                gameplay.maxMinionsEcran,
                gameplay.maxInvocationsManche
            );
            reseau.envoyerDemarrerMatch();
            return ResultatSalonEnLigne::LancerMatchEnLigneAutoritaire;
        }
        else if (reseau.getRole() == RoleReseauJcj::Client) {
            m_messageNotificationSalon = "En attente du lancement par l'Hôte...";
        }
        else {
            m_messageNotificationSalon = "Connectez d'abord les 2 joueurs (Hôte + Client)";
        }
        break;

    case ActionMenuSalonEnLigne::FermerEtRetourTitre:
        fermerEtDeconnecter(reseau, gameplay);
        return ResultatSalonEnLigne::RetourEcranTitre;

    case ActionMenuSalonEnLigne::Aucune:
        break;
    }

    return ResultatSalonEnLigne::Aucun;
}

void ControleurSalonEnLigne::dessiner(
    sf::RenderWindow& fenetre,
    InterfacePixel& kitUi,
    GestionnaireReseau& reseau,
    const sf::RectangleShape& voileFond,
    float horlogeUiSec,
    const ParametresGameplay& gameplay)
{
    bool estClient = (reseau.getRole() == RoleReseauJcj::Client);
    ProtocoleReseau::TypeCombattantReseau monCombattant = estClient ? m_combattantClientReseau : m_combattantHoteReseau;
    ProtocoleReseau::TypeCombattantReseau autreCombattant = estClient ? m_combattantHoteReseau : m_combattantClientReseau;
    TypeMinionAssignation monMinion = estClient ? m_minionClientReseau : m_minionHoteReseau;
    TypeMinionAssignation autreMinion = estClient ? m_minionHoteReseau : m_minionClientReseau;

    ContexteSalonEnLigne ctx;
    ctx.kitUi = &kitUi;
    ctx.apercu = &m_apercuSalonEnLigne;
    ctx.reseau = &reseau;
    ctx.voileFond = &voileFond;
    ctx.horlogeUiSec = horlogeUiSec;
    ctx.ipSaisie = m_ipSaisieSalon;
    ctx.portSaisi = m_portSaisiSalon;
    ctx.messageNotification = m_messageNotificationSalon;
    ctx.combattantHote = m_combattantHoteReseau;
    ctx.combattantClient = m_combattantClientReseau;
    ctx.minionHote = m_minionHoteReseau;
    ctx.minionClient = m_minionClientReseau;
    ctx.maxMinionsEcran = gameplay.maxMinionsEcran;
    ctx.maxInvocationsManche = gameplay.maxInvocationsManche;
    ctx.libelleCombattantMoi = getLibelleCombattantReseau(monCombattant);
    ctx.libelleCombattantAutre = getLibelleCombattantReseau(autreCombattant);
    ctx.libelleMinionMoi = getLibelleMinionCourt(monMinion);
    ctx.libelleMinionAutre = getLibelleMinionCourt(autreMinion);

    m_menuSalonEnLigne.dessiner(fenetre, ctx);
}

std::string ControleurSalonEnLigne::getLibelleCombattantReseau(ProtocoleReseau::TypeCombattantReseau type) {
    switch (type) {
    case ProtocoleReseau::TypeCombattantReseau::HeroKnight:     return "Chevalier (Hero Knight)";
    case ProtocoleReseau::TypeCombattantReseau::Guerrier:       return "Guerrier (Lance & Epee)";
    case ProtocoleReseau::TypeCombattantReseau::Duelliste:      return "Duelliste (Lame Cyan)";
    case ProtocoleReseau::TypeCombattantReseau::LeafRanger:     return "Leaf Ranger (Arc & Dague)";
    case ProtocoleReseau::TypeCombattantReseau::WaterPriestess: return "Water Priestess (Magie d'Eau)";
    case ProtocoleReseau::TypeCombattantReseau::FireWorm:       return "Fire Worm (Boss)";
    case ProtocoleReseau::TypeCombattantReseau::EvilWizard:     return "Evil Wizard (Boss)";
    case ProtocoleReseau::TypeCombattantReseau::Sorciere:       return "Sorciere (Boss)";
    case ProtocoleReseau::TypeCombattantReseau::EvilWizard2:    return "Sorcier d'Ombre (Boss)";
    case ProtocoleReseau::TypeCombattantReseau::Necromancien:   return "Necromancien (Boss)";
    case ProtocoleReseau::TypeCombattantReseau::Golem:          return "Golem de Pierre (Boss)";
    default:                                                    return "Aucun";
    }
}

std::string ControleurSalonEnLigne::getLibelleMinionCourt(TypeMinionAssignation type) {
    switch (type) {
    case TypeMinionAssignation::ChauveSouris: return "BAT";
    case TypeMinionAssignation::Rat:          return "RAT";
    case TypeMinionAssignation::Mimic:        return "MIMIC";
    case TypeMinionAssignation::Squelette:    return "SQUELETTE";
    case TypeMinionAssignation::Undead:       return "UNDEAD";
    case TypeMinionAssignation::FireDemon:    return "FIRE DEMON";
    case TypeMinionAssignation::LittleWorm:   return "LITTLE WORM";
    case TypeMinionAssignation::Minotaure:    return "MINOTAURE";
    case TypeMinionAssignation::Slime:
    default:                                  return "SLIME";
    }
}