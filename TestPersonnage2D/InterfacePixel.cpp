#include "InterfacePixel.h"
#include "AppConstants.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cmath>
#include <iostream>

PolicePixel::PolicePixel()
    : m_hauteurLigne(16)
    , m_ligneBase(12)
    , m_chargee(false)
{
}

bool PolicePixel::chargerDepuisFnt(const std::string& cheminFnt) {
    m_glyphes.clear();
    m_chargee = false;

    std::ifstream fichier(cheminFnt);
    if (!fichier.is_open()) {
        std::cerr << "[InterfacePixel] Impossible d'ouvrir le fichier BMFont : " << cheminFnt << std::endl;
        return false;
    }

    std::string dossierBase;
    std::size_t posSlash = cheminFnt.find_last_of("/\\");
    if (posSlash != std::string::npos) {
        dossierBase = cheminFnt.substr(0, posSlash + 1);
    }

    std::string nomPagePng;
    std::string ligne;

    auto extraireValeurInt = [](const std::string& source, const std::string& cle, int defaut) -> int {
        std::string motif = cle + "=";
        std::size_t pos = source.find(motif);
        if (pos == std::string::npos) {
            return defaut;
        }
        pos += motif.size();
        try {
            return std::stoi(source.substr(pos));
        }
        catch (...) {
            return defaut;
        }
        };

    while (std::getline(fichier, ligne)) {
        if (ligne.rfind("common ", 0) == 0) {
            m_hauteurLigne = extraireValeurInt(ligne, "lineHeight", 16);
            m_ligneBase = extraireValeurInt(ligne, "base", 12);
        }
        else if (ligne.rfind("page ", 0) == 0) {
            std::size_t posFile = ligne.find("file=\"");
            if (posFile != std::string::npos) {
                posFile += 6;
                std::size_t posFin = ligne.find('"', posFile);
                if (posFin != std::string::npos) {
                    nomPagePng = ligne.substr(posFile, posFin - posFile);
                }
            }
        }
        else if (ligne.rfind("char ", 0) == 0) {
            int id = extraireValeurInt(ligne, "id", -1);
            if (id >= 0) {
                GlypheBmFont g;
                g.x = extraireValeurInt(ligne, "x", 0);
                g.y = extraireValeurInt(ligne, "y", 0);
                g.largeur = extraireValeurInt(ligne, "width", 0);
                g.hauteur = extraireValeurInt(ligne, "height", 0);
                g.decalageX = extraireValeurInt(ligne, "xoffset", 0);
                g.decalageY = extraireValeurInt(ligne, "yoffset", 0);
                g.avanceX = extraireValeurInt(ligne, "xadvance", 0);
                m_glyphes[static_cast<std::uint32_t>(id)] = g;
            }
        }
    }

    if (nomPagePng.empty()) {
        std::cerr << "[InterfacePixel] Aucune page PNG trouvee dans : " << cheminFnt << std::endl;
        return false;
    }

    if (!m_textureAtlas.loadFromFile(dossierBase + nomPagePng)) {
        std::cerr << "[InterfacePixel] Impossible de charger l'atlas BMFont : " << (dossierBase + nomPagePng) << std::endl;
        return false;
    }

    m_textureAtlas.setSmooth(false);
    m_chargee = !m_glyphes.empty();
    return m_chargee;
}

std::uint32_t PolicePixel::lireCodepointUtf8(const std::string& texte, std::size_t& index) {
    unsigned char c0 = static_cast<unsigned char>(texte[index]);
    if (c0 < 0x80) {
        index += 1;
        return c0;
    }
    if ((c0 & 0xE0) == 0xC0 && index + 1 < texte.size()) {
        unsigned char c1 = static_cast<unsigned char>(texte[index + 1]);
        index += 2;
        return ((static_cast<std::uint32_t>(c0 & 0x1F) << 6) | static_cast<std::uint32_t>(c1 & 0x3F));
    }
    if ((c0 & 0xF0) == 0xE0 && index + 2 < texte.size()) {
        unsigned char c1 = static_cast<unsigned char>(texte[index + 1]);
        unsigned char c2 = static_cast<unsigned char>(texte[index + 2]);
        index += 3;
        return ((static_cast<std::uint32_t>(c0 & 0x0F) << 12) |
            (static_cast<std::uint32_t>(c1 & 0x3F) << 6) |
            static_cast<std::uint32_t>(c2 & 0x3F));
    }
    index += 1;
    return static_cast<std::uint32_t>('?');
}

