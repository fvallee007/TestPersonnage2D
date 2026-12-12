#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <unordered_map>
#include <cstdint>

enum class EtatBoutonPierre {
    Normal,
    Hover,
    Focused,
    Pressed,
    Disabled
};

enum class TypeBanniereHud {
    YouWin,
    GameOver,
    LevelComplete,
    Loading,
    Paused,
    Victory
};

enum class TypeBarreStatutHud {
    Vie,
    Endurance,
    Mana
};

enum class CouleurChiffresHud {
    Blanc,
    Or,
    Vert,
    Rouge
};

struct ZonesClicStepper {
    sf::FloatRect zoneMoins;
    sf::FloatRect zonePlus;
};

class PolicePixel {
public:
    PolicePixel();

    // Charge un fichier descripteur BMFont (.fnt) et l'atlas PNG associé
    bool chargerDepuisFnt(const std::string& cheminFnt);

    bool estChargee() const { return m_chargee; }

    // Calcule les dimensions en pixels du texte rendu à l'échelle donnée
    sf::Vector2f mesurerTexte(const std::string& texteUtf8, float echelle = 1.0f) const;

    // Dessine un texte aligné à gauche (avec ombre portée pixel art optionnelle)
    void dessinerTexte(
        sf::RenderTarget& cible,
        const std::string& texteUtf8,
        float x,
        float y,
        float echelle = 1.0f,
        sf::Color couleur = sf::Color::White,
        bool avecOmbre = true
    ) const;

    // Dessine un texte centré horizontalement autour de centreX
    void dessinerTexteCentre(
        sf::RenderTarget& cible,
        const std::string& texteUtf8,
        float centreX,
        float y,
        float echelle = 1.0f,
        sf::Color couleur = sf::Color::White,
        bool avecOmbre = true
    ) const;

    // Dessine un texte aligné à droite jusqu'à droiteX
    void dessinerTexteDroite(
        sf::RenderTarget& cible,
        const std::string& texteUtf8,
        float droiteX,
        float y,
        float echelle = 1.0f,
        sf::Color couleur = sf::Color::White,
        bool avecOmbre = true
    ) const;

private:
    struct GlypheBmFont {
        int x = 0;
        int y = 0;
        int largeur = 0;
        int hauteur = 0;
        int decalageX = 0;
        int decalageY = 0;
        int avanceX = 0;
    };

    static std::uint32_t lireCodepointUtf8(const std::string& texte, std::size_t& index);

    void ajouterQuadTexte(
        sf::VertexArray& sommets,
        const std::string& texteUtf8,
        float departX,
        float departY,
        float echelle,
        sf::Color couleur
    ) const;

private:
    sf::Texture m_textureAtlas;
    std::unordered_map<std::uint32_t, GlypheBmFont> m_glyphes;
    int m_hauteurLigne;
    int m_ligneBase;
    bool m_chargee;
};

class InterfacePixel {
public:
    InterfacePixel();

    // Charge toutes les textures Stone, PS4, les 5 lots HUD et les 3 polices pixel art
    bool initialiser();

    bool estInitialisee() const { return m_initialisee; }
    bool estHudCombatCharge() const { return m_hudCombatCharge; }

    const PolicePixel& getPoliceTitre() const { return m_policeTitre; }
    const PolicePixel& getPoliceReguliere() const { return m_policeReguliere; }
    const PolicePixel& getPolicePetite() const { return m_policePetite; }

    // Panneaux, rubans et boutons Stone
    void dessinerPanneauPierre(
        sf::RenderTarget& cible,
        const sf::FloatRect& zone,
        float echelleBordure = 3.0f,
        bool remplirTuileFond = true,
        sf::Color teinteBordure = sf::Color::White
    ) const;

    void dessinerPanneauEncastre(
        sf::RenderTarget& cible,
        const sf::FloatRect& zone,
        float echelleBordure = 2.0f,
        sf::Color teinte = sf::Color::White
    ) const;

    void dessinerOrnementsCoins(
        sf::RenderTarget& cible,
        const sf::FloatRect& zone,
        float echelle = 3.0f,
        float retrait = 6.0f
    ) const;

    void dessinerRubanEntete(
        sf::RenderTarget& cible,
        float centreX,
        float hautY,
        float largeurTotale,
        float echelle = 3.0f
    ) const;

