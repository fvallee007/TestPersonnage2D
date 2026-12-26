#include "EditeurNiveau.h"
#include "GestionnaireSprites.h"
#include "AppConstants.h"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <filesystem>
#include <iostream>
#include <iomanip>
#include <sstream>
#include <unordered_set>
#include <vector>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <commdlg.h>
#endif

namespace {
    sf::Color couleurPourType(TypeCollisionTuile type) {
        switch (type) {
        case TypeCollisionTuile::Solide:
            return sf::Color(80, 220, 120);
        case TypeCollisionTuile::Plateforme:
            return sf::Color(255, 200, 50);
        case TypeCollisionTuile::Mortel:
            return sf::Color(255, 70, 70);
        case TypeCollisionTuile::Decor:
        default:
            return sf::Color(150, 160, 180);
        }
    }

    long long cleCase(int gx, int gy) {
        return (static_cast<long long>(gy) << 32) | static_cast<unsigned int>(gx);
    }
}

EditeurNiveau::EditeurNiveau()
    : m_cacheSprites(nullptr)
    , m_modeOutil(ModeOutilEditeur::Tuile)
    , m_typeObjetActif(TypeObjetEditeur::SpawnHero)
    , m_coucheActive(CoucheCarte::Collisions)
    , m_afficherFond(true)
    , m_afficherCollisions(true)
    , m_afficherPremierPlan(true)
    , m_typeActif(TypeCollisionTuile::Solide)
    , m_aTuileSelectionnee(true)
    , m_idTuileSelectionnee(1)
    , m_rectTuileSelectionnee(0, 0, 16, 16)
    , m_selectionEnCours(false)
    , m_aSelectionMultiple(false)
    , m_glissementSelectionEnCours(false)
    , m_derniereCaseGlissement(0, 0)
    , m_selDebutGrille(0, 0)
    , m_selFinGrille(0, 0)
    , m_derniereCaseCliquee(-1, -1)
    , m_delaiDoubleClicMax(0.35f)
    , m_largeurPalette(280.0f)
    , m_hauteurBandeau(44.0f)
    , m_hauteurBarrePlanche(34.0f)
    , m_echellePalette(1.0f)
    , m_zoomPalette(1.0f)
    , m_panPalette(0.0f, 0.0f)
    , m_panPaletteEnCours(false)
    , m_dernierePosPanPalette(0.0f, 0.0f)
    , m_offsetPalette(12.0f, 90.0f)
    , m_cameraX(640.0f)
    , m_cameraY(360.0f)
    , m_zoom(1.0f)
    , m_largeurVue(1280.0f)
    , m_hauteurVue(720.0f)
    , m_posSourisLogique(-1.0f, -1.0f)
    , m_sourisDansCanevas(false)
    , m_afficherGrille(true)
    , m_afficherHitboxes(true)
    , m_sourisGaucheEnfoncee(false)
    , m_sourisDroiteEnfoncee(false)
{
}

bool EditeurNiveau::chargerPolice(const std::string& cheminFnt) {
    return m_police.chargerDepuisFnt(cheminFnt);
}

void EditeurNiveau::setCheminTilesetActif(const std::string& idTileset, const std::string& cheminJson) {
    m_idTilesetActif = idTileset;
    m_cheminTilesetActifJson = cheminJson;
    if (!idTileset.empty() && !cheminJson.empty()) {
        m_cheminsTilesetsParId[idTileset] = cheminJson;
        if (m_cheminTilesetParDefautJson.empty()) {
            m_idTilesetParDefaut = idTileset;
            m_cheminTilesetParDefautJson = cheminJson;
        }
    }
}

sf::FloatRect EditeurNiveau::getZonePlanchePalette(float hauteurVue) const {
    const float hauteurEncadre = 304.0f;
    const float top = m_hauteurBandeau + m_hauteurBarrePlanche + 4.0f;
    const float bottom = hauteurVue - hauteurEncadre - 16.0f;
    return sf::FloatRect(8.0f, top, m_largeurPalette - 16.0f, std::max(10.0f, bottom - top));
}

void EditeurNiveau::bornerPanPalette() {
    const InterpreteurTileset* ts = m_carte.getTileset(m_idTilesetActif);
    if (!ts || !ts->getTexture()) {
        m_panPalette = { 0.0f, 0.0f };
        return;
    }

    sf::FloatRect zone = getZonePlanchePalette(m_hauteurVue);
    sf::Vector2u sz = ts->getTexture()->getSize();
    float echelleFinale = m_echellePalette * m_zoomPalette;
    float imgW = static_cast<float>(sz.x) * echelleFinale;
    float imgH = static_cast<float>(sz.y) * echelleFinale;

    float minPanX = std::min(0.0f, zone.width - imgW);
    float minPanY = std::min(0.0f, zone.height - imgH);
    m_panPalette.x = std::clamp(m_panPalette.x, minPanX, 0.0f);
    m_panPalette.y = std::clamp(m_panPalette.y, minPanY, 0.0f);
}

void EditeurNiveau::recalculerEchellePalette() {
    const InterpreteurTileset* ts = m_carte.getTileset(m_idTilesetActif);
    if (!ts || !ts->getTexture()) {
        return;
    }
    sf::FloatRect zone = getZonePlanchePalette(m_hauteurVue);
    sf::Vector2u sz = ts->getTexture()->getSize();
    if (sz.x > 0 && sz.y > 0) {
        float sx = zone.width / static_cast<float>(sz.x);
        float sy = zone.height / static_cast<float>(sz.y);
        m_echellePalette = std::min(sx, sy);
    }
    m_zoomPalette = 1.0f;
    m_panPalette = { 0.0f, 0.0f };

    const DefinitionTuile* def = ts->getTuile(m_idTuileSelectionnee);
    if (def) {
        m_rectTuileSelectionnee = def->rect;
        m_typeActif = def->type;
    }
    else {
        int t = ts->getTailleTuile();
        m_rectTuileSelectionnee = sf::IntRect(0, 0, t, t);
    }
    m_aTuileSelectionnee = true;
}

void EditeurNiveau::cyclerTilesetActif(int direction) {
    const auto& tous = m_carte.getTilesets();
    if (tous.empty()) {
        return;
    }
    std::vector<std::string> ids;
    ids.reserve(tous.size());
    for (const auto& p : tous) {
        ids.push_back(p.first);
    }
    std::sort(ids.begin(), ids.end());

    int idx = 0;
    for (std::size_t i = 0; i < ids.size(); ++i) {
        if (ids[i] == m_idTilesetActif) {
            idx = static_cast<int>(i);
            break;
        }
    }

    int taille = static_cast<int>(ids.size());
    int nouvelIdx = (idx + direction + taille) % taille;
    m_idTilesetActif = ids[nouvelIdx];
    auto itChemin = m_cheminsTilesetsParId.find(m_idTilesetActif);
    if (itChemin != m_cheminsTilesetsParId.end()) {
        m_cheminTilesetActifJson = itChemin->second;
    }
    recalculerEchellePalette();
}

void EditeurNiveau::ouvrirDialogueAjouterPlanche() {
#ifdef _WIN32
    if (!m_cacheSprites) {
        return;
    }

    char nomFichier[MAX_PATH] = "";
    OPENFILENAMEA ofn = {};
    ofn.lStructSize = sizeof(ofn);
    ofn.lpstrFilter = "Images PNG (*.png)\0*.png\0Tous les fichiers (*.*)\0*.*\0";
    ofn.lpstrFile = nomFichier;
    ofn.nMaxFile = MAX_PATH;
    ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;
    ofn.lpstrTitle = "Choisir une planche de sprites (.png)";

    if (!GetOpenFileNameA(&ofn)) {
        return;
    }

    std::filesystem::path p(nomFichier);
    std::string id = p.stem().string();
    std::string cheminImage = p.string();

    // Chemin du tileset.json associe dans assets/tilesets/<id>.json
    std::string cheminJson = "assets/tilesets/" + id + ".json";
    std::filesystem::create_directories("assets/tilesets");

    int tailleTuile = 16;
    if (const InterpreteurTileset* actif = m_carte.getTileset(m_idTilesetActif)) {
        tailleTuile = actif->getTailleTuile();
    }

    if (m_carte.ajouterTilesetImage(id, cheminImage, tailleTuile, *m_cacheSprites, cheminJson)) {
        m_idTilesetActif = id;
        m_cheminTilesetActifJson = cheminJson;
        m_cheminsTilesetsParId[id] = cheminJson;
        recalculerEchellePalette();
        std::cout << "[EditeurNiveau] Planche ajoutee : " << id << " (" << cheminImage << ")" << std::endl;
    }
#endif
}

void EditeurNiveau::creerNouveauNiveau() {
#ifdef _WIN32
    int reponse = MessageBoxA(
        nullptr,
        "Creer un nouveau niveau vierge ?\nLes modifications non sauvegardees seront perdues.",
        "Nouveau niveau",
        MB_YESNO | MB_ICONQUESTION | MB_DEFBUTTON2
    );
    if (reponse != IDYES) {
        return;
    }
#endif

    m_carte.reinitialiser(400, 23, 32, true);
    m_cheminNiveauJson.clear();
    m_cheminsTilesetsParId.clear();
    m_idTilesetActif.clear();
    m_cheminTilesetActifJson.clear();

    // Recharge uniquement la palette d'origine si connue
    if (m_cacheSprites && !m_cheminTilesetParDefautJson.empty()) {
        if (m_carte.ajouterTilesetJson(m_cheminTilesetParDefautJson, *m_cacheSprites)) {
            const auto& tous = m_carte.getTilesets();
            if (!tous.empty()) {
                m_idTilesetActif = tous.begin()->first;
                m_cheminTilesetActifJson = m_cheminTilesetParDefautJson;
                m_cheminsTilesetsParId[m_idTilesetActif] = m_cheminTilesetParDefautJson;
                recalculerEchellePalette();
            }
        }
    }

    m_selectionEnCours = false;
    m_aSelectionMultiple = false;
    m_glissementSelectionEnCours = false;
    m_cameraX = (m_largeurVue - m_largeurPalette) * 0.5f;
    m_cameraY = (m_hauteurVue - m_hauteurBandeau) * 0.5f;
    m_zoom = 1.0f;
}