sf::Vector2f PolicePixel::mesurerTexte(const std::string& texteUtf8, float echelle) const {
    if (!m_chargee || texteUtf8.empty()) {
        return sf::Vector2f(0.0f, static_cast<float>(m_hauteurLigne) * echelle);
    }

    float curseurX = 0.0f;
    float largeurMax = 0.0f;
    int nbLignes = 1;

    std::size_t idx = 0;
    while (idx < texteUtf8.size()) {
        std::uint32_t cp = lireCodepointUtf8(texteUtf8, idx);
        if (cp == '\n') {
            largeurMax = std::max(largeurMax, curseurX);
            curseurX = 0.0f;
            nbLignes++;
            continue;
        }

        auto it = m_glyphes.find(cp);
        if (it == m_glyphes.end()) {
            it = m_glyphes.find(static_cast<std::uint32_t>('?'));
        }
        if (it != m_glyphes.end()) {
            curseurX += static_cast<float>(it->second.avanceX) * echelle;
        }
    }

    largeurMax = std::max(largeurMax, curseurX);
    float hauteurTotale = static_cast<float>(nbLignes * m_hauteurLigne) * echelle;
    return sf::Vector2f(largeurMax, hauteurTotale);
}

void PolicePixel::ajouterQuadTexte(
    sf::VertexArray& sommets,
    const std::string& texteUtf8,
    float departX,
    float departY,
    float echelle,
    sf::Color couleur
) const {
    float curseurX = departX;
    float curseurY = departY;

    std::size_t idx = 0;
    while (idx < texteUtf8.size()) {
        std::uint32_t cp = lireCodepointUtf8(texteUtf8, idx);
        if (cp == '\n') {
            curseurX = departX;
            curseurY += static_cast<float>(m_hauteurLigne) * echelle;
            continue;
        }

        auto it = m_glyphes.find(cp);
        if (it == m_glyphes.end()) {
            it = m_glyphes.find(static_cast<std::uint32_t>('?'));
        }
        if (it == m_glyphes.end()) {
            continue;
        }

        const GlypheBmFont& g = it->second;
        if (g.largeur > 0 && g.hauteur > 0) {
            float x0 = curseurX + static_cast<float>(g.decalageX) * echelle;
            float y0 = curseurY + static_cast<float>(g.decalageY) * echelle;
            float x1 = x0 + static_cast<float>(g.largeur) * echelle;
            float y1 = y0 + static_cast<float>(g.hauteur) * echelle;

            float u0 = static_cast<float>(g.x);
            float v0 = static_cast<float>(g.y);
            float u1 = static_cast<float>(g.x + g.largeur);
            float v1 = static_cast<float>(g.y + g.hauteur);

            sommets.append(sf::Vertex(sf::Vector2f(x0, y0), couleur, sf::Vector2f(u0, v0)));
            sommets.append(sf::Vertex(sf::Vector2f(x1, y0), couleur, sf::Vector2f(u1, v0)));
            sommets.append(sf::Vertex(sf::Vector2f(x1, y1), couleur, sf::Vector2f(u1, v1)));
            sommets.append(sf::Vertex(sf::Vector2f(x0, y1), couleur, sf::Vector2f(u0, v1)));
        }

        curseurX += static_cast<float>(g.avanceX) * echelle;
    }
}

void PolicePixel::dessinerTexte(
    sf::RenderTarget& cible,
    const std::string& texteUtf8,
    float x,
    float y,
    float echelle,
    sf::Color couleur,
    bool avecOmbre
) const {
    if (!m_chargee || texteUtf8.empty()) {
        return;
    }

    sf::VertexArray sommets(sf::Quads);
    if (avecOmbre) {
        sf::Color couleurOmbre(12, 10, 18, couleur.a);
        float decalOmbre = std::max(1.0f, std::round(echelle));
        ajouterQuadTexte(sommets, texteUtf8, x + decalOmbre, y + decalOmbre, echelle, couleurOmbre);
    }
    ajouterQuadTexte(sommets, texteUtf8, x, y, echelle, couleur);

    sf::RenderStates etats;
    etats.texture = &m_textureAtlas;
    cible.draw(sommets, etats);
}

void PolicePixel::dessinerTexteCentre(
    sf::RenderTarget& cible,
    const std::string& texteUtf8,
    float centreX,
    float y,
    float echelle,
    sf::Color couleur,
    bool avecOmbre
) const {
    sf::Vector2f taille = mesurerTexte(texteUtf8, echelle);
    float posX = std::round(centreX - taille.x * 0.5f);
    dessinerTexte(cible, texteUtf8, posX, std::round(y), echelle, couleur, avecOmbre);
}

