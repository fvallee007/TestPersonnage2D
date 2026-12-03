#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <random>

enum class TypeImpactParticule {
    EpeeVersEnnemi,
    FeuVersHero,
    ParadeBouclier,
    OndePsychique,
    Etourdissement,
    InvocationSlime,
    LevitationWizard
};

struct Particule {
    sf::Vector2f position;
    sf::Vector2f vitesse;
    sf::Color couleur;
    float tailleInitiale;
    float rotation;
    float vitesseRotation;
    float tempsEcoule;
    float dureeVie;
    bool affecteeParGravite;
};

class GestionnaireParticules {
private:
    std::vector<Particule> m_particules;
    std::mt19937 m_generateur;

    float aleatoire(float min, float max);

public:
    GestionnaireParticules();

    void emettre(sf::Vector2f origine, TypeImpactParticule type, int directionHorizontale = 0);
    void emettreInvocationSlime(sf::Vector2f positionSol, float progression);
    void emettreTraineeLevitationWizard(sf::Vector2f positionPieds);
    void mettreAJour(float dt);
    void dessiner(sf::RenderTarget& cible) const;
    void vider();
};