#pragma once
#include <SFML/Graphics.hpp>
#include <array>
#include <string>
#include <vector>

enum class TypeArene {
    RempartsCite = 0,
    CrypteDonjon = 1,
    CimesRocheuses = 2
};

struct DefinitionNiveau {
    TypeArene typeArene = TypeArene::RempartsCite;
    std::string id = "cite_crepuscule";
    std::string nomAffichage = "Remparts de la Cite";
    std::string cheminBg01;
    std::string cheminBg02;
    std::string cheminBg03;
    std::string cheminBg04;
    std::string cheminBg05;
    std::string cheminTileSol;
    std::string cheminTileMurGauche;
    std::string cheminTileMurDroit;
    float positionSolY = 0.0f;
    std::vector<sf::FloatRect> plateformes;
    sf::Color teinteAmbiante = sf::Color::White;
    bool avecEclairageInterieur = false;
};

class DecorArene {
public:
    DecorArene();

    // Charge l'arène par défaut (Remparts de la Cité)
    bool initialiser();

    // Charge une arène prédéfinie (Remparts de la Cité, Crypte du Donjon ou Cimes Rocheuses)
    bool chargerArene(TypeArene typeArene);

    // Charge un niveau spécifique à partir de sa définition (extensibilité multi-niveaux)
    bool chargerNiveau(const DefinitionNiveau& definition);

    // Définitions prêtes à l'emploi des trois arènes
    static DefinitionNiveau creerDefinitionNiveauCiteDefaut();
    static DefinitionNiveau creerDefinitionNiveauCrypteDonjon();
    static DefinitionNiveau creerDefinitionNiveauCimesRocheuses();

    // Anime les torches, lanternes suspendues et braises d'ambiance
    void mettreAJour(float dt);

    // Renvoie la liste complète des plateformes traversables de l'arène active
    const std::vector<sf::FloatRect>& getPlateformes() const { return m_plateformes; }

    // Renvoie la première plateforme (ou un rectangle vide s'il n'y en a pas)
    sf::FloatRect getHitboxPlateformeRepli() const;

    TypeArene getTypeAreneActive() const { return m_definitionCourante.typeArene; }
    const std::string& getNomAreneActive() const { return m_definitionCourante.nomAffichage; }

    // Dessine l'arrière-plan pixel art, le décor, les éclairages, le sol et les plateformes
    void dessiner(sf::RenderWindow& fenetre, bool afficherHitboxes = false) const;

private:
    enum class TypeEclairageDecor {
        LanterneSuspendue, // light-01..04
        TorcheMuraleGauche, // torch-B-01..04 (inclinée vers la droite)
        TorcheMuraleDroite, // torch-A-01..04 (inclinée vers la gauche)
        TorcheVerticale     // torch-C-01..04 (sur pied)
    };

    struct SourceLumiereDecor {
        TypeEclairageDecor type = TypeEclairageDecor::TorcheVerticale;
        sf::Vector2f position;
        float phase = 0.0f;
        float echelle = 2.6f;
    };

    struct BraiseAmbiance {
        sf::Vector2f position;
        sf::Vector2f velocite;
        float tempsVie = 0.0f;
        float dureeVie = 1.5f;
    };

    void assemblerCouchesArrierePlan(float largeurFenetre, float hauteurSol);
    void construireFondCrypteDonjon(float largeurFenetre, float hauteurSol);

private:
    DefinitionNiveau m_definitionCourante;

    // Textures d'arrière-plan superposées (01 -> 05) pour les arènes extérieures
    sf::Texture m_texBg01;
    sf::Texture m_texBg02;
    sf::Texture m_texBg03;
    sf::Texture m_texBg04;
    sf::Texture m_texBg05;
    bool m_aBgPixelArt;
    std::vector<sf::Sprite> m_spritesArrierePlan;

    // Planches architecturales et décoratives de donjon (main_lev_build & other_and_decorative)
    sf::Texture m_texMainLevBuild;
    sf::Texture m_texOtherDecorative;
    std::vector<sf::RectangleShape> m_elementsFondCrypte;
    std::vector<sf::Sprite> m_spritesArchitectureCrypte;

    // Séquences d'animation 4 frames des torches et lanternes
    std::array<sf::Texture, 4> m_framesLanterne;
    std::array<sf::Texture, 4> m_framesTorcheA;
    std::array<sf::Texture, 4> m_framesTorcheB;
    std::array<sf::Texture, 4> m_framesTorcheC;
    bool m_aSpritesEclairage;

    // Tuiles du sol et des bordures latérales
    sf::Texture m_textureTile0;
    sf::Texture m_textureTile1;
    sf::Texture m_textureTile2;
    sf::Texture m_textureTile3;

    // Secours dégradé si les images de fond sont absentes
    sf::VertexArray m_cielDegradeSecours;

    // Sources lumineuses animées et braises
    std::vector<sf::Sprite> m_mursLateraux;
    std::vector<SourceLumiereDecor> m_sourcesLumiere;
    std::vector<BraiseAmbiance> m_braises;
    float m_tempsAnimationDecor;

    // Sol et plateformes traversables multiples
    sf::RectangleShape m_remblaiSousSol;
    std::vector<sf::Sprite> m_tuilesSol;
    std::vector<sf::Sprite> m_tuilesPlateformes;
    std::vector<sf::RectangleShape> m_borduresPlateformes;
    std::vector<sf::FloatRect> m_plateformes;
};