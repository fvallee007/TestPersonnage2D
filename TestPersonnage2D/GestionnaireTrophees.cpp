#include "GestionnaireTrophees.h"
#include "AppConstants.h"
#include <algorithm>
#include <ostream>

GestionnaireTrophees::GestionnaireTrophees()
    : m_policeChargee(false)
{
    const std::vector<int> paliersEspece = {
        AppConstants::PALIER_TROPHEE_BRONZE,
        AppConstants::PALIER_TROPHEE_ARGENT,
        AppConstants::PALIER_TROPHEE_OR,
        AppConstants::PALIER_TROPHEE_PLATINE
    };

    const std::vector<int> paliersGlobal = {
        AppConstants::PALIER_TROPHEE_BRONZE * 3,
        AppConstants::PALIER_TROPHEE_ARGENT * 3,
        AppConstants::PALIER_TROPHEE_OR * 3,
        AppConstants::PALIER_TROPHEE_PLATINE * 3
    };

    const std::vector<int> paliersVictoires = { 3, 10, 25, 50 };

    m_trophees.emplace_back(
        CategorieTrophee::ChauveSouris,
        "chauves_souris_abattues",
        "Chasseur Nocturne",
        "Chauves-souris abattues",
        paliersEspece
    );

    m_trophees.emplace_back(
        CategorieTrophee::Slime,
        "slimes_abattus",
        "Purificateur d'Acide",
        "Slimes elimines",
        paliersEspece
    );

    m_trophees.emplace_back(
        CategorieTrophee::Rat,
        "rats_abattus",
        "Deratiseur de l'Arene",
        "Rats elimines",
        paliersEspece
    );

    m_trophees.emplace_back(
        CategorieTrophee::Mimic,
        "mimics_abattus",
        "Chasseur de Coffres",
        "Mimics elimines",
        paliersEspece
    );

    m_trophees.emplace_back(
        CategorieTrophee::Squelette,
        "squelettes_abattus",
        "Briseur d'Os",
        "Squelettes elimines",
        paliersEspece
    );

    m_trophees.emplace_back(
        CategorieTrophee::Undead,
        "undeads_abattus",
        "Chasseur de NightBorne",
        "Undeads elimines",
        paliersEspece
    );

    m_trophees.emplace_back(
        CategorieTrophee::FireDemon,
        "fire_demons_abattus",
        "Dompteur de Braises",
        "FireDemons elimines",
        paliersEspece
    );

    m_trophees.emplace_back(
        CategorieTrophee::LittleWorm,
        "little_worms_abattus",
        "Chasseur de Vers",
        "LittleWorms elimines",
        paliersEspece
    );

    m_trophees.emplace_back(
        CategorieTrophee::Minotaure,
        "minotaures_abattus",
        "Dompteur du Labyrinthe",
        "Minotaures elimines",
        paliersEspece
    );

    m_trophees.emplace_back(
        CategorieTrophee::MinionsGlobal,
        "minions_global_abattus",
        "Fleau des Sbires",
        "Total de minions elimines",
        paliersGlobal
    );

    m_trophees.emplace_back(
        CategorieTrophee::VictoiresMatch,
        "victoires_match_hero",
        "Champion de l'Arene",
        "Matchs Best of 3 remportes",
        paliersVictoires
    );

  
}

void GestionnaireTrophees::initialiser(const sf::Font& police) {
    m_police = police;
    m_policeChargee = true;
}

Trophee* GestionnaireTrophees::getTropheeMutable(CategorieTrophee categorie) {
    for (auto& t : m_trophees) {
        if (t.getCategorie() == categorie) {
            return &t;
        }
    }
    return nullptr;
}

const Trophee* GestionnaireTrophees::getTrophee(CategorieTrophee categorie) const {
    for (const auto& t : m_trophees) {
        if (t.getCategorie() == categorie) {
            return &t;
        }
    }
    return nullptr;
}

