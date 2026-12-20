#pragma once
#include <SFML/Graphics.hpp>
#include <functional>
#include <vector>
#include "Personnage.h"
#include "Ennemi.h"
#include "GestionnaireMinions.h"
#include "Projectile.h"
#include "GestionnaireParticules.h"
#include "GestionnaireAudio.h"
#include "GestionnaireTrophees.h"

class GestionnaireCollisions {
public:
    using CallbackEliminationMinion = std::function<void(CategorieTrophee, const sf::Vector2f&)>;

    // Retourne true si les points de vie du héros ou du boss ont été modifiés (pour vérifier la fin de manche)
    bool resoudre(
        Personnage& hero,
        Ennemi& adversaire,
        GestionnaireMinions& minions,
        std::vector<Projectile>& projectiles,
        const std::vector<sf::FloatRect>& plateformesArene,
        GestionnaireParticules& particules,
        GestionnaireAudio& audio,
        const CallbackEliminationMinion& onMinionElimine
    ) const;
};