void EditeurNiveau::ouvrirDialogueChargerNiveau() {
#ifdef _WIN32
    if (!m_cacheSprites) {
        return;
    }

    char nomFichier[MAX_PATH] = "";
    OPENFILENAMEA ofn = {};
    ofn.lStructSize = sizeof(ofn);
    ofn.lpstrFilter = "Niveaux JSON (*.json)\0*.json\0Tous les fichiers (*.*)\0*.*\0";
    ofn.lpstrFile = nomFichier;
    ofn.nMaxFile = MAX_PATH;
    ofn.lpstrInitialDir = "assets/niveaux";
    ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;
    ofn.lpstrTitle = "Charger un niveau (.json)";

    if (!GetOpenFileNameA(&ofn)) {
        return;
    }

    if (chargerNiveau(nomFichier, *m_cacheSprites)) {
        m_selectionEnCours = false;
        m_aSelectionMultiple = false;
        m_glissementSelectionEnCours = false;
        std::cout << "[EditeurNiveau] Niveau charge : " << nomFichier << std::endl;
    }
#endif
}

void EditeurNiveau::ouvrirDialogueSauvegarderNiveauSous() {
#ifdef _WIN32
    std::filesystem::create_directories("assets/niveaux");

    char nomFichier[MAX_PATH] = "";
    if (!m_cheminNiveauJson.empty()) {
        std::string nomActuel = std::filesystem::path(m_cheminNiveauJson).filename().string();
        strncpy_s(nomFichier, MAX_PATH, nomActuel.c_str(), _TRUNCATE);
    }

    OPENFILENAMEA ofn = {};
    ofn.lStructSize = sizeof(ofn);
    ofn.lpstrFilter = "Niveaux JSON (*.json)\0*.json\0Tous les fichiers (*.*)\0*.*\0";
    ofn.lpstrFile = nomFichier;
    ofn.nMaxFile = MAX_PATH;
    ofn.lpstrInitialDir = "assets/niveaux";
    ofn.lpstrDefExt = "json";
    ofn.Flags = OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;
    ofn.lpstrTitle = "Enregistrer le niveau sous (.json)";

    if (!GetSaveFileNameA(&ofn)) {
        return;
    }

    m_cheminNiveauJson = nomFichier;
    sauvegarderTout();
#endif
}

void EditeurNiveau::confirmerEtEffacerNiveau() {
#ifdef _WIN32
    if (m_cheminNiveauJson.empty()) {
        return;
    }

    std::string msg = "Effacer definitivement ce niveau ?\n\n" + m_cheminNiveauJson;
    int reponse = MessageBoxA(nullptr, msg.c_str(), "Confirmation de suppression", MB_YESNO | MB_ICONWARNING | MB_DEFBUTTON2);
    if (reponse != IDYES) {
        return;
    }

    std::error_code ec;
    if (std::filesystem::remove(m_cheminNiveauJson, ec)) {
        std::cout << "[EditeurNiveau] Niveau efface : " << m_cheminNiveauJson << std::endl;
        m_cheminNiveauJson.clear();
    }
    else {
        std::cerr << "[EditeurNiveau] Impossible d'effacer : " << m_cheminNiveauJson << std::endl;
    }
#endif
}

bool EditeurNiveau::chargerNiveau(const std::string& cheminNiveauJson, GestionnaireSprites& cacheSprites) {
    m_cacheSprites = &cacheSprites;
    if (!m_carte.chargerDepuisJson(cheminNiveauJson, cacheSprites)) {
        return false;
    }

    // Reutilise directement la police pixel art du jeu
    if (!m_police.estChargee()) {
        m_police.chargerDepuisFnt(AppConstants::FONT_PIXEL_REGULAR_FNT);
    }

    m_cheminNiveauJson = cheminNiveauJson;
    m_cameraX = (m_largeurVue - m_largeurPalette) * 0.5f;
    m_cameraY = (m_hauteurVue - m_hauteurBandeau) * 0.5f;
    m_zoom = 1.0f;

    // Selectionne automatiquement le premier tileset charge et memorise la palette d'origine
    const auto& tous = m_carte.getTilesets();
    if (!tous.empty()) {
        m_idTilesetActif = tous.begin()->first;
        const auto& chemins = m_carte.getCheminsTilesets();
        if (!chemins.empty() && m_cheminTilesetParDefautJson.empty()) {
            m_idTilesetParDefaut = m_idTilesetActif;
            m_cheminTilesetParDefautJson = chemins.front();
            m_cheminTilesetActifJson = chemins.front();
            m_cheminsTilesetsParId[m_idTilesetActif] = chemins.front();
        }
        recalculerEchellePalette();
    }

    return true;
}

bool EditeurNiveau::sauvegarderTout() const {
    bool okNiveau = true;
    if (!m_cheminNiveauJson.empty()) {
        okNiveau = m_carte.sauvegarderVersJson(m_cheminNiveauJson);
    }

    bool okTileset = true;
    if (!m_idTilesetActif.empty() && !m_cheminTilesetActifJson.empty()) {
        const InterpreteurTileset* ts = m_carte.getTileset(m_idTilesetActif);
        if (ts) {
            okTileset = ts->sauvegarderVersJson(m_cheminTilesetActifJson);
        }
    }

    if (okNiveau && okTileset) {
        std::cout << "[EditeurNiveau] Sauvegarde terminee : " << m_cheminNiveauJson << std::endl;
    }
    return okNiveau && okTileset;
}

std::string EditeurNiveau::nomCouche(CoucheCarte couche) {
    switch (couche) {
    case CoucheCarte::Fond:
        return "Fond (1)";
    case CoucheCarte::PremierPlan:
        return "PremierPlan (3)";
    case CoucheCarte::Collisions:
    default:
        return "Collisions (2)";
    }
}

std::string EditeurNiveau::nomType(TypeCollisionTuile type) {
    switch (type) {
    case TypeCollisionTuile::Solide:
        return "Solide";
    case TypeCollisionTuile::Plateforme:
        return "Plateforme";
    case TypeCollisionTuile::Mortel:
        return "Mortel";
    case TypeCollisionTuile::Decor:
    default:
        return "Decor";
    }
}

std::string EditeurNiveau::nomTypeObjet(TypeObjetEditeur type) {
    switch (type) {
    case TypeObjetEditeur::ZoneSpawnMinion:
        return "Zone Minion";
    case TypeObjetEditeur::SpawnHero:
    default:
        return "Spawn Hero";
    }
}

bool EditeurNiveau::coucheEstVisible(CoucheCarte couche) const {
    switch (couche) {
    case CoucheCarte::Fond:
        return m_afficherFond;
    case CoucheCarte::PremierPlan:
        return m_afficherPremierPlan;
    case CoucheCarte::Collisions:
    default:
        return m_afficherCollisions;
    }
}

void EditeurNiveau::togglerVisibiliteCouche(CoucheCarte couche) {
    switch (couche) {
    case CoucheCarte::Fond:
        m_afficherFond = !m_afficherFond;
        break;
    case CoucheCarte::PremierPlan:
        m_afficherPremierPlan = !m_afficherPremierPlan;
        break;
    case CoucheCarte::Collisions:
    default:
        m_afficherCollisions = !m_afficherCollisions;
        break;
    }
}

void EditeurNiveau::activerOuTogglerCouche(CoucheCarte couche) {
    if (m_coucheActive == couche) {
        // Option B : re-appuyer / re-cliquer sur la couche active la cache ou la reaffiche
        togglerVisibiliteCouche(couche);
    }
    else {
        m_coucheActive = couche;
        // S'assure que la nouvelle couche active est visible
        if (couche == CoucheCarte::Fond) {
            m_afficherFond = true;
        }
        else if (couche == CoucheCarte::Collisions) {
            m_afficherCollisions = true;
        }
        else {
            m_afficherPremierPlan = true;
        }
    }
}

sf::FloatRect EditeurNiveau::getRectBoutonNiveau(int index, float largeurVue) const {
    const float largeurBtnCouche = 104.0f;
    const float espacementCouche = 8.0f;
    const float margeDroite = 12.0f;
    float debutCouchesX = largeurVue - margeDroite - (3.0f * largeurBtnCouche + 2.0f * espacementCouche);

    const float largeurBtn = 68.0f;
    const float hauteurBtn = 28.0f;
    const float espacement = 6.0f;
    float totalLargeur = 4.0f * largeurBtn + 3.0f * espacement;
    float startX = debutCouchesX - 18.0f - totalLargeur;
    float y = (m_hauteurBandeau - hauteurBtn) * 0.5f;
    return sf::FloatRect(startX + index * (largeurBtn + espacement), y, largeurBtn, hauteurBtn);
}

sf::FloatRect EditeurNiveau::getRectBoutonCouche(int index, float largeurVue) const {
    const float largeurBtn = 104.0f;
    const float hauteurBtn = 28.0f;
    const float espacement = 8.0f;
    const float margeDroite = 12.0f;
    float totalLargeur = 3.0f * largeurBtn + 2.0f * espacement;
    float startX = largeurVue - margeDroite - totalLargeur;
    float y = (m_hauteurBandeau - hauteurBtn) * 0.5f;
    return sf::FloatRect(startX + index * (largeurBtn + espacement), y, largeurBtn, hauteurBtn);
}

