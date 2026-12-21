#include "GestionnaireMatch.h"
#include <algorithm>

GestionnaireMatch::GestionnaireMatch()
    : m_mancheActuelle(1)
    , m_victoiresHero(0)
    , m_victoiresAdversaire(0)
    , m_heroGagneDerniereManche(true)
    , m_dernierAdversaireAffronte(TypeAdversaire::FireWorm)
    , m_minionAssignationManche(TypeMinionAssignation::Slime)
{
}

void GestionnaireMatch::reinitialiserMatch() {
    m_mancheActuelle = 1;
    m_victoiresHero = 0;
    m_victoiresAdversaire = 0;
    m_heroGagneDerniereManche = true;
    m_ennemisElimines.clear();
}

void GestionnaireMatch::preparerMancheSuivante() {
    m_mancheActuelle++;
}

void GestionnaireMatch::enregistrerEliminationEnnemi(TypeAdversaire type) {
    if (std::find(m_ennemisElimines.begin(), m_ennemisElimines.end(), type) == m_ennemisElimines.end()) {
        m_ennemisElimines.push_back(type);
    }
}

void GestionnaireMatch::enregistrerVictoireHero() {
    m_heroGagneDerniereManche = true;
    m_victoiresHero++;
}

void GestionnaireMatch::enregistrerVictoireAdversaire() {
    m_heroGagneDerniereManche = false;
    m_victoiresAdversaire++;
}

