#pragma once
#include <SFML/Graphics.hpp>
#include <array>
#include <memory>
#include <string>
#include <vector>

class GestionnaireSprites;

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
    virtual ~DecorArene();

    virtual bool initialiser();
    bool chargerArene(TypeArene typeArene);
    bool chargerNiveau(const DefinitionNiveau& definition);

    static DefinitionNiveau creerDefinitionNiveauCiteDefaut();
    static DefinitionNiveau creerDefinitionNiveauCrypteDonjon();
    static DefinitionNiveau creerDefinitionNiveauCimesRocheuses();
    static DefinitionNiveau creerDefinitionNiveauForetSombre();
    static DefinitionNiveau creerDefinitionNiveauGouffreRocheux();
    static DefinitionNiveau creerDefinitionNiveauCaverneFantastique();

    virtual void mettreAJour(float dt);

    const std::vector<sf::FloatRect>& getPlateformes() const { return m_plateformes; }
    sf::FloatRect getHitboxPlateformeRepli() const;

    TypeArene getTypeAreneActive() const { return m_definitionCourante.typeArene; }
    const std::string& getNomAreneActive() const { return m_definitionCourante.nomAffichage; }

    virtual void dessiner(sf::RenderTarget& cible, bool afficherHitboxes = false) const;

protected:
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

    // Point d'extension pour les sous-classes Arene001..Arene006
    virtual bool construireArene(float largeurMonde, float hauteurSol);

    // Outils communs réutilisables par toutes les sous-classes
    void reinitialiserCouches();
    const sf::Texture* chargerTextureDecor(const std::string& chemin);
    void construireCielDegradeSecours(float largeurMonde, float hauteurSol, sf::Color haut, sf::Color milieu, sf::Color horizon);
    void assemblerCouchesArrierePlan(
        float largeurMonde,
        float hauteurSol,
        const sf::Texture* tex01,
        const sf::Texture* tex02,
        const sf::Texture* tex03,
        const sf::Texture* tex04,
        const sf::Texture* tex05
    );
    bool chargerEclairageInterieur(float hauteurSol, bool modeCaverne);
    bool construireSolEtPlateformesTuiles(float largeurMonde, float hauteurSol);

    // Constructeurs historiques conservés en protected le temps de migrer vers les 6 sous-classes
    void construireFondCrypteDonjon(float largeurMonde, float hauteurSol);
    void construireFondForetSombre(float largeurMonde, float hauteurSol);
    bool construireAreneGouffreRocheux(float largeurMonde, float hauteurSol);
    bool construireAreneCaverneFantastique(float largeurMonde, float hauteurSol);

protected:
    DefinitionNiveau m_definitionCourante;
    std::unique_ptr<GestionnaireSprites> m_cacheSprites;

    // Couches génériques unifiées
    std::vector<sf::RectangleShape> m_elementsFondFormes;
    std::vector<sf::Sprite> m_coucheFondSprites;
    std::vector<sf::Sprite> m_couchePremierPlanSprites;
    sf::VertexArray m_cielDegradeSecours;
    bool m_utiliserCielDegradeSecours;

    // Éclairage dynamique (torches & lanternes)
    std::array<const sf::Texture*, 4> m_framesLanterne;
    std::array<const sf::Texture*, 4> m_framesTorcheA;
    std::array<const sf::Texture*, 4> m_framesTorcheB;
    std::array<const sf::Texture*, 4> m_framesTorcheC;
    bool m_aSpritesEclairage;
    std::vector<SourceLumiereDecor> m_sourcesLumiere;
    std::vector<BraiseAmbiance> m_braises;
    float m_tempsAnimationDecor;

    // Sol et plateformes
    sf::RectangleShape m_remblaiSousSol;
    std::vector<sf::Sprite> m_tuilesSol;
    std::vector<sf::Sprite> m_tuilesPlateformes;
    std::vector<sf::RectangleShape> m_borduresPlateformes;
    std::vector<sf::FloatRect> m_plateformes;
};