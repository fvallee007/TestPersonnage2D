#pragma once
#include <SFML/Graphics.hpp>
#include "InterpreteurTileset.h"
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

class GestionnaireSprites;

enum class CoucheCarte {
    Fond = 0,
    Collisions = 1,
    PremierPlan = 2
};

struct PlanParallaxe {
    std::string cheminImage;
    float facteurVitesse = 0.25f;
    float decalageY = 0.0f;
    sf::Color teinte = sf::Color::White;
    const sf::Texture* texture = nullptr;
};

struct TuilePlacee {
    std::string idTileset;
    int idTuile = 0;
    int gx = 0;
    int gy = 0;
};

struct ObjetNiveau {
    std::string type;
    float x = 0.0f;
    float y = 0.0f;
    float largeur = 0.0f;
    float hauteur = 0.0f;
    float rayonActivation = 0.0f;
    std::string espece;
    std::string boss;
    int quantite = 0;
};

struct LotRenduTileset {
    const sf::Texture* texture = nullptr;
    sf::VertexArray sommets;
};

class CarteNiveau {
public:
    CarteNiveau();
    ~CarteNiveau() = default;

    // Charge un fichier niveau.json, ses tilesets et ses plans de parallaxe
    bool chargerDepuisJson(const std::string& cheminJson, GestionnaireSprites& cacheSprites);

    // Ajoute une planche image (.png) a la carte sans effacer les tilesets ou tuiles existants
    bool ajouterTilesetImage(const std::string& id, const std::string& cheminImage, int tailleTuile, GestionnaireSprites& cacheSprites, const std::string& cheminJsonSortie = "");

    // Reinitialise completement la carte (utilisable pour "Nouveau" dans l'editeur)
    void reinitialiser(int largeurTuiles = 400, int hauteurTuiles = 23, int tailleTuileRendu = 32, bool viderTilesets = true);

    // Charge un tileset JSON supplementaire dans la carte
    bool ajouterTilesetJson(const std::string& cheminJson, GestionnaireSprites& cacheSprites);

    // Sauvegarde l'etat courant du niveau vers un fichier niveau.json
    bool sauvegarderVersJson(const std::string& cheminJson) const;

    // Reconstruit les VertexArrays et les boites de collision apres modification
    void reconstruireRenduEtCollisions();

    // Outils d'edition (utilisables par l'editeur maison)
    void placerTuile(CoucheCarte couche, const TuilePlacee& tuile);
    bool retirerTuile(CoucheCarte couche, int gx, int gy);
    void ajouterObjet(const ObjetNiveau& objet);
    void definirSpawnHero(float x, float y);
    bool retirerObjetProche(float x, float y, float rayonMax = 28.0f);

    // Rendu complet (parallaxe + couches de tuiles + hitboxes optionnelles)
    void dessinerParallaxe(sf::RenderTarget& cible, float cameraCentreX, float largeurVue, float hauteurVue) const;
    void dessinerCouche(sf::RenderTarget& cible, CoucheCarte couche) const;
    void dessinerHitboxes(sf::RenderTarget& cible) const;
    void dessinerObjets(sf::RenderTarget& cible) const;
    void dessiner(sf::RenderTarget& cible, float cameraCentreX, float largeurVue, float hauteurVue, bool afficherHitboxes = false) const;

    // Accesseurs de dimensions et collisions
    const std::string& getId() const { return m_id; }
    const std::string& getNomAffichage() const { return m_nomAffichage; }
    int getLargeurTuiles() const { return m_largeurTuiles; }
    int getHauteurTuiles() const { return m_hauteurTuiles; }
    int getTailleTuileRendu() const { return m_tailleTuileRendu; }
    float getLargeurMondePx() const { return static_cast<float>(m_largeurTuiles * m_tailleTuileRendu); }
    float getHauteurMondePx() const { return static_cast<float>(m_hauteurTuiles * m_tailleTuileRendu); }
    float getLimiteChuteY() const { return m_limiteChuteY; }

    const std::vector<sf::FloatRect>& getCollisionsSolides() const { return m_collisionsSolides; }
    const std::vector<sf::FloatRect>& getPlateformes() const { return m_plateformes; }
    const std::vector<sf::FloatRect>& getZonesMortelles() const { return m_zonesMortelles; }
    const std::vector<ObjetNiveau>& getObjets() const { return m_objets; }
    const std::vector<TuilePlacee>& getTuiles(CoucheCarte couche) const { return obtenirVecteurCouche(couche); }

    const InterpreteurTileset* getTileset(const std::string& idTileset) const;
    const std::unordered_map<std::string, std::unique_ptr<InterpreteurTileset>>& getTilesets() const { return m_tilesets; }
    const std::vector<std::string>& getCheminsTilesets() const { return m_cheminsTilesets; }

private:
    std::vector<TuilePlacee>& obtenirVecteurCouche(CoucheCarte couche);
    const std::vector<TuilePlacee>& obtenirVecteurCouche(CoucheCarte couche) const;
    std::vector<LotRenduTileset>& obtenirLotsCouche(CoucheCarte couche);
    const std::vector<LotRenduTileset>& obtenirLotsCouche(CoucheCarte couche) const;

    void construireLotsPourCouche(const std::vector<TuilePlacee>& tuiles, std::vector<LotRenduTileset>& lotsOut);

private:
    std::string m_id;
    std::string m_nomAffichage;
    int m_largeurTuiles = 400;
    int m_hauteurTuiles = 23;
    int m_tailleTuileRendu = 32;
    float m_limiteChuteY = 820.0f;

    std::vector<std::string> m_cheminsTilesets;
    std::unordered_map<std::string, std::unique_ptr<InterpreteurTileset>> m_tilesets;
    std::vector<PlanParallaxe> m_plansParallaxe;

    std::vector<TuilePlacee> m_tuilesFond;
    std::vector<TuilePlacee> m_tuilesCollisions;
    std::vector<TuilePlacee> m_tuilesPremierPlan;

    std::vector<LotRenduTileset> m_lotsFond;
    std::vector<LotRenduTileset> m_lotsCollisions;
    std::vector<LotRenduTileset> m_lotsPremierPlan;

    std::vector<sf::FloatRect> m_collisionsSolides;
    std::vector<sf::FloatRect> m_plateformes;
    std::vector<sf::FloatRect> m_zonesMortelles;
    std::vector<ObjetNiveau> m_objets;
};