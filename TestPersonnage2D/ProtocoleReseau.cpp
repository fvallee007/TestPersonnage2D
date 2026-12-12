#include "ProtocoleReseau.h"

namespace ProtocoleReseau {

    TypeCombattantReseau encoderHeros(TypeHeros type) {
        switch (type) {
        case TypeHeros::HeroKnight:     return TypeCombattantReseau::HeroKnight;
        case TypeHeros::Guerrier:       return TypeCombattantReseau::Guerrier;
        case TypeHeros::Duelliste:      return TypeCombattantReseau::Duelliste;
        case TypeHeros::LeafRanger:     return TypeCombattantReseau::LeafRanger;
        case TypeHeros::WaterPriestess: return TypeCombattantReseau::WaterPriestess;
        default:                        return TypeCombattantReseau::HeroKnight;
        }
    }

    TypeCombattantReseau encoderAdversaire(TypeAdversaire type) {
        switch (type) {
        case TypeAdversaire::FireWorm:     return TypeCombattantReseau::FireWorm;
        case TypeAdversaire::EvilWizard:   return TypeCombattantReseau::EvilWizard;
        case TypeAdversaire::Sorciere:     return TypeCombattantReseau::Sorciere;
        case TypeAdversaire::EvilWizard2:  return TypeCombattantReseau::EvilWizard2;
        case TypeAdversaire::Necromancien: return TypeCombattantReseau::Necromancien;
        case TypeAdversaire::Golem:        return TypeCombattantReseau::Golem;
        default:                           return TypeCombattantReseau::FireWorm;
        }
    }


    bool estCombattantHeros(TypeCombattantReseau type) {
        return type == TypeCombattantReseau::HeroKnight ||
            type == TypeCombattantReseau::Guerrier ||
            type == TypeCombattantReseau::Duelliste ||
            type == TypeCombattantReseau::LeafRanger ||
            type == TypeCombattantReseau::WaterPriestess;
    }

    TypeHeros decoderVersHeros(TypeCombattantReseau type) {
        switch (type) {
        case TypeCombattantReseau::HeroKnight:     return TypeHeros::HeroKnight;
        case TypeCombattantReseau::Guerrier:       return TypeHeros::Guerrier;
        case TypeCombattantReseau::Duelliste:      return TypeHeros::Duelliste;
        case TypeCombattantReseau::LeafRanger:     return TypeHeros::LeafRanger;
        case TypeCombattantReseau::WaterPriestess: return TypeHeros::WaterPriestess;
        default:                                   return TypeHeros::HeroKnight;
        }
    }

    TypeAdversaire decoderVersAdversaire(TypeCombattantReseau type) {
        switch (type) {
        case TypeCombattantReseau::FireWorm:     return TypeAdversaire::FireWorm;
        case TypeCombattantReseau::EvilWizard:   return TypeAdversaire::EvilWizard;
        case TypeCombattantReseau::Sorciere:     return TypeAdversaire::Sorciere;
        case TypeCombattantReseau::EvilWizard2:  return TypeAdversaire::EvilWizard2;
        case TypeCombattantReseau::Necromancien: return TypeAdversaire::Necromancien;
        case TypeCombattantReseau::Golem:        return TypeAdversaire::Golem;
        default:                                 return TypeAdversaire::FireWorm;
        }
    }


    void ecrireEntreesClient(sf::Packet& paquet, const PaquetEntreesClient& entrees) {
        paquet.clear();
        paquet << entrees.sequence
            << entrees.gauche
            << entrees.droite
            << entrees.haut
            << entrees.bas
            << entrees.courir
            << entrees.sauterPresse
            << entrees.esquivePresse
            << entrees.gardeMaintenue
            << entrees.attaque1Presse
            << entrees.attaque2Presse
            << entrees.attaque3Presse
            << entrees.invoquerMinionPresse;
    }

    bool lireEntreesClient(sf::Packet& paquet, PaquetEntreesClient& outEntrees) {
        return static_cast<bool>(
            paquet >> outEntrees.sequence
            >> outEntrees.gauche
            >> outEntrees.droite
            >> outEntrees.haut
            >> outEntrees.bas
            >> outEntrees.courir
            >> outEntrees.sauterPresse
            >> outEntrees.esquivePresse
            >> outEntrees.gardeMaintenue
            >> outEntrees.attaque1Presse
            >> outEntrees.attaque2Presse
            >> outEntrees.attaque3Presse
            >> outEntrees.invoquerMinionPresse
            );
    }

