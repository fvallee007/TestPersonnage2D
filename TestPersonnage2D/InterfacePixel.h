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

    // Charge toutes les textures Stone, les icônes PS4 et les 3 polices pixel art
    bool initialiser();

    bool estInitialisee() const { return m_initialisee; }

    const PolicePixel& getPoliceTitre() const { return m_policeTitre; }
    const PolicePixel& getPoliceReguliere() const { return m_policeReguliere; }
    const PolicePixel& getPolicePetite() const { return m_policePetite; }

    // Dessine un panneau extérieur en pierre (9-slice sur panel_48x48 + fond tuilé optionnel)
    void dessinerPanneauPierre(
        sf::RenderTarget& cible,
        const sf::FloatRect& zone,
        float echelleBordure = 3.0f,
        bool remplirTuileFond = true,
        sf::Color teinteBordure = sf::Color::White
    ) const;

    // Dessine un panneau encastré creusé (9-slice sur inset_panel_32x32)
    void dessinerPanneauEncastre(
        sf::RenderTarget& cible,
        const sf::FloatRect& zone,
        float echelleBordure = 2.0f,
        sf::Color teinte = sf::Color::White
    ) const;

    // Dessine les 4 ornements de coin en miroir autour d'une zone
    void dessinerOrnementsCoins(
        sf::RenderTarget& cible,
        const sf::FloatRect& zone,
        float echelle = 3.0f,
        float retrait = 6.0f
    ) const;

    // Dessine le ruban d'en-tête centré en X (3-slice horizontal sur header_ribbon_98x24)
    void dessinerRubanEntete(
        sf::RenderTarget& cible,
        float centreX,
        float hautY,
        float largeurTotale,
        float echelle = 3.0f
    ) const;

    // Dessine un séparateur horizontal centré en X (3-slice horizontal sur divider_64x7)
    void dessinerSeparateur(
        sf::RenderTarget& cible,
        float centreX,
        float centreY,
        float largeurTotale,
        float echelle = 2.5f
    ) const;

    // Dessine un bouton large Stone (5 états) avec texte centré en police titre
    void dessinerBoutonLarge(
        sf::RenderTarget& cible,
        const sf::FloatRect& zone,
        const std::string& libelleUtf8,
        EtatBoutonPierre etat,
        float echelleBordure = 3.0f,
        float echelleTexte = 1.45f,
        sf::Color teinte = sf::Color::White
    ) const;

    // Dessine une ligne d'option encastrée avec mise en évidence au focus/survol
    void dessinerLigneOption(
        sf::RenderTarget& cible,
        const sf::FloatRect& zone,
        bool estSelectionnee,
        bool estSurvolee,
        float echelleBordure = 2.0f,
        sf::Color teintePersonnalisee = sf::Color::White
    ) const;

    // Dessine un interrupteur à bascule Stone (ON / OFF) aligné à droite de droiteX
    sf::FloatRect dessinerToggle(
        sf::RenderTarget& cible,
        float droiteX,
        float centreY,
        bool actif,
        bool survol,
        bool desactive = false,
        float echelle = 2.5f
    ) const;

    // Dessine un compteur numérique [-][valeur][+] aligné à droite de droiteX et retourne les zones cliquables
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

    // Dessine un champ de saisie texte Stone (avec curseur clignotant si actif)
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

    // Dessine un curseur horizontal Stone (track + fill + knob) et retourne le rectangle de la piste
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

    // Dessine l'icône de trophée pixel art teintée de la couleur du palier
    void dessinerIconeTrophee(
        sf::RenderTarget& cible,
        float centreX,
        float centreY,
        sf::Color couleurPalier,
        bool debloque,
        float echelle = 2.5f
    ) const;

    // Dessine l'icône PS4 correspondant au bouton matériel (retourne false si inconnu)
    bool dessinerIconeBoutonPS4(
        sf::RenderTarget& cible,
        float droiteX,
        float centreY,
        unsigned int boutonId,
        float echelle = 1.9f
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

    bool m_initialisee;
};