void GestionnaireMatch::appliquerArenePourManche(int numeroManche, const ParametresGameplay& gameplay, DecorArene& decor) {
    TypeArene areneCible = TypeArene::RempartsCite;

    if (gameplay.choixArene == ChoixArene::RempartsCite) {
        areneCible = TypeArene::RempartsCite;
    }
    else if (gameplay.choixArene == ChoixArene::CrypteDonjon) {
        areneCible = TypeArene::CrypteDonjon;
    }
    else if (gameplay.choixArene == ChoixArene::CimesRocheuses) {
        areneCible = TypeArene::CimesRocheuses;
    }
    else if (gameplay.choixArene == ChoixArene::ForetSombre) {
        areneCible = TypeArene::ForetSombre;
    }
    else if (gameplay.choixArene == ChoixArene::GouffreRocheux) {
        areneCible = TypeArene::GouffreRocheux;
    }
    else if (gameplay.choixArene == ChoixArene::CaverneFantastique) {
        areneCible = TypeArene::CaverneFantastique;
    }
    else if (gameplay.choixArene == ChoixArene::Aleatoire) {
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<int> dist(0, AppConstants::NB_ARENES - 1);
        int tirage = dist(gen);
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
        else if (tirage == 4) {
            areneCible = TypeArene::GouffreRocheux;
        }
        else {
            areneCible = TypeArene::CaverneFantastique;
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

    if (decor.getTypeAreneActive() != areneCible) {
        decor.chargerArene(areneCible);
    }
}

Ennemi* GestionnaireMatch::choisirAdversaireAleatoire(
    const std::array<std::unique_ptr<Ennemi>, 6>& ennemis,
    std::mt19937& generateur)
{
    std::vector<Ennemi*> disponibles;
    for (const auto& ennemi : ennemis) {
        TypeAdversaire candidat = ennemi->getTypeAdversaire();
        bool dejaElimine = std::find(m_ennemisElimines.begin(), m_ennemisElimines.end(), candidat) != m_ennemisElimines.end();
        if (!dejaElimine) {
            disponibles.push_back(ennemi.get());
        }
    }

    if (disponibles.empty()) {
        for (const auto& ennemi : ennemis) {
            disponibles.push_back(ennemi.get());
        }
    }

    std::uniform_int_distribution<std::size_t> dist(0, disponibles.size() - 1);
    Ennemi* choisi = disponibles[dist(generateur)];
    m_dernierAdversaireAffronte = choisi->getTypeAdversaire();
    return choisi;
}

Ennemi* GestionnaireMatch::selectionnerAdversaireDebutMatch(
    const std::array<std::unique_ptr<Ennemi>, 6>& ennemis,
    const ParametresGameplay& gameplay,
    std::mt19937& generateur)
{
    if (gameplay.modeJeu != ModeJeu::Solo && gameplay.choixBoss1v1 != ChoixBoss1v1::Aleatoire) {
        TypeAdversaire cible = TypeAdversaire::FireWorm;
        switch (gameplay.choixBoss1v1) {
        case ChoixBoss1v1::FireWorm:     cible = TypeAdversaire::FireWorm; break;
        case ChoixBoss1v1::EvilWizard:   cible = TypeAdversaire::EvilWizard; break;
        case ChoixBoss1v1::Sorciere:     cible = TypeAdversaire::Sorciere; break;
        case ChoixBoss1v1::EvilWizard2:  cible = TypeAdversaire::EvilWizard2; break;
        case ChoixBoss1v1::Necromancien: cible = TypeAdversaire::Necromancien; break;
        case ChoixBoss1v1::Golem:        cible = TypeAdversaire::Golem; break;
        default: break;
        }
        for (const auto& ennemi : ennemis) {
            if (ennemi->getTypeAdversaire() == cible) {
                m_dernierAdversaireAffronte = cible;
                return ennemi.get();
            }
        }
    }
    return choisirAdversaireAleatoire(ennemis, generateur);
}

TypeMinionAssignation GestionnaireMatch::getMinionFixePourAdversaire(TypeAdversaire type) const {
    switch (type) {
    case TypeAdversaire::EvilWizard:
        return TypeMinionAssignation::ChauveSouris;
    case TypeAdversaire::FireWorm:
        return TypeMinionAssignation::Slime;
    case TypeAdversaire::EvilWizard2:
        return TypeMinionAssignation::Rat;
    case TypeAdversaire::Necromancien:
        return TypeMinionAssignation::Undead;
    case TypeAdversaire::Golem:
        return TypeMinionAssignation::Slime;
    case TypeAdversaire::Sorciere:
    default:
        return TypeMinionAssignation::Mimic;
    }
}

void GestionnaireMatch::resoudreAttributionMinionManche(
    TypeAdversaire typeBoss,
    const ParametresGameplay& gameplay,
    std::mt19937& generateur)
{
    if (gameplay.modeMinion == ModeAttributionMinion::Fixe) {
        m_minionAssignationManche = getMinionFixePourAdversaire(typeBoss);
    }
    else {
        const std::array<TypeMinionAssignation, AppConstants::NB_MINIONS_INVOCABLES_POOL> candidats = {
            TypeMinionAssignation::Slime,
            TypeMinionAssignation::ChauveSouris,
            TypeMinionAssignation::Rat,
            TypeMinionAssignation::Mimic,
            TypeMinionAssignation::Undead,
            TypeMinionAssignation::FireDemon,
            TypeMinionAssignation::LittleWorm,
            TypeMinionAssignation::Minotaure
        };
        std::uniform_int_distribution<std::size_t> dist(0, candidats.size() - 1);
        m_minionAssignationManche = candidats[dist(generateur)];
    }
}

void GestionnaireMatch::tirerMinionsDistinctsEnLigne(
    std::mt19937& generateur,
    TypeMinionAssignation& outMinionHote,
    TypeMinionAssignation& outMinionClient)
{
    std::array<TypeMinionAssignation, AppConstants::NB_MINIONS_INVOCABLES_POOL> pool = {
        TypeMinionAssignation::ChauveSouris,
        TypeMinionAssignation::Slime,
        TypeMinionAssignation::Rat,
        TypeMinionAssignation::Mimic,
        TypeMinionAssignation::Undead,
        TypeMinionAssignation::FireDemon,
        TypeMinionAssignation::LittleWorm,
        TypeMinionAssignation::Minotaure
    };
    std::shuffle(pool.begin(), pool.end(), generateur);
    outMinionHote = pool[0];
    outMinionClient = pool[1];
}   