#pragma once
#include <SFML/Graphics.hpp>
#include <memory>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>
#include "Animation.h"
#include "ProtocoleReseau.h"

enum class ModeChargementSprite {
    PlancheHorizontale,
    LigneGrille,
    SequenceNumerotee
};

enum class TypeProjectile;

struct DefinitionSpriteIdleMinion {
    ModeChargementSprite mode = ModeChargementSprite::PlancheHorizontale;
    std::string chemin;
    int colonnes = 1;
    int lignes = 1;
    int ligneCible = 0;
    int nbPlans = 1;
    int indexDepartSequence = 0;
    int nbChiffresSequence = 3;
    float dureePlan = 0.09f;
    float echellePortrait = 1.0f;
    float decalageYPortrait = 0.0f;
    bool regardeGaucheParDefaut = false;
};

struct OriginesProjectileCache {
    std::vector<sf::Vector2f> deplacement;
    std::vector<sf::Vector2f> explosion;
    bool aOriginePersonnalisee = false;
};

struct PivotsEvilWizardCache {
    std::vector<float> idle;
    std::vector<float> move;
    std::vector<float> attack;
    std::vector<float> takeHit;
    std::vector<float> death;
};

struct PivotsEvilWizard2Cache {
    std::vector<float> pivotsIdleX;
    std::vector<float> pivotsRunX;
    std::vector<float> pivotsJumpX;
    std::vector<float> pivotsFallX;
    std::vector<float> pivotsAttack1X;
    std::vector<float> pivotsAttack2X;
    std::vector<float> pivotsTakeHitX;
    std::vector<float> pivotsDeathX;

    std::vector<float> basIdleY;
    std::vector<float> basRunY;
    std::vector<float> basJumpY;
    std::vector<float> basFallY;
    std::vector<float> basAttack1Y;
    std::vector<float> basAttack2Y;
    std::vector<float> basTakeHitY;
    std::vector<float> basDeathY;
};

struct PivotsGolemCache {
    std::vector<float> pivotsIdleX;
    std::vector<float> pivotsMoveX;
    std::vector<float> pivotsAttack1X;
    std::vector<float> pivotsAttack2X;
    std::vector<float> pivotsAttack3X;
    std::vector<float> pivotsForteresseX;
    std::vector<float> pivotsDeathX;

    std::vector<float> basIdleY;
    std::vector<float> basMoveY;
    std::vector<float> basAttack1Y;
    std::vector<float> basAttack2Y;
    std::vector<float> basAttack3Y;
    std::vector<float> basForteresseY;
    std::vector<float> basDeathY;

    float origineLaserX = 48.0f;
    float origineLaserY = 50.0f;
};

struct PivotsSorciereCache {
    std::vector<float> pivotsIdleX;
    std::vector<float> pivotsWalkX;
    std::vector<float> pivotsRunX;
    std::vector<float> pivotsJumpX;
    std::vector<float> pivotsAttackX;
    std::vector<float> pivotsGetHitX;
    std::vector<float> pivotsDeathX;

    std::vector<float> basIdleY;
    std::vector<float> basWalkY;
    std::vector<float> basRunY;
    std::vector<float> basJumpY;
    std::vector<float> basAttackY;
    std::vector<float> basGetHitY;
    std::vector<float> basDeathY;
};

struct PivotsNecromancienCache {
    std::vector<float> pivotsIdleX;
    std::vector<float> pivotsMoveX;
    std::vector<float> pivotsAttack1X;
    std::vector<float> pivotsAttack2X;
    std::vector<float> pivotsAttack3X;
    std::vector<float> pivotsTakeHitX;
    std::vector<float> pivotsDeathX;

    std::vector<float> basIdleY;
    std::vector<float> basMoveY;
    std::vector<float> basAttack1Y;
    std::vector<float> basAttack2Y;
    std::vector<float> basAttack3Y;
    std::vector<float> basTakeHitY;
    std::vector<float> basDeathY;
};

struct AncrageFixeLigneCache {
    float pivotX = 144.0f;
    float basPiedsY = 128.0f;
};

class GestionnaireSprites {
public:
    GestionnaireSprites() = default;

