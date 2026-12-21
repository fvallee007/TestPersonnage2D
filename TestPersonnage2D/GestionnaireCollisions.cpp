#include "GestionnaireCollisions.h"
#include "AppConstants.h"

bool GestionnaireCollisions::resoudre(
    Personnage& hero,
    Ennemi& adversaire,
    GestionnaireMinions& minions,
    std::vector<Projectile>& projectiles,
    const std::vector<sf::FloatRect>& plateformesArene,
    GestionnaireParticules& particules,
    GestionnaireAudio& audio,
    const CallbackEliminationMinion& onMinionElimine) const
{
    bool vieModifiee = false;
    std::vector<sf::FloatRect> hurtboxesEnnemi = adversaire.getHurtboxes();
    auto& chauveSouris = minions.getChauveSouris();
    auto& slimes = minions.getSlimes();
    auto& rats = minions.getRats();
    auto& mimics = minions.getMimics();
    auto& squelettes = minions.getSquelettes();
    auto& undeads = minions.getUndeads();
    auto& fireDemons = minions.getFireDemons();
    auto& littleWorms = minions.getLittleWorms();
    auto& minotaures = minions.getMinotaures();

    if (hero.estEnRoulade()) {
        sf::FloatRect hurtboxHero = hero.getHurtbox();
        float dirRoulade = hero.getRegardeADroite() ? 1.0f : -1.0f;

        auto bousculerMinionEnRoulade = [&](Minion& minion) {
            if (!minion.estVivant()) {
                return;
            }
            if (hurtboxHero.intersects(minion.getHurtbox())) {
                minion.appliquerReculHorizontal(dirRoulade * 12.0f, plateformesArene);
            }
            };

        for (auto& slime : slimes) { if (slime) bousculerMinionEnRoulade(*slime); }
        for (auto& rat : rats) { if (rat) bousculerMinionEnRoulade(*rat); }
        for (auto& mimic : mimics) { if (mimic) bousculerMinionEnRoulade(*mimic); }
        for (auto& squelette : squelettes) { if (squelette) bousculerMinionEnRoulade(*squelette); }
        for (auto& undead : undeads) { if (undead) bousculerMinionEnRoulade(*undead); }
        for (auto& fd : fireDemons) { if (fd) bousculerMinionEnRoulade(*fd); }
        for (auto& lw : littleWorms) { if (lw) bousculerMinionEnRoulade(*lw); }
        for (auto& mn : minotaures) { if (mn) bousculerMinionEnRoulade(*mn); }
    }

    if (hero.peutEtourdirParRoulade() && !adversaire.estMort()) {
        sf::FloatRect hurtboxHero = hero.getHurtbox();
        for (const sf::FloatRect& hb : hurtboxesEnnemi) {
            sf::FloatRect zoneContact;
            if (hurtboxHero.intersects(hb, zoneContact)) {
                hero.marquerImpactRouladeEffectue();
                if (adversaire.recevoirImpactRoulade(AppConstants::DUREE_STUN_ROULADE_SUR_WORM)) {
                    sf::Vector2f pointContact(zoneContact.left + zoneContact.width / 2.0f, zoneContact.top + zoneContact.height / 2.0f);
                    int dirImpact = (pointContact.x >= hero.getPositionX()) ? 1 : -1;
                    particules.emettre(pointContact, TypeImpactParticule::Etourdissement, dirImpact);
                    audio.jouerSon(IdSon::StunWormRoulade);
                }
                break;
            }
        }
    }

    if (hero.aUneAttaqueActive()) {
        sf::FloatRect hitboxEpee = hero.getHitboxAttaque();
        bool coupConsomme = false;
        int degats = hero.getDegatsAttaqueActive();
        int intensite = (degats >= AppConstants::DEGATS_ATTAQUE3) ? 3 : ((degats >= AppConstants::DEGATS_ATTAQUE2) ? 2 : 1);
        float reculMinion = (intensite == 3) ? 38.0f : ((intensite == 2) ? 26.0f : 18.0f);

        if (!adversaire.estMort()) {
            for (const sf::FloatRect& hb : hurtboxesEnnemi) {
                sf::FloatRect zoneTouchee;
                if (hitboxEpee.intersects(hb, zoneTouchee)) {
                    float pitchImpact = (intensite == 3) ? 0.85f : ((intensite == 2) ? 0.96f : 1.08f);
                    sf::Vector2f pointImpact(zoneTouchee.left + zoneTouchee.width / 2.0f, zoneTouchee.top + zoneTouchee.height / 2.0f);
                    int dirImpact = (pointImpact.x >= hero.getPositionX()) ? 1 : -1;

                    particules.emettre(pointImpact, TypeImpactParticule::EpeeVersEnnemi, dirImpact);
                    audio.jouerSon(IdSon::ImpactEpeeChair, pitchImpact);
                    adversaire.subirDegat(degats);
                    coupConsomme = true;
                    vieModifiee = true;
                    break;
                }
            }
        }

        if (chauveSouris.estActive()) {
            sf::FloatRect zoneToucheeBat;
            if (hitboxEpee.intersects(chauveSouris.getHurtbox(), zoneToucheeBat)) {
                sf::Vector2f pointImpact(zoneToucheeBat.left + zoneToucheeBat.width / 2.0f, zoneToucheeBat.top + zoneToucheeBat.height / 2.0f);
                int dirImpact = (pointImpact.x >= hero.getPositionX()) ? 1 : -1;

                particules.emettre(pointImpact, TypeImpactParticule::EpeeVersEnnemi, dirImpact);
                audio.jouerSon(IdSon::ImpactEpeeChair, 1.18f);
                sf::Vector2f posBatAvantMort = chauveSouris.getPosition();
                if (chauveSouris.subirDegat(degats) && onMinionElimine) {
                    onMinionElimine(CategorieTrophee::ChauveSouris, posBatAvantMort);
                }
                coupConsomme = true;
            }
        }

        for (auto& slime : slimes) {
            if (!slime || !slime->estVivant()) {
                continue;
            }
            sf::FloatRect zoneToucheeSlime;
            if (hitboxEpee.intersects(slime->getHurtbox(), zoneToucheeSlime)) {
                sf::Vector2f pointImpact(zoneToucheeSlime.left + zoneToucheeSlime.width / 2.0f, zoneToucheeSlime.top + zoneToucheeSlime.height / 2.0f);
                int dirImpact = (pointImpact.x >= hero.getPositionX()) ? 1 : -1;

                particules.emettre(pointImpact, TypeImpactParticule::EpeeVersEnnemi, dirImpact);
                audio.jouerSon(IdSon::ImpactEpeeChair, 1.24f);
                sf::Vector2f posSlimeAvantMort = slime->getPosition();
                slime->subirDegats(degats, &audio);
                if (slime->estVivant()) {
                    slime->appliquerReculHorizontal(static_cast<float>(dirImpact) * reculMinion, plateformesArene);
                }
                else if (onMinionElimine) {
                    onMinionElimine(CategorieTrophee::Slime, posSlimeAvantMort);
                }
                coupConsomme = true;
                break;
            }
        }

        for (auto& rat : rats) {
            if (!rat || !rat->estVivant()) {
                continue;
            }
            sf::FloatRect zoneToucheeRat;
            if (hitboxEpee.intersects(rat->getHurtbox(), zoneToucheeRat)) {
                sf::Vector2f pointImpact(zoneToucheeRat.left + zoneToucheeRat.width / 2.0f, zoneToucheeRat.top + zoneToucheeRat.height / 2.0f);
                int dirImpact = (pointImpact.x >= hero.getPositionX()) ? 1 : -1;

                particules.emettre(pointImpact, TypeImpactParticule::EpeeVersEnnemi, dirImpact);
                audio.jouerSon(IdSon::ImpactEpeeChair, 1.28f);
                sf::Vector2f posRatAvantMort = rat->getPosition();
                rat->subirDegats(degats, &audio);
                if (rat->estVivant()) {
                    rat->appliquerReculHorizontal(static_cast<float>(dirImpact) * (reculMinion * 1.25f), plateformesArene);
                }
                else if (onMinionElimine) {
                    onMinionElimine(CategorieTrophee::Rat, posRatAvantMort);
                }
                coupConsomme = true;
                break;
            }
        }

        for (auto& mimic : mimics) {
            if (!mimic || !mimic->estVivant()) {
                continue;
            }
            sf::FloatRect zoneToucheeMimic;
            if (hitboxEpee.intersects(mimic->getHurtbox(), zoneToucheeMimic)) {
                sf::Vector2f pointImpact(zoneToucheeMimic.left + zoneToucheeMimic.width / 2.0f, zoneToucheeMimic.top + zoneToucheeMimic.height / 2.0f);
                int dirImpact = (pointImpact.x >= hero.getPositionX()) ? 1 : -1;

                particules.emettre(pointImpact, TypeImpactParticule::EpeeVersEnnemi, dirImpact);
                audio.jouerSon(IdSon::ImpactEpeeChair, 1.12f);
                sf::Vector2f posMimicAvantMort = mimic->getPosition();
                mimic->subirDegats(degats, &audio);
                if (mimic->estVivant()) {
                    mimic->appliquerReculHorizontal(static_cast<float>(dirImpact) * (reculMinion * 0.85f), plateformesArene);
                }
                else if (onMinionElimine) {
                    onMinionElimine(CategorieTrophee::Mimic, posMimicAvantMort);
                }
                coupConsomme = true;
                break;
            }
        }

        for (auto& squelette : squelettes) {
            if (!squelette || !squelette->estVivant()) {
                continue;
            }
            sf::FloatRect zoneToucheeSquelette;
            if (hitboxEpee.intersects(squelette->getHurtbox(), zoneToucheeSquelette)) {
                sf::Vector2f pointImpact(zoneToucheeSquelette.left + zoneToucheeSquelette.width / 2.0f, zoneToucheeSquelette.top + zoneToucheeSquelette.height / 2.0f);
                int dirImpact = (pointImpact.x >= hero.getPositionX()) ? 1 : -1;

                sf::Vector2f posSqAvantMort = squelette->getPosition();
                squelette->subirDegats(degats, &audio);
                if (squelette->estVivant()) {
                    if (squelette->estEnParade()) {
                        particules.emettre(pointImpact, TypeImpactParticule::ParadeBouclier, dirImpact);
                    }
                    else {
                        particules.emettre(pointImpact, TypeImpactParticule::EpeeVersEnnemi, dirImpact);
                        squelette->appliquerReculHorizontal(static_cast<float>(dirImpact) * reculMinion, plateformesArene);
                    }
                }
                else {
                    particules.emettre(pointImpact, TypeImpactParticule::EpeeVersEnnemi, dirImpact);
                    if (onMinionElimine) {
                        onMinionElimine(CategorieTrophee::Squelette, posSqAvantMort);
                    }
                }
                coupConsomme = true;
                break;
            }
        }

        for (auto& undead : undeads) {
            if (!undead || !undead->estVivant()) {
                continue;
            }
            sf::FloatRect zoneToucheeUndead;
            if (hitboxEpee.intersects(undead->getHurtbox(), zoneToucheeUndead)) {
                sf::Vector2f pointImpact(zoneToucheeUndead.left + zoneToucheeUndead.width / 2.0f, zoneToucheeUndead.top + zoneToucheeUndead.height / 2.0f);
                int dirImpact = (pointImpact.x >= hero.getPositionX()) ? 1 : -1;

                particules.emettre(pointImpact, TypeImpactParticule::EpeeVersEnnemi, dirImpact);
                audio.jouerSon(IdSon::ImpactEpeeChair, 1.22f);
                sf::Vector2f posUndeadAvantMort = undead->getPosition();
                undead->subirDegats(degats, &audio);
                if (undead->estVivant()) {
                    undead->appliquerReculHorizontal(static_cast<float>(dirImpact) * reculMinion, plateformesArene);
                }
                else if (onMinionElimine) {
                    onMinionElimine(CategorieTrophee::Undead, posUndeadAvantMort);
                }
                coupConsomme = true;
                break;
            }
        }

        for (auto& fd : fireDemons) {
            if (!fd || !fd->estVivant()) {
                continue;
            }
            sf::FloatRect zoneToucheeFd;
            if (hitboxEpee.intersects(fd->getHurtbox(), zoneToucheeFd)) {
                sf::Vector2f pointImpact(zoneToucheeFd.left + zoneToucheeFd.width / 2.0f, zoneToucheeFd.top + zoneToucheeFd.height / 2.0f);
                int dirImpact = (pointImpact.x >= hero.getPositionX()) ? 1 : -1;

                particules.emettre(pointImpact, TypeImpactParticule::EpeeVersEnnemi, dirImpact);
                audio.jouerSon(IdSon::ImpactEpeeChair, 1.08f);
                sf::Vector2f posFdAvantMort = fd->getPosition();
                fd->subirDegats(degats, &audio);
                if (fd->estVivant()) {
                    fd->appliquerReculHorizontal(static_cast<float>(dirImpact) * reculMinion, plateformesArene);
                }
                else if (onMinionElimine) {
                    onMinionElimine(CategorieTrophee::FireDemon, posFdAvantMort);
                }
                coupConsomme = true;
                break;
            }
        }

        for (auto& lw : littleWorms) {
            if (!lw || !lw->estVivant()) {
                continue;
            }
            sf::FloatRect zoneToucheeLw;
            if (hitboxEpee.intersects(lw->getHurtbox(), zoneToucheeLw)) {
                sf::Vector2f pointImpact(zoneToucheeLw.left + zoneToucheeLw.width / 2.0f, zoneToucheeLw.top + zoneToucheeLw.height / 2.0f);
                int dirImpact = (pointImpact.x >= hero.getPositionX()) ? 1 : -1;

                particules.emettre(pointImpact, TypeImpactParticule::EpeeVersEnnemi, dirImpact);
                audio.jouerSon(IdSon::ImpactEpeeChair, 1.24f);
                lw->subirDegats(degats, &audio);
                if (lw->estVivant()) {
                    lw->appliquerReculHorizontal(static_cast<float>(dirImpact) * reculMinion, plateformesArene);
                }
                coupConsomme = true;
                break;
            }
        }

        for (auto& mn : minotaures) {
            if (!mn || !mn->estVivant()) {
                continue;
            }
            sf::FloatRect zoneToucheeMn;
            if (hitboxEpee.intersects(mn->getHurtbox(), zoneToucheeMn)) {
                sf::Vector2f pointImpact(zoneToucheeMn.left + zoneToucheeMn.width / 2.0f, zoneToucheeMn.top + zoneToucheeMn.height / 2.0f);
                int dirImpact = (pointImpact.x >= hero.getPositionX()) ? 1 : -1;

                particules.emettre(pointImpact, TypeImpactParticule::EpeeVersEnnemi, dirImpact);
                audio.jouerSon(IdSon::ImpactEpeeChair, 0.90f);
                mn->subirDegats(degats, &audio);
                if (mn->estVivant()) {
                    mn->appliquerReculHorizontal(static_cast<float>(dirImpact) * (reculMinion * 0.65f), plateformesArene);
                }
                coupConsomme = true;
                break;
            }
        }

        if (coupConsomme) {
            hero.marquerCoupPorte();
        }
    }

    // Collisions des flèches du Héros (Leaf Ranger) contre le Boss et ses Minions
    for (auto& proj : projectiles) {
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

        if (!adversaire.estMort()) {
            for (const sf::FloatRect& hb : hurtboxesEnnemi) {
                sf::FloatRect zoneImpact;
                if (hbProj.intersects(hb, zoneImpact)) {
                    sf::Vector2f pointImpact(zoneImpact.left + zoneImpact.width / 2.0f, zoneImpact.top + zoneImpact.height / 2.0f);
                    particules.emettre(pointImpact, TypeImpactParticule::EpeeVersEnnemi, dirImpact);
                    audio.jouerSon(IdSon::ImpactEpeeChair, 1.15f);
                    adversaire.subirDegat(proj.getDegats());
                    aTouche = true;
                    vieModifiee = true;
                    centreHorizontalCible = hb.left + hb.width * 0.5f;
                    aCentreHorizontalCible = true;
                    break;
                }
            }
        }

        if ((!aTouche || proj.getType() == TypeProjectile::VoleeFlechesLeafRanger) && chauveSouris.estActive()) {
            sf::FloatRect hbBat = chauveSouris.getHurtbox();
            sf::FloatRect zoneImpact;
            if (hbProj.intersects(hbBat, zoneImpact)) {
                sf::Vector2f pointImpact(zoneImpact.left + zoneImpact.width / 2.0f, zoneImpact.top + zoneImpact.height / 2.0f);
                particules.emettre(pointImpact, TypeImpactParticule::EpeeVersEnnemi, dirImpact);
                audio.jouerSon(IdSon::ImpactEpeeChair, 1.25f);
                sf::Vector2f posBat = chauveSouris.getPosition();
                if (chauveSouris.subirDegat(proj.getDegats()) && onMinionElimine) {
                    onMinionElimine(CategorieTrophee::ChauveSouris, posBat);
                }
                if (!aCentreHorizontalCible) {
                    centreHorizontalCible = hbBat.left + hbBat.width * 0.5f;
                    aCentreHorizontalCible = true;
                }
                aTouche = true;
            }
        }

        if (!aTouche || proj.getType() == TypeProjectile::VoleeFlechesLeafRanger) {
            for (auto& slime : slimes) {
                if (slime && slime->estVivant()) {
                    sf::FloatRect hbSlime = slime->getHurtbox();
                    if (hbProj.intersects(hbSlime)) {
                        sf::Vector2f pos = slime->getPosition();
                        particules.emettre(pos, TypeImpactParticule::EpeeVersEnnemi, dirImpact);
                        slime->subirDegats(proj.getDegats(), &audio);
                        if (slime->estVivant()) {
                            slime->appliquerReculHorizontal(static_cast<float>(dirImpact) * reculFleche, plateformesArene);
                        }
                        else if (onMinionElimine) {
                            onMinionElimine(CategorieTrophee::Slime, pos);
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
            for (auto& rat : rats) {
                if (rat && rat->estVivant()) {
                    sf::FloatRect hbRat = rat->getHurtbox();
                    if (hbProj.intersects(hbRat)) {
                        sf::Vector2f pos = rat->getPosition();
                        particules.emettre(pos, TypeImpactParticule::EpeeVersEnnemi, dirImpact);
                        rat->subirDegats(proj.getDegats(), &audio);
                        if (rat->estVivant()) {
                            rat->appliquerReculHorizontal(static_cast<float>(dirImpact) * (reculFleche * 1.25f), plateformesArene);
                        }
                        else if (onMinionElimine) {
                            onMinionElimine(CategorieTrophee::Rat, pos);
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
            for (auto& mimic : mimics) {
                if (mimic && mimic->estVivant()) {
                    sf::FloatRect hbMimic = mimic->getHurtbox();
                    if (hbProj.intersects(hbMimic)) {
                        sf::Vector2f pos = mimic->getPosition();
                        particules.emettre(pos, TypeImpactParticule::EpeeVersEnnemi, dirImpact);
                        mimic->subirDegats(proj.getDegats(), &audio);
                        if (mimic->estVivant()) {
                            mimic->appliquerReculHorizontal(static_cast<float>(dirImpact) * (reculFleche * 0.85f), plateformesArene);
                        }
                        else if (onMinionElimine) {
                            onMinionElimine(CategorieTrophee::Mimic, pos);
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
            for (auto& squelette : squelettes) {
                if (squelette && squelette->estVivant()) {
                    sf::FloatRect hbSq = squelette->getHurtbox();
                    if (hbProj.intersects(hbSq)) {
                        sf::Vector2f pos = squelette->getPosition();
                        squelette->subirDegats(proj.getDegats(), &audio);
                        if (squelette->estVivant()) {
                            if (squelette->estEnParade()) {
                                particules.emettre(pos, TypeImpactParticule::ParadeBouclier, dirImpact);
                            }
                            else {
                                particules.emettre(pos, TypeImpactParticule::EpeeVersEnnemi, dirImpact);
                                squelette->appliquerReculHorizontal(static_cast<float>(dirImpact) * reculFleche, plateformesArene);
                            }
                        }
                        else {
                            particules.emettre(pos, TypeImpactParticule::EpeeVersEnnemi, dirImpact);
                            if (onMinionElimine) {
                                onMinionElimine(CategorieTrophee::Squelette, pos);
                            }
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

        if (!aTouche || proj.getType() == TypeProjectile::VoleeFlechesLeafRanger) {
            for (auto& undead : undeads) {
                if (undead && undead->estVivant()) {
                    sf::FloatRect hbUndead = undead->getHurtbox();
                    if (hbProj.intersects(hbUndead)) {
                        sf::Vector2f pos = undead->getPosition();
                        particules.emettre(pos, TypeImpactParticule::EpeeVersEnnemi, dirImpact);
                        undead->subirDegats(proj.getDegats(), &audio);
                        if (undead->estVivant()) {
                            undead->appliquerReculHorizontal(static_cast<float>(dirImpact) * reculFleche, plateformesArene);
                        }
                        else if (onMinionElimine) {
                            onMinionElimine(CategorieTrophee::Undead, pos);
                        }
                        if (!aCentreHorizontalCible) {
                            centreHorizontalCible = hbUndead.left + hbUndead.width * 0.5f;
                            aCentreHorizontalCible = true;
                        }
                        aTouche = true;
                        if (proj.getType() != TypeProjectile::VoleeFlechesLeafRanger) break;
                    }
                }
            }
        }

        if (!aTouche || proj.getType() == TypeProjectile::VoleeFlechesLeafRanger) {
            for (auto& fd : fireDemons) {
                if (fd && fd->estVivant()) {
                    sf::FloatRect hbFd = fd->getHurtbox();
                    if (hbProj.intersects(hbFd)) {
                        sf::Vector2f pos = fd->getPosition();
                        particules.emettre(pos, TypeImpactParticule::EpeeVersEnnemi, dirImpact);
                        fd->subirDegats(proj.getDegats(), &audio);
                        if (fd->estVivant()) {
                            fd->appliquerReculHorizontal(static_cast<float>(dirImpact) * reculFleche, plateformesArene);
                        }
                        else if (onMinionElimine) {
                            onMinionElimine(CategorieTrophee::FireDemon, pos);
                        }
                        if (!aCentreHorizontalCible) {
                            centreHorizontalCible = hbFd.left + hbFd.width * 0.5f;
                            aCentreHorizontalCible = true;
                        }
                        aTouche = true;
                        if (proj.getType() != TypeProjectile::VoleeFlechesLeafRanger) break;
                    }
                }
            }
        }

        if (!aTouche || proj.getType() == TypeProjectile::VoleeFlechesLeafRanger) {
            for (auto& lw : littleWorms) {
                if (lw && lw->estVivant()) {
                    sf::FloatRect hbLw = lw->getHurtbox();
                    if (hbProj.intersects(hbLw)) {
                        sf::Vector2f pos = lw->getPosition();
                        particules.emettre(pos, TypeImpactParticule::EpeeVersEnnemi, dirImpact);
                        lw->subirDegats(proj.getDegats(), &audio);
                        if (lw->estVivant()) {
                            lw->appliquerReculHorizontal(static_cast<float>(dirImpact) * reculFleche, plateformesArene);
                        }
                        if (!aCentreHorizontalCible) {
                            centreHorizontalCible = hbLw.left + hbLw.width * 0.5f;
                            aCentreHorizontalCible = true;
                        }
                        aTouche = true;
                        if (proj.getType() != TypeProjectile::VoleeFlechesLeafRanger) break;
                    }
                }
            }
        }

        if (!aTouche || proj.getType() == TypeProjectile::VoleeFlechesLeafRanger) {
            for (auto& mn : minotaures) {
                if (mn && mn->estVivant()) {
                    sf::FloatRect hbMn = mn->getHurtbox();
                    if (hbProj.intersects(hbMn)) {
                        sf::Vector2f pos = mn->getPosition();
                        particules.emettre(pos, TypeImpactParticule::EpeeVersEnnemi, dirImpact);
                        mn->subirDegats(proj.getDegats(), &audio);
                        if (mn->estVivant()) {
                            mn->appliquerReculHorizontal(static_cast<float>(dirImpact) * (reculFleche * 0.65f), plateformesArene);
                        }
                        if (!aCentreHorizontalCible) {
                            centreHorizontalCible = hbMn.left + hbMn.width * 0.5f;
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

    if (adversaire.aUneAttaqueMeleeActive() && !hero.estMort() && !hero.estEnRoulade()) {
        sf::FloatRect zoneImpact;
        if (adversaire.getHitboxMelee().intersects(hero.getHurtbox(), zoneImpact)) {
            adversaire.marquerMeleeDejaTouchee();
            sf::Vector2f pointImpact(zoneImpact.left + zoneImpact.width / 2.0f, zoneImpact.top + zoneImpact.height / 2.0f);
            bool vientDeLaDroite = (adversaire.getPositionX() >= hero.getPositionX());
            int dirImpact = vientDeLaDroite ? -1 : 1;
            TypeImpactParticule typeImpact = (adversaire.getTypeAdversaire() == TypeAdversaire::EvilWizard2)
                ? TypeImpactParticule::ParadeBouclier
                : TypeImpactParticule::FeuVersHero;

            if (hero.recevoirImpactProjectile(vientDeLaDroite, adversaire.getDegatsMelee())) {
                particules.emettre(pointImpact, typeImpact, dirImpact);
                audio.jouerSon(IdSon::BlessureHero);
                vieModifiee = true;
            }
            else {
                particules.emettre(pointImpact, TypeImpactParticule::ParadeBouclier, vientDeLaDroite ? 1 : -1);
                audio.jouerSon(IdSon::ParadeBouclier);
            }
        }
    }

    if (chauveSouris.aUneAttaqueActive() && !hero.estMort() && !hero.estEnRoulade()) {
        sf::FloatRect zoneImpact;
        if (chauveSouris.getHitboxAttaque().intersects(hero.getHurtbox(), zoneImpact)) {
            chauveSouris.marquerAttaqueCommeTouchee();
            sf::Vector2f pointImpact(zoneImpact.left + zoneImpact.width / 2.0f, zoneImpact.top + zoneImpact.height / 2.0f);
            bool vientDeLaDroite = (chauveSouris.getPosition().x >= hero.getPositionX());

            if (hero.recevoirImpactProjectile(vientDeLaDroite, AppConstants::DEGATS_MORSURE_CHAUVE_SOURIS)) {
                particules.emettre(pointImpact, TypeImpactParticule::FeuVersHero, vientDeLaDroite ? -1 : 1);
                audio.jouerSon(IdSon::BlessureHero, 1.15f);
                vieModifiee = true;
            }
            else {
                particules.emettre(pointImpact, TypeImpactParticule::ParadeBouclier, vientDeLaDroite ? 1 : -1);
                audio.jouerSon(IdSon::ParadeBouclier);
            }
        }
    }

    if (!hero.estMort() && !hero.estEnRoulade()) {
        for (auto& slime : slimes) {
            if (!slime || !slime->aUneAttaqueActive() || !slime->estVivant()) {
                continue;
            }
            sf::FloatRect zoneImpact;
            if (slime->getHitboxAttaque().intersects(hero.getHurtbox(), zoneImpact)) {
                slime->marquerAttaqueCommeTouchee();
                sf::Vector2f pointImpact(zoneImpact.left + zoneImpact.width / 2.0f, zoneImpact.top + zoneImpact.height / 2.0f);
                bool vientDeLaDroite = (slime->getPosition().x >= hero.getPositionX());

                if (hero.recevoirImpactProjectile(vientDeLaDroite, AppConstants::DEGATS_ATTAQUE_SLIME)) {
                    particules.emettre(pointImpact, TypeImpactParticule::FeuVersHero, vientDeLaDroite ? -1 : 1);
                    audio.jouerSon(IdSon::BlessureHero, 1.12f);
                    vieModifiee = true;
                }
                else {
                    particules.emettre(pointImpact, TypeImpactParticule::ParadeBouclier, vientDeLaDroite ? 1 : -1);
                    audio.jouerSon(IdSon::ParadeBouclier);
                }
            }
        }

        for (auto& rat : rats) {
            if (!rat || !rat->aUneAttaqueActive() || !rat->estVivant()) {
                continue;
            }
            sf::FloatRect zoneImpact;
            if (rat->getHitboxAttaque().intersects(hero.getHurtbox(), zoneImpact)) {
                rat->marquerAttaqueCommeTouchee();
                sf::Vector2f pointImpact(zoneImpact.left + zoneImpact.width / 2.0f, zoneImpact.top + zoneImpact.height / 2.0f);
                bool vientDeLaDroite = (rat->getPosition().x >= hero.getPositionX());

                if (hero.recevoirImpactProjectile(vientDeLaDroite, AppConstants::DEGATS_MORSURE_RAT)) {
                    particules.emettre(pointImpact, TypeImpactParticule::FeuVersHero, vientDeLaDroite ? -1 : 1);
                    audio.jouerSon(IdSon::BlessureHero, 1.18f);
                    vieModifiee = true;
                }
                else {
                    particules.emettre(pointImpact, TypeImpactParticule::ParadeBouclier, vientDeLaDroite ? 1 : -1);
                    audio.jouerSon(IdSon::ParadeBouclier);
                }
            }
        }

        for (auto& mimic : mimics) {
            if (!mimic || !mimic->aUneAttaqueActive() || !mimic->estVivant()) {
                continue;
            }
            sf::FloatRect zoneImpact;
            if (mimic->getHitboxAttaque().intersects(hero.getHurtbox(), zoneImpact)) {
                mimic->marquerAttaqueCommeTouchee();
                sf::Vector2f pointImpact(zoneImpact.left + zoneImpact.width / 2.0f, zoneImpact.top + zoneImpact.height / 2.0f);
                bool vientDeLaDroite = (mimic->getPosition().x >= hero.getPositionX());

                if (hero.recevoirImpactProjectile(vientDeLaDroite, AppConstants::DEGATS_ATTAQUE_MIMIC)) {
                    particules.emettre(pointImpact, TypeImpactParticule::FeuVersHero, vientDeLaDroite ? -1 : 1);
                    audio.jouerSon(IdSon::BlessureHero, 1.05f);
                    vieModifiee = true;
                }
                else {
                    particules.emettre(pointImpact, TypeImpactParticule::ParadeBouclier, vientDeLaDroite ? 1 : -1);
                    audio.jouerSon(IdSon::ParadeBouclier);
                }
            }
        }

        for (auto& squelette : squelettes) {
            if (!squelette || !squelette->aUneAttaqueActive() || !squelette->estVivant()) {
                continue;
            }
            sf::FloatRect zoneImpact;
            if (squelette->getHitboxAttaque().intersects(hero.getHurtbox(), zoneImpact)) {
                squelette->marquerAttaqueCommeTouchee();
                sf::Vector2f pointImpact(zoneImpact.left + zoneImpact.width / 2.0f, zoneImpact.top + zoneImpact.height / 2.0f);
                bool vientDeLaDroite = (squelette->getPosition().x >= hero.getPositionX());

                if (hero.recevoirImpactProjectile(vientDeLaDroite, AppConstants::DEGATS_HACHE_SQUELETTE)) {
                    particules.emettre(pointImpact, TypeImpactParticule::FeuVersHero, vientDeLaDroite ? -1 : 1);
                    audio.jouerSon(IdSon::BlessureHero, 0.95f);
                    vieModifiee = true;
                }
                else {
                    particules.emettre(pointImpact, TypeImpactParticule::ParadeBouclier, vientDeLaDroite ? 1 : -1);
                    audio.jouerSon(IdSon::ParadeBouclier);
                }
            }
        }

        for (auto& undead : undeads) {
            if (!undead || !undead->aUneAttaqueActive() || !undead->estVivant()) {
                continue;
            }
            sf::FloatRect zoneImpact;
            if (undead->getHitboxAttaque().intersects(hero.getHurtbox(), zoneImpact)) {
                undead->marquerAttaqueCommeTouchee();
                sf::Vector2f pointImpact(zoneImpact.left + zoneImpact.width / 2.0f, zoneImpact.top + zoneImpact.height / 2.0f);
                bool vientDeLaDroite = (undead->getPosition().x >= hero.getPositionX());

                if (hero.recevoirImpactProjectile(vientDeLaDroite, AppConstants::DEGATS_ATTAQUE_UNDEAD)) {
                    particules.emettre(pointImpact, TypeImpactParticule::OndePsychique, vientDeLaDroite ? -1 : 1);
                    audio.jouerSon(IdSon::BlessureHero, 1.08f);
                    vieModifiee = true;
                }
                else {
                    particules.emettre(pointImpact, TypeImpactParticule::ParadeBouclier, vientDeLaDroite ? 1 : -1);
                    audio.jouerSon(IdSon::ParadeBouclier);
                }
            }
        }

        for (auto& fd : fireDemons) {
            if (!fd || !fd->aUneAttaqueActive() || !fd->estVivant()) {
                continue;
            }
            sf::FloatRect zoneImpact;
            if (fd->getHitboxAttaque().intersects(hero.getHurtbox(), zoneImpact)) {
                fd->marquerAttaqueCommeTouchee();
                sf::Vector2f pointImpact(zoneImpact.left + zoneImpact.width / 2.0f, zoneImpact.top + zoneImpact.height / 2.0f);
                bool vientDeLaDroite = (fd->getPosition().x >= hero.getPositionX());

                if (hero.recevoirImpactProjectile(vientDeLaDroite, AppConstants::DEGATS_ATTAQUE_FIRE_DEMON)) {
                    particules.emettre(pointImpact, TypeImpactParticule::FeuVersHero, vientDeLaDroite ? -1 : 1);
                    audio.jouerSon(IdSon::BlessureHero, 0.98f);
                    vieModifiee = true;
                }
                else {
                    particules.emettre(pointImpact, TypeImpactParticule::ParadeBouclier, vientDeLaDroite ? 1 : -1);
                    audio.jouerSon(IdSon::ParadeBouclier);
                }
            }
        }

        // Explosion toxique du LittleWorm (active pendant EtatLittleWorm::Explosion, donc sans tester estVivant())
        for (auto& lw : littleWorms) {
            if (!lw || !lw->aUneAttaqueActive()) {
                continue;
            }
            sf::FloatRect zoneImpact;
            if (lw->getHitboxAttaque().intersects(hero.getHurtbox(), zoneImpact)) {
                lw->marquerAttaqueCommeTouchee();
                int degats = lw->getDegatsExplosion();
                if (degats <= 0) {
                    continue;
                }

                sf::Vector2f pointImpact(zoneImpact.left + zoneImpact.width / 2.0f, zoneImpact.top + zoneImpact.height / 2.0f);
                bool vientDeLaDroite = (lw->getPosition().x >= hero.getPositionX());

                if (hero.recevoirImpactProjectile(vientDeLaDroite, degats)) {
                    particules.emettreInvocationSlime(pointImpact, 1.0f);
                    audio.jouerSon(IdSon::BlessureHero, 1.08f);
                    vieModifiee = true;
                }
                else {
                    particules.emettre(pointImpact, TypeImpactParticule::ParadeBouclier, vientDeLaDroite ? 1 : -1);
                    audio.jouerSon(IdSon::ParadeBouclier);
                }
            }
        }

        // Double coup de hache du Minotaure
        for (auto& mn : minotaures) {
            if (!mn || !mn->aUneAttaqueActive() || !mn->estVivant()) {
                continue;
            }
            sf::FloatRect zoneImpact;
            if (mn->getHitboxAttaque().intersects(hero.getHurtbox(), zoneImpact)) {
                int degats = mn->getDegatsAttaque();
                mn->marquerAttaqueCommeTouchee();
                sf::Vector2f pointImpact(zoneImpact.left + zoneImpact.width / 2.0f, zoneImpact.top + zoneImpact.height / 2.0f);
                bool vientDeLaDroite = (mn->getPosition().x >= hero.getPositionX());

                if (hero.recevoirImpactProjectile(vientDeLaDroite, degats)) {
                    particules.emettre(pointImpact, TypeImpactParticule::FeuVersHero, vientDeLaDroite ? -1 : 1);
                    audio.jouerSon(IdSon::BlessureHero, 0.88f);
                    vieModifiee = true;
                }
                else {
                    particules.emettre(pointImpact, TypeImpactParticule::ParadeBouclier, vientDeLaDroite ? 1 : -1);
                    audio.jouerSon(IdSon::ParadeBouclier);
                }
            }
        }

        sf::FloatRect hurtboxHero = hero.getHurtbox();
        for (auto& proj : projectiles) {
            if (proj.estEnExplosion() || proj.estProjectileHeros()) {
                continue;
            }
            sf::FloatRect zoneImpact;
            if (proj.getHitbox().intersects(hurtboxHero, zoneImpact)) {
                proj.setPositionX(hurtboxHero.left + hurtboxHero.width * 0.5f);
                proj.declencherExplosion();
                bool estOrbe = (proj.getType() == TypeProjectile::OrbeArcaniqueSorciere || proj.getType() == TypeProjectile::OrbeNecromancien);
                audio.jouerSon(IdSon::ExplosionBouleDeFeu, estOrbe ? 1.25f : 1.0f);

                sf::Vector2f pointImpact(zoneImpact.left + zoneImpact.width / 2.0f, zoneImpact.top + zoneImpact.height / 2.0f);
                bool vientDeLaDroite = !proj.vaVersLaDroite();
                TypeImpactParticule typeImpact = (proj.getType() == TypeProjectile::OrbeArcaniqueSorciere)
                    ? TypeImpactParticule::OndePsychique
                    : TypeImpactParticule::FeuVersHero;

                if (hero.recevoirImpactProjectile(vientDeLaDroite, proj.getDegats())) {
                    particules.emettre(pointImpact, typeImpact, vientDeLaDroite ? -1 : 1);
                    audio.jouerSon(IdSon::BlessureHero);
                    vieModifiee = true;
                }
                else {
                    particules.emettre(pointImpact, TypeImpactParticule::ParadeBouclier, vientDeLaDroite ? 1 : -1);
                    audio.jouerSon(IdSon::ParadeBouclier);
                }
            }
        }
    }

    return vieModifiee;
}