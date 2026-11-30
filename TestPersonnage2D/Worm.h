#pragma once
#include <SFML/Graphics.hpp>
#include <unordered_map>
#include <random>
#include <string>
#include "Ennemi.h"

enum class EtatWorm {
    Repos,
    Marche,
    Attaque,
    AttaquePsychique,
    Degat,
    Etourdi,
    Mort
};

class Worm : public Ennemi {
public:
    Worm();

    bool initialiser(const sf::Font& police) override;
    void reinitialiserCombat() override;
    TypeAdversaire getTypeAdversaire() const override { return TypeAdversaire::FireWorm; }
    std::string getNomAffichage() const override { return "FIRE WORM"; }

    // Actions spécifiques du Fire Worm
    void attaquer();
    void lancerAttaquePsychique();
    void subirDegat(int degats = 0) override;
    bool recevoirImpactRoulade(float dureeStun) override;
    void actionTestMortOuRelever() override;

    void traiterEvenementControle(const sf::Event& evenement, const ContexteCibleEnnemi& cible, const GestionnaireManette& manette, GestionnaireAudio& audio) override;
    void mettreAJour(float dt, bool estControle, const ContexteCibleEnnemi& cible, bool iaActive, const sf::FloatRect& hitboxPlateforme, const GestionnaireManette& manette, GestionnaireAudio& audio) override;

    bool verifierEtRecupererProjectile(EmissionProjectileEnnemi& outEmission) override;
    bool verifierEtRecupererZone(EmissionZoneEnnemi& outZone) override;

    std::vector<sf::FloatRect> getHurtboxes() const override;
    sf::FloatRect getHurtboxCorps() const;
    sf::FloatRect getHurtboxQueue() const;
    bool estMort() const override;

    void dessiner(sf::RenderWindow& fenetre, bool afficherHitboxes = false) const override;

private:
    void changerEtat(EtatWorm nouvelEtat);
    void gererDeplacements(float dt, const GestionnaireManette& manette);
    void gererOrientationVersHero(float dt, float positionHeroX);
    void gererIntelligenceArtificielle(float dt, const ContexteCibleEnnemi& cible);
    bool estEnRage() const;
    float tirerDelaiTirAleatoire();
    void mettreAJourSprite();
    void mettreAJourIndicateursLocaux(float dt);

private:
    std::unordered_map<EtatWorm, Animation> m_animations;
    EtatWorm m_etatActuel;

    bool m_projectileTireCeTour;
    float m_tempsAvantRetournement;

    sf::Vector2f m_derniereCibleTir;
    bool m_viserEnAngleCeTour;

    float m_tempsEtatPsychique;
    float m_cooldownPsychiqueIA;
    bool m_ondePsychiqueDeclencheeCeTour;

    float m_tempsRechargeTirIA;
    std::mt19937 m_generateurIA;

    sf::Text m_textePvRestants;
    sf::Text m_texteStun;
};