    void ecrireSnapshot(sf::Packet& paquet, const SnapshotEtatJeu& snapshot) {
        paquet.clear();
        paquet << snapshot.tick
            << static_cast<std::uint8_t>(snapshot.etatMatch)
            << snapshot.enPauseHote
            << static_cast<sf::Int32>(snapshot.mancheActuelle)
            << static_cast<sf::Int32>(snapshot.victoiresHote)
            << static_cast<sf::Int32>(snapshot.victoiresClient)
            << static_cast<std::uint8_t>(snapshot.minionHote)
            << static_cast<std::uint8_t>(snapshot.minionClient)
            << static_cast<sf::Int32>(snapshot.invocationsRestantesHote)
            << static_cast<sf::Int32>(snapshot.invocationsRestantesClient)
            << static_cast<std::uint8_t>(snapshot.typeArene);

        const auto ecrireCombattant = [&paquet](const EtatCombattantReseau& c) {
            paquet << static_cast<std::uint8_t>(c.type)
                << c.position.x << c.position.y
                << c.velocite.x << c.velocite.y
                << c.regardeADroite
                << c.estAuSol
                << c.surPlateforme
                << c.estMort
                << c.estEtourdi
                << c.estEnGarde
                << c.estEnRoulade
                << c.champMagnetiqueActif
                << c.chargePsychiqueActive
                << c.auraPsychiqueActive
                << c.progressionChargePsychique
                << static_cast<sf::Int32>(c.indexEtatAnim)
                << static_cast<sf::Uint64>(c.indexPlanAnim)
                << static_cast<sf::Int32>(c.pointsDeVie)
                << static_cast<sf::Int32>(c.pointsDeVieMax)
                << c.endurance
                << c.enduranceMax;
            };

        ecrireCombattant(snapshot.combattantHote);
        ecrireCombattant(snapshot.combattantClient);

        paquet << static_cast<sf::Uint32>(snapshot.projectiles.size());
        for (const auto& p : snapshot.projectiles) {
            paquet << p.position.x << p.position.y
                << p.direction.x << p.direction.y
                << static_cast<std::uint8_t>(p.typeProjectile)
                << p.enExplosion
                << static_cast<sf::Uint64>(p.indexPlan);
        }

        paquet << static_cast<sf::Uint32>(snapshot.minions.size());
        for (const auto& m : snapshot.minions) {
            paquet << static_cast<std::uint8_t>(m.espece)
                << m.appartientAuClient
                << m.actif
                << m.position.x << m.position.y
                << m.regardeADroite
                << static_cast<sf::Int32>(m.indexEtat)
                << m.drapeauSecondaire
                << static_cast<sf::Int32>(m.pointsDeVie)
                << static_cast<sf::Int32>(m.pointsDeVieMax)
                << static_cast<sf::Uint64>(m.indexPlan);
        }

        paquet << static_cast<sf::Uint32>(snapshot.evenements.size());
        for (const auto& ev : snapshot.evenements) {
            paquet << ev.jouerSon
                << static_cast<sf::Int32>(ev.idSon)
                << ev.pitchSon
                << ev.emettreParticules
                << ev.positionParticules.x << ev.positionParticules.y
                << static_cast<sf::Int32>(ev.typeParticule)
                << static_cast<sf::Int32>(ev.directionParticule)
                << ev.afficherDegatFlottant
                << ev.positionDegat.x << ev.positionDegat.y
                << static_cast<sf::Int32>(ev.valeurDegat)
                << ev.degatBloque
                << ev.degatCritique;
        }
    }