void PolicePixel::dessinerTexteDroite(
    sf::RenderTarget& cible,
    const std::string& texteUtf8,
    float droiteX,
    float y,
    float echelle,
    sf::Color couleur,
    bool avecOmbre
) const {
    sf::Vector2f taille = mesurerTexte(texteUtf8, echelle);
    float posX = std::round(droiteX - taille.x);
    dessinerTexte(cible, texteUtf8, posX, std::round(y), echelle, couleur, avecOmbre);
}

// ============================================================================
// InterfacePixel (Panneaux, Rubans, Séparateurs, Boutons Stone & Icônes PS4)
// ============================================================================

InterfacePixel::InterfacePixel()
    : m_ps4Chargee(false)
    , m_initialisee(false)
{
}

bool InterfacePixel::initialiser() {
    auto chargerTex = [](sf::Texture& tex, const char* chemin, bool repeter = false) -> bool {
        if (!tex.loadFromFile(chemin)) {
            std::cerr << "[InterfacePixel] Echec chargement texture : " << chemin << std::endl;
            return false;
        }
        tex.setSmooth(false);
        tex.setRepeated(repeter);
        return true;
        };

    bool okFonts =
        m_policeTitre.chargerDepuisFnt(AppConstants::FONT_PIXEL_TITLE_FNT) &&
        m_policeReguliere.chargerDepuisFnt(AppConstants::FONT_PIXEL_REGULAR_FNT) &&
        m_policePetite.chargerDepuisFnt(AppConstants::FONT_PIXEL_SMALL_FNT);

    bool okTextures =
        chargerTex(m_texPanneauPierre, AppConstants::UI_STONE_PANEL) &&
        chargerTex(m_texPanneauEncastre, AppConstants::UI_STONE_INSET_PANEL) &&
        chargerTex(m_texTuileFond, AppConstants::UI_STONE_BG_TILE, true) &&
        chargerTex(m_texRubanEntete, AppConstants::UI_STONE_HEADER_RIBBON) &&
        chargerTex(m_texSeparateur, AppConstants::UI_STONE_DIVIDER) &&
        chargerTex(m_texOrnementCoin, AppConstants::UI_STONE_CORNER_2) &&
        chargerTex(m_texBoutonLNormal, AppConstants::UI_STONE_BTN_L_NORMAL) &&
        chargerTex(m_texBoutonLHover, AppConstants::UI_STONE_BTN_L_HOVER) &&
        chargerTex(m_texBoutonLFocused, AppConstants::UI_STONE_BTN_L_FOCUSED) &&
        chargerTex(m_texBoutonLPressed, AppConstants::UI_STONE_BTN_L_PRESSED) &&
        chargerTex(m_texBoutonLDisabled, AppConstants::UI_STONE_BTN_L_DISABLED) &&
        chargerTex(m_texToggleOffNormal, AppConstants::UI_STONE_TOGGLE_OFF_NORMAL) &&
        chargerTex(m_texToggleOffHover, AppConstants::UI_STONE_TOGGLE_OFF_HOVER) &&
        chargerTex(m_texToggleOffDisabled, AppConstants::UI_STONE_TOGGLE_OFF_DISABLED) &&
        chargerTex(m_texToggleOnNormal, AppConstants::UI_STONE_TOGGLE_ON_NORMAL) &&
        chargerTex(m_texToggleOnHover, AppConstants::UI_STONE_TOGGLE_ON_HOVER) &&
        chargerTex(m_texToggleOnDisabled, AppConstants::UI_STONE_TOGGLE_ON_DISABLED) &&
        chargerTex(m_texStepperMoinsNormal, AppConstants::UI_STONE_STEPPER_MINUS_NORMAL) &&
        chargerTex(m_texStepperMoinsHover, AppConstants::UI_STONE_STEPPER_MINUS_HOVER) &&
        chargerTex(m_texStepperMoinsPressed, AppConstants::UI_STONE_STEPPER_MINUS_PRESSED) &&
        chargerTex(m_texStepperMoinsDisabled, AppConstants::UI_STONE_STEPPER_MINUS_DISABLED) &&
        chargerTex(m_texStepperPlusNormal, AppConstants::UI_STONE_STEPPER_PLUS_NORMAL) &&
        chargerTex(m_texStepperPlusHover, AppConstants::UI_STONE_STEPPER_PLUS_HOVER) &&
        chargerTex(m_texStepperPlusPressed, AppConstants::UI_STONE_STEPPER_PLUS_PRESSED) &&
        chargerTex(m_texStepperPlusDisabled, AppConstants::UI_STONE_STEPPER_PLUS_DISABLED) &&
        chargerTex(m_texStepperBoiteValeur, AppConstants::UI_STONE_STEPPER_VALUE_BOX) &&
        chargerTex(m_texChampTexteVide, AppConstants::UI_STONE_TEXT_FIELD_EMPTY) &&
        chargerTex(m_texChampTexteFocus, AppConstants::UI_STONE_TEXT_FIELD_FOCUSED) &&
        chargerTex(m_texChampTexteErreur, AppConstants::UI_STONE_TEXT_FIELD_ERROR) &&
        chargerTex(m_texChampTexteDesactive, AppConstants::UI_STONE_TEXT_FIELD_DISABLED) &&
        chargerTex(m_texCurseurTexte, AppConstants::UI_STONE_TEXT_CARET) &&
        chargerTex(m_texSliderTrack, AppConstants::UI_STONE_SLIDER_TRACK) &&
        chargerTex(m_texSliderFill, AppConstants::UI_STONE_SLIDER_FILL) &&
        chargerTex(m_texSliderKnobNormal, AppConstants::UI_STONE_SLIDER_KNOB_NORMAL) &&
        chargerTex(m_texSliderKnobHover, AppConstants::UI_STONE_SLIDER_KNOB_HOVER) &&
        chargerTex(m_texSliderKnobPressed, AppConstants::UI_STONE_SLIDER_KNOB_PRESSED) &&
        chargerTex(m_texSliderKnobDisabled, AppConstants::UI_STONE_SLIDER_KNOB_DISABLED) &&
        chargerTex(m_texIconeTrophee, AppConstants::UI_STONE_ICON_TROPHY);

    m_ps4Chargee = chargerTex(m_texIconesPs4, AppConstants::UI_PS4_ICONS_SHEET);

    m_initialisee = okFonts && okTextures;
    return m_initialisee;
}