    void dessinerSeparateur(
        sf::RenderTarget& cible,
        float centreX,
        float centreY,
        float largeurTotale,
        float echelle = 2.5f
    ) const;

    void dessinerBoutonLarge(
        sf::RenderTarget& cible,
        const sf::FloatRect& zone,
        const std::string& libelleUtf8,
        EtatBoutonPierre etat,
        float echelleBordure = 3.0f,
        float echelleTexte = 1.45f,
        sf::Color teinte = sf::Color::White
    ) const;

    void dessinerLigneOption(
        sf::RenderTarget& cible,
        const sf::FloatRect& zone,
        bool estSelectionnee,
        bool estSurvolee,
        float echelleBordure = 2.0f,
        sf::Color teintePersonnalisee = sf::Color::White
    ) const;

    sf::FloatRect dessinerToggle(
        sf::RenderTarget& cible,
        float droiteX,
        float centreY,
        bool actif,
        bool survol,
        bool desactive = false,
        float echelle = 2.5f
    ) const;

    ZonesClicStepper dessinerStepper(
        sf::RenderTarget& cible,
        float droiteX,
        float centreY,
        int valeur,
        int valeurMin,
        int valeurMax,
        bool survolMoins,
        bool survolPlus,
        bool presseMoins,
        bool pressePlus,
        float echelle = 2.3f
    ) const;

    sf::FloatRect dessinerChampTexte(
        sf::RenderTarget& cible,
        float droiteX,
        float centreY,
        float largeur,
        float hauteur,
        const std::string& texteUtf8,
        bool editionActive,
        bool erreur = false,
        bool desactive = false,
        float tempsHorlogeSec = 0.0f,
        float echelleBordure = 2.0f
    ) const;

    sf::FloatRect dessinerSlider(
        sf::RenderTarget& cible,
        float droiteX,
        float centreY,
        float largeurPiste,
        float ratio,
        bool survol,
        bool presse,
        bool desactive = false,
        float echelle = 2.4f
    ) const;

    void dessinerIconeTrophee(
        sf::RenderTarget& cible,
        float centreX,
        float centreY,
        sf::Color couleurPalier,
        bool debloque,
        float echelle = 2.5f
    ) const;

    bool dessinerIconeBoutonPS4(
        sf::RenderTarget& cible,
        float droiteX,
        float centreY,
        unsigned int boutonId,
        float echelle = 1.9f
    ) const;

    // --- Lot 1 : Bannières HUD ---
    bool dessinerBanniereHud(
        sf::RenderTarget& cible,
        TypeBanniereHud type,
        float centreX,
        float centreY,
        float echelle = 2.5f
    ) const;

    // --- Lot 2 : Barres & Icônes de statut (Vie / Endurance / Mana) ---
    bool dessinerBarreStatutHero(
        sf::RenderTarget& cible,
        TypeBarreStatutHud type,
        float centreX,
        float hautY,
        float largeurBarre,
        float hauteurBarre,
        float ratioActuel,
        float ratioRetard,
        bool afficherIcone = true
    ) const;

    // --- Lot 2bis : Barre de vie compacte pixel art pour Minions ---
    bool dessinerBarreVieMinion(
        sf::RenderTarget& cible,
        float centreX,
        float hautY,
        float largeurBarre,
        float hauteurBarre,
        float ratioActuel,
        float ratioRetard,
        sf::Color couleurVie
    ) const;

    // --- Lot 3 : Barre de vie Boss (boss_frame_160x18 + damage_chip + fill) ---
    bool dessinerBarreVieBoss(
        sf::RenderTarget& cible,
        float centreX,
        float hautY,
        float ratioActuel,
        float ratioRetard,
        float echelle = 1.35f
    ) const;

    // --- Lot 4 : Chiffres pixel art 8x11 ---
    float mesurerChiffresHud(const std::string& texte, float echelle = 1.5f) const;
    bool dessinerChiffresHud(
        sf::RenderTarget& cible,
        const std::string& texte,
        float centreX,
        float centreY,
        CouleurChiffresHud couleur,
        float echelle = 1.5f
    ) const;

    // --- Lot 5 : Cadre titre & invite clignotante 2 frames ---
    bool dessinerCadreTitrePierre(
        sf::RenderTarget& cible,
        float centreX,
        float hautY,
        float largeur,
        float hauteur
    ) const;

