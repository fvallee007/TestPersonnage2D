#pragma once
#include <SFML/Window/Event.hpp>
#include <memory>
#include "CommandesCombat.h"
#include "GestionnaireManette.h"

class GestionnaireEntrees {
public:
    std::unique_ptr<ICommandeCombat> traduireEvenement(
        const sf::Event& evenement,
        const GestionnaireManette& manette,
        SourceControle source
    ) const;
};