void InterfacePixel::dessiner9Slice(
    sf::RenderTarget& cible,
    const sf::Texture& texture,
    const sf::FloatRect& zone,
    int bordGauche,
    int bordDroite,
    int bordHaut,
    int bordBas,
    float echelle,
    sf::Color teinte
) {
    sf::Vector2u tailleTex = texture.getSize();
    int texW = static_cast<int>(tailleTex.x);
    int texH = static_cast<int>(tailleTex.y);

    float gW = static_cast<float>(bordGauche) * echelle;
    float dW = static_cast<float>(bordDroite) * echelle;
    float hH = static_cast<float>(bordHaut) * echelle;
    float bH = static_cast<float>(bordBas) * echelle;

    float midW = std::max(0.0f, zone.width - gW - dW);
    float midH = std::max(0.0f, zone.height - hH - bH);

    float x[4] = { zone.left, zone.left + gW, zone.left + gW + midW, zone.left + zone.width };
    float y[4] = { zone.top, zone.top + hH, zone.top + hH + midH, zone.top + zone.height };

    int u[4] = { 0, bordGauche, texW - bordDroite, texW };
    int v[4] = { 0, bordHaut, texH - bordBas, texH };

    sf::Sprite morceau(texture);
    morceau.setColor(teinte);

    for (int ligne = 0; ligne < 3; ++ligne) {
        float destH = y[ligne + 1] - y[ligne];
        int srcH = v[ligne + 1] - v[ligne];
        if (destH <= 0.0f || srcH <= 0) {
            continue;
        }
        for (int col = 0; col < 3; ++col) {
            float destW = x[col + 1] - x[col];
            int srcW = u[col + 1] - u[col];
            if (destW <= 0.0f || srcW <= 0) {
                continue;
            }
            morceau.setTextureRect(sf::IntRect(u[col], v[ligne], srcW, srcH));
            morceau.setPosition(x[col], y[ligne]);
            morceau.setScale(destW / static_cast<float>(srcW), destH / static_cast<float>(srcH));
            cible.draw(morceau);
        }
    }
}

void InterfacePixel::dessiner3SliceHorizontal(
    sf::RenderTarget& cible,
    const sf::Texture& texture,
    float gaucheX,
    float hautY,
    float largeurTotale,
    int bordGauche,
    int bordDroite,
    float echelle
) {
    sf::Vector2u tailleTex = texture.getSize();
    int texW = static_cast<int>(tailleTex.x);
    int texH = static_cast<int>(tailleTex.y);
    int centreSrcW = std::max(1, texW - bordGauche - bordDroite);

    float gW = static_cast<float>(bordGauche) * echelle;
    float dW = static_cast<float>(bordDroite) * echelle;
    float midW = std::max(0.0f, largeurTotale - gW - dW);

    sf::Sprite morceau(texture);

    morceau.setTextureRect(sf::IntRect(0, 0, bordGauche, texH));
    morceau.setPosition(gaucheX, hautY);
    morceau.setScale(echelle, echelle);
    cible.draw(morceau);

    if (midW > 0.0f) {
        morceau.setTextureRect(sf::IntRect(bordGauche, 0, centreSrcW, texH));
        morceau.setPosition(gaucheX + gW, hautY);
        morceau.setScale(midW / static_cast<float>(centreSrcW), echelle);
        cible.draw(morceau);
    }

    morceau.setTextureRect(sf::IntRect(texW - bordDroite, 0, bordDroite, texH));
    morceau.setPosition(gaucheX + gW + midW, hautY);
    morceau.setScale(echelle, echelle);
    cible.draw(morceau);
}

