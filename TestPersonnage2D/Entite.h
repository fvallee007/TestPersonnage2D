#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include "GestionnaireManette.h"
#include "InterfacePixel.h"

struct EntreesReseauCombattant {
    bool actif = false;
    bool gauche = false;
    bool droite = false;
    bool haut = false;
    bool bas = false;
    bool courir = false;
    bool garde = false;
};

class Entite {
public:
    Entite(int pointsDeVieMax, float positionDepartX, float positionDepartY, bool regardeADroite);
    virtual ~Entite() = default;

    // Cycle de vie et identité
    virtual bool initialiser(const sf::Font& police) = 0;
    virtual void reinitialiserCombat() = 0;
    virtual std::string getNomAffichage() const = 0;

    // Rendu
    virtual void dessiner(sf::RenderWindow& fenetre, bool afficherHitboxes = false) const = 0;

    // Interface d'actions unifiée (prépare le Command pattern)
    virtual bool sauter() { return false; }
    virtual void attaquer(int numeroAttaque) { (void)numeroAttaque; }
    virtual void esquiverOuDefendre(const GestionnaireManette& manette, SourceControle source = SourceControle::ClavierEtManette) {
        (void)manette;
        (void)source;
    }

    // Dégâts et états communs
    virtual void subirDegat(int degats) = 0;
    virtual bool estMort() const = 0;
    virtual bool estEtourdi() const;

    // Réseau et UI
    void definirEntreesReseau(const EntreesReseauCombattant& entrees) { m_entreesReseau = entrees; }
    void definirKitUi(const InterfacePixel* kitUi) { m_kitUi = kitUi; }

    // Accesseurs et mutateurs communs
    float getPositionX() const { return m_position.x; }
    float getPositionY() const { return m_position.y; }
    sf::Vector2f getVelocite() const { return m_velocite; }
    bool getRegardeADroite() const { return m_regardeADroite; }
    int getPointsDeVie() const { return m_pointsDeVie; }
    int getPointsDeVieMax() const { return m_pointsDeVieMax; }

    void setPositionX(float x) {
        m_position.x = x;
        m_sprite.setPosition(x, m_sprite.getPosition().y);
    }

    void setPositionY(float y) { m_position.y = y; m_sprite.setPosition(m_position); }

protected:
    struct TexteDegatFlottant {
        sf::Text texte;
        float tempsRestant = 0.0f;
    };

    void initialiserPoliceEtTextesBase(const sf::Font& police);
    void reinitialiserVieEtTextesBase();
    void ajouterTexteDegatFlottantBase(const std::string& texteStr, const sf::Color& couleur, unsigned int taillePolice, float posY);
    void afficherNomAttaqueBase(const std::string& nom, const sf::Color& couleur, float posY);
    void mettreAJourTraineeVieEtTextes(float dt);

protected:
    const InterfacePixel* m_kitUi = nullptr;

    sf::Sprite m_sprite;
    sf::Font m_police;

    sf::Vector2f m_position;
    sf::Vector2f m_velocite;
    bool m_regardeADroite;

    int m_pointsDeVie;
    int m_pointsDeVieMax;
    float m_vieAfficheeRetard;
    float m_timerPauseTrainee;

    float m_timerStun;

    EntreesReseauCombattant m_entreesReseau;

    std::vector<TexteDegatFlottant> m_degatsFlottants;
    sf::Text m_texteNomAttaque;
    float m_timerNomAttaque;
};