sf::FloatRect EditeurNiveau::getRectCaseCouche(int index, float largeurVue) const {
    sf::FloatRect btn = getRectBoutonCouche(index, largeurVue);
    return sf::FloatRect(btn.left + 6.0f, btn.top + 6.0f, 16.0f, 16.0f);
}

sf::FloatRect EditeurNiveau::getRectBoutonPlanchePrec() const {
    return sf::FloatRect(8.0f, m_hauteurBandeau + 6.0f, 24.0f, 24.0f);
}

sf::FloatRect EditeurNiveau::getRectBoutonPlancheSuiv() const {
    return sf::FloatRect(160.0f, m_hauteurBandeau + 6.0f, 24.0f, 24.0f);
}

sf::FloatRect EditeurNiveau::getRectBoutonAjouterPlanche() const {
    return sf::FloatRect(190.0f, m_hauteurBandeau + 6.0f, 82.0f, 24.0f);
}

bool EditeurNiveau::gererClicBandeau(const sf::Vector2f& posLogique) {
    // 1. Boutons de gestion du niveau (en haut du canevas)
    if (getRectBoutonNiveau(0, m_largeurVue).contains(posLogique)) {
        creerNouveauNiveau();
        return true;
    }
    if (getRectBoutonNiveau(1, m_largeurVue).contains(posLogique)) {
        ouvrirDialogueChargerNiveau();
        return true;
    }
    if (getRectBoutonNiveau(2, m_largeurVue).contains(posLogique)) {
        if (m_cheminNiveauJson.empty()) {
            ouvrirDialogueSauvegarderNiveauSous();
        }
        else {
            sauvegarderTout();
        }
        return true;
    }
    if (getRectBoutonNiveau(3, m_largeurVue).contains(posLogique)) {
        confirmerEtEffacerNiveau();
        return true;
    }

    // 2. Cases a cocher des couches
    const CoucheCarte couches[3] = { CoucheCarte::Fond, CoucheCarte::Collisions, CoucheCarte::PremierPlan };
    for (int i = 0; i < 3; ++i) {
        sf::FloatRect caseRect = getRectCaseCouche(i, m_largeurVue);
        if (caseRect.contains(posLogique)) {
            togglerVisibiliteCouche(couches[i]);
            return true;
        }
        sf::FloatRect btnRect = getRectBoutonCouche(i, m_largeurVue);
        if (btnRect.contains(posLogique)) {
            activerOuTogglerCouche(couches[i]);
            return true;
        }
    }
    return false;
}

bool EditeurNiveau::gererClicBarrePalette(const sf::Vector2f& posLogique) {
    if (getRectBoutonPlanchePrec().contains(posLogique)) {
        cyclerTilesetActif(-1);
        return true;
    }
    if (getRectBoutonPlancheSuiv().contains(posLogique)) {
        cyclerTilesetActif(1);
        return true;
    }
    if (getRectBoutonAjouterPlanche().contains(posLogique)) {
        ouvrirDialogueAjouterPlanche();
        return true;
    }
    return false;
}

sf::Vector2f EditeurNiveau::ecranVersMondeCanevas(const sf::Vector2f& posLogique) const {
    float largeurCanevas = m_largeurVue - m_largeurPalette;
    float hauteurCanevas = m_hauteurVue - m_hauteurBandeau;
    float localX = posLogique.x - m_largeurPalette;
    float localY = posLogique.y - m_hauteurBandeau;

    float vueW = largeurCanevas / m_zoom;
    float vueH = hauteurCanevas / m_zoom;

    float mondeX = (m_cameraX - vueW * 0.5f) + (localX / m_zoom);
    float mondeY = (m_cameraY - vueH * 0.5f) + (localY / m_zoom);
    return sf::Vector2f(mondeX, mondeY);
}

sf::Vector2i EditeurNiveau::mondeVersGrille(const sf::Vector2f& posMonde) const {
    int taille = m_carte.getTailleTuileRendu();
    if (taille <= 0) {
        return sf::Vector2i(0, 0);
    }
    int gx = static_cast<int>(std::floor(posMonde.x / static_cast<float>(taille)));
    int gy = static_cast<int>(std::floor(posMonde.y / static_cast<float>(taille)));
    gx = std::clamp(gx, 0, std::max(0, m_carte.getLargeurTuiles() - 1));
    gy = std::clamp(gy, 0, std::max(0, m_carte.getHauteurTuiles() - 1));
    return sf::Vector2i(gx, gy);
}

bool EditeurNiveau::aTuileALaCase(int gx, int gy) const {
    const auto& tuiles = m_carte.getTuiles(m_coucheActive);
    for (const auto& t : tuiles) {
        if (t.gx == gx && t.gy == gy) {
            return true;
        }
    }
    return false;
}

bool EditeurNiveau::caseDansSelection(int gx, int gy) const {
    if (!m_aSelectionMultiple) {
        return false;
    }
    int gxMin = std::min(m_selDebutGrille.x, m_selFinGrille.x);
    int gxMax = std::max(m_selDebutGrille.x, m_selFinGrille.x);
    int gyMin = std::min(m_selDebutGrille.y, m_selFinGrille.y);
    int gyMax = std::max(m_selDebutGrille.y, m_selFinGrille.y);
    return (gx >= gxMin && gx <= gxMax && gy >= gyMin && gy <= gyMax);
}

bool EditeurNiveau::tenterDeplacerContenuSelection(int dx, int dy) {
    if (!m_aSelectionMultiple || (dx == 0 && dy == 0)) {
        return false;
    }

    int maxGx = std::max(0, m_carte.getLargeurTuiles() - 1);
    int maxGy = std::max(0, m_carte.getHauteurTuiles() - 1);
    int gxMin = std::min(m_selDebutGrille.x, m_selFinGrille.x);
    int gxMax = std::max(m_selDebutGrille.x, m_selFinGrille.x);
    int gyMin = std::min(m_selDebutGrille.y, m_selFinGrille.y);
    int gyMax = std::max(m_selDebutGrille.y, m_selFinGrille.y);

    const auto& toutesTuiles = m_carte.getTuiles(m_coucheActive);
    std::vector<TuilePlacee> aDeplacer;
    std::unordered_set<long long> casesSelectionnees;
    std::unordered_set<long long> casesExternes;

    for (const auto& t : toutesTuiles) {
        if (t.gx >= gxMin && t.gx <= gxMax && t.gy >= gyMin && t.gy <= gyMax) {
            aDeplacer.push_back(t);
            casesSelectionnees.insert(cleCase(t.gx, t.gy));
        }
        else {
            casesExternes.insert(cleCase(t.gx, t.gy));
        }
    }

    // Si la selection est vide, on deplace simplement le cadre dans les bornes
    if (aDeplacer.empty()) {
        if (gxMin + dx < 0 || gxMax + dx > maxGx || gyMin + dy < 0 || gyMax + dy > maxGy) {
            return false;
        }
        m_selDebutGrille.x += dx;
        m_selDebutGrille.y += dy;
        m_selFinGrille.x += dx;
        m_selFinGrille.y += dy;
        recalerCameraSurSelection();
        return true;
    }

    // Verifie que chaque tuile a deplacer reste dans la grille et ne collisionne pas avec une tuile externe
    for (const auto& t : aDeplacer) {
        int nx = t.gx + dx;
        int ny = t.gy + dy;
        if (nx < 0 || nx > maxGx || ny < 0 || ny > maxGy) {
            return false;
        }
        if (casesExternes.count(cleCase(nx, ny)) > 0) {
            return false; // Bloqué par une tuile déjà présente
        }
    }

    // Retire les anciennes positions
    for (const auto& t : aDeplacer) {
        m_carte.retirerTuile(m_coucheActive, t.gx, t.gy);
    }

    // Replace aux nouvelles positions
    for (auto t : aDeplacer) {
        t.gx += dx;
        t.gy += dy;
        m_carte.placerTuile(m_coucheActive, t);
    }

    // Deplace aussi le rectangle de selection avec le contenu
    m_selDebutGrille.x += dx;
    m_selDebutGrille.y += dy;
    m_selFinGrille.x += dx;
    m_selFinGrille.y += dy;

    m_carte.reconstruireRenduEtCollisions();
    recalerCameraSurSelection();
    return true;
}

void EditeurNiveau::recalerCameraSurSelection() {
    int taille = m_carte.getTailleTuileRendu();
    if (taille <= 0) {
        return;
    }

    float largeurCanevas = m_largeurVue - m_largeurPalette;
    float hauteurCanevas = m_hauteurVue - m_hauteurBandeau;
    float vueW = largeurCanevas / m_zoom;
    float vueH = hauteurCanevas / m_zoom;
    float demiVueW = vueW * 0.5f;
    float demiVueH = vueH * 0.5f;

    float cibleX = (static_cast<float>(m_selFinGrille.x) + 0.5f) * static_cast<float>(taille);
    float cibleY = (static_cast<float>(m_selFinGrille.y) + 0.5f) * static_cast<float>(taille);

    float marge = static_cast<float>(taille) * 2.0f;
    float minX = m_cameraX - demiVueW + marge;
    float maxX = m_cameraX + demiVueW - marge;
    float minY = m_cameraY - demiVueH + marge;
    float maxY = m_cameraY + demiVueH - marge;

    if (cibleX < minX) {
        m_cameraX -= (minX - cibleX);
    }
    else if (cibleX > maxX) {
        m_cameraX += (cibleX - maxX);
    }

    if (cibleY < minY) {
        m_cameraY -= (minY - cibleY);
    }
    else if (cibleY > maxY) {
        m_cameraY += (cibleY - maxY);
    }

    float maxCamX = std::max(demiVueW, m_carte.getLargeurMondePx() - demiVueW);
    float maxCamY = std::max(demiVueH, m_carte.getHauteurMondePx() - demiVueH);
    m_cameraX = std::clamp(m_cameraX, std::min(demiVueW, m_carte.getLargeurMondePx() * 0.5f), maxCamX);
    m_cameraY = std::clamp(m_cameraY, std::min(demiVueH, m_carte.getHauteurMondePx() * 0.5f), maxCamY);
}