    bool dessinerInviteClignotanteTitre(
        sf::RenderTarget& cible,
        float centreX,
        float centreY,
        float tempsSec,
        bool modeManette,
        float echelle = 2.0f
    ) const;

private:
    static void dessiner9Slice(
        sf::RenderTarget& cible,
        const sf::Texture& texture,
        const sf::FloatRect& zone,
        int bordGauche,
        int bordDroite,
        int bordHaut,
        int bordBas,
        float echelle,
        sf::Color teinte = sf::Color::White
    );

    static void dessiner3SliceHorizontal(
        sf::RenderTarget& cible,
        const sf::Texture& texture,
        float gaucheX,
        float hautY,
        float largeurTotale,
        int bordGauche,
        int bordDroite,
        float echelle
    );

private:
    PolicePixel m_policeTitre;
    PolicePixel m_policeReguliere;
    PolicePixel m_policePetite;

    sf::Texture m_texPanneauPierre;
    sf::Texture m_texPanneauEncastre;
    sf::Texture m_texTuileFond;
    sf::Texture m_texRubanEntete;
    sf::Texture m_texSeparateur;
    sf::Texture m_texOrnementCoin;

    sf::Texture m_texBoutonLNormal;
    sf::Texture m_texBoutonLHover;
    sf::Texture m_texBoutonLFocused;
    sf::Texture m_texBoutonLPressed;
    sf::Texture m_texBoutonLDisabled;

    sf::Texture m_texToggleOffNormal;
    sf::Texture m_texToggleOffHover;
    sf::Texture m_texToggleOffDisabled;
    sf::Texture m_texToggleOnNormal;
    sf::Texture m_texToggleOnHover;
    sf::Texture m_texToggleOnDisabled;

    sf::Texture m_texStepperMoinsNormal;
    sf::Texture m_texStepperMoinsHover;
    sf::Texture m_texStepperMoinsPressed;
    sf::Texture m_texStepperMoinsDisabled;

    sf::Texture m_texStepperPlusNormal;
    sf::Texture m_texStepperPlusHover;
    sf::Texture m_texStepperPlusPressed;
    sf::Texture m_texStepperPlusDisabled;

    sf::Texture m_texStepperBoiteValeur;

    sf::Texture m_texChampTexteVide;
    sf::Texture m_texChampTexteFocus;
    sf::Texture m_texChampTexteErreur;
    sf::Texture m_texChampTexteDesactive;
    sf::Texture m_texCurseurTexte;

    sf::Texture m_texSliderTrack;
    sf::Texture m_texSliderFill;
    sf::Texture m_texSliderKnobNormal;
    sf::Texture m_texSliderKnobHover;
    sf::Texture m_texSliderKnobPressed;
    sf::Texture m_texSliderKnobDisabled;

    sf::Texture m_texIconeTrophee;
    sf::Texture m_texIconesPs4;
    bool m_ps4Chargee;

    // Lot 1 : Bannières
    sf::Texture m_texBannerYouWin;
    sf::Texture m_texBannerGameOver;
    sf::Texture m_texBannerLevelComplete;
    sf::Texture m_texBannerLoading;
    sf::Texture m_texBannerPaused;
    sf::Texture m_texBannerVictory;

    // Lot 2 : Barres et icônes de statut
    sf::Texture m_texBarFrame64;
    sf::Texture m_texBarFillHealth;
    sf::Texture m_texBarFillMana;
    sf::Texture m_texBarFillStamina;
    sf::Texture m_texIconHealth10;
    sf::Texture m_texIconMana10;
    sf::Texture m_texIconStamina10;
    sf::Texture m_texIconXp10;

    // Lot 3 : Barre de Boss
    sf::Texture m_texBossFrame;
    sf::Texture m_texBossDamageChip;
    sf::Texture m_texBossFill;

    // Lot 4 : Chiffres 8x11
    sf::Texture m_texDigitsWhite;
    sf::Texture m_texDigitsGold;
    sf::Texture m_texDigitsGreen;
    sf::Texture m_texDigitsRed;

    // Lot 5 : Titre & invites
    sf::Texture m_texTitleFrameStone;
    sf::Texture m_texTitlePressStart;
    sf::Texture m_texTitlePressAnyKey;

    bool m_hudCombatCharge;
    bool m_initialisee;
};