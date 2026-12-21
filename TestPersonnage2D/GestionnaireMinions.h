#pragma once
#include <SFML/Graphics.hpp>
#include <memory>
#include <vector>
#include "AppConstants.h"
#include "ProtocoleReseau.h"
#include "ChauveSouris.h"
#include "Slime.h"
#include "Rat.h"
#include "Mimic.h"
#include "Squelette.h"
#include "Undead.h"
#include "FireDemon.h"
#include "LittleWorm.h"
#include "Minotaure.h"
#include "GestionnaireConfig.h"
#include "GestionnaireAudio.h"
#include "GestionnaireParticules.h"

class GestionnaireMinions {
public:
    GestionnaireMinions();

    void reserverCapacites();
    void vider();

    sf::Vector2f calculerPositionInvocationDevantMaitre(
        float maitreX,
        float maitreY,
        bool regardeADroite,
        float decalageDevant,
        const std::vector<sf::FloatRect>& plateformes
    ) const;

    int compterActifsEcran() const;

    bool invoquerPourEspece(
        TypeMinionAssignation espece,
        const sf::Vector2f& positionSol,
        bool regardeADroite,
        float cibleX,
        float cibleY,
        int& compteurInvoc,
        int maxInvocationsManche,
        int maxMinionsEcran,
        const sf::Font* policeHud,
        GestionnaireAudio& audio
    );

    bool invoquerSqueletteAllie(
        const sf::Vector2f& positionSol,
        bool regardeADroite,
        const sf::Font* policeHud
    );

    void appliquerRepulsionTerrestres(float dt, const std::vector<sf::FloatRect>& plateformes);

    void mettreAJour(
        float dt,
        const ContexteCibleEnnemi& contexteCible,
        bool bossEnCanalisationOuStun,
        bool bossEstMort,
        bool combatInteractif,
        bool chauveSourisActiveCeMatch,
        const std::vector<sf::FloatRect>& plateformesArene,
        GestionnaireParticules& particules,
        GestionnaireAudio& audio
    );

    void dessiner(sf::RenderWindow& cible, bool afficherHitboxes, bool dessinerChauveSouris) const;

    // Accès directs pour les collisions et snapshots réseau dans Jeu.cpp
    ChauveSouris& getChauveSouris() { return m_chauveSouris; }
    const ChauveSouris& getChauveSouris() const { return m_chauveSouris; }

    std::vector<std::unique_ptr<Slime>>& getSlimes() { return m_slimes; }
    std::vector<std::unique_ptr<Rat>>& getRats() { return m_rats; }
    std::vector<std::unique_ptr<Mimic>>& getMimics() { return m_mimics; }
    std::vector<std::unique_ptr<Squelette>>& getSquelettes() { return m_squelettes; }
    std::vector<std::unique_ptr<Undead>>& getUndeads() { return m_undeads; }
    std::vector<std::unique_ptr<FireDemon>>& getFireDemons() { return m_fireDemons; }
    std::vector<std::unique_ptr<LittleWorm>>& getLittleWorms() { return m_littleWorms; }
    std::vector<std::unique_ptr<Minotaure>>& getMinotaures() { return m_minotaures; }

    const std::vector<std::unique_ptr<Slime>>& getSlimes() const { return m_slimes; }
    const std::vector<std::unique_ptr<Rat>>& getRats() const { return m_rats; }
    const std::vector<std::unique_ptr<Mimic>>& getMimics() const { return m_mimics; }
    const std::vector<std::unique_ptr<Squelette>>& getSquelettes() const { return m_squelettes; }
    const std::vector<std::unique_ptr<Undead>>& getUndeads() const { return m_undeads; }
    const std::vector<std::unique_ptr<FireDemon>>& getFireDemons() const { return m_fireDemons; }
    const std::vector<std::unique_ptr<LittleWorm>>& getLittleWorms() const { return m_littleWorms; }
    const std::vector<std::unique_ptr<Minotaure>>& getMinotaures() const { return m_minotaures; }

private:
    ChauveSouris m_chauveSouris;
    std::vector<std::unique_ptr<Slime>> m_slimes;
    std::vector<std::unique_ptr<Rat>> m_rats;
    std::vector<std::unique_ptr<Mimic>> m_mimics;
    std::vector<std::unique_ptr<Squelette>> m_squelettes;
    std::vector<std::unique_ptr<Undead>> m_undeads;
    std::vector<std::unique_ptr<FireDemon>> m_fireDemons;
    std::vector<std::unique_ptr<LittleWorm>> m_littleWorms;
    std::vector<std::unique_ptr<Minotaure>> m_minotaures;
};