void EditeurNiveau::deplacerSelectionClavier(int dx, int dy) {
    if (!m_aSelectionMultiple) {
        sf::Vector2i depart = m_sourisDansCanevas
            ? mondeVersGrille(ecranVersMondeCanevas(m_posSourisLogique))
            : mondeVersGrille(sf::Vector2f(m_cameraX, m_cameraY));
        m_selDebutGrille = depart;
        m_selFinGrille = depart;
        m_aSelectionMultiple = true;
    }

    tenterDeplacerContenuSelection(dx, dy);
}

void EditeurNiveau::cyclerTypeCollision() {
    // 1. Si une selection multiple est active, cycle le type de toutes les tuiles uniques dans la zone
    if (m_aSelectionMultiple) {
        int gxMin = std::min(m_selDebutGrille.x, m_selFinGrille.x);
        int gxMax = std::max(m_selDebutGrille.x, m_selFinGrille.x);
        int gyMin = std::min(m_selDebutGrille.y, m_selFinGrille.y);
        int gyMax = std::max(m_selDebutGrille.y, m_selFinGrille.y);

        std::unordered_set<std::string> dejaTraites;
        bool modifie = false;
        const auto& tuilesCouche = m_carte.getTuiles(m_coucheActive);

        for (const auto& t : tuilesCouche) {
            if (t.gx < gxMin || t.gx > gxMax || t.gy < gyMin || t.gy > gyMax) {
                continue;
            }
            std::string cle = t.idTileset + "#" + std::to_string(t.idTuile);
            if (!dejaTraites.insert(cle).second) {
                continue;
            }

            const InterpreteurTileset* tsConst = m_carte.getTileset(t.idTileset);
            if (!tsConst) {
                continue;
            }
            const DefinitionTuile* defExistante = tsConst->getTuile(t.idTuile);
            if (!defExistante) {
                continue;
            }

            TypeCollisionTuile nouveauType = static_cast<TypeCollisionTuile>((static_cast<int>(defExistante->type) + 1) % 4);
            DefinitionTuile def = *defExistante;
            def.type = nouveauType;
            const_cast<InterpreteurTileset*>(tsConst)->definirTuile(def);
            modifie = true;

            if (m_aTuileSelectionnee && t.idTileset == m_idTilesetActif && t.idTuile == m_idTuileSelectionnee) {
                m_typeActif = nouveauType;
            }
        }

        if (modifie) {
            m_carte.reconstruireRenduEtCollisions();
            return;
        }
    }

    // 2. Sinon, verifie si le curseur survole une tuile placee dans le canevas
    std::string idTilesetCible = m_idTilesetActif;
    int idTuileCible = m_idTuileSelectionnee;
    sf::IntRect rectCible = m_rectTuileSelectionnee;
    TypeCollisionTuile typeCible = m_typeActif;
    bool trouveSousCurseur = false;

    if (m_sourisDansCanevas) {
        sf::Vector2f monde = ecranVersMondeCanevas(m_posSourisLogique);
        int taille = m_carte.getTailleTuileRendu();
        if (taille > 0) {
            int gx = static_cast<int>(std::floor(monde.x / static_cast<float>(taille)));
            int gy = static_cast<int>(std::floor(monde.y / static_cast<float>(taille)));

            const auto& tuilesCouche = m_carte.getTuiles(m_coucheActive);
            for (const auto& t : tuilesCouche) {
                if (t.gx == gx && t.gy == gy) {
                    idTilesetCible = t.idTileset;
                    idTuileCible = t.idTuile;
                    const InterpreteurTileset* tsConst = m_carte.getTileset(idTilesetCible);
                    if (tsConst) {
                        const DefinitionTuile* defExistante = tsConst->getTuile(idTuileCible);
                        if (defExistante) {
                            rectCible = defExistante->rect;
                            typeCible = defExistante->type;
                            trouveSousCurseur = true;
                        }
                    }
                    break;
                }
            }
        }
    }

    if (!trouveSousCurseur && !m_aTuileSelectionnee) {
        return;
    }

    // 3. Cycle le type de collision et reconstruit les hitboxes
    TypeCollisionTuile nouveauType = static_cast<TypeCollisionTuile>((static_cast<int>(typeCible) + 1) % 4);
    const InterpreteurTileset* tsConst = m_carte.getTileset(idTilesetCible);
    if (tsConst) {
        DefinitionTuile def;
        def.id = idTuileCible;
        def.nom = "tuile_" + std::to_string(idTuileCible);
        def.rect = rectCible;
        def.type = nouveauType;
        const_cast<InterpreteurTileset*>(tsConst)->definirTuile(def);
        m_carte.reconstruireRenduEtCollisions();
    }

    if (!trouveSousCurseur || (m_aTuileSelectionnee && idTilesetCible == m_idTilesetActif && idTuileCible == m_idTuileSelectionnee)) {
        m_typeActif = nouveauType;
    }
}

void EditeurNiveau::cyclerTypeObjet() {
    if (m_typeObjetActif == TypeObjetEditeur::SpawnHero) {
        m_typeObjetActif = TypeObjetEditeur::ZoneSpawnMinion;
    }
    else {
        m_typeObjetActif = TypeObjetEditeur::SpawnHero;
    }
}

void EditeurNiveau::supprimerTuilesSelectionnees() {
    if (!m_aSelectionMultiple) {
        return;
    }

    int gxMin = std::min(m_selDebutGrille.x, m_selFinGrille.x);
    int gxMax = std::max(m_selDebutGrille.x, m_selFinGrille.x);
    int gyMin = std::min(m_selDebutGrille.y, m_selFinGrille.y);
    int gyMax = std::max(m_selDebutGrille.y, m_selFinGrille.y);

    bool auMoinsUne = false;
    for (int gy = gyMin; gy <= gyMax; ++gy) {
        for (int gx = gxMin; gx <= gxMax; ++gx) {
            if (m_carte.retirerTuile(m_coucheActive, gx, gy)) {
                auMoinsUne = true;
            }
        }
    }

    if (auMoinsUne) {
        m_carte.reconstruireRenduEtCollisions();
    }
    m_aSelectionMultiple = false;
    m_selectionEnCours = false;
    m_glissementSelectionEnCours = false;
}