void InterfacePixel::dessinerPanneauPierre(
    sf::RenderTarget& cible,
    const sf::FloatRect& zone,
    float echelleBordure,
    bool remplirTuileFond,
    sf::Color teinteBordure
) const {
    if (!m_initialisee) {
        return;
    }

    dessiner9Slice(cible, m_texPanneauPierre, zone, 8, 8, 8, 8, echelleBordure, teinteBordure);

    if (remplirTuileFond) {
        float marge = 7.0f * echelleBordure;
        float interieurW = std::max(0.0f, zone.width - marge * 2.0f);
        float interieurH = std::max(0.0f, zone.height - marge * 2.0f);
        if (interieurW > 0.0f && interieurH > 0.0f) {
            sf::Sprite fondTuile(m_texTuileFond);
            fondTuile.setTextureRect(sf::IntRect(
                0,
                0,
                static_cast<int>(interieurW / echelleBordure),
                static_cast<int>(interieurH / echelleBordure)
            ));
            fondTuile.setPosition(zone.left + marge, zone.top + marge);
            fondTuile.setScale(echelleBordure, echelleBordure);
            fondTuile.setColor(sf::Color(155, 165, 185, 145));
            cible.draw(fondTuile);
        }
    }
}

void InterfacePixel::dessinerPanneauEncastre(
    sf::RenderTarget& cible,
    const sf::FloatRect& zone,
    float echelleBordure,
    sf::Color teinte
) const {
    if (!m_initialisee) {
        return;
    }
    dessiner9Slice(cible, m_texPanneauEncastre, zone, 5, 5, 5, 5, echelleBordure, teinte);
}

void InterfacePixel::dessinerOrnementsCoins(
    sf::RenderTarget& cible,
    const sf::FloatRect& zone,
    float echelle,
    float retrait
) const {
    if (!m_initialisee) {
        return;
    }

    sf::Sprite coin(m_texOrnementCoin);

    coin.setScale(echelle, echelle);
    coin.setPosition(zone.left + retrait, zone.top + retrait);
    cible.draw(coin);

    coin.setScale(-echelle, echelle);
    coin.setPosition(zone.left + zone.width - retrait, zone.top + retrait);
    cible.draw(coin);

    coin.setScale(echelle, -echelle);
    coin.setPosition(zone.left + retrait, zone.top + zone.height - retrait);
    cible.draw(coin);

    coin.setScale(-echelle, -echelle);
    coin.setPosition(zone.left + zone.width - retrait, zone.top + zone.height - retrait);
    cible.draw(coin);
}

void InterfacePixel::dessinerRubanEntete(
    sf::RenderTarget& cible,
    float centreX,
    float hautY,
    float largeurTotale,
    float echelle
) const {
    if (!m_initialisee) {
        return;
    }
    dessiner3SliceHorizontal(
        cible,
        m_texRubanEntete,
        centreX - largeurTotale * 0.5f,
        hautY,
        largeurTotale,
        18,
        18,
        echelle
    );
}

void InterfacePixel::dessinerSeparateur(
    sf::RenderTarget& cible,
    float centreX,
    float centreY,
    float largeurTotale,
    float echelle
) const {
    if (!m_initialisee) {
        return;
    }
    float hautY = centreY - (static_cast<float>(m_texSeparateur.getSize().y) * echelle) * 0.5f;
    dessiner3SliceHorizontal(
        cible,
        m_texSeparateur,
        centreX - largeurTotale * 0.5f,
        hautY,
        largeurTotale,
        8,
        8,
        echelle
    );
}

