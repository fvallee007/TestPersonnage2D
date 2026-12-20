#include "GestionnaireEntrees.h"

std::unique_ptr<ICommandeCombat> GestionnaireEntrees::traduireEvenement(
    const sf::Event& evenement,
    const GestionnaireManette& manette,
    SourceControle source) const
{
    bool clavierAutorise = (source != SourceControle::ManetteUniquement);
    bool manetteAutorisee = (source != SourceControle::ClavierUniquement);

    if (manetteAutorisee && evenement.type == sf::Event::JoystickButtonPressed) {
        ActionManette action = manette.traduireBoutonPresse(evenement);
        if (action == ActionManette::Sauter) {
            return std::make_unique<CommandeSauter>();
        }
        if (action == ActionManette::Roulade) {
            return std::make_unique<CommandeEsquiver>(manette, source);
        }
        if (action == ActionManette::Attaque1) {
            return std::make_unique<CommandeAttaquer>(1);
        }
        if (action == ActionManette::Attaque2) {
            return std::make_unique<CommandeAttaquer>(2);
        }
        if (action == ActionManette::Attaque3) {
            return std::make_unique<CommandeAttaquer>(3);
        }
    }
    else if (clavierAutorise && evenement.type == sf::Event::KeyPressed) {
        if (evenement.key.code == sf::Keyboard::Space ||
            evenement.key.code == sf::Keyboard::Up ||
            evenement.key.code == sf::Keyboard::W) {
            return std::make_unique<CommandeSauter>();
        }
        if (evenement.key.code == sf::Keyboard::E ||
            evenement.key.code == sf::Keyboard::LControl) {
            return std::make_unique<CommandeEsquiver>(manette, source);
        }
        if (evenement.key.code == sf::Keyboard::J ||
            evenement.key.code == sf::Keyboard::Num1 ||
            evenement.key.code == sf::Keyboard::Numpad1) {
            return std::make_unique<CommandeAttaquer>(1);
        }
        if (evenement.key.code == sf::Keyboard::K ||
            evenement.key.code == sf::Keyboard::Num2 ||
            evenement.key.code == sf::Keyboard::Numpad2) {
            return std::make_unique<CommandeAttaquer>(2);
        }
        if (evenement.key.code == sf::Keyboard::L ||
            evenement.key.code == sf::Keyboard::Num3 ||
            evenement.key.code == sf::Keyboard::Numpad3 ||
            evenement.key.code == sf::Keyboard::Enter) {
            return std::make_unique<CommandeAttaquer>(3);
        }
    }
    else if (clavierAutorise &&
        evenement.type == sf::Event::MouseButtonPressed &&
        evenement.mouseButton.button == sf::Mouse::Left) {
        return std::make_unique<CommandeAttaquer>(1);
    }

    return nullptr;
}