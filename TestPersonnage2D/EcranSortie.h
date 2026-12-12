#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include "Animation.h"
#include "GestionnaireAudio.h"
#include "GestionnaireManette.h"
#include "EcransMatch.h"
#include "InterfacePixel.h"
#include "Personnage.h"

enum class IssueSortieMatch {
    AucunResultat,
    VictoireHero,
    VictoireAdversaire
};

class EcranSortie {
public:
    EcranSortie();

    // Charge les animations Idle et Death des combattants et prépare les textes
    bool initialiser(const sf::Font& police, const InterfacePixel* kitUi = nullptr);

    // Déclenche l'écran de sortie selon le héros joué, l'adversaire actif et le résultat du match
    void demarrer(IssueSortieMatch issue, TypeHeros heroActif, TypeAdversaire adversaireActif, float volumeMusiqueInitial);

    // Permet au joueur de passer immédiatement le fondu avec Entrée, Espace, Échap ou Croix PS4
    bool traiterEvenement(const sf::Event& evenement, const GestionnaireManette& manette);

    // Met à jour les animations des personnages, la barre de progression et le fade-out musical.
    bool mettreAJour(float dt, GestionnaireAudio& audio);

    // Dessine le voile progressif, le panneau de clôture et les sprites des deux combattants
    void dessiner(sf::RenderWindow& fenetre) const;

private:
    void calculerPivotsPieds(const std::string& cheminFichier, int nbPlans, std::vector<float>& outPivotsX, std::vector<float>& outBasPiedsY);
    void calculerPivotsGrille(const std::string& cheminFichier, int colonnes, int lignes, int ligneCible, int nbPlansLigne, std::vector<float>& outPivotsX, std::vector<float>& outBasPiedsY);
    void mettreAJourSprites();

private:
    bool m_actif;
    IssueSortieMatch m_issue;
    TypeAdversaire m_adversaire;
    float m_tempsEcoule;
    float m_dureeTotale;
    float m_volumeMusiqueInitial;
    std::string m_texteBilanPixel;

    TypeHeros m_hero;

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
    Animation m_animGolemIdle;
    Animation m_animGolemDeath;


    std::vector<float> m_pivotsWizard2IdleX;
    std::vector<float> m_basWizard2IdleY;
    std::vector<float> m_pivotsWizard2DeathX;
    std::vector<float> m_basWizard2DeathY;

    std::vector<float> m_pivotsNecromancienIdleX;
    std::vector<float> m_basNecromancienIdleY;
    std::vector<float> m_pivotsNecromancienDeathX;
    std::vector<float> m_basNecromancienDeathY;

    sf::Sprite m_spriteHero;
    sf::Sprite m_spriteAdversaire;

    const InterfacePixel* m_kitUi;
    sf::RectangleShape m_voileFond;
    sf::RectangleShape m_panneauCentral;
    sf::RectangleShape m_fondBarreProgression;
    sf::RectangleShape m_barreProgression;

    sf::Text m_titreSortie;
    sf::Text m_sousTitreBilan;
    sf::Text m_texteSauvegarde;
    sf::Text m_textePasser;
};