void EditeurNiveau::traiterEvenement(const sf::Event& evenement, const sf::RenderWindow& fenetre) {
    if (evenement.type == sf::Event::KeyPressed) {
        if (evenement.key.code == sf::Keyboard::N && evenement.key.control) {
            creerNouveauNiveau();
        }
        else if (evenement.key.code == sf::Keyboard::Right || evenement.key.code == sf::Keyboard::D) {
            deplacerSelectionClavier(1, 0);
        }
        else if (evenement.key.code == sf::Keyboard::Left || evenement.key.code == sf::Keyboard::A) {
            deplacerSelectionClavier(-1, 0);
        }
        else if (evenement.key.code == sf::Keyboard::Down || (evenement.key.code == sf::Keyboard::S && !evenement.key.control)) {
            deplacerSelectionClavier(0, 1);
        }
        else if (evenement.key.code == sf::Keyboard::Up || evenement.key.code == sf::Keyboard::W) {
            deplacerSelectionClavier(0, -1);
        }
        else if (evenement.key.code == sf::Keyboard::Add || evenement.key.code == sf::Keyboard::Equal) {
            m_zoom = std::clamp(m_zoom * 1.15f, 0.5f, 3.0f);
            if (m_aSelectionMultiple) {
                recalerCameraSurSelection();
            }
        }
        else if (evenement.key.code == sf::Keyboard::Subtract || evenement.key.code == sf::Keyboard::Hyphen) {
            m_zoom = std::clamp(m_zoom / 1.15f, 0.5f, 3.0f);
            if (m_aSelectionMultiple) {
                recalerCameraSurSelection();
            }
        }
        else if (evenement.key.code == sf::Keyboard::Num1) {
            activerOuTogglerCouche(CoucheCarte::Fond);
        }
        else if (evenement.key.code == sf::Keyboard::Num2) {
            activerOuTogglerCouche(CoucheCarte::Collisions);
        }
        else if (evenement.key.code == sf::Keyboard::Num3) {
            activerOuTogglerCouche(CoucheCarte::PremierPlan);
        }
        else if (evenement.key.code == sf::Keyboard::Tab) {
            m_modeOutil = (m_modeOutil == ModeOutilEditeur::Tuile)
                ? ModeOutilEditeur::Objet
                : ModeOutilEditeur::Tuile;
            m_selectionEnCours = false;
            m_aSelectionMultiple = false;
            m_glissementSelectionEnCours = false;
        }
        else if (evenement.key.code == sf::Keyboard::O && evenement.key.control) {
            ouvrirDialogueChargerNiveau();
        }
        else if (evenement.key.code == sf::Keyboard::O) {
            cyclerTypeObjet();
            m_modeOutil = ModeOutilEditeur::Objet;
            m_selectionEnCours = false;
            m_aSelectionMultiple = false;
            m_glissementSelectionEnCours = false;
        }
        else if (evenement.key.code == sf::Keyboard::G) {
            m_afficherGrille = !m_afficherGrille;
        }
        else if (evenement.key.code == sf::Keyboard::H) {
            m_afficherHitboxes = !m_afficherHitboxes;
        }
        else if (evenement.key.code == sf::Keyboard::T) {
            cyclerTypeCollision();
        }
        else if (evenement.key.code == sf::Keyboard::Delete || evenement.key.code == sf::Keyboard::BackSpace) {
            supprimerTuilesSelectionnees();
        }
        else if (evenement.key.code == sf::Keyboard::Escape) {
            if (m_aSelectionMultiple || m_selectionEnCours) {
                m_aSelectionMultiple = false;
                m_selectionEnCours = false;
                m_glissementSelectionEnCours = false;
            }
        }
        else if (evenement.key.code == sf::Keyboard::S && evenement.key.control && evenement.key.shift) {
            ouvrirDialogueSauvegarderNiveauSous();
        }
        else if (evenement.key.code == sf::Keyboard::S && evenement.key.control) {
            if (m_cheminNiveauJson.empty()) {
                ouvrirDialogueSauvegarderNiveauSous();
            }
            else {
                sauvegarderTout();
            }
        }
    }
    else if (evenement.type == sf::Event::MouseWheelScrolled) {
        if (evenement.mouseWheelScroll.wheel == sf::Mouse::VerticalWheel) {
            sf::Vector2f posLogique = fenetre.mapPixelToCoords(sf::Vector2i(evenement.mouseWheelScroll.x, evenement.mouseWheelScroll.y));
            float delta = evenement.mouseWheelScroll.delta;
            float facteur = (delta > 0.0f) ? 1.15f : (1.0f / 1.15f);

            if (getZonePlanchePalette(m_hauteurVue).contains(posLogique)) {
                m_zoomPalette = std::clamp(m_zoomPalette * facteur, 1.0f, 5.0f);
                bornerPanPalette();
            }
            else if (posLogique.x >= m_largeurPalette && posLogique.y > m_hauteurBandeau) {
                m_zoom = std::clamp(m_zoom * facteur, 0.5f, 3.0f);
                if (m_aSelectionMultiple) {
                    recalerCameraSurSelection();
                }
            }
        }
    }
    else if (evenement.type == sf::Event::MouseMoved) {
        m_posSourisLogique = fenetre.mapPixelToCoords(sf::Vector2i(evenement.mouseMove.x, evenement.mouseMove.y));
        m_sourisDansCanevas = (m_posSourisLogique.x >= m_largeurPalette && m_posSourisLogique.y > m_hauteurBandeau);

        if (m_panPaletteEnCours) {
            m_panPalette.x += (m_posSourisLogique.x - m_dernierePosPanPalette.x);
            m_panPalette.y += (m_posSourisLogique.y - m_dernierePosPanPalette.y);
            m_dernierePosPanPalette = m_posSourisLogique;
            bornerPanPalette();
        }
        else if (m_glissementSelectionEnCours && m_sourisDansCanevas) {
            sf::Vector2i cell = mondeVersGrille(ecranVersMondeCanevas(m_posSourisLogique));
            int dx = cell.x - m_derniereCaseGlissement.x;
            int dy = cell.y - m_derniereCaseGlissement.y;
            if (dx != 0 || dy != 0) {
                if (tenterDeplacerContenuSelection(dx, dy)) {
                    m_derniereCaseGlissement = cell;
                }
            }
        }
        else if (m_selectionEnCours && m_sourisDansCanevas) {
            m_selFinGrille = mondeVersGrille(ecranVersMondeCanevas(m_posSourisLogique));
        }
    }
    else if (evenement.type == sf::Event::MouseButtonPressed) {
        sf::Vector2f posLogique = fenetre.mapPixelToCoords(sf::Vector2i(evenement.mouseButton.x, evenement.mouseButton.y));
        m_posSourisLogique = posLogique;
        m_sourisDansCanevas = (posLogique.x >= m_largeurPalette && posLogique.y > m_hauteurBandeau);
        sf::Vector2i pos(static_cast<int>(std::round(posLogique.x)), static_cast<int>(std::round(posLogique.y)));

        if (evenement.mouseButton.button == sf::Mouse::Middle) {
            if (getZonePlanchePalette(m_hauteurVue).contains(posLogique)) {
                m_panPaletteEnCours = true;
                m_dernierePosPanPalette = posLogique;
            }
        }
        else if (evenement.mouseButton.button == sf::Mouse::Left) {
            if (posLogique.y <= m_hauteurBandeau) {
                m_sourisGaucheEnfoncee = false;
                m_selectionEnCours = false;
                m_glissementSelectionEnCours = false;
                gererClicBandeau(posLogique);
            }
            else if (posLogique.x < m_largeurPalette && posLogique.y > m_hauteurBandeau) {
                m_sourisGaucheEnfoncee = false;
                m_selectionEnCours = false;
                m_glissementSelectionEnCours = false;
                if (!gererClicBarrePalette(posLogique)) {
                    m_modeOutil = ModeOutilEditeur::Tuile;
                    selectionnerTuileDansPalette(pos);
                }
            }
            else if (m_sourisDansCanevas) {
                if (m_modeOutil == ModeOutilEditeur::Tuile) {
                    sf::Vector2i cell = mondeVersGrille(ecranVersMondeCanevas(posLogique));
                    float elapsed = m_horlogeDoubleClic.restart().asSeconds();
                    bool estDoubleClic = (elapsed <= m_delaiDoubleClicMax && cell == m_derniereCaseCliquee);
                    m_derniereCaseCliquee = cell;

                    if (estDoubleClic) {
                        // Double-clic maintenu : deselectionne la palette (toggle off) et active la selection multiple
                        m_aTuileSelectionnee = false;
                        m_selDebutGrille = cell;
                        m_selFinGrille = cell;
                        m_selectionEnCours = true;
                        m_aSelectionMultiple = true;
                        m_glissementSelectionEnCours = false;
                        m_sourisGaucheEnfoncee = false;
                    }
                    else if (m_aSelectionMultiple && caseDansSelection(cell.x, cell.y)) {
                        // Clic gauche maintenu a l'interieur d'une selection existante : glisser-deposer les tuiles
                        m_glissementSelectionEnCours = true;
                        m_derniereCaseGlissement = cell;
                        m_selectionEnCours = false;
                        m_sourisGaucheEnfoncee = false;
                    }
                    else if (!m_aTuileSelectionnee || aTuileALaCase(cell.x, cell.y)) {
                        // Option 1 : clic sur une case deja occupee (ou curseur libre) => toggle off palette + selection dans le canevas
                        m_aTuileSelectionnee = false;
                        m_selDebutGrille = cell;
                        m_selFinGrille = cell;
                        m_selectionEnCours = true;
                        m_aSelectionMultiple = true;
                        m_glissementSelectionEnCours = false;
                        m_sourisGaucheEnfoncee = false;
                    }
                    else {
                        // Case vide avec une tuile selectionnee dans la palette : peinture normale
                        m_selectionEnCours = false;
                        m_aSelectionMultiple = false;
                        m_glissementSelectionEnCours = false;
                        m_sourisGaucheEnfoncee = true;
                        appliquerOutilDansCanevas(posLogique, false);
                    }
                }
                else {
                    m_selectionEnCours = false;
                    m_aSelectionMultiple = false;
                    m_glissementSelectionEnCours = false;
                    m_sourisGaucheEnfoncee = false;
                    appliquerOutilDansCanevas(posLogique, false);
                }
            }
        }
        else if (evenement.mouseButton.button == sf::Mouse::Right) {
            if (getZonePlanchePalette(m_hauteurVue).contains(posLogique)) {
                m_panPaletteEnCours = true;
                m_dernierePosPanPalette = posLogique;
            }
            else if (m_sourisDansCanevas) {
                if (m_modeOutil == ModeOutilEditeur::Tuile && m_aSelectionMultiple) {
                    sf::Vector2i cell = mondeVersGrille(ecranVersMondeCanevas(posLogique));
                    if (caseDansSelection(cell.x, cell.y)) {
                        // Clic droit dans la selection : suppression globale
                        supprimerTuilesSelectionnees();
                    }
                    else {
                        // Clic droit a l'exterieur : deselectionne et libere le curseur
                        m_aSelectionMultiple = false;
                        m_selectionEnCours = false;
                        m_glissementSelectionEnCours = false;
                    }
                    m_sourisDroiteEnfoncee = false;
                }
                else {
                    m_sourisDroiteEnfoncee = (m_modeOutil == ModeOutilEditeur::Tuile);
                    appliquerOutilDansCanevas(posLogique, true);
                }
            }
        }
    }
    else if (evenement.type == sf::Event::MouseButtonReleased) {
        if (evenement.mouseButton.button == sf::Mouse::Middle) {
            m_panPaletteEnCours = false;
        }
        else if (evenement.mouseButton.button == sf::Mouse::Left) {
            m_sourisGaucheEnfoncee = false;
            m_glissementSelectionEnCours = false;
            if (m_selectionEnCours) {
                m_selectionEnCours = false;
                m_selFinGrille = mondeVersGrille(ecranVersMondeCanevas(m_posSourisLogique));
                m_aSelectionMultiple = true;
            }
        }
        else if (evenement.mouseButton.button == sf::Mouse::Right) {
            m_sourisDroiteEnfoncee = false;
            m_panPaletteEnCours = false;
        }
    }
}

