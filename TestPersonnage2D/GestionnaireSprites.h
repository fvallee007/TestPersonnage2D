#pragma once
#include <SFML/Graphics.hpp>
#include <memory>
#include <string>
#include <unordered_map>
#include "Animation.h"
#include "ProtocoleReseau.h"

enum class ModeChargementSprite {
    PlancheHorizontale,
    LigneGrille,
    SequenceNumerotee
};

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

    std::size_t getNombreTexturesEnCache() const { return m_cacheTextures.size(); }

private:
    std::unordered_map<std::string, std::unique_ptr<sf::Texture>> m_cacheTextures;
};