#include "GestionnaireSessionReseau.h"
#include <algorithm>

GestionnaireSessionReseau::GestionnaireSessionReseau()
    : m_tickReseau(0)
    , m_sequenceEntreesClient(0)
    , m_timerEnvoiReseau(0.0f)
    , m_aSnapshotClientValide(false)
{
}

void GestionnaireSessionReseau::reinitialiserMatch() {
    m_tickReseau = 0;
    m_sequenceEntreesClient = 0;
    m_timerEnvoiReseau = 0.0f;
    m_entreesClientCourantes = ProtocoleReseau::PaquetEntreesClient{};
    m_entreesClientPrecedentes = ProtocoleReseau::PaquetEntreesClient{};
    m_evenementsVisuelsTick.clear();
}

void GestionnaireSessionReseau::ajouterEvenementVisuel(const ProtocoleReseau::EvenementVisuelReseau& evt) {
    m_evenementsVisuelsTick.push_back(evt);
}

void GestionnaireSessionReseau::viderEvenementsVisuels() {
    m_evenementsVisuelsTick.clear();
}

ProtocoleReseau::PaquetEntreesClient GestionnaireSessionReseau::capturerEntreesLocalesPourClient(
    const sf::RenderWindow& fenetre,
    const GestionnaireManette& manette)
{
    ProtocoleReseau::PaquetEntreesClient pkt;
    pkt.sequence = ++m_sequenceEntreesClient;

    if (!fenetre.hasFocus()) {
        return pkt;
    }

    pkt.gauche = sf::Keyboard::isKeyPressed(sf::Keyboard::Left) || sf::Keyboard::isKeyPressed(sf::Keyboard::A) || manette.estGaucheMaintenu();
    pkt.droite = sf::Keyboard::isKeyPressed(sf::Keyboard::Right) || sf::Keyboard::isKeyPressed(sf::Keyboard::D) || manette.estDroiteMaintenu();
    pkt.haut = sf::Keyboard::isKeyPressed(sf::Keyboard::Up) || sf::Keyboard::isKeyPressed(sf::Keyboard::W) || manette.estHautMaintenu();
    pkt.bas = sf::Keyboard::isKeyPressed(sf::Keyboard::Down) || sf::Keyboard::isKeyPressed(sf::Keyboard::S) || manette.estBasMaintenu();
    pkt.courir = sf::Keyboard::isKeyPressed(sf::Keyboard::LShift) || sf::Keyboard::isKeyPressed(sf::Keyboard::RShift) || manette.estCourseMaintenue();
    pkt.sauterPresse = sf::Keyboard::isKeyPressed(sf::Keyboard::Space) || sf::Keyboard::isKeyPressed(sf::Keyboard::Up) || sf::Keyboard::isKeyPressed(sf::Keyboard::W) ||
        (manette.estConnectee() && sf::Joystick::isButtonPressed(manette.getJoystickId(), manette.getBoutonPourAction(ActionManette::Sauter)));
    pkt.esquivePresse = sf::Keyboard::isKeyPressed(sf::Keyboard::E) || sf::Keyboard::isKeyPressed(sf::Keyboard::LControl) ||
        (manette.estConnectee() && sf::Joystick::isButtonPressed(manette.getJoystickId(), manette.getBoutonPourAction(ActionManette::Roulade)));
    pkt.gardeMaintenue = sf::Keyboard::isKeyPressed(sf::Keyboard::C) || sf::Mouse::isButtonPressed(sf::Mouse::Right) || manette.estGardeMaintenue();
    pkt.attaque1Presse = sf::Keyboard::isKeyPressed(sf::Keyboard::J) || sf::Keyboard::isKeyPressed(sf::Keyboard::Num1) || sf::Keyboard::isKeyPressed(sf::Keyboard::Numpad1) ||
        (manette.estConnectee() && sf::Joystick::isButtonPressed(manette.getJoystickId(), manette.getBoutonPourAction(ActionManette::Attaque1)));
    pkt.attaque2Presse = sf::Keyboard::isKeyPressed(sf::Keyboard::K) || sf::Keyboard::isKeyPressed(sf::Keyboard::Num2) || sf::Keyboard::isKeyPressed(sf::Keyboard::Numpad2) ||
        (manette.estConnectee() && sf::Joystick::isButtonPressed(manette.getJoystickId(), manette.getBoutonPourAction(ActionManette::Attaque2)));
    pkt.attaque3Presse = sf::Keyboard::isKeyPressed(sf::Keyboard::L) || sf::Keyboard::isKeyPressed(sf::Keyboard::Num3) || sf::Keyboard::isKeyPressed(sf::Keyboard::Numpad3) ||
        (manette.estConnectee() && sf::Joystick::isButtonPressed(manette.getJoystickId(), manette.getBoutonPourAction(ActionManette::Attaque3)));
    pkt.invoquerMinionPresse = sf::Keyboard::isKeyPressed(sf::Keyboard::B) ||
        (manette.estConnectee() && sf::Joystick::isButtonPressed(manette.getJoystickId(), manette.getBoutonPourAction(ActionManette::SubirDegatTest)));
    return pkt;
}