void EditeurNiveau::mettreAJour(float deltaTime, const sf::RenderWindow& fenetre) {
    sf::Vector2f szVue = fenetre.getView().getSize();
    m_largeurVue = szVue.x;
    m_hauteurVue = szVue.y;

    m_posSourisLogique = fenetre.mapPixelToCoords(sf::Mouse::getPosition(fenetre));
    m_sourisDansCanevas = (m_posSourisLogique.x >= m_largeurPalette && m_posSourisLogique.y > m_hauteurBandeau);

    // Auto-scroll de la camera lors d'une selection multiple ou d'un glisser-deposer pres des bords du canevas
    if (m_selectionEnCours || m_glissementSelectionEnCours) {
        const float margeBord = 40.0f;
        const float vitesseScroll = 450.0f / m_zoom;
        float scrollX = 0.0f;
        float scrollY = 0.0f;

        if (m_posSourisLogique.x < m_largeurPalette + margeBord) {
            scrollX = -vitesseScroll * deltaTime;
        }
        else if (m_posSourisLogique.x > m_largeurVue - margeBord) {
            scrollX = vitesseScroll * deltaTime;
        }

        if (m_posSourisLogique.y < m_hauteurBandeau + margeBord) {
            scrollY = -vitesseScroll * deltaTime;
        }
        else if (m_posSourisLogique.y > m_hauteurVue - margeBord) {
            scrollY = vitesseScroll * deltaTime;
        }

        if (scrollX != 0.0f || scrollY != 0.0f) {
            float largeurCanevas = m_largeurVue - m_largeurPalette;
            float hauteurCanevas = m_hauteurVue - m_hauteurBandeau;
            float demiVueW = (largeurCanevas / m_zoom) * 0.5f;
            float demiVueH = (hauteurCanevas / m_zoom) * 0.5f;

            float minCamX = std::min(demiVueW, m_carte.getLargeurMondePx() * 0.5f);
            float maxCamX = std::max(demiVueW, m_carte.getLargeurMondePx() - demiVueW);
            float minCamY = std::min(demiVueH, m_carte.getHauteurMondePx() * 0.5f);
            float maxCamY = std::max(demiVueH, m_carte.getHauteurMondePx() - demiVueH);

            m_cameraX = std::clamp(m_cameraX + scrollX, minCamX, maxCamX);
            m_cameraY = std::clamp(m_cameraY + scrollY, minCamY, maxCamY);

            sf::Vector2i cell = mondeVersGrille(ecranVersMondeCanevas(m_posSourisLogique));
            if (m_selectionEnCours) {
                m_selFinGrille = cell;
            }
            else if (m_glissementSelectionEnCours) {
                int dx = cell.x - m_derniereCaseGlissement.x;
                int dy = cell.y - m_derniereCaseGlissement.y;
                if (dx != 0 || dy != 0) {
                    if (tenterDeplacerContenuSelection(dx, dy)) {
                        m_derniereCaseGlissement = cell;
                    }
                }
            }
        }
    }

    // Peinture continue uniquement si une tuile est selectionnee (ou gommage clic droit)
    if (m_modeOutil == ModeOutilEditeur::Tuile && m_sourisDansCanevas && !m_glissementSelectionEnCours) {
        if ((m_sourisGaucheEnfoncee && m_aTuileSelectionnee) || m_sourisDroiteEnfoncee) {
            appliquerOutilDansCanevas(m_posSourisLogique, m_sourisDroiteEnfoncee);
        }
    }
}

void EditeurNiveau::selectionnerTuileDansPalette(const sf::Vector2i& posSouris) {
    sf::FloatRect zone = getZonePlanchePalette(m_hauteurVue);
    if (!zone.contains(static_cast<float>(posSouris.x), static_cast<float>(posSouris.y))) {
        return;
    }

    const InterpreteurTileset* tsConst = m_carte.getTileset(m_idTilesetActif);
    if (!tsConst || !tsConst->getTexture()) {
        return;
    }

    float echelleFinale = m_echellePalette * m_zoomPalette;
    float localX = (static_cast<float>(posSouris.x) - (zone.left + m_panPalette.x)) / echelleFinale;
    float localY = (static_cast<float>(posSouris.y) - (zone.top + m_panPalette.y)) / echelleFinale;
    sf::Vector2u sz = tsConst->getTexture()->getSize();

    if (localX < 0.0f || localY < 0.0f || localX >= static_cast<float>(sz.x) || localY >= static_cast<float>(sz.y)) {
        return;
    }

    int taille = tsConst->getTailleTuile();
    int col = static_cast<int>(localX) / taille;
    int lig = static_cast<int>(localY) / taille;
    sf::IntRect rectCible(col * taille, lig * taille, taille, taille);

    // Mode toggle : re-cliquer sur la tuile deja selectionnee la deselectionne (curseur libre)
    if (m_aTuileSelectionnee && m_rectTuileSelectionnee == rectCible) {
        m_aTuileSelectionnee = false;
        return;
    }

    // Desactive toute selection multiple precedente lorsqu'on prend une tuile
    m_aSelectionMultiple = false;
    m_selectionEnCours = false;
    m_glissementSelectionEnCours = false;

    // Cherche si cette tuile existe deja dans le tileset
    int maxId = 0;
    for (const auto& paire : tsConst->getToutesLesTuiles()) {
        maxId = std::max(maxId, paire.first);
        if (paire.second.rect == rectCible) {
            m_aTuileSelectionnee = true;
            m_idTuileSelectionnee = paire.first;
            m_rectTuileSelectionnee = paire.second.rect;
            m_typeActif = paire.second.type;
            return;
        }
    }

    // Sinon l'ajoute automatiquement au tileset avec le type actif
    int nouvelId = maxId + 1;
    DefinitionTuile def;
    def.id = nouvelId;
    def.nom = "tuile_" + std::to_string(nouvelId);
    def.rect = rectCible;
    def.type = m_typeActif;

    const_cast<InterpreteurTileset*>(tsConst)->definirTuile(def);

    m_aTuileSelectionnee = true;
    m_idTuileSelectionnee = nouvelId;
    m_rectTuileSelectionnee = rectCible;
}

void EditeurNiveau::appliquerOutilDansCanevas(const sf::Vector2f& posLogique, bool gommer) {
    sf::Vector2f monde = ecranVersMondeCanevas(posLogique);
    int taille = m_carte.getTailleTuileRendu();
    if (taille <= 0) {
        return;
    }

    if (m_modeOutil == ModeOutilEditeur::Objet) {
        if (gommer) {
            m_carte.retirerObjetProche(monde.x, monde.y, 28.0f);
        }
        else if (m_typeObjetActif == TypeObjetEditeur::SpawnHero) {
            m_carte.definirSpawnHero(std::round(monde.x), std::round(monde.y));
        }
        else {
            ObjetNiveau zone;
            zone.type = "zone_spawn_minion";
            zone.x = std::round(monde.x);
            zone.y = std::round(monde.y);
            zone.rayonActivation = 350.0f;
            zone.espece = "Slime";
            zone.quantite = 2;
            m_carte.ajouterObjet(zone);
        }
        return;
    }

    int gx = static_cast<int>(std::floor(monde.x / static_cast<float>(taille)));
    int gy = static_cast<int>(std::floor(monde.y / static_cast<float>(taille)));

    if (gx < 0 || gy < 0 || gx >= m_carte.getLargeurTuiles() || gy >= m_carte.getHauteurTuiles()) {
        return;
    }

    if (gommer) {
        if (m_carte.retirerTuile(m_coucheActive, gx, gy)) {
            m_carte.reconstruireRenduEtCollisions();
        }
    }
    else if (m_aTuileSelectionnee) {
        TuilePlacee tp;
        tp.idTileset = m_idTilesetActif;
        tp.idTuile = m_idTuileSelectionnee;
        tp.gx = gx;
        tp.gy = gy;
        m_carte.placerTuile(m_coucheActive, tp);
        m_carte.reconstruireRenduEtCollisions();
    }
}

void EditeurNiveau::dessinerGrilleCanevas(sf::RenderTarget& cible) const {
    if (!m_afficherGrille) {
        return;
    }

    int taille = m_carte.getTailleTuileRendu();
    float largeurCanevas = m_largeurVue - m_largeurPalette;
    float hauteurCanevas = m_hauteurVue - m_hauteurBandeau;
    float demiVueW = (largeurCanevas / m_zoom) * 0.5f;
    float demiVueH = (hauteurCanevas / m_zoom) * 0.5f;

    float debutX = m_cameraX - demiVueW;
    float finX = m_cameraX + demiVueW;
    float debutY = std::max(0.0f, m_cameraY - demiVueH);
    float finY = std::min(m_carte.getHauteurMondePx(), m_cameraY + demiVueH);

    sf::VertexArray lignes(sf::Lines);
    sf::Color couleur(255, 255, 255, 28);

    int colDebut = std::max(0, static_cast<int>(std::floor(debutX / static_cast<float>(taille))));
    int colFin = std::min(m_carte.getLargeurTuiles(), static_cast<int>(std::ceil(finX / static_cast<float>(taille))));
    int ligDebut = std::max(0, static_cast<int>(std::floor(debutY / static_cast<float>(taille))));
    int ligFin = std::min(m_carte.getHauteurTuiles(), static_cast<int>(std::ceil(finY / static_cast<float>(taille))));

    for (int gx = colDebut; gx <= colFin; ++gx) {
        float x = static_cast<float>(gx * taille);
        lignes.append(sf::Vertex(sf::Vector2f(x, static_cast<float>(ligDebut * taille)), couleur));
        lignes.append(sf::Vertex(sf::Vector2f(x, static_cast<float>(ligFin * taille)), couleur));
    }

    for (int gy = ligDebut; gy <= ligFin; ++gy) {
        float y = static_cast<float>(gy * taille);
        lignes.append(sf::Vertex(sf::Vector2f(static_cast<float>(colDebut * taille), y), couleur));
        lignes.append(sf::Vertex(sf::Vector2f(static_cast<float>(colFin * taille), y), couleur));
    }

    cible.draw(lignes);
}

