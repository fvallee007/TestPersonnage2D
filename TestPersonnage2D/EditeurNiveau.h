#pragma once
#include <SFML/Graphics.hpp>
#include "CarteNiveau.h"
#include "InterfacePixel.h"
#include <string>
#include <unordered_map>

class GestionnaireSprites;

enum class ModeOutilEditeur {
    Tuile,
    Objet
};

enum class TypeObjetEditeur {
    SpawnHero,
    ZoneSpawnMinion
};

class EditeurNiveau {
public:
    EditeurNiveau();
    ~EditeurNiveau() = default;

    // Charge un niveau JSON existant dans l'editeur
    bool chargerNiveau(const std::string& cheminNiveauJson, GestionnaireSprites& cacheSprites);

    // Sauvegarde le niveau et la definition du tileset actif
    bool sauvegarderTout() const;

    // Boucle de traitement d'un evenement SFML
    void traiterEvenement(const sf::Event& evenement, const sf::RenderWindow& fenetre);

    // Mise a jour (peinture continue, suivi du curseur)
    void mettreAJour(float deltaTime, const sf::RenderWindow& fenetre);

    // Rendu complet (canevas du niveau + apercu fantome + panneau palette + bandeau haut)
    void dessiner(sf::RenderTarget& cible) const;

    // Charge une police BMFont (.fnt) du jeu (ex: AppConstants::FONT_PIXEL_REGULAR_FNT)
    bool chargerPolice(const std::string& cheminFnt);

    // Permet de specifier le chemin du tileset.json actif pour la sauvegarde
    void setCheminTilesetActif(const std::string& idTileset, const std::string& cheminJson);

private:
    sf::Vector2f ecranVersMondeCanevas(const sf::Vector2f& posLogique) const;
    sf::Vector2i mondeVersGrille(const sf::Vector2f& posMonde) const;
    bool aTuileALaCase(int gx, int gy) const;
    bool caseDansSelection(int gx, int gy) const;
    bool tenterDeplacerContenuSelection(int dx, int dy);
    void deplacerSelectionClavier(int dx, int dy);
    void recalerCameraSurSelection();
    void selectionnerTuileDansPalette(const sf::Vector2i& posSouris);
    void appliquerOutilDansCanevas(const sf::Vector2f& posLogique, bool gommer);
    void supprimerTuilesSelectionnees();
    void dessinerGrilleCanevas(sf::RenderTarget& cible) const;
    void dessinerSelectionMultiple(sf::RenderTarget& cible) const;
    void dessinerFantomeCurseur(sf::RenderTarget& cible) const;
    void dessinerPalette(sf::RenderTarget& cible) const;
    void dessinerBandeau(sf::RenderTarget& cible) const;
    void cyclerTypeCollision();
    void cyclerTypeObjet();
    void activerOuTogglerCouche(CoucheCarte couche);
    void togglerVisibiliteCouche(CoucheCarte couche);
    bool coucheEstVisible(CoucheCarte couche) const;
    bool gererClicBandeau(const sf::Vector2f& posLogique);
    bool gererClicBarrePalette(const sf::Vector2f& posLogique);
    void recalculerEchellePalette();
    void bornerPanPalette();
    sf::FloatRect getZonePlanchePalette(float hauteurVue) const;
    void cyclerTilesetActif(int direction);
    void ouvrirDialogueAjouterPlanche();
    void creerNouveauNiveau();
    void ouvrirDialogueChargerNiveau();
    void ouvrirDialogueSauvegarderNiveauSous();
    void confirmerEtEffacerNiveau();
    sf::FloatRect getRectBoutonNiveau(int index, float largeurVue) const;
    sf::FloatRect getRectBoutonCouche(int index, float largeurVue) const;
    sf::FloatRect getRectCaseCouche(int index, float largeurVue) const;
    sf::FloatRect getRectBoutonPlanchePrec() const;
    sf::FloatRect getRectBoutonPlancheSuiv() const;
    sf::FloatRect getRectBoutonAjouterPlanche() const;
    static std::string nomCouche(CoucheCarte couche);
    static std::string nomType(TypeCollisionTuile type);
    static std::string nomTypeObjet(TypeObjetEditeur type);

private:
    CarteNiveau m_carte;
    GestionnaireSprites* m_cacheSprites = nullptr;
    std::string m_cheminNiveauJson;
    std::string m_idTilesetActif;
    std::string m_cheminTilesetActifJson;
    std::string m_idTilesetParDefaut;
    std::string m_cheminTilesetParDefautJson;
    std::unordered_map<std::string, std::string> m_cheminsTilesetsParId;

    ModeOutilEditeur m_modeOutil = ModeOutilEditeur::Tuile;
    TypeObjetEditeur m_typeObjetActif = TypeObjetEditeur::SpawnHero;

    CoucheCarte m_coucheActive = CoucheCarte::Collisions;
    bool m_afficherFond = true;
    bool m_afficherCollisions = true;
    bool m_afficherPremierPlan = true;
    TypeCollisionTuile m_typeActif = TypeCollisionTuile::Solide;

    // Selection de tuile dans la palette (mode toggle : false = curseur libre)
    bool m_aTuileSelectionnee = true;
    int m_idTuileSelectionnee = 1;
    sf::IntRect m_rectTuileSelectionnee;

    // Selection multiple / curseur clavier dans le canevas
    bool m_selectionEnCours = false;
    bool m_aSelectionMultiple = false;
    bool m_glissementSelectionEnCours = false;
    sf::Vector2i m_derniereCaseGlissement = { 0, 0 };
    sf::Vector2i m_selDebutGrille = { 0, 0 };
    sf::Vector2i m_selFinGrille = { 0, 0 };

    // Detection de double-clic gauche dans le canevas
    sf::Clock m_horlogeDoubleClic;
    sf::Vector2i m_derniereCaseCliquee = { -1, -1 };
    float m_delaiDoubleClicMax = 0.35f;

    // Dimensions de l'interface (base 1280x720)
    float m_largeurPalette = 280.0f;
    float m_hauteurBandeau = 44.0f;
    float m_hauteurBarrePlanche = 34.0f;
    float m_echellePalette = 1.0f;
    float m_zoomPalette = 1.0f;
    sf::Vector2f m_panPalette = { 0.0f, 0.0f };
    bool m_panPaletteEnCours = false;
    sf::Vector2f m_dernierePosPanPalette = { 0.0f, 0.0f };
    sf::Vector2f m_offsetPalette = { 12.0f, 90.0f };

    // Camera et zoom du canevas
    float m_cameraX = 640.0f;
    float m_cameraY = 360.0f;
    float m_zoom = 1.0f;
    float m_largeurVue = 1280.0f;
    float m_hauteurVue = 720.0f;

    // Etat du curseur pour l'apercu fantome
    sf::Vector2f m_posSourisLogique = { -1.0f, -1.0f };
    bool m_sourisDansCanevas = false;

    bool m_afficherGrille = true;
    bool m_afficherHitboxes = true;
    bool m_sourisGaucheEnfoncee = false;
    bool m_sourisDroiteEnfoncee = false;

    PolicePixel m_police;
};