#include "GestionnaireMinions.h"
#include "AppConstants.h"
#include <algorithm>
#include <cmath>

GestionnaireMinions::GestionnaireMinions() {
    reserverCapacites();
}

void GestionnaireMinions::reserverCapacites() {
    m_slimes.reserve(AppConstants::MAX_SLIMES_SIMULTANES);
    m_rats.reserve(AppConstants::MAX_SLIMES_SIMULTANES);
    m_mimics.reserve(AppConstants::MAX_SLIMES_SIMULTANES);
    m_squelettes.reserve(AppConstants::MAX_SLIMES_SIMULTANES);
    m_undeads.reserve(AppConstants::MAX_SLIMES_SIMULTANES);
    m_fireDemons.reserve(AppConstants::MAX_SLIMES_SIMULTANES);
    m_littleWorms.reserve(AppConstants::MAX_SLIMES_SIMULTANES);
    m_minotaures.reserve(AppConstants::MAX_SLIMES_SIMULTANES);
}

void GestionnaireMinions::vider() {
    m_slimes.clear();
    m_rats.clear();
    m_mimics.clear();
    m_squelettes.clear();
    m_undeads.clear();
    m_fireDemons.clear();
    m_littleWorms.clear();
    m_minotaures.clear();
    m_chauveSouris.placerEnAttente();
}