void InterfacePixel::dessinerBoutonLarge(
    sf::RenderTarget& cible,
    const sf::FloatRect& zone,
    const std::string& libelleUtf8,
    EtatBoutonPierre etat,
    float echelleBordure,
    float echelleTexte,
    sf::Color teinte
) const {
    if (!m_initialisee) {
        return;
    }

    const sf::Texture* texBouton = &m_texBoutonLNormal;
    sf::Color couleurTexte(225, 232, 245);
    float decalageYTexte = 0.0f;

    switch (etat) {
    case EtatBoutonPierre::Hover:
        texBouton = &m_texBoutonLHover;
        couleurTexte = sf::Color(255, 250, 220);
        break;
    case EtatBoutonPierre::Focused:
        texBouton = &m_texBoutonLFocused;
        couleurTexte = sf::Color(255, 236, 130);
        break;
    case EtatBoutonPierre::Pressed:
        texBouton = &m_texBoutonLPressed;
        couleurTexte = sf::Color(215, 240, 255);
        decalageYTexte = 2.0f;
        break;
    case EtatBoutonPierre::Disabled:
        texBouton = &m_texBoutonLDisabled;
        couleurTexte = sf::Color(135, 142, 160);
        break;
    case EtatBoutonPierre::Normal:
    default:
        texBouton = &m_texBoutonLNormal;
        couleurTexte = sf::Color(220, 226, 240);
        break;
    }

    dessiner9Slice(cible, *texBouton, zone, 6, 6, 6, 6, echelleBordure, teinte);

    sf::Vector2f tailleTxt = m_policeTitre.mesurerTexte(libelleUtf8, echelleTexte);
    float posYTexte = zone.top + (zone.height - tailleTxt.y) * 0.5f - 2.0f * echelleTexte + decalageYTexte;

    m_policeTitre.dessinerTexteCentre(
        cible,
        libelleUtf8,
        zone.left + zone.width * 0.5f,
        posYTexte,
        echelleTexte,
        couleurTexte,
        true
    );
}

void InterfacePixel::dessinerLigneOption(
    sf::RenderTarget& cible,
    const sf::FloatRect& zone,
    bool estSelectionnee,
    bool estSurvolee,
    float echelleBordure,
    sf::Color teintePersonnalisee
) const {
    if (!m_initialisee) {
        return;
    }

    sf::Color teinte = teintePersonnalisee;
    if (teintePersonnalisee == sf::Color::White) {
        teinte = sf::Color(200, 205, 225, 225);
        if (estSelectionnee) {
            teinte = sf::Color(255, 245, 205, 255);
        }
        else if (estSurvolee) {
            teinte = sf::Color(225, 235, 255, 245);
        }
    }

    dessinerPanneauEncastre(cible, zone, echelleBordure, teinte);

    if (estSelectionnee) {
        sf::RectangleShape filetSelection(sf::Vector2f(zone.width - 4.0f, zone.height - 4.0f));
        filetSelection.setPosition(zone.left + 2.0f, zone.top + 2.0f);
        filetSelection.setFillColor(sf::Color(245, 210, 105, 26));
        filetSelection.setOutlineThickness(1.5f);
        filetSelection.setOutlineColor(sf::Color(245, 210, 105, 215));
        cible.draw(filetSelection);
    }
}

sf::FloatRect InterfacePixel::dessinerToggle(
    sf::RenderTarget& cible,
    float droiteX,
    float centreY,
    bool actif,
    bool survol,
    bool desactive,
    float echelle
) const {
    if (!m_initialisee) {
        return sf::FloatRect();
    }

    const sf::Texture* tex = nullptr;
    if (actif) {
        if (desactive) tex = &m_texToggleOnDisabled;
        else if (survol) tex = &m_texToggleOnHover;
        else tex = &m_texToggleOnNormal;
    }
    else {
        if (desactive) tex = &m_texToggleOffDisabled;
        else if (survol) tex = &m_texToggleOffHover;
        else tex = &m_texToggleOffNormal;
    }

    sf::Vector2u sz = tex->getSize();
    float w = static_cast<float>(sz.x) * echelle;
    float h = static_cast<float>(sz.y) * echelle;
    float x = droiteX - w;
    float y = std::round(centreY - h * 0.5f);

    sf::Sprite spr(*tex);
    spr.setPosition(x, y);
    spr.setScale(echelle, echelle);
    cible.draw(spr);

    return sf::FloatRect(x, y, w, h);
}