void EditeurNiveau::dessinerSelectionMultiple(sf::RenderTarget& cible) const {
    if (!m_aSelectionMultiple) {
        return;
    }

    int taille = m_carte.getTailleTuileRendu();
    int gxMin = std::min(m_selDebutGrille.x, m_selFinGrille.x);
    int gxMax = std::max(m_selDebutGrille.x, m_selFinGrille.x);
    int gyMin = std::min(m_selDebutGrille.y, m_selFinGrille.y);
    int gyMax = std::max(m_selDebutGrille.y, m_selFinGrille.y);

    float px = static_cast<float>(gxMin * taille);
    float py = static_cast<float>(gyMin * taille);
    float w = static_cast<float>((gxMax - gxMin + 1) * taille);
    float h = static_cast<float>((gyMax - gyMin + 1) * taille);

    sf::RectangleShape zone(sf::Vector2f(w, h));
    zone.setPosition(px, py);
    zone.setFillColor(m_glissementSelectionEnCours
        ? sf::Color(255, 200, 70, 58)
        : sf::Color(80, 195, 255, 52));
    zone.setOutlineThickness(2.0f / m_zoom);
    zone.setOutlineColor(m_glissementSelectionEnCours
        ? sf::Color(255, 220, 90, 240)
        : sf::Color(110, 220, 255, 235));
    cible.draw(zone);
}

void EditeurNiveau::dessinerFantomeCurseur(sf::RenderTarget& cible) const {
    if (!m_sourisDansCanevas || m_glissementSelectionEnCours) {
        return;
    }

    sf::Vector2f monde = ecranVersMondeCanevas(m_posSourisLogique);
    int taille = m_carte.getTailleTuileRendu();
    if (taille <= 0) {
        return;
    }

    if (m_modeOutil == ModeOutilEditeur::Objet) {
        sf::CircleShape fantome(10.0f);
        fantome.setOrigin(10.0f, 10.0f);
        fantome.setPosition(std::round(monde.x), std::round(monde.y));
        if (m_typeObjetActif == TypeObjetEditeur::SpawnHero) {
            fantome.setFillColor(sf::Color(70, 200, 255, 85));
            fantome.setOutlineColor(sf::Color(70, 200, 255, 220));
        }
        else {
            fantome.setPointCount(4);
            fantome.setFillColor(sf::Color(255, 110, 60, 85));
            fantome.setOutlineColor(sf::Color(255, 160, 80, 220));
        }
        fantome.setOutlineThickness(2.0f);
        cible.draw(fantome);
        return;
    }

    // Pas d'apercu fantome de tuile quand le curseur est libre
    if (!m_aTuileSelectionnee) {
        return;
    }

    int gx = static_cast<int>(std::floor(monde.x / static_cast<float>(taille)));
    int gy = static_cast<int>(std::floor(monde.y / static_cast<float>(taille)));
    if (gx < 0 || gy < 0 || gx >= m_carte.getLargeurTuiles() || gy >= m_carte.getHauteurTuiles()) {
        return;
    }

    float px = static_cast<float>(gx * taille);
    float py = static_cast<float>(gy * taille);

    const InterpreteurTileset* ts = m_carte.getTileset(m_idTilesetActif);
    if (ts && ts->getTexture() && m_rectTuileSelectionnee.width > 0 && m_rectTuileSelectionnee.height > 0) {
        sf::Sprite spr(*ts->getTexture());
        spr.setTextureRect(m_rectTuileSelectionnee);
        spr.setPosition(px, py);
        spr.setScale(
            static_cast<float>(taille) / static_cast<float>(m_rectTuileSelectionnee.width),
            static_cast<float>(taille) / static_cast<float>(m_rectTuileSelectionnee.height)
        );
        spr.setColor(sf::Color(255, 255, 255, 145));
        cible.draw(spr);
    }

    sf::RectangleShape contour(sf::Vector2f(static_cast<float>(taille), static_cast<float>(taille)));
    contour.setPosition(px, py);
    contour.setFillColor(sf::Color::Transparent);
    contour.setOutlineThickness(1.5f);
    contour.setOutlineColor(couleurPourType(m_typeActif));
    cible.draw(contour);
}

void EditeurNiveau::dessinerPalette(sf::RenderTarget& cible) const {
    sf::View vueOriginale = cible.getView();
    sf::Vector2f szVue = vueOriginale.getSize();
    float largeurVue = szVue.x;
    float hauteurVue = szVue.y;

    sf::RectangleShape fond(sf::Vector2f(m_largeurPalette, hauteurVue - m_hauteurBandeau));
    fond.setPosition(0.0f, m_hauteurBandeau);
    fond.setFillColor(sf::Color(22, 24, 30));
    cible.draw(fond);

    // Barre de selection de planche (< Planche > + Planche)
    auto dessinerBtn = [&](const sf::FloatRect& r, const std::string& texte, sf::Color bordure) {
        sf::RectangleShape shape(sf::Vector2f(r.width, r.height));
        shape.setPosition(r.left, r.top);
        shape.setFillColor(sf::Color(34, 40, 54));
        shape.setOutlineThickness(1.0f);
        shape.setOutlineColor(bordure);
        cible.draw(shape);
        if (m_police.estChargee()) {
            m_police.dessinerTexte(cible, texte, r.left + 6.0f, r.top + 5.0f, 1.05f, sf::Color(240, 244, 252), true);
        }
        };

    dessinerBtn(getRectBoutonPlanchePrec(), "<", sf::Color(90, 102, 130));
    dessinerBtn(getRectBoutonPlancheSuiv(), ">", sf::Color(90, 102, 130));
    dessinerBtn(getRectBoutonAjouterPlanche(), "+ Planche", sf::Color(80, 200, 140));

    if (m_police.estChargee()) {
        std::string nomCourt = m_idTilesetActif.empty() ? "Aucune" : m_idTilesetActif;
        if (nomCourt.size() > 14) {
            nomCourt = nomCourt.substr(0, 12) + "..";
        }
        m_police.dessinerTexte(cible, nomCourt, 38.0f, m_hauteurBandeau + 11.0f, 1.05f, sf::Color(255, 220, 90), true);
    }

    // Zone decoupee par viewport pour la planche zoomable et deplacable
    sf::FloatRect zone = getZonePlanchePalette(hauteurVue);
    sf::RectangleShape fondZone(sf::Vector2f(zone.width, zone.height));
    fondZone.setPosition(zone.left, zone.top);
    fondZone.setFillColor(sf::Color(16, 18, 24));
    fondZone.setOutlineThickness(1.0f);
    fondZone.setOutlineColor(sf::Color(50, 56, 72));
    cible.draw(fondZone);

    const InterpreteurTileset* ts = m_carte.getTileset(m_idTilesetActif);
    if (ts && ts->getTexture()) {
        sf::View vuePalette(sf::FloatRect(0.0f, 0.0f, zone.width, zone.height));
        vuePalette.setViewport(sf::FloatRect(
            zone.left / largeurVue,
            zone.top / hauteurVue,
            zone.width / largeurVue,
            zone.height / hauteurVue
        ));
        cible.setView(vuePalette);

        float echelleFinale = m_echellePalette * m_zoomPalette;
        sf::Sprite spr(*ts->getTexture());
        spr.setScale(echelleFinale, echelleFinale);
        spr.setPosition(m_panPalette);
        cible.draw(spr);

        // Surbrillance uniquement si une tuile est selectionnee
        if (m_aTuileSelectionnee) {
            sf::RectangleShape sel(sf::Vector2f(
                static_cast<float>(m_rectTuileSelectionnee.width) * echelleFinale,
                static_cast<float>(m_rectTuileSelectionnee.height) * echelleFinale
            ));
            sel.setPosition(
                m_panPalette.x + static_cast<float>(m_rectTuileSelectionnee.left) * echelleFinale,
                m_panPalette.y + static_cast<float>(m_rectTuileSelectionnee.top) * echelleFinale
            );
            sel.setFillColor(sf::Color(255, 220, 60, 45));
            sel.setOutlineThickness(2.0f);
            sel.setOutlineColor(sf::Color(255, 220, 60));
            cible.draw(sel);
        }

        cible.setView(vueOriginale);
    }

    // Encadre visuel des commandes + apercu agrandi de la tuile/outil actif en bas de la palette
    float hauteurEncadre = 304.0f;
    float panneauY = hauteurVue - hauteurEncadre - 8.0f;
    sf::RectangleShape encadre(sf::Vector2f(m_largeurPalette - 16.0f, hauteurEncadre));
    encadre.setPosition(8.0f, panneauY);
    encadre.setFillColor(sf::Color(15, 17, 23));
    encadre.setOutlineThickness(1.0f);
    encadre.setOutlineColor(sf::Color(60, 68, 86));
    cible.draw(encadre);

    // Apercu de la tuile active avec contour colore selon le type de collision
    sf::Color cType = (m_modeOutil == ModeOutilEditeur::Objet)
        ? (m_typeObjetActif == TypeObjetEditeur::SpawnHero ? sf::Color(70, 200, 255) : sf::Color(255, 110, 60))
        : (m_aTuileSelectionnee ? couleurPourType(m_typeActif) : sf::Color(95, 185, 235));

    sf::RectangleShape cadreApercu(sf::Vector2f(40.0f, 40.0f));
    cadreApercu.setPosition(18.0f, panneauY + 12.0f);
    cadreApercu.setFillColor(sf::Color(28, 30, 38));
    cadreApercu.setOutlineThickness(2.0f);
    cadreApercu.setOutlineColor(cType);
    cible.draw(cadreApercu);

    if (m_modeOutil == ModeOutilEditeur::Tuile && m_aTuileSelectionnee && ts && ts->getTexture() && m_rectTuileSelectionnee.width > 0 && m_rectTuileSelectionnee.height > 0) {
        sf::Sprite apercu(*ts->getTexture());
        apercu.setTextureRect(m_rectTuileSelectionnee);
        float scX = 32.0f / static_cast<float>(m_rectTuileSelectionnee.width);
        float scY = 32.0f / static_cast<float>(m_rectTuileSelectionnee.height);
        apercu.setScale(scX, scY);
        apercu.setPosition(22.0f, panneauY + 16.0f);
        cible.draw(apercu);
    }

    if (m_police.estChargee()) {
        if (m_modeOutil == ModeOutilEditeur::Objet) {
            m_police.dessinerTexte(cible, "OUTIL: OBJET", 68.0f, panneauY + 14.0f, 1.25f, sf::Color(235, 240, 250), true);
            m_police.dessinerTexte(cible, nomTypeObjet(m_typeObjetActif), 68.0f, panneauY + 34.0f, 1.25f, cType, true);
        }
        else if (!m_aTuileSelectionnee) {
            m_police.dessinerTexte(cible, "CURSEUR LIBRE", 68.0f, panneauY + 14.0f, 1.2f, sf::Color(235, 240, 250), true);
            m_police.dessinerTexte(cible, "Sel. / Deplacer", 68.0f, panneauY + 34.0f, 1.2f, cType, true);
        }
        else {
            m_police.dessinerTexte(cible, "ID: " + std::to_string(m_idTuileSelectionnee), 68.0f, panneauY + 14.0f, 1.3f, sf::Color(235, 240, 250), true);
            m_police.dessinerTexte(cible, nomType(m_typeActif), 68.0f, panneauY + 34.0f, 1.3f, cType, true);
        }

        struct LigneCommande {
            const char* touche;
            const char* action;
        };
        const LigneCommande lignes[] = {
            { "WASD",    "Deplacer tuile" },
            { "+/-, Mol","Zoom canevas" },
            { "Clic G",  "Peindre / Glisser" },
            { "2x Clic", "Sel. multiple" },
            { "Clic D",  "Gommer / Pan pal." },
            { "Suppr",   "Effacer selection" },
            { "Tab",     "Mode Tuile/Objet" },
            { "O",       "Type objet" },
            { "1/2/3",   "Activer / Toggle" },
            { "T / G/H", "Type / Grille/HB" }
        };

        float ligneY = panneauY + 64.0f;
        for (const auto& cmd : lignes) {
            sf::RectangleShape badge(sf::Vector2f(74.0f, 18.0f));
            badge.setPosition(18.0f, ligneY - 2.0f);
            badge.setFillColor(sf::Color(38, 44, 60));
            badge.setOutlineThickness(1.0f);
            badge.setOutlineColor(sf::Color(90, 102, 130));
            cible.draw(badge);

            m_police.dessinerTexte(cible, cmd.touche, 22.0f, ligneY, 1.05f, sf::Color(255, 220, 90), true);
            m_police.dessinerTexte(cible, cmd.action, 102.0f, ligneY, 1.05f, sf::Color(215, 222, 235), true);
            ligneY += 23.0f;
        }
    }
}

