#pragma once
#include <SFML/Graphics.hpp>
#include <memory>
#include <string>
#include <unordered_map>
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

    std::size_t getNombreTexturesEnCache() const { return m_cacheTextures.size(); }

private:
    static sf::Vector2f mesurerCentreRectangle(const sf::Image& img, const sf::IntRect& rect);
    static sf::Vector2f mesurerAncrageGaucheRectangle(const sf::Image& img, const sf::IntRect& rect);

    std::unordered_map<std::string, std::unique_ptr<sf::Texture>> m_cacheTextures;
};