    // Cache de textures partagées (charge une seule fois depuis le disque)
    const sf::Texture* obtenirTexture(const std::string& chemin);
    void prechargerTexture(const std::string& chemin);
    void viderCache();

    // Catalogue centralisé des minions (source unique de vérité)
    static DefinitionSpriteIdleMinion getDefinitionIdleMinion(TypeMinionAssignation type);
    static bool chargerAnimationIdleMinion(Animation& anim, TypeMinionAssignation type);

    // Cache d'origines précalculées pour les projectiles (évite les scans sf::Image à chaque tir)
    static const OriginesProjectileCache& obtenirOriginesProjectile(TypeProjectile type);

    // Cache de pivots horizontaux précalculés pour EvilWizard (évite les scans sf::Image à chaque initialisation)
    static const PivotsEvilWizardCache& obtenirPivotsEvilWizard();

    // Cache de pivots et bas de pieds précalculés pour EvilWizard2 (évite les scans sf::Image à chaque initialisation)
    static const PivotsEvilWizard2Cache& obtenirPivotsEvilWizard2();

    // Cache de pivots, bas de pieds et origine du laser précalculés pour Golem
    static const PivotsGolemCache& obtenirPivotsGolem();

    // Cache de pivots et bas de pieds précalculés pour Sorciere (évite les scans sf::Image à chaque initialisation)
    static const PivotsSorciereCache& obtenirPivotsSorciere();

    // Cache de pivots et bas de pieds précalculés pour Necromancien (évite les scans sf::Image à chaque initialisation)
    static const PivotsNecromancienCache& obtenirPivotsNecromancien();

    // Caches génériques pour tous les héros (Personnage et sous-classes)
    static const std::vector<float>& obtenirPivotsVisiblesPersonnage(const std::string& cheminFichier, int nbPlans);
    static float obtenirOffsetSolDepuisPlanche(const std::string& cheminFichier, int nbPlans, float echelleSprite);
    static const std::vector<float>& obtenirPivotsCorporelsDuelliste(const std::string& cheminFichier, int nbPlans);
    static const std::vector<float>& obtenirPivotsCorporelsGuerrier(const std::string& cheminFichier, int nbPlans, bool ignorerPixelsBlancs);
    static const AncrageFixeLigneCache& obtenirAncrageFixeLignePersonnage(
        const std::string& cheminFichier,
        int colonnes,
        int lignes,
        int ligneCible,
        int nbPlansLigne
    );

    std::size_t getNombreTexturesEnCache() const { return m_cacheTextures.size(); }

private:
    static sf::Vector2f mesurerCentreRectangle(const sf::Image& img, const sf::IntRect& rect);
    static sf::Vector2f mesurerAncrageGaucheRectangle(const sf::Image& img, const sf::IntRect& rect);
    static void calculerPivotsVisiblesHorizontaux(const std::string& cheminFichier, int nbPlans, bool ignorerJetFlammeAvant, std::vector<float>& outPivotsX);
    static void calculerPivotsEtBasPiedsVisibles(
        const std::string& cheminFichier,
        int nbPlans,
        bool ancrerSurCorpsAvantEffet,
        std::vector<float>& outPivotsX,
        std::vector<float>& outBasPiedsY
    );
    static void calculerPivotsEtBasPiedsSorciere(
        const std::string& cheminFichier,
        int nbPlans,
        bool ancrerSurCorpsAvantProjection,
        std::vector<float>& outPivotsX,
        std::vector<float>& outBasPiedsY
    );
    static void calculerPivotsSegmentsGrille(
        const sf::Image& img,
        int colonnes,
        int lignes,
        const std::vector<std::pair<int, int>>& segments,
        std::vector<float>& outPivotsX,
        std::vector<float>& outBasPiedsY
    );
    static void calculerPivotsLigneGrille(
        const sf::Image& img,
        int colonnes,
        int lignes,
        int ligneCible,
        int nbPlansLigne,
        std::vector<float>& outPivotsX,
        std::vector<float>& outBasPiedsY
    );

    std::unordered_map<std::string, std::unique_ptr<sf::Texture>> m_cacheTextures;
};