ProtocoleReseau::SnapshotEtatJeu GestionnaireSessionReseau::construireSnapshotHote(const ContexteCaptureSnapshot& ctx) {
    ProtocoleReseau::SnapshotEtatJeu snap;
    snap.tick = ++m_tickReseau;
    snap.etatMatch = ctx.etatMatch;
    snap.enPauseHote = ctx.enPauseHote;
    snap.mancheActuelle = ctx.mancheActuelle;
    snap.victoiresHote = ctx.victoiresHote;
    snap.victoiresClient = ctx.victoiresClient;
    snap.minionHote = ctx.minionHote;
    snap.minionClient = ctx.minionClient;
    snap.invocationsRestantesHote = std::max(0, ctx.maxInvocationsManche - ctx.invocationsHote);
    snap.invocationsRestantesClient = std::max(0, ctx.maxInvocationsManche - ctx.invocationsClient);
    snap.typeArene = ctx.typeArene;

    if (ctx.hero) {
        snap.combattantHote.type = ctx.combattantHote;
        snap.combattantHote.position = sf::Vector2f(ctx.hero->getPositionX(), ctx.hero->getPositionY());
        snap.combattantHote.velocite = ctx.hero->getVelocite();
        snap.combattantHote.regardeADroite = ctx.hero->getRegardeADroite();
        snap.combattantHote.estAuSol = ctx.hero->getEstAuSol();
        snap.combattantHote.surPlateforme = ctx.hero->estSurPlateforme();
        snap.combattantHote.indexEtatAnim = static_cast<int>(ctx.hero->getEtat());
        snap.combattantHote.pointsDeVie = ctx.hero->getPointsDeVie();
        snap.combattantHote.pointsDeVieMax = ctx.hero->getPointsDeVieMax();
        snap.combattantHote.endurance = ctx.hero->getEndurance();
        snap.combattantHote.enduranceMax = ctx.hero->getEnduranceMax();
        snap.combattantHote.estMort = ctx.hero->estMort();
        snap.combattantHote.estEtourdi = ctx.hero->estEtourdi();
        snap.combattantHote.estEnGarde = ctx.hero->estEnGardeActive();
        snap.combattantHote.estEnRoulade = ctx.hero->estEnRoulade();
    }

    if (ctx.adversaire) {
        snap.combattantClient.type = ctx.combattantClient;
        snap.combattantClient.position = sf::Vector2f(ctx.adversaire->getPositionX(), ctx.adversaire->getPositionY());
        snap.combattantClient.velocite = ctx.adversaire->getVelocite();
        snap.combattantClient.regardeADroite = ctx.adversaire->getRegardeADroite();
        snap.combattantClient.pointsDeVie = ctx.adversaire->getPointsDeVie();
        snap.combattantClient.pointsDeVieMax = ctx.adversaire->getPointsDeVieMax();
        snap.combattantClient.estMort = ctx.adversaire->estMort();
        snap.combattantClient.estEtourdi = ctx.adversaire->estEtourdi();
        snap.combattantClient.champMagnetiqueActif = ctx.adversaire->estChampMagnetiqueActif();
    }

    if (ctx.projectiles) {
        for (const auto& p : *ctx.projectiles) {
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
    }

    if (ctx.minions) {
        const auto& chauveSouris = ctx.minions->getChauveSouris();
        if (chauveSouris.estActive()) {
            ProtocoleReseau::EtatMinionReseau em;
            em.espece = TypeMinionAssignation::ChauveSouris;
            em.appartientAuClient = (ctx.minionClient == TypeMinionAssignation::ChauveSouris);
            em.actif = true;
            em.position = chauveSouris.getPosition();
            em.pointsDeVie = chauveSouris.getPointsDeVie();
            em.pointsDeVieMax = chauveSouris.getPointsDeVieMax();
            snap.minions.push_back(em);
        }

        for (const auto& s : ctx.minions->getSlimes()) {
            if (s && !s->estTermine()) {
                ProtocoleReseau::EtatMinionReseau em;
                em.espece = TypeMinionAssignation::Slime;
                em.appartientAuClient = (ctx.minionClient == TypeMinionAssignation::Slime);
                em.actif = s->estVivant();
                em.position = s->getPosition();
                em.regardeADroite = s->getRegardeADroite();
                em.indexEtat = s->getIndexEtatReseau();
                em.pointsDeVie = s->getPointsDeVie();
                em.pointsDeVieMax = s->getPointsDeVieMax();
                snap.minions.push_back(em);
            }
        }

        for (const auto& r : ctx.minions->getRats()) {
            if (r && !r->estTermine()) {
                ProtocoleReseau::EtatMinionReseau em;
                em.espece = TypeMinionAssignation::Rat;
                em.appartientAuClient = (ctx.minionClient == TypeMinionAssignation::Rat);
                em.actif = r->estVivant();
                em.position = r->getPosition();
                em.regardeADroite = r->getRegardeADroite();
                em.indexEtat = r->getIndexEtatReseau();
                em.pointsDeVie = r->getPointsDeVie();
                em.pointsDeVieMax = r->getPointsDeVieMax();
                snap.minions.push_back(em);
            }
        }

        for (const auto& m : ctx.minions->getMimics()) {
            if (m && !m->estTermine()) {
                ProtocoleReseau::EtatMinionReseau em;
                em.espece = TypeMinionAssignation::Mimic;
                em.appartientAuClient = (ctx.minionClient == TypeMinionAssignation::Mimic);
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

        for (const auto& sq : ctx.minions->getSquelettes()) {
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

        for (const auto& u : ctx.minions->getUndeads()) {
            if (u && !u->estTermine()) {
                ProtocoleReseau::EtatMinionReseau em;
                em.espece = TypeMinionAssignation::Undead;
                em.appartientAuClient = (ctx.minionClient == TypeMinionAssignation::Undead);
                em.actif = u->estVivant();
                em.position = u->getPosition();
                em.regardeADroite = u->getRegardeADroite();
                em.indexEtat = u->getIndexEtatReseau();
                em.pointsDeVie = u->getPointsDeVie();
                em.pointsDeVieMax = u->getPointsDeVieMax();
                snap.minions.push_back(em);
            }
        }

        for (const auto& fd : ctx.minions->getFireDemons()) {
            if (fd && !fd->estTermine()) {
                ProtocoleReseau::EtatMinionReseau em;
                em.espece = TypeMinionAssignation::FireDemon;
                em.appartientAuClient = (ctx.minionClient == TypeMinionAssignation::FireDemon);
                em.actif = fd->estVivant();
                em.position = fd->getPosition();
                em.regardeADroite = fd->getRegardeADroite();
                em.indexEtat = fd->getIndexEtatReseau();
                em.pointsDeVie = fd->getPointsDeVie();
                em.pointsDeVieMax = fd->getPointsDeVieMax();
                snap.minions.push_back(em);
            }
        }
    }

    snap.evenements = m_evenementsVisuelsTick;
    m_evenementsVisuelsTick.clear();
    return snap;
}

void GestionnaireSessionReseau::appliquerSnapshotClient(
    const ProtocoleReseau::SnapshotEtatJeu& snapshot,
    ContexteApplicationSnapshot& ctx,
    bool& outEnPauseHote,
    int& outMancheActuelle,
    int& outVictoiresHote,
    int& outVictoiresClient,
    TypeMinionAssignation& outMinionHote,
    TypeMinionAssignation& outMinionClient,
    int& outInvocationsHote,
    int& outInvocationsClient,
    ProtocoleReseau::TypeCombattantReseau& outCombattantHote,
    ProtocoleReseau::TypeCombattantReseau& outCombattantClient)
{
    m_dernierSnapshotRecu = snapshot;
    m_aSnapshotClientValide = true;
    outEnPauseHote = snapshot.enPauseHote;
    outMancheActuelle = snapshot.mancheActuelle;
    outVictoiresHote = snapshot.victoiresHote;
    outVictoiresClient = snapshot.victoiresClient;
    outMinionHote = snapshot.minionHote;
    outMinionClient = snapshot.minionClient;
    outInvocationsHote = std::max(0, ctx.maxInvocationsManche - snapshot.invocationsRestantesHote);
    outInvocationsClient = std::max(0, ctx.maxInvocationsManche - snapshot.invocationsRestantesClient);
    outCombattantHote = snapshot.combattantHote.type;
    outCombattantClient = snapshot.combattantClient.type;

    if (ctx.decor && ctx.decor->getTypeAreneActive() != snapshot.typeArene) {
        ctx.decor->chargerArene(snapshot.typeArene);
    }

    if (ctx.hero) {
        ctx.hero->appliquerEtatReseau(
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

    if (ctx.adversaire) {
        ctx.adversaire->appliquerEtatReseau(
            snapshot.combattantClient.position,
            snapshot.combattantClient.velocite,
            snapshot.combattantClient.regardeADroite,
            snapshot.combattantClient.pointsDeVie,
            snapshot.combattantClient.pointsDeVieMax,
            ProtocoleReseau::INTERVALLE_ENVOI_UDP_SEC
        );
    }

    if (ctx.projectiles) {
        ctx.projectiles->clear();
        for (const auto& ep : snapshot.projectiles) {
            Projectile p;
            if (p.initialiser(ep.position, ep.direction, ep.typeProjectile)) {
                p.appliquerEtatReseau(ep.position, ep.direction, ep.enExplosion);
                ctx.projectiles->push_back(std::move(p));
            }
        }
    }

    if (ctx.minions) {
        auto& slimes = ctx.minions->getSlimes();
        auto& rats = ctx.minions->getRats();
        auto& mimics = ctx.minions->getMimics();
        auto& squelettes = ctx.minions->getSquelettes();
        auto& undeads = ctx.minions->getUndeads();
        auto& fireDemons = ctx.minions->getFireDemons();

        std::size_t idxSlime = 0;
        std::size_t idxRat = 0;
        std::size_t idxMimic = 0;
        std::size_t idxSquelette = 0;
        std::size_t idxUndead = 0;
        std::size_t idxFireDemon = 0;

        for (const auto& em : snapshot.minions) {
            if (em.espece == TypeMinionAssignation::Slime) {
                if (idxSlime >= slimes.size()) {
                    auto s = std::make_unique<Slime>();
                    if (s->initialiser(ctx.policeHud)) {
                        slimes.push_back(std::move(s));
                    }
                }
                if (idxSlime < slimes.size() && slimes[idxSlime]) {
                    slimes[idxSlime]->appliquerEtatReseau(
                        em.position, em.regardeADroite, em.indexEtat,
                        em.pointsDeVie, em.pointsDeVieMax,
                        ProtocoleReseau::INTERVALLE_ENVOI_UDP_SEC
                    );
                    idxSlime++;
                }
            }
            else if (em.espece == TypeMinionAssignation::Rat) {
                if (idxRat >= rats.size()) {
                    auto r = std::make_unique<Rat>();
                    if (r->initialiser(ctx.policeHud)) {
                        rats.push_back(std::move(r));
                    }
                }
                if (idxRat < rats.size() && rats[idxRat]) {
                    rats[idxRat]->appliquerEtatReseau(
                        em.position, em.regardeADroite, em.indexEtat,
                        em.pointsDeVie, em.pointsDeVieMax,
                        ProtocoleReseau::INTERVALLE_ENVOI_UDP_SEC
                    );
                    idxRat++;
                }
            }
            else if (em.espece == TypeMinionAssignation::Mimic) {
                if (idxMimic >= mimics.size()) {
                    auto m = std::make_unique<Mimic>();
                    if (m->initialiser(ctx.policeHud)) {
                        mimics.push_back(std::move(m));
                    }
                }
                if (idxMimic < mimics.size() && mimics[idxMimic]) {
                    mimics[idxMimic]->appliquerEtatReseau(
                        em.position, em.regardeADroite, em.indexEtat, em.drapeauSecondaire,
                        em.pointsDeVie, em.pointsDeVieMax,
                        ProtocoleReseau::INTERVALLE_ENVOI_UDP_SEC
                    );
                    idxMimic++;
                }
            }
            else if (em.espece == TypeMinionAssignation::Squelette) {
                if (idxSquelette >= squelettes.size()) {
                    auto sq = std::make_unique<Squelette>();
                    if (sq->initialiser(ctx.policeHud)) {
                        squelettes.push_back(std::move(sq));
                    }
                }
                if (idxSquelette < squelettes.size() && squelettes[idxSquelette]) {
                    squelettes[idxSquelette]->appliquerEtatReseau(
                        em.position, em.regardeADroite, em.indexEtat,
                        em.pointsDeVie, em.pointsDeVieMax,
                        ProtocoleReseau::INTERVALLE_ENVOI_UDP_SEC
                    );
                    idxSquelette++;
                }
            }
            else if (em.espece == TypeMinionAssignation::Undead) {
                if (idxUndead >= undeads.size()) {
                    auto u = std::make_unique<Undead>();
                    if (u->initialiser(ctx.policeHud)) {
                        undeads.push_back(std::move(u));
                    }
                }
                if (idxUndead < undeads.size() && undeads[idxUndead]) {
                    undeads[idxUndead]->appliquerEtatReseau(
                        em.position, em.regardeADroite, em.indexEtat,
                        em.pointsDeVie, em.pointsDeVieMax,
                        ProtocoleReseau::INTERVALLE_ENVOI_UDP_SEC
                    );
                    idxUndead++;
                }
            }
            else if (em.espece == TypeMinionAssignation::FireDemon) {
                if (idxFireDemon >= fireDemons.size()) {
                    auto fd = std::make_unique<FireDemon>();
                    if (fd->initialiser(ctx.policeHud)) {
                        fireDemons.push_back(std::move(fd));
                    }
                }
                if (idxFireDemon < fireDemons.size() && fireDemons[idxFireDemon]) {
                    fireDemons[idxFireDemon]->appliquerEtatReseau(
                        em.position, em.regardeADroite, em.indexEtat,
                        em.pointsDeVie, em.pointsDeVieMax,
                        ProtocoleReseau::INTERVALLE_ENVOI_UDP_SEC
                    );
                    idxFireDemon++;
                }
            }
        }

        slimes.resize(idxSlime);
        rats.resize(idxRat);
        mimics.resize(idxMimic);
        squelettes.resize(idxSquelette);
        undeads.resize(idxUndead);
        fireDemons.resize(idxFireDemon);
    }

    if (ctx.audio && ctx.particules) {
        for (const auto& ev : snapshot.evenements) {
            if (ev.jouerSon) {
                ctx.audio->jouerSon(ev.idSon, ev.pitchSon);
            }
            if (ev.emettreParticules) {
                ctx.particules->emettre(ev.positionParticules, ev.typeParticule, ev.directionParticule);
            }
        }
    }
}