    bool lireSnapshot(sf::Packet& paquet, SnapshotEtatJeu& outSnapshot) {
        std::uint8_t etatRaw = 0;
        sf::Int32 mancheRaw = 1;
        sf::Int32 vicHoteRaw = 0;
        sf::Int32 vicClientRaw = 0;
        std::uint8_t minionHoteRaw = 0;
        std::uint8_t minionClientRaw = 0;
        sf::Int32 invHoteRaw = 0;
        sf::Int32 invClientRaw = 0;
        std::uint8_t areneRaw = 0;

        if (!(paquet >> outSnapshot.tick
            >> etatRaw
            >> outSnapshot.enPauseHote
            >> mancheRaw
            >> vicHoteRaw
            >> vicClientRaw
            >> minionHoteRaw
            >> minionClientRaw
            >> invHoteRaw
            >> invClientRaw
            >> areneRaw)) {
            return false;
        }

        outSnapshot.etatMatch = static_cast<EtatMatch>(etatRaw);
        outSnapshot.mancheActuelle = mancheRaw;
        outSnapshot.victoiresHote = vicHoteRaw;
        outSnapshot.victoiresClient = vicClientRaw;
        outSnapshot.minionHote = static_cast<TypeMinionAssignation>(minionHoteRaw);
        outSnapshot.minionClient = static_cast<TypeMinionAssignation>(minionClientRaw);
        outSnapshot.invocationsRestantesHote = invHoteRaw;
        outSnapshot.invocationsRestantesClient = invClientRaw;
        outSnapshot.typeArene = static_cast<TypeArene>(areneRaw);

        const auto lireCombattant = [&paquet](EtatCombattantReseau& c) -> bool {
            std::uint8_t typeRaw = 0;
            sf::Int32 etatAnimRaw = 0;
            sf::Uint64 planAnimRaw = 0;
            sf::Int32 pvRaw = 0;
            sf::Int32 pvMaxRaw = 0;

            if (!(paquet >> typeRaw
                >> c.position.x >> c.position.y
                >> c.velocite.x >> c.velocite.y
                >> c.regardeADroite
                >> c.estAuSol
                >> c.surPlateforme
                >> c.estMort
                >> c.estEtourdi
                >> c.estEnGarde
                >> c.estEnRoulade
                >> c.champMagnetiqueActif
                >> c.chargePsychiqueActive
                >> c.auraPsychiqueActive
                >> c.progressionChargePsychique
                >> etatAnimRaw
                >> planAnimRaw
                >> pvRaw
                >> pvMaxRaw
                >> c.endurance
                >> c.enduranceMax)) {
                return false;
            }

            c.type = static_cast<TypeCombattantReseau>(typeRaw);
            c.indexEtatAnim = etatAnimRaw;
            c.indexPlanAnim = static_cast<std::size_t>(planAnimRaw);
            c.pointsDeVie = pvRaw;
            c.pointsDeVieMax = pvMaxRaw;
            return true;
            };

        if (!lireCombattant(outSnapshot.combattantHote) || !lireCombattant(outSnapshot.combattantClient)) {
            return false;
        }

        sf::Uint32 nbProj = 0;
        if (!(paquet >> nbProj)) {
            return false;
        }
        outSnapshot.projectiles.clear();
        outSnapshot.projectiles.reserve(nbProj);
        for (sf::Uint32 i = 0; i < nbProj; ++i) {
            EtatProjectileReseau p;
            std::uint8_t typeProjRaw = 0;
            sf::Uint64 planRaw = 0;
            if (!(paquet >> p.position.x >> p.position.y
                >> p.direction.x >> p.direction.y
                >> typeProjRaw
                >> p.enExplosion
                >> planRaw)) {
                return false;
            }
            p.typeProjectile = static_cast<TypeProjectile>(typeProjRaw);
            p.indexPlan = static_cast<std::size_t>(planRaw);
            outSnapshot.projectiles.push_back(p);
        }

        sf::Uint32 nbMinions = 0;
        if (!(paquet >> nbMinions)) {
            return false;
        }
        outSnapshot.minions.clear();
        outSnapshot.minions.reserve(nbMinions);
        for (sf::Uint32 i = 0; i < nbMinions; ++i) {
            EtatMinionReseau m;
            std::uint8_t espRaw = 0;
            sf::Int32 etatRawMinion = 0;
            sf::Int32 pvRaw = 0;
            sf::Int32 pvMaxRaw = 0;
            sf::Uint64 planRaw = 0;
            if (!(paquet >> espRaw
                >> m.appartientAuClient
                >> m.actif
                >> m.position.x >> m.position.y
                >> m.regardeADroite
                >> etatRawMinion
                >> m.drapeauSecondaire
                >> pvRaw
                >> pvMaxRaw
                >> planRaw)) {
                return false;
            }
            m.espece = static_cast<TypeMinionAssignation>(espRaw);
            m.indexEtat = etatRawMinion;
            m.pointsDeVie = pvRaw;
            m.pointsDeVieMax = pvMaxRaw;
            m.indexPlan = static_cast<std::size_t>(planRaw);
            outSnapshot.minions.push_back(m);
        }

        sf::Uint32 nbEv = 0;
        if (!(paquet >> nbEv)) {
            return false;
        }
        outSnapshot.evenements.clear();
        outSnapshot.evenements.reserve(nbEv);
        for (sf::Uint32 i = 0; i < nbEv; ++i) {
            EvenementVisuelReseau ev;
            sf::Int32 sonRaw = 0;
            sf::Int32 partRaw = 0;
            sf::Int32 dirPartRaw = 0;
            sf::Int32 valDegRaw = 0;
            if (!(paquet >> ev.jouerSon
                >> sonRaw
                >> ev.pitchSon
                >> ev.emettreParticules
                >> ev.positionParticules.x >> ev.positionParticules.y
                >> partRaw
                >> dirPartRaw
                >> ev.afficherDegatFlottant
                >> ev.positionDegat.x >> ev.positionDegat.y
                >> valDegRaw
                >> ev.degatBloque
                >> ev.degatCritique)) {
                return false;
            }
            ev.idSon = static_cast<IdSon>(sonRaw);
            ev.typeParticule = static_cast<TypeImpactParticule>(partRaw);
            ev.directionParticule = dirPartRaw;
            ev.valeurDegat = valDegRaw;
            outSnapshot.evenements.push_back(ev);
        }

        return true;
    }



} // namespace ProtocoleReseau