void EditeurNiveau::dessinerBandeau(sf::RenderTarget& cible) const {
    sf::Vector2f szVue = cible.getView().getSize();
    sf::RectangleShape fond(sf::Vector2f(szVue.x, m_hauteurBandeau));
    fond.setPosition(0.0f, 0.0f);
    fond.setFillColor(sf::Color(15, 16, 22));
    fond.setOutlineThickness(1.0f);
    fond.setOutlineColor(sf::Color(60, 65, 80));
    cible.draw(fond);

    if (m_police.estChargee()) {
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(1) << m_zoom;
        std::string etatOutil;
        if (m_modeOutil == ModeOutilEditeur::Objet) {
            etatOutil = "Mode: OBJET (" + nomTypeObjet(m_typeObjetActif) + ")";
        }
        else if (!m_aTuileSelectionnee) {
            etatOutil = m_aSelectionMultiple ? "Mode: SELECTION" : "Mode: LIBRE";
        }
        else {
            etatOutil = "Mode: TUILE (" + nomType(m_typeActif) + ")";
        }

        std::string info =
            etatOutil +
            "  |  " + oss.str() + "x";
        m_police.dessinerTexte(cible, info, 14.0f, 12.0f, 1.35f, sf::Color(230, 235, 245), true);
    }

    // Boutons de gestion du niveau (Nouveau / Ouvrir / Sauver / Effacer) en haut du canevas
    const char* libellesNiv[4] = { "Nouveau", "Ouvrir", "Sauver", "Effacer" };
    const sf::Color borduresNiv[4] = {
        sf::Color(255, 200, 70),
        sf::Color(95, 175, 235),
        sf::Color(80, 220, 120),
        sf::Color(235, 95, 95)
    };
    for (int i = 0; i < 4; ++i) {
        sf::FloatRect r = getRectBoutonNiveau(i, szVue.x);
        sf::RectangleShape btn(sf::Vector2f(r.width, r.height));
        btn.setPosition(r.left, r.top);
        btn.setFillColor(sf::Color(30, 35, 48));
        btn.setOutlineThickness(1.0f);
        btn.setOutlineColor(borduresNiv[i]);
        cible.draw(btn);
        if (m_police.estChargee()) {
            m_police.dessinerTexte(cible, libellesNiv[i], r.left + 6.0f, r.top + 6.0f, 1.05f, sf::Color(235, 240, 250), true);
        }
    }

    // Cases a cocher cliquables pour afficher/masquer et activer chaque couche
    const CoucheCarte couches[3] = { CoucheCarte::Fond, CoucheCarte::Collisions, CoucheCarte::PremierPlan };
    const char* libelles[3] = { "1:Fond", "2:Coll.", "3:PP" };

    for (int i = 0; i < 3; ++i) {
        sf::FloatRect btnRect = getRectBoutonCouche(i, szVue.x);
        sf::FloatRect caseRect = getRectCaseCouche(i, szVue.x);
        bool estActive = (m_coucheActive == couches[i]);
        bool estVisible = coucheEstVisible(couches[i]);

        sf::RectangleShape bouton(sf::Vector2f(btnRect.width, btnRect.height));
        bouton.setPosition(btnRect.left, btnRect.top);
        bouton.setFillColor(estActive ? sf::Color(44, 52, 70) : sf::Color(26, 29, 38));
        bouton.setOutlineThickness(estActive ? 2.0f : 1.0f);
        bouton.setOutlineColor(estActive ? sf::Color(255, 220, 60) : sf::Color(80, 90, 112));
        cible.draw(bouton);

        sf::RectangleShape caseCoche(sf::Vector2f(caseRect.width, caseRect.height));
        caseCoche.setPosition(caseRect.left, caseRect.top);
        caseCoche.setFillColor(sf::Color(16, 18, 24));
        caseCoche.setOutlineThickness(1.0f);
        caseCoche.setOutlineColor(estVisible ? sf::Color(80, 220, 120) : sf::Color(110, 118, 136));
        cible.draw(caseCoche);

        if (estVisible) {
            sf::RectangleShape coche(sf::Vector2f(caseRect.width - 6.0f, caseRect.height - 6.0f));
            coche.setPosition(caseRect.left + 3.0f, caseRect.top + 3.0f);
            coche.setFillColor(sf::Color(80, 220, 120));
            cible.draw(coche);
        }

        if (m_police.estChargee()) {
            sf::Color cTexte = estVisible ? sf::Color(235, 240, 250) : sf::Color(130, 138, 155);
            m_police.dessinerTexte(cible, libelles[i], btnRect.left + 28.0f, btnRect.top + 6.0f, 1.15f, cTexte, true);
        }
    }
}

void EditeurNiveau::dessiner(sf::RenderTarget& cible) const {
    sf::View vueOriginale = cible.getView();
    sf::Vector2f szVue = vueOriginale.getSize();
    float largeurVue = szVue.x;
    float hauteurVue = szVue.y;

    // 1. Rendu du canevas du niveau (viewport a droite de la palette et sous le bandeau)
    float largeurCanevas = largeurVue - m_largeurPalette;
    float hauteurCanevas = hauteurVue - m_hauteurBandeau;
    float vueW = largeurCanevas / m_zoom;
    float vueH = hauteurCanevas / m_zoom;

    sf::View vueCanevas(sf::FloatRect(
        m_cameraX - vueW * 0.5f,
        m_cameraY - vueH * 0.5f,
        vueW,
        vueH
    ));
    vueCanevas.setViewport(sf::FloatRect(
        m_largeurPalette / largeurVue,
        m_hauteurBandeau / hauteurVue,
        largeurCanevas / largeurVue,
        hauteurCanevas / hauteurVue
    ));

    cible.setView(vueCanevas);

    // Superposition selon les cases a cocher (Fond -> Collisions -> PremierPlan)
    if (m_afficherFond) {
        m_carte.dessinerCouche(cible, CoucheCarte::Fond);
    }
    if (m_afficherCollisions) {
        m_carte.dessinerCouche(cible, CoucheCarte::Collisions);
        if (m_afficherHitboxes) {
            m_carte.dessinerHitboxes(cible);
        }
    }
    if (m_afficherPremierPlan) {
        m_carte.dessinerCouche(cible, CoucheCarte::PremierPlan);
    }
    if (m_modeOutil == ModeOutilEditeur::Objet) {
        m_carte.dessinerObjets(cible);
    }

    dessinerGrilleCanevas(cible);
    dessinerSelectionMultiple(cible);
    dessinerFantomeCurseur(cible);

    // 2. Rendu de l'interface (palette + bandeau haut) en vue ecran
    cible.setView(vueOriginale);
    dessinerPalette(cible);
    dessinerBandeau(cible);
}