sf::Vector2f GestionnaireMinions::calculerPositionInvocationDevantMaitre(
    float maitreX,
    float maitreY,
    bool regardeADroite,
    float decalageDevant,
    const std::vector<sf::FloatRect>& plateformes) const
{
    float dir = regardeADroite ? 1.0f : -1.0f;
    float spawnX = maitreX + dir * decalageDevant;
    float spawnY = maitreY;
    float minX = 70.0f;
    float maxX = static_cast<float>(AppConstants::LARGEUR_MONDE) - 70.0f;
    bool surPlateforme = false;

    // Si le maître est sur une plateforme, borner le minion sur cette même plateforme
    for (const auto& plat : plateformes) {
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
        for (const auto& u : m_undeads) {
            if (u && u->estVivant() &&
                std::abs(u->getPosition().y - spawnY) <= 24.0f &&
                std::abs(u->getPosition().x - testX) < seuilEspacement) {
                return true;
            }
        }
        for (const auto& fd : m_fireDemons) {
            if (fd && fd->estVivant() &&
                std::abs(fd->getPosition().y - spawnY) <= 24.0f &&
                std::abs(fd->getPosition().x - testX) < seuilEspacement) {
                return true;
            }
        }
        for (const auto& lw : m_littleWorms) {
            if (lw && (lw->estVivant() || lw->estEnInvocation()) &&
                std::abs(lw->getPosition().y - spawnY) <= 24.0f &&
                std::abs(lw->getPosition().x - testX) < seuilEspacement) {
                return true;
            }
        }
        for (const auto& mn : m_minotaures) {
            if (mn && mn->estVivant() &&
                std::abs(mn->getPosition().y - spawnY) <= 24.0f &&
                std::abs(mn->getPosition().x - testX) < seuilEspacement) {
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

int GestionnaireMinions::compterActifsEcran() const {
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
    for (const auto& u : m_undeads) {
        if (u && u->estVivant()) total++;
    }
    for (const auto& fd : m_fireDemons) {
        if (fd && fd->estVivant()) total++;
    }
    for (const auto& lw : m_littleWorms) {
        if (lw && (lw->estVivant() || lw->estEnInvocation())) total++;
    }
    for (const auto& mn : m_minotaures) {
        if (mn && mn->estVivant()) total++;
    }
    return total;
}

bool GestionnaireMinions::invoquerSqueletteAllie(
    const sf::Vector2f& positionSol,
    bool regardeADroite,
    const sf::Font* policeHud)
{
    auto nouveauSquelette = std::make_unique<Squelette>();
    if (nouveauSquelette->initialiser(policeHud)) {
        nouveauSquelette->invoquerA(positionSol, regardeADroite);
        m_squelettes.push_back(std::move(nouveauSquelette));
        return true;
    }
    return false;
}

bool GestionnaireMinions::invoquerPourEspece(
    TypeMinionAssignation espece,
    const sf::Vector2f& positionSol,
    bool regardeADroite,
    float cibleX,
    float cibleY,
    int& compteurInvoc,
    int maxInvocationsManche,
    int maxMinionsEcran,
    const sf::Font* policeHud,
    GestionnaireAudio& audio)
{
    if (espece == TypeMinionAssignation::ChauveSouris) {
        if (m_chauveSouris.estActive()) {
            if (m_chauveSouris.lancerPique(cibleX, cibleY)) {
                audio.jouerSon(IdSon::PiqueChauveSouris);
            }
            return false;
        }

        if (compteurInvoc >= maxInvocationsManche || compterActifsEcran() >= maxMinionsEcran) {
            return false;
        }

        m_chauveSouris.invoquerEnVol(positionSol.x, regardeADroite);
        compteurInvoc++;
        audio.jouerSon(IdSon::OndePsychiqueExplosion, 1.15f);
        return true;
    }

    if (compteurInvoc >= maxInvocationsManche || compterActifsEcran() >= maxMinionsEcran) {
        return false;
    }

    if (espece == TypeMinionAssignation::Slime) {
        auto nouveauSlime = std::make_unique<Slime>();
        if (nouveauSlime->initialiser(policeHud)) {
            nouveauSlime->invoquerA(positionSol, regardeADroite);
            m_slimes.push_back(std::move(nouveauSlime));
            compteurInvoc++;
            return true;
        }
    }
    else if (espece == TypeMinionAssignation::Rat) {
        auto nouveauRat = std::make_unique<Rat>();
        if (nouveauRat->initialiser(policeHud)) {
            nouveauRat->faireApparaitreA(positionSol, regardeADroite);
            m_rats.push_back(std::move(nouveauRat));
            compteurInvoc++;
            return true;
        }
    }
    else if (espece == TypeMinionAssignation::Mimic) {
        auto nouveauMimic = std::make_unique<Mimic>();
        if (nouveauMimic->initialiser(policeHud)) {
            nouveauMimic->faireApparaitreA(positionSol, regardeADroite);
            m_mimics.push_back(std::move(nouveauMimic));
            compteurInvoc++;
            return true;
        }
    }
    else if (espece == TypeMinionAssignation::Squelette) {
        if (invoquerSqueletteAllie(positionSol, regardeADroite, policeHud)) {
            compteurInvoc++;
            return true;
        }
    }
    else if (espece == TypeMinionAssignation::Undead) {
        auto nouvelUndead = std::make_unique<Undead>();
        if (nouvelUndead->initialiser(policeHud)) {
            nouvelUndead->faireApparaitreA(positionSol, regardeADroite);
            m_undeads.push_back(std::move(nouvelUndead));
            compteurInvoc++;
            return true;
        }
    }
    else if (espece == TypeMinionAssignation::FireDemon) {
        auto nouveauFd = std::make_unique<FireDemon>();
        if (nouveauFd->initialiser(policeHud)) {
            nouveauFd->faireApparaitreA(positionSol, regardeADroite);
            m_fireDemons.push_back(std::move(nouveauFd));
            compteurInvoc++;
            return true;
        }
    }
    else if (espece == TypeMinionAssignation::LittleWorm) {
        auto nouveauLw = std::make_unique<LittleWorm>();
        if (nouveauLw->initialiser(policeHud)) {
            nouveauLw->invoquerA(positionSol, regardeADroite);
            m_littleWorms.push_back(std::move(nouveauLw));
            compteurInvoc++;
            return true;
        }
    }
    else if (espece == TypeMinionAssignation::Minotaure) {
        auto nouveauMn = std::make_unique<Minotaure>();
        if (nouveauMn->initialiser(policeHud)) {
            nouveauMn->faireApparaitreA(positionSol, regardeADroite);
            m_minotaures.push_back(std::move(nouveauMn));
            compteurInvoc++;
            return true;
        }
    }

    return false;
}

void GestionnaireMinions::appliquerRepulsionTerrestres(float dt, const std::vector<sf::FloatRect>& plateformes) {
    std::vector<Minion*> actifs;
    actifs.reserve(
        m_slimes.size() + m_rats.size() + m_mimics.size() +
        m_squelettes.size() + m_undeads.size() + m_fireDemons.size() +
        m_littleWorms.size() + m_minotaures.size()
    );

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
    for (auto& u : m_undeads) {
        if (u && u->estVivant()) actifs.push_back(u.get());
    }
    for (auto& fd : m_fireDemons) {
        if (fd && fd->estVivant()) actifs.push_back(fd.get());
    }
    for (auto& lw : m_littleWorms) {
        if (lw && lw->estVivant()) actifs.push_back(lw.get());
    }
    for (auto& mn : m_minotaures) {
        if (mn && mn->estVivant()) actifs.push_back(mn.get());
    }

    if (actifs.size() < 2) {
        return;
    }

    const float distanceMin = 54.0f;
    const float forceRepulsion = 195.0f;

    for (std::size_t i = 0; i < actifs.size(); ++i) {
        for (std::size_t j = i + 1; j < actifs.size(); ++j) {
            actifs[i]->appliquerRepulsionAvec(*actifs[j], distanceMin, forceRepulsion, dt, plateformes);
        }
    }
}

void GestionnaireMinions::mettreAJour(
    float dt,
    const ContexteCibleEnnemi& contexteCible,
    bool bossEnCanalisationOuStun,
    bool bossEstMort,
    bool combatInteractif,
    bool chauveSourisActiveCeMatch,
    const std::vector<sf::FloatRect>& plateformesArene,
    GestionnaireParticules& particules,
    GestionnaireAudio& audio)
{
    if (chauveSourisActiveCeMatch) {
        bool batEnAttaqueAvant = m_chauveSouris.aUneAttaqueActive();
        m_chauveSouris.mettreAJour(
            dt,
            contexteCible,
            bossEnCanalisationOuStun,
            bossEstMort,
            combatInteractif
        );
        if (combatInteractif && !batEnAttaqueAvant && m_chauveSouris.aUneAttaqueActive()) {
            audio.jouerSon(IdSon::PiqueChauveSouris);
        }
    }

    sf::Vector2f posCible(contexteCible.positionX, contexteCible.positionY);

    for (auto& slime : m_slimes) {
        if (!slime) continue;
        bool enAtkAvant = slime->aUneAttaqueActive();
        slime->mettreAJour(dt, posCible, contexteCible.estMort, plateformesArene, particules, &audio);
        if (combatInteractif && !enAtkAvant && slime->aUneAttaqueActive()) {
            audio.jouerSon(IdSon::PiqueChauveSouris, 0.78f);
        }
    }
    m_slimes.erase(
        std::remove_if(m_slimes.begin(), m_slimes.end(), [](const std::unique_ptr<Slime>& s) {
            return !s || s->estTermine();
            }),
        m_slimes.end()
    );

    for (auto& rat : m_rats) {
        if (!rat) continue;
        bool enAtkAvant = rat->aUneAttaqueActive();
        rat->mettreAJour(dt, posCible, contexteCible.estMort, plateformesArene, particules, &audio);
        if (combatInteractif && !enAtkAvant && rat->aUneAttaqueActive()) {
            audio.jouerSon(IdSon::PiqueChauveSouris, 1.25f);
        }
    }
    m_rats.erase(
        std::remove_if(m_rats.begin(), m_rats.end(), [](const std::unique_ptr<Rat>& r) {
            return !r || r->estTermine();
            }),
        m_rats.end()
    );

    for (auto& mimic : m_mimics) {
        if (!mimic) continue;
        bool enAtkAvant = mimic->aUneAttaqueActive();
        mimic->mettreAJour(dt, posCible, contexteCible.estMort, plateformesArene, particules, &audio);
        if (combatInteractif && !enAtkAvant && mimic->aUneAttaqueActive()) {
            audio.jouerSon(IdSon::PiqueChauveSouris, 0.90f);
        }
    }
    m_mimics.erase(
        std::remove_if(m_mimics.begin(), m_mimics.end(), [](const std::unique_ptr<Mimic>& m) {
            return !m || m->estTermine();
            }),
        m_mimics.end()
    );

    for (auto& squelette : m_squelettes) {
        if (!squelette) continue;
        squelette->mettreAJour(dt, posCible, contexteCible.estMort, plateformesArene, particules, &audio);
    }

    for (auto& undead : m_undeads) {
        if (!undead) continue;
        undead->mettreAJour(dt, posCible, contexteCible.estMort, plateformesArene, particules, &audio);
    }

    for (auto& fd : m_fireDemons) {
        if (!fd) continue;
        fd->mettreAJour(dt, posCible, contexteCible.estMort, plateformesArene, particules, &audio);
    }

    for (auto& lw : m_littleWorms) {
        if (!lw) continue;
        lw->mettreAJour(dt, posCible, contexteCible.estMort, plateformesArene, particules, &audio);
    }

    for (auto& mn : m_minotaures) {
        if (!mn) continue;
        mn->mettreAJour(dt, posCible, contexteCible.estMort, plateformesArene, particules, &audio);
    }

    appliquerRepulsionTerrestres(dt, plateformesArene);

    m_squelettes.erase(
        std::remove_if(m_squelettes.begin(), m_squelettes.end(), [](const std::unique_ptr<Squelette>& sq) {
            return !sq || sq->estTermine();
            }),
        m_squelettes.end()
    );

    m_undeads.erase(
        std::remove_if(m_undeads.begin(), m_undeads.end(), [](const std::unique_ptr<Undead>& u) {
            return !u || u->estTermine();
            }),
        m_undeads.end()
    );

    m_fireDemons.erase(
        std::remove_if(m_fireDemons.begin(), m_fireDemons.end(), [](const std::unique_ptr<FireDemon>& fd) {
            return !fd || fd->estTermine();
            }),
        m_fireDemons.end()
    );

    m_littleWorms.erase(
        std::remove_if(m_littleWorms.begin(), m_littleWorms.end(), [](const std::unique_ptr<LittleWorm>& lw) {
            return !lw || lw->estTermine();
            }),
        m_littleWorms.end()
    );

    m_minotaures.erase(
        std::remove_if(m_minotaures.begin(), m_minotaures.end(), [](const std::unique_ptr<Minotaure>& mn) {
            return !mn || mn->estTermine();
            }),
        m_minotaures.end()
    );
}

void GestionnaireMinions::dessiner(sf::RenderWindow& cible, bool afficherHitboxes, bool dessinerChauveSouris) const {
    if (dessinerChauveSouris) {
        m_chauveSouris.dessiner(cible, afficherHitboxes);
    }

    auto dessinerMinionsSol = [&](const auto& listeMinions) {
        for (const auto& minion : listeMinions) {
            if (!minion) continue;
            minion->dessiner(cible);
            if (afficherHitboxes && minion->estVivant()) {
                sf::FloatRect hb = minion->getHurtbox();
                sf::RectangleShape boiteHb(sf::Vector2f(hb.width, hb.height));
                boiteHb.setPosition(hb.left, hb.top);
                boiteHb.setFillColor(sf::Color(110, 255, 110, 55));
                boiteHb.setOutlineColor(sf::Color::Green);
                boiteHb.setOutlineThickness(2.0f);
                cible.draw(boiteHb);

                sf::FloatRect atk = minion->getHitboxAttaque();
                if (atk.width > 0.0f && atk.height > 0.0f) {
                    sf::RectangleShape boiteAtk(sf::Vector2f(atk.width, atk.height));
                    boiteAtk.setPosition(atk.left, atk.top);
                    boiteAtk.setFillColor(sf::Color(220, 255, 70, 55));
                    boiteAtk.setOutlineColor(sf::Color::Yellow);
                    boiteAtk.setOutlineThickness(2.0f);
                    cible.draw(boiteAtk);
                }
            }
        }
        };

    dessinerMinionsSol(m_slimes);
    dessinerMinionsSol(m_rats);
    dessinerMinionsSol(m_mimics);
    dessinerMinionsSol(m_squelettes);
    dessinerMinionsSol(m_undeads);
    dessinerMinionsSol(m_fireDemons);
    dessinerMinionsSol(m_littleWorms);
    dessinerMinionsSol(m_minotaures);
}