ZonesClicStepper InterfacePixel::dessinerStepper(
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
    float echelle
) const {
    ZonesClicStepper zones;
    if (!m_initialisee) {
        return zones;
    }

    bool peutDiminuer = (valeur > valeurMin);
    bool peutAugmenter = (valeur < valeurMax);

    const sf::Texture* texMoins = &m_texStepperMoinsNormal;
    if (!peutDiminuer) texMoins = &m_texStepperMoinsDisabled;
    else if (presseMoins) texMoins = &m_texStepperMoinsPressed;
    else if (survolMoins) texMoins = &m_texStepperMoinsHover;

    const sf::Texture* texPlus = &m_texStepperPlusNormal;
    if (!peutAugmenter) texPlus = &m_texStepperPlusDisabled;
    else if (pressePlus) texPlus = &m_texStepperPlusPressed;
    else if (survolPlus) texPlus = &m_texStepperPlusHover;

    float wBtn = static_cast<float>(m_texStepperMoinsNormal.getSize().x) * echelle;
    float hBtn = static_cast<float>(m_texStepperMoinsNormal.getSize().y) * echelle;
    float wBox = static_cast<float>(m_texStepperBoiteValeur.getSize().x) * echelle;
    float hBox = static_cast<float>(m_texStepperBoiteValeur.getSize().y) * echelle;
    float espacement = 4.0f;

    float xPlus = droiteX - wBtn;
    float xBox = xPlus - espacement - wBox;
    float xMoins = xBox - espacement - wBtn;
    float yHaut = std::round(centreY - hBtn * 0.5f);

    sf::Sprite sprMoins(*texMoins);
    sprMoins.setPosition(xMoins, yHaut);
    sprMoins.setScale(echelle, echelle);
    cible.draw(sprMoins);
    zones.zoneMoins = sf::FloatRect(xMoins, yHaut, wBtn, hBtn);

    sf::Sprite sprBox(m_texStepperBoiteValeur);
    sprBox.setPosition(xBox, yHaut);
    sprBox.setScale(echelle, echelle);
    cible.draw(sprBox);

    std::string texteVal = std::to_string(valeur);
    float echelleVal = std::max(1.5f, echelle * 0.85f);
    sf::Vector2f tailleVal = m_policeReguliere.mesurerTexte(texteVal, echelleVal);
    float posYVal = yHaut + (hBox - tailleVal.y) * 0.5f - 2.0f * echelleVal;
    m_policeReguliere.dessinerTexteCentre(
        cible,
        texteVal,
        xBox + wBox * 0.5f,
        posYVal,
        echelleVal,
        sf::Color(255, 242, 165),
        true
    );

    sf::Sprite sprPlus(*texPlus);
    sprPlus.setPosition(xPlus, yHaut);
    sprPlus.setScale(echelle, echelle);
    cible.draw(sprPlus);
    zones.zonePlus = sf::FloatRect(xPlus, yHaut, wBtn, hBtn);

    return zones;
}

sf::FloatRect InterfacePixel::dessinerChampTexte(
    sf::RenderTarget& cible,
    float droiteX,
    float centreY,
    float largeur,
    float hauteur,
    const std::string& texteUtf8,
    bool editionActive,
    bool erreur,
    bool desactive,
    float tempsHorlogeSec,
    float echelleBordure
) const {
    if (!m_initialisee) {
        return sf::FloatRect();
    }

    const sf::Texture* tex = &m_texChampTexteVide;
    if (desactive) tex = &m_texChampTexteDesactive;
    else if (erreur) tex = &m_texChampTexteErreur;
    else if (editionActive) tex = &m_texChampTexteFocus;

    float x = droiteX - largeur;
    float y = std::round(centreY - hauteur * 0.5f);
    sf::FloatRect zone(x, y, largeur, hauteur);

    dessiner9Slice(cible, *tex, zone, 4, 4, 4, 4, echelleBordure);

    float echelleTexte = 1.85f;
    sf::Vector2f tailleTxt = m_policeReguliere.mesurerTexte(texteUtf8, echelleTexte);
    float texteX = x + 12.0f;
    float texteY = y + (hauteur - tailleTxt.y) * 0.5f - 2.0f;

    sf::Color couleurTxt = desactive
        ? sf::Color(145, 150, 165)
        : (editionActive ? sf::Color(175, 245, 255) : sf::Color(235, 240, 250));

    m_policeReguliere.dessinerTexte(cible, texteUtf8, texteX, texteY, echelleTexte, couleurTxt, true);

    if (editionActive && !desactive) {
        int frameIndex = static_cast<int>(std::fmod(tempsHorlogeSec * 2.2f, 2.0f));
        sf::Sprite caret(m_texCurseurTexte);
        caret.setTextureRect(sf::IntRect(frameIndex * 5, 0, 5, 13));
        float echelleCaret = 1.7f;
        caret.setScale(echelleCaret, echelleCaret);
        caret.setPosition(
            texteX + tailleTxt.x + 3.0f,
            std::round(y + (hauteur - 13.0f * echelleCaret) * 0.5f)
        );
        cible.draw(caret);
    }

    return zone;
}

