#pragma once
#include <SFML/Graphics.hpp>
#include <array>
#include <vector>
#include <string>
#include "Animation.h"
#include "Personnage.h"
#include "EcransMatch.h"
#include "GestionnaireConfig.h"
#include "ProtocoleReseau.h"
#include "InterfacePixel.h"

class ApercuCombattant {
public:
    ApercuCombattant();

    bool initialiser();
    void mettreAJour(float dt);

    // Dessine l'aperçu d'un seul combattant dans un cadre pixel art encastré
    void dessinerCombattantUnique(
        sf::RenderWindow& fenetre,
        const InterfacePixel* kitUi,
        const sf::FloatRect& zoneCadre,
        ProtocoleReseau::TypeCombattantReseau type,
        const std::string& etiquetteHaut,
        const std::string& nomAffiche,
        const std::string& sousInfo,
        bool regarderADroite = true
    ) const;

    // Dessine un duel face-à-face (J1 / Moi à gauche vs J2 / Adversaire à droite)
    void dessinerFaceAFace(
        sf::RenderWindow& fenetre,
        const InterfacePixel* kitUi,
        const sf::FloatRect& zoneCadre,
        ProtocoleReseau::TypeCombattantReseau typeGauche,
        const std::string& etiquetteGauche,
        const std::string& nomGauche,
        ProtocoleReseau::TypeCombattantReseau typeDroite,
        bool droiteEstAleatoire,
        const std::string& etiquetteDroite,
        const std::string& nomDroite
    ) const;

    // Dessine le portrait Idle animé d'un minion dans un cadre HUD
    void dessinerPortraitMinion(
        sf::RenderWindow& fenetre,
        const sf::FloatRect& zoneCadre,
        TypeMinionAssignation type,
        bool regarderADroite = true
    ) const;

    static ProtocoleReseau::TypeCombattantReseau convertirChoixBoss(ChoixBoss1v1 choix);
    static std::string getStatsCourtesCombattant(ProtocoleReseau::TypeCombattantReseau type);

private:
    struct ModeleApercu {
        Animation animIdle;
        std::vector<float> pivotsX;
        std::vector<float> basPiedsY;
        float echelle = 2.0f;
        float decalageY = 0.0f;
        bool regardeGaucheParDefaut = false;
        bool charge = false;
    };

    void calculerPivotsPieds(const std::string& cheminFichier, int nbPlans, std::vector<float>& outPivotsX, std::vector<float>& outBasPiedsY);
    void calculerPivotsGrille(const std::string& cheminFichier, int colonnes, int lignes, int ligneCible, int nbPlansLigne, std::vector<float>& outPivotsX, std::vector<float>& outBasPiedsY);
    void dessinerSpriteModele(
        sf::RenderWindow& fenetre,
        ProtocoleReseau::TypeCombattantReseau type,
        float posX,
        float posSolY,
        float multEchelle,
        bool regarderADroite
    ) const;

    static int getIndexModeleMinion(TypeMinionAssignation type);

private:
    std::array<ModeleApercu, 12> m_modeles;
    std::array<ModeleApercu, 9> m_modelesMinions;
    float m_horlogeAnimation;
};