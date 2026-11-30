#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <random>

enum class TypeImpactParticule {
    CoupEpee,
    ParadeBouclier,
    ImpactFeu
};

class GestionnaireParticules {
public:
    GestionnaireParticules();

    // Génère une gerbe d'étincelles/particules au point de collision
    void emettreImpact(const sf::Vector2f& position, TypeImpactParticule type, bool versLaDroite, int intensite = 1);

    // Génère l'onde de choc circulaire et les étincelles violettes de l'aura psychique du Worm
    void emettreOndePsychique(const sf::Vector2f& centre, float rayonMax);

    // Génère le nuage de particules arcaniques sous les pieds de l'Evil Wizard (permanent au repos, amplifié en vertical)
    void emettreLevitationWizard(const sf::Vector2f& positionPieds, bool deplacementVerticalActif);

    // Génère les flux de particules d'attraction magnétique tirant le Chevalier vers l'Evil Wizard
    void emettreChampMagnetique(const sf::Vector2f& cibleHero, const sf::Vector2f& sourceWizard);

    // Génère la colonne d'éclairs arcaniques verticaux de la faille de zone de la Sorcière
    void emettreZoneFoudreSorciere(const sf::Vector2f& centreSol, float rayon);

    // Supprime toutes les particules actives (lors d'un reset du duel)
    void vider();

    // Met à jour la physique et la transparence des particules
    void mettreAJour(float dt);

    // Dessine toutes les particules actives
    void dessiner(sf::RenderWindow& fenetre) const;

private:
    struct Particule {
        sf::Vector2f position;
        sf::Vector2f velocite;
        sf::Color couleurInitiale;
        float tailleInitiale;
        float dureeVieMax;
        float tempsRestant;
        float rotation;
        float vitesseRotation;
        bool soumiseGravite;
    };

    struct OndePsychiqueVisuelle {
        sf::Vector2f centre;
        float rayonMax;
        float dureeMax;
        float tempsEcoule;
    };

    std::vector<Particule> m_particules;
    std::vector<OndePsychiqueVisuelle> m_ondesPsychiques;
    std::mt19937 m_generateur;
};