EvenementTrophee GestionnaireTrophees::enregistrerProgression(CategorieTrophee categorie, int delta) {
    EvenementTrophee evt{};
    evt.categorie = categorie;

    Trophee* trophee = getTropheeMutable(categorie);
    if (!trophee) {
        return evt;
    }

    int palierAtteint = 0;
    bool debloque = trophee->ajouterProgression(delta, palierAtteint);

    evt.titreTrophee = trophee->getTitre();
    evt.compteurActuel = trophee->getCompteur();
    evt.palierAtteint = palierAtteint;
    evt.prochainPalier = trophee->getProchainPalier();
    evt.palierDebloque = debloque;
    evt.nomNiveau = trophee->getNomNiveauActuel();
    evt.couleurNiveau = trophee->getCouleurNiveauActuel();

    return evt;
}

std::vector<EvenementTrophee> GestionnaireTrophees::enregistrerEliminationMinion(
    CategorieTrophee especeMinion,
    const sf::Vector2f& positionImpact
) {
    std::vector<EvenementTrophee> evenements;

    EvenementTrophee evtEspece = enregistrerProgression(especeMinion, 1);
    evenements.push_back(evtEspece);

    EvenementTrophee evtGlobal = enregistrerProgression(CategorieTrophee::MinionsGlobal, 1);
    evenements.push_back(evtGlobal);

    if (evtEspece.palierDebloque) {
        ajouterNotificationDeblocage(positionImpact, evtEspece);
    }
    else {
        std::string nomCourt = "Minion";
        if (especeMinion == CategorieTrophee::Slime) {
            nomCourt = "Slime";
        }
        else if (especeMinion == CategorieTrophee::ChauveSouris) {
            nomCourt = "Bat";
        }
        else if (especeMinion == CategorieTrophee::Rat) {
            nomCourt = "Rat";
        }
        else if (especeMinion == CategorieTrophee::Mimic) {
            nomCourt = "Mimic";
        }
        else if (especeMinion == CategorieTrophee::Squelette) {
            nomCourt = "Squelette";
        }
        else if (especeMinion == CategorieTrophee::Undead) {
            nomCourt = "Undead";
        }
        else if (especeMinion == CategorieTrophee::FireDemon) {
            nomCourt = "FireDemon";
        }
        else if (especeMinion == CategorieTrophee::LittleWorm) {
            nomCourt = "LittleWorm";
        }
        else if (especeMinion == CategorieTrophee::Minotaure) {
            nomCourt = "Minotaure";
        }

        ajouterNotificationProgression(
            positionImpact,
            nomCourt,
            evtEspece.compteurActuel,
            evtEspece.prochainPalier,
            sf::Color(185, 240, 195)
        );
    }

    if (evtGlobal.palierDebloque) {
        sf::Vector2f posDecalee(positionImpact.x, positionImpact.y - 34.0f);
        ajouterNotificationDeblocage(posDecalee, evtGlobal);
    }

    return evenements;
}

void GestionnaireTrophees::ajouterNotificationProgression(
    const sf::Vector2f& pos,
    const std::string& label,
    int compteur,
    int prochainPalier,
    sf::Color couleur
) {
    if (!m_policeChargee) {
        return;
    }

    NotificationFlottante notif;
    notif.textePrincipal.setFont(m_police);
    notif.textePrincipal.setStyle(sf::Text::Bold);
    notif.textePrincipal.setCharacterSize(15);
    notif.textePrincipal.setFillColor(couleur);
    notif.textePrincipal.setOutlineThickness(1.0f);
    notif.textePrincipal.setOutlineColor(sf::Color(12, 14, 20));

    if (prochainPalier > 0) {
        notif.textePrincipal.setString(label + " " + std::to_string(compteur) + " / " + std::to_string(prochainPalier));
    }
    else {
        notif.textePrincipal.setString(label + " " + std::to_string(compteur) + " (PLATINE)");
    }

    sf::FloatRect b = notif.textePrincipal.getLocalBounds();
    notif.textePrincipal.setOrigin(b.width / 2.0f, b.height / 2.0f);
    notif.textePrincipal.setPosition(pos.x, pos.y - 32.0f);
    notif.dureeMax = 1.25f;
    notif.tempsRestant = notif.dureeMax;
    notif.vitesseMontee = 34.0f;

    m_notifications.push_back(std::move(notif));
}

