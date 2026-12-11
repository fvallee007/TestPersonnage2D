#pragma once
#include <SFML/Graphics.hpp>
#include <array>
#include <string>
#include <vector>


enum class TypeArene {
    RempartsCite = 0,
    CrypteDonjon = 1,
    CimesRocheuses = 2,
    ForetSombre = 3,
    GouffreRocheux = 4,
    CaverneFantastique = 5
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

    bool initialiser();
    bool chargerArene(TypeArene typeArene);
    bool chargerNiveau(const DefinitionNiveau& definition);

    static DefinitionNiveau creerDefinitionNiveauCiteDefaut();
    static DefinitionNiveau creerDefinitionNiveauCrypteDonjon();
    static DefinitionNiveau creerDefinitionNiveauCimesRocheuses();
    static DefinitionNiveau creerDefinitionNiveauForetSombre();
    static DefinitionNiveau creerDefinitionNiveauGouffreRocheux();

    void mettreAJour(float dt);

    const std::vector<sf::FloatRect>& getPlateformes() const { return m_plateformes; }
    sf::FloatRect getHitboxPlateformeRepli() const;

    TypeArene getTypeAreneActive() const { return m_definitionCourante.typeArene; }
    const std::string& getNomAreneActive() const { return m_definitionCourante.nomAffichage; }

    void dessiner(sf::RenderWindow& fenetre, bool afficherHitboxes = false) const;

    static DefinitionNiveau creerDefinitionNiveauCaverneFantastique();

private:
    enum class TypeEclairageDecor {
        LanterneSuspendue,
        TorcheMuraleGauche,
        TorcheMuraleDroite,
        TorcheVerticale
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
    void construireFondForetSombre(float largeurFenetre, float hauteurSol);
    bool construireAreneGouffreRocheux(float largeurFenetre, float hauteurSol);

    bool construireAreneCaverneFantastique(float largeurFenetre, float hauteurSol);

private:
    DefinitionNiveau m_definitionCourante;

    sf::Texture m_texBg01;
    sf::Texture m_texBg02;
    sf::Texture m_texBg03;
    sf::Texture m_texBg04;
    sf::Texture m_texBg05;
    bool m_aBgPixelArt;
    std::vector<sf::Sprite> m_spritesArrierePlan;

    sf::Texture m_texMainLevBuild;
    sf::Texture m_texOtherDecorative;
    std::vector<sf::RectangleShape> m_elementsFondCrypte;
    std::vector<sf::Sprite> m_spritesArchitectureCrypte;

    // Couches dédiées à la Forêt Sombre (main_background.png + bgrd_tree1..5.png)
    sf::Texture m_texForetLune;
    std::array<sf::Texture, 5> m_texForetArbres;
    std::vector<sf::Sprite> m_spritesForetSombre;
    bool m_aFondForetSombre;

    // Textures et couches dédiées au Gouffre Rocheux (assets/Decor/Rocky Level/)
    std::array<sf::Texture, 3> m_texRockyBg;
    sf::Texture m_texRockyMainBuild;
    sf::Texture m_texRockyOtherBuild;
    std::vector<sf::Sprite> m_spritesRockyArrierePlan;
    std::vector<sf::Sprite> m_spritesRockyPremierPlan;
    bool m_aDecorRocky;

    std::array<sf::Texture, 4> m_framesLanterne;
    std::array<sf::Texture, 4> m_framesTorcheA;
    std::array<sf::Texture, 4> m_framesTorcheB;
    std::array<sf::Texture, 4> m_framesTorcheC;
    bool m_aSpritesEclairage;

    sf::Texture m_textureTile0;
    sf::Texture m_textureTile1;
    sf::Texture m_textureTile2;
    sf::Texture m_textureTile3;

    sf::VertexArray m_cielDegradeSecours;

    std::vector<sf::Sprite> m_mursLateraux;
    std::vector<SourceLumiereDecor> m_sourcesLumiere;
    std::vector<BraiseAmbiance> m_braises;
    float m_tempsAnimationDecor;

    sf::RectangleShape m_remblaiSousSol;
    std::vector<sf::Sprite> m_tuilesSol;
    std::vector<sf::Sprite> m_tuilesPlateformes;
    std::vector<sf::RectangleShape> m_borduresPlateformes;
    std::vector<sf::FloatRect> m_plateformes;

    // Textures et couches dédiées à la Caverne Fantastique (assets/Decor/FantasyCave/)
    sf::Texture m_texCaveMainBuild;
    sf::Texture m_texCaveProps1;
    sf::Texture m_texCaveProps2;
    std::vector<sf::Sprite> m_spritesCaveArrierePlan;
    std::vector<sf::Sprite> m_spritesCavePremierPlan;
    bool m_aDecorCave;

};