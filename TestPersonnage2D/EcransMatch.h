#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <random>
#include <string>
#include "Animation.h"
#include "GestionnaireManette.h"
#include "InterfacePixel.h"
#include "Personnage.h"

enum class TypeAdversaire {
    FireWorm = 0,
    EvilWizard = 1,
    Sorciere = 2,
    EvilWizard2 = 3,
    Necromancien = 4,
    Golem = 5
};


enum class ActionModal {
    Aucune = 0,
    ConfirmerOui,
    AnnulerNon,
    MancheSuivante,
    RejouerMatch,
    RetourAccueil
};

class EcransMatch {
public:
    EcransMatch();

    // Charge les animations Idle et Death du Chevalier et de tous les adversaires
    bool initialiser(const sf::Font& police, const InterfacePixel* kitUi = nullptr);

    // 1. Modale "Quitter l'application ?" sur l'écran d'accueil
    void ouvrirConfirmationQuitterAccueil();
    bool estConfirmationQuitterAccueilOuverte() const;

    // 2. Modale "Match en cours - Souhaitez-vous vraiment quitter ?" avec les deux duellistes en Idle
    void ouvrirConfirmationQuitterMatch(TypeHeros heroActif, TypeAdversaire adversaireActif);
    bool estConfirmationQuitterMatchOuverte() const;

    // 3. Panneau d'inter-manche (vainqueur en Idle + vaincu en Death)
    void ouvrirPanneauInterManche(TypeHeros heroManche, TypeAdversaire adversaireManche, bool heroGagneManche, int mancheTerminee, int victoiresHero, int victoiresWorm);
    bool estPanneauInterMancheOuvert() const;

    // 4. Écran final du match (Héros seul en Idle + particules ascendantes ou Héros seul en Death + pluie)
    void ouvrirPanneauFinMatch(TypeHeros dernierHero, TypeAdversaire dernierAdversaire, bool heroVainqueurMatch, int victoiresHero, int victoiresWorm);
    bool estPanneauFinMatchOuvert() const;

    void fermerTout();

    // Gestion unifiée clavier / manette PS4 / souris (coordonnées logiques) pour le panneau actif
    ActionModal traiterEvenement(const sf::Event& evenement, const GestionnaireManette& manette, const sf::Vector2f& posSourisLogique = sf::Vector2f(-1.0f, -1.0f));

    // Met à jour les animations de sprites et les particules dédiées (aura de victoire / pluie de défaite)
    void mettreAJour(float dt, const GestionnaireManette& manette);

    // Dessine le panneau actif par-dessus la scène
    void dessiner(sf::RenderWindow& fenetre, const GestionnaireManette& manette) const;

private:
    enum class TypeModal {
        Aucun = 0,
        QuitterAccueil,
        QuitterMatch,
        InterManche,
        FinMatch
    };

    struct ParticuleFinale {
        sf::Vector2f position;
        sf::Vector2f velocite;
        float taille = 0.0f;
        float alpha = 0.0f;
        bool estPluie = false;
    };

    void calculerPivotsPieds(const std::string& cheminFichier, int nbPlans, std::vector<float>& outPivotsX, std::vector<float>& outBasPiedsY);
    void calculerPivotsGrille(const std::string& cheminFichier, int colonnes, int lignes, int ligneCible, int nbPlansLigne, std::vector<float>& outPivotsX, std::vector<float>& outBasPiedsY);
    void initialiserParticulesFinMatch();
    void mettreAJourParticulesFinMatch(float dt);
    void mettreAJourSprites();
    ActionModal validerChoixActuel() const;

private:
    TypeModal m_typeActif;
    TypeAdversaire m_adversaireAffiche;
    std::size_t m_indexSelection;
    int m_indexSurvol;
    bool m_clicMaintenu;
    float m_cooldownNavManette;

    bool m_heroGagneManche;
    bool m_heroVainqueurMatch;
    int m_mancheTerminee;
    int m_victoiresHero;
    int m_victoiresWorm;

    TypeHeros m_heroAffiche;

   
    Animation m_animHeroIdle;
    Animation m_animHeroDeath;
    Animation m_animGuerrierIdle;
    Animation m_animGuerrierDeath;
    Animation m_animDuellisteIdle;
    Animation m_animDuellisteDeath;
    Animation m_animLeafRangerIdle;
    Animation m_animLeafRangerDeath;

    std::vector<float> m_pivotsGuerrierIdleX;
    std::vector<float> m_basGuerrierIdleY;
    std::vector<float> m_pivotsGuerrierDeathX;
    std::vector<float> m_basGuerrierDeathY;

    std::vector<float> m_pivotsDuellisteIdleX;
    std::vector<float> m_basDuellisteIdleY;
    std::vector<float> m_pivotsDuellisteDeathX;
    std::vector<float> m_basDuellisteDeathY;

    std::vector<float> m_pivotsLeafRangerIdleX;
    std::vector<float> m_basLeafRangerIdleY;
    std::vector<float> m_pivotsLeafRangerDeathX;
    std::vector<float> m_basLeafRangerDeathY;

    Animation m_animWaterPriestessIdle;
    Animation m_animWaterPriestessDeath;

    std::vector<float> m_pivotsWaterPriestessIdleX;
    std::vector<float> m_basWaterPriestessIdleY;
    std::vector<float> m_pivotsWaterPriestessDeathX;
    std::vector<float> m_basWaterPriestessDeathY;

    Animation m_animWormIdle;
    Animation m_animWormDeath;
    Animation m_animWizardIdle;
    Animation m_animWizardDeath;
    Animation m_animSorciereIdle;
    Animation m_animSorciereDeath;
    Animation m_animWizard2Idle;
    Animation m_animWizard2Death;
    Animation m_animNecromancienIdle;
    Animation m_animNecromancienDeath;

    std::vector<float> m_pivotsWizard2IdleX;
    std::vector<float> m_basWizard2IdleY;
    std::vector<float> m_pivotsWizard2DeathX;
    std::vector<float> m_basWizard2DeathY;

    std::vector<float> m_pivotsNecromancienIdleX;
    std::vector<float> m_basNecromancienIdleY;
    std::vector<float> m_pivotsNecromancienDeathX;
    std::vector<float> m_basNecromancienDeathY;

    Animation m_animGolemIdle;
    Animation m_animGolemDeath;

    std::vector<float> m_pivotsGolemIdleX;
    std::vector<float> m_basGolemIdleY;
    std::vector<float> m_pivotsGolemDeathX;
    std::vector<float> m_basGolemDeathY;

    sf::Sprite m_spriteHero;
    sf::Sprite m_spriteAdversaire;

    std::vector<ParticuleFinale> m_particulesFinales;
    std::mt19937 m_generateur;

    const InterfacePixel* m_kitUi;
    sf::Font m_police;
    sf::RectangleShape m_voileFond;
    sf::RectangleShape m_panneau;
    sf::Text m_titre;
    sf::Text m_sousTitre;
    sf::Text m_aide;
    mutable std::vector<sf::FloatRect> m_zonesClicBoutons;
};