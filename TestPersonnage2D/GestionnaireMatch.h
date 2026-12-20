#pragma once
#include <array>
#include <memory>
#include <random>
#include <vector>
#include "AppConstants.h"
#include "GestionnaireConfig.h"
#include "ProtocoleReseau.h"
#include "DecorArene.h"
#include "Ennemi.h"
#include "Minion.h"


class GestionnaireMatch {
public:
    GestionnaireMatch();

    void reinitialiserMatch();
    void preparerMancheSuivante();

    void enregistrerEliminationEnnemi(TypeAdversaire type);
    void enregistrerVictoireHero();
    void enregistrerVictoireAdversaire();

    void appliquerArenePourManche(int numeroManche, const ParametresGameplay& gameplay, DecorArene& decor);

    Ennemi* choisirAdversaireAleatoire(
        const std::array<std::unique_ptr<Ennemi>, 6>& ennemis,
        std::mt19937& generateur
    );

    Ennemi* selectionnerAdversaireDebutMatch(
        const std::array<std::unique_ptr<Ennemi>, 6>& ennemis,
        const ParametresGameplay& gameplay,
        std::mt19937& generateur
    );

    TypeMinionAssignation getMinionFixePourAdversaire(TypeAdversaire type) const;

    void resoudreAttributionMinionManche(
        TypeAdversaire typeBoss,
        const ParametresGameplay& gameplay,
        std::mt19937& generateur
    );

    void tirerMinionsDistinctsEnLigne(
        std::mt19937& generateur,
        TypeMinionAssignation& outMinionHote,
        TypeMinionAssignation& outMinionClient
    );

    // Getters
    int getMancheActuelle() const { return m_mancheActuelle; }
    int& getMancheActuelleRef() { return m_mancheActuelle; }
    int getVictoiresHero() const { return m_victoiresHero; }
    int& getVictoiresHeroRef() { return m_victoiresHero; }
    int getVictoiresAdversaire() const { return m_victoiresAdversaire; }
    int& getVictoiresAdversaireRef() { return m_victoiresAdversaire; }
    TypeAdversaire getDernierAdversaireAffronte() const { return m_dernierAdversaireAffronte; }
    TypeMinionAssignation getMinionAssignationManche() const { return m_minionAssignationManche; }
    bool aHeroGagneDerniereManche() const { return m_heroGagneDerniereManche; }

    // Setters
    void setMancheActuelle(int manche) { m_mancheActuelle = manche; }
    void setVictoiresHero(int victoires) { m_victoiresHero = victoires; }
    void setVictoiresAdversaire(int victoires) { m_victoiresAdversaire = victoires; }
    void setDernierAdversaireAffronte(TypeAdversaire type) { m_dernierAdversaireAffronte = type; }
    void setHeroGagneDerniereManche(bool gagne) { m_heroGagneDerniereManche = gagne; }

    void viderEnnemisElimines() { m_ennemisElimines.clear(); }

private:
    int m_mancheActuelle;
    int m_victoiresHero;
    int m_victoiresAdversaire;
    bool m_heroGagneDerniereManche;
    TypeAdversaire m_dernierAdversaireAffronte;
    TypeMinionAssignation m_minionAssignationManche;
    std::vector<TypeAdversaire> m_ennemisElimines;
};