sf::FloatRect InterfacePixel::dessinerSlider(
    sf::RenderTarget& cible,
    float droiteX,
    float centreY,
    float largeurPiste,
    float ratio,
    bool survol,
    bool presse,
    bool desactive,
    float echelle
) const {
    if (!m_initialisee) {
        return sf::FloatRect();
    }

    float r = std::clamp(ratio, 0.0f, 1.0f);
    float hauteurPiste = static_cast<float>(m_texSliderTrack.getSize().y) * echelle;
    float gaucheX = droiteX - largeurPiste;
    float hautY = std::round(centreY - hauteurPiste * 0.5f);

    dessiner3SliceHorizontal(cible, m_texSliderTrack, gaucheX, hautY, largeurPiste, 4, 4, echelle);

    float largeurFill = largeurPiste * r;
    if (largeurFill > 2.0f) {
        dessiner3SliceHorizontal(cible, m_texSliderFill, gaucheX, hautY, largeurFill, 3, 3, echelle);
    }

    const sf::Texture* texKnob = &m_texSliderKnobNormal;
    if (desactive) texKnob = &m_texSliderKnobDisabled;
    else if (presse) texKnob = &m_texSliderKnobPressed;
    else if (survol) texKnob = &m_texSliderKnobHover;

    float wKnob = static_cast<float>(texKnob->getSize().x) * echelle;
    float hKnob = static_cast<float>(texKnob->getSize().y) * echelle;
    float posXKnob = std::round(gaucheX + r * std::max(0.0f, largeurPiste - wKnob));
    float posYKnob = std::round(centreY - hKnob * 0.5f);

    sf::Sprite sprKnob(*texKnob);
    sprKnob.setPosition(posXKnob, posYKnob);
    sprKnob.setScale(echelle, echelle);
    cible.draw(sprKnob);

    return sf::FloatRect(gaucheX, posYKnob, largeurPiste, hKnob);
}

void InterfacePixel::dessinerIconeTrophee(
    sf::RenderTarget& cible,
    float centreX,
    float centreY,
    sf::Color couleurPalier,
    bool debloque,
    float echelle
) const {
    if (!m_initialisee) {
        return;
    }

    sf::Vector2u sz = m_texIconeTrophee.getSize();
    float w = static_cast<float>(sz.x) * echelle;
    float h = static_cast<float>(sz.y) * echelle;

    sf::Sprite spr(m_texIconeTrophee);
    spr.setPosition(std::round(centreX - w * 0.5f), std::round(centreY - h * 0.5f));
    spr.setScale(echelle, echelle);
    spr.setColor(debloque ? couleurPalier : sf::Color(95, 102, 120, 175));
    cible.draw(spr);
}

bool InterfacePixel::dessinerIconeBoutonPS4(
    sf::RenderTarget& cible,
    float droiteX,
    float centreY,
    unsigned int boutonId,
    float echelle
) const {
    if (!m_ps4Chargee) {
        return false;
    }

    sf::Vector2u texSz = m_texIconesPs4.getSize();
    int cellW = static_cast<int>(texSz.x) / 5;
    int cellH = static_cast<int>(texSz.y) / 7;
    if (cellW <= 0 || cellH <= 0) {
        return false;
    }

    int col = -1;
    int row = -1;

    switch (boutonId) {
    case AppConstants::PS4_BOUTON_L1:
        col = 3; row = 0;
        break;
    case AppConstants::PS4_BOUTON_L2:
        col = 3; row = 1;
        break;
    case AppConstants::PS4_BOUTON_R1:
        col = 3; row = 2;
        break;
    case AppConstants::PS4_BOUTON_R2:
        col = 3; row = 3;
        break;
    case AppConstants::PS4_BOUTON_CROIX:
        col = 2; row = 3;
        break;
    case AppConstants::PS4_BOUTON_CARRE:
        col = 2; row = 4;
        break;
    case AppConstants::PS4_BOUTON_TRIANGLE:
        col = 2; row = 5;
        break;
    case AppConstants::PS4_BOUTON_ROND:
        col = 2; row = 6;
        break;
    case AppConstants::PS4_BOUTON_OPTIONS:
        col = 4; row = 5;
        break;
    case AppConstants::PS4_BOUTON_SHARE:
        col = 4; row = 6;
        break;
    default:
        return false;
    }

    sf::IntRect rectSource(col * cellW, row * cellH, cellW, cellH);

    // Normalise la hauteur affichée à ~26 px quelle que soit la résolution native de PS4.png
    float hauteurCible = 14.0f * echelle;
    float facteurEchelle = hauteurCible / static_cast<float>(rectSource.height);

    float w = static_cast<float>(rectSource.width) * facteurEchelle;
    float h = static_cast<float>(rectSource.height) * facteurEchelle;

    sf::Sprite spr(m_texIconesPs4);
    spr.setTextureRect(rectSource);
    spr.setScale(facteurEchelle, facteurEchelle);
    spr.setPosition(std::round(droiteX - w), std::round(centreY - h * 0.5f));
    cible.draw(spr);
    return true;
}