void GestionnaireTrophees::ajouterNotificationDeblocage(const sf::Vector2f& pos, const EvenementTrophee& evt) {
    if (!m_policeChargee) {
        return;
    }

    NotificationFlottante notif;
    notif.textePrincipal.setFont(m_police);
    notif.textePrincipal.setStyle(sf::Text::Bold);
    notif.textePrincipal.setCharacterSize(20);
    notif.textePrincipal.setFillColor(evt.couleurNiveau);
    notif.textePrincipal.setOutlineThickness(1.5f);
    notif.textePrincipal.setOutlineColor(sf::Color(15, 16, 24));
    notif.textePrincipal.setString("TROPHEE " + evt.nomNiveau + " (" + std::to_string(evt.palierAtteint) + ")");

    sf::FloatRect b1 = notif.textePrincipal.getLocalBounds();
    notif.textePrincipal.setOrigin(b1.width / 2.0f, b1.height / 2.0f);
    notif.textePrincipal.setPosition(pos.x, pos.y - 52.0f);

    notif.texteSecondaire.setFont(m_police);
    notif.texteSecondaire.setStyle(sf::Text::Bold);
    notif.texteSecondaire.setCharacterSize(14);
    notif.texteSecondaire.setFillColor(sf::Color(245, 245, 250));
    notif.texteSecondaire.setOutlineThickness(1.0f);
    notif.texteSecondaire.setOutlineColor(sf::Color(15, 16, 24));
    notif.texteSecondaire.setString(evt.titreTrophee);

    sf::FloatRect b2 = notif.texteSecondaire.getLocalBounds();
    notif.texteSecondaire.setOrigin(b2.width / 2.0f, b2.height / 2.0f);
    notif.texteSecondaire.setPosition(pos.x, pos.y - 30.0f);

    notif.aTexteSecondaire = true;
    notif.dureeMax = 2.60f;
    notif.tempsRestant = notif.dureeMax;
    notif.vitesseMontee = 28.0f;

    m_notifications.push_back(std::move(notif));
}

void GestionnaireTrophees::mettreAJour(float dt) {
    for (auto& notif : m_notifications) {
        notif.tempsRestant -= dt;
        float dy = -notif.vitesseMontee * dt;
        notif.textePrincipal.move(0.0f, dy);
        if (notif.aTexteSecondaire) {
            notif.texteSecondaire.move(0.0f, dy);
        }

        float ratio = std::clamp(notif.tempsRestant / notif.dureeMax, 0.0f, 1.0f);
        sf::Uint8 alpha = static_cast<sf::Uint8>(255.0f * ratio);

        sf::Color c1 = notif.textePrincipal.getFillColor();
        c1.a = alpha;
        notif.textePrincipal.setFillColor(c1);

        sf::Color o1 = notif.textePrincipal.getOutlineColor();
        o1.a = alpha;
        notif.textePrincipal.setOutlineColor(o1);

        if (notif.aTexteSecondaire) {
            sf::Color c2 = notif.texteSecondaire.getFillColor();
            c2.a = alpha;
            notif.texteSecondaire.setFillColor(c2);

            sf::Color o2 = notif.texteSecondaire.getOutlineColor();
            o2.a = alpha;
            notif.texteSecondaire.setOutlineColor(o2);
        }
    }

    m_notifications.erase(
        std::remove_if(m_notifications.begin(), m_notifications.end(),
            [](const NotificationFlottante& n) { return n.tempsRestant <= 0.0f; }),
        m_notifications.end()
    );
}

void GestionnaireTrophees::dessinerNotifications(sf::RenderWindow& fenetre) const {
    for (const auto& notif : m_notifications) {
        fenetre.draw(notif.textePrincipal);
        if (notif.aTexteSecondaire) {
            fenetre.draw(notif.texteSecondaire);
        }
    }
}

bool GestionnaireTrophees::chargerDepuisCleValeur(const std::string& cle, int valeur) {
    for (auto& t : m_trophees) {
        if (t.getCleConfig() == cle) {
            t.definirCompteur(valeur);
            return true;
        }
    }
    return false;
}

void GestionnaireTrophees::ecrireDansFluxConfig(std::ostream& flux) const {
    for (const auto& t : m_trophees) {
        flux << t.getCleConfig() << "=" << t.getCompteur() << "\n";
    }
}