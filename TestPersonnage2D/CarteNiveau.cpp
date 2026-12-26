#include "CarteNiveau.h"
#include "GestionnaireSprites.h"
#include <nlohmann/json.hpp>
#include <algorithm>
#include <cmath>
#include <fstream>
#include <iostream>

using json = nlohmann::json;

CarteNiveau::CarteNiveau()
    : m_largeurTuiles(400)
    , m_hauteurTuiles(23)
    , m_tailleTuileRendu(32)
    , m_limiteChuteY(820.0f)
{
}

std::vector<TuilePlacee>& CarteNiveau::obtenirVecteurCouche(CoucheCarte couche) {
    switch (couche) {
    case CoucheCarte::Fond:
        return m_tuilesFond;
    case CoucheCarte::PremierPlan:
        return m_tuilesPremierPlan;
    case CoucheCarte::Collisions:
    default:
        return m_tuilesCollisions;
    }
}

const std::vector<TuilePlacee>& CarteNiveau::obtenirVecteurCouche(CoucheCarte couche) const {
    switch (couche) {
    case CoucheCarte::Fond:
        return m_tuilesFond;
    case CoucheCarte::PremierPlan:
        return m_tuilesPremierPlan;
    case CoucheCarte::Collisions:
    default:
        return m_tuilesCollisions;
    }
}

std::vector<LotRenduTileset>& CarteNiveau::obtenirLotsCouche(CoucheCarte couche) {
    switch (couche) {
    case CoucheCarte::Fond:
        return m_lotsFond;
    case CoucheCarte::PremierPlan:
        return m_lotsPremierPlan;
    case CoucheCarte::Collisions:
    default:
        return m_lotsCollisions;
    }
}

const std::vector<LotRenduTileset>& CarteNiveau::obtenirLotsCouche(CoucheCarte couche) const {
    switch (couche) {
    case CoucheCarte::Fond:
        return m_lotsFond;
    case CoucheCarte::PremierPlan:
        return m_lotsPremierPlan;
    case CoucheCarte::Collisions:
    default:
        return m_lotsCollisions;
    }
}

const InterpreteurTileset* CarteNiveau::getTileset(const std::string& idTileset) const {
    auto it = m_tilesets.find(idTileset);
    if (it == m_tilesets.end()) {
        return nullptr;
    }
    return it->second.get();
}

bool CarteNiveau::ajouterTilesetImage(const std::string& id, const std::string& cheminImage, int tailleTuile, GestionnaireSprites& cacheSprites, const std::string& cheminJsonSortie) {
    if (id.empty() || cheminImage.empty()) {
        return false;
    }

    auto interp = std::make_unique<InterpreteurTileset>();
    if (!interp->chargerDepuisImage(id, cheminImage, tailleTuile, cacheSprites)) {
        return false;
    }

    if (!cheminJsonSortie.empty()) {
        interp->sauvegarderVersJson(cheminJsonSortie);
        if (std::find(m_cheminsTilesets.begin(), m_cheminsTilesets.end(), cheminJsonSortie) == m_cheminsTilesets.end()) {
            m_cheminsTilesets.push_back(cheminJsonSortie);
        }
    }

    m_tilesets[interp->getId()] = std::move(interp);
    reconstruireRenduEtCollisions();
    return true;
}

bool CarteNiveau::ajouterTilesetJson(const std::string& cheminJson, GestionnaireSprites& cacheSprites) {
    if (cheminJson.empty()) {
        return false;
    }

    auto interp = std::make_unique<InterpreteurTileset>();
    if (!interp->chargerDepuisJson(cheminJson, cacheSprites)) {
        return false;
    }

    if (std::find(m_cheminsTilesets.begin(), m_cheminsTilesets.end(), cheminJson) == m_cheminsTilesets.end()) {
        m_cheminsTilesets.push_back(cheminJson);
    }

    m_tilesets[interp->getId()] = std::move(interp);
    reconstruireRenduEtCollisions();
    return true;
}

void CarteNiveau::reinitialiser(int largeurTuiles, int hauteurTuiles, int tailleTuileRendu, bool viderTilesets) {
    m_id = "nouveau_niveau";
    m_nomAffichage = "nouveau_niveau";
    m_largeurTuiles = largeurTuiles;
    m_hauteurTuiles = hauteurTuiles;
    m_tailleTuileRendu = tailleTuileRendu;
    m_limiteChuteY = 820.0f;

    if (viderTilesets) {
        m_cheminsTilesets.clear();
        m_tilesets.clear();
    }

    m_plansParallaxe.clear();
    m_tuilesFond.clear();
    m_tuilesCollisions.clear();
    m_tuilesPremierPlan.clear();
    m_objets.clear();

    reconstruireRenduEtCollisions();
}

bool CarteNiveau::chargerDepuisJson(const std::string& cheminJson, GestionnaireSprites& cacheSprites) {
    std::ifstream fichier(cheminJson);
    if (!fichier.is_open()) {
        std::cerr << "[CarteNiveau] Impossible d'ouvrir : " << cheminJson << std::endl;
        return false;
    }

    json donnees;
    try {
        fichier >> donnees;
    }
    catch (const json::parse_error& e) {
        std::cerr << "[CarteNiveau] Erreur JSON (" << cheminJson << ") : " << e.what() << std::endl;
        return false;
    }

    m_cheminsTilesets.clear();
    m_tilesets.clear();
    m_plansParallaxe.clear();
    m_tuilesFond.clear();
    m_tuilesCollisions.clear();
    m_tuilesPremierPlan.clear();
    m_objets.clear();

    m_id = donnees.value("id", "niveau_sans_nom");
    m_nomAffichage = donnees.value("nomAffichage", m_id);
    m_largeurTuiles = donnees.value("largeurTuiles", 400);
    m_hauteurTuiles = donnees.value("hauteurTuiles", 23);
    m_tailleTuileRendu = donnees.value("tailleTuileRendu", 32);
    m_limiteChuteY = donnees.value("limiteChuteY", 820.0f);

    // 1. Chargement des tilesets references
    if (donnees.contains("tilesets") && donnees["tilesets"].is_array()) {
        for (const auto& elem : donnees["tilesets"]) {
            std::string cheminTs = elem.get<std::string>();
            auto interp = std::make_unique<InterpreteurTileset>();
            if (!interp->chargerDepuisJson(cheminTs, cacheSprites)) {
                std::cerr << "[CarteNiveau] Echec chargement tileset : " << cheminTs << std::endl;
                continue;
            }
            m_cheminsTilesets.push_back(cheminTs);
            m_tilesets[interp->getId()] = std::move(interp);
        }
    }

    // 2. Chargement des plans de parallaxe
    if (donnees.contains("parallaxe") && donnees["parallaxe"].is_array()) {
        for (const auto& obj : donnees["parallaxe"]) {
            PlanParallaxe plan;
            plan.cheminImage = obj.value("cheminImage", "");
            plan.facteurVitesse = obj.value("facteurVitesse", 0.25f);
            plan.decalageY = obj.value("decalageY", 0.0f);

            if (obj.contains("teinte") && obj["teinte"].is_array() && obj["teinte"].size() >= 3) {
                sf::Uint8 r = static_cast<sf::Uint8>(obj["teinte"][0].get<int>());
                sf::Uint8 g = static_cast<sf::Uint8>(obj["teinte"][1].get<int>());
                sf::Uint8 b = static_cast<sf::Uint8>(obj["teinte"][2].get<int>());
                sf::Uint8 a = (obj["teinte"].size() >= 4)
                    ? static_cast<sf::Uint8>(obj["teinte"][3].get<int>())
                    : static_cast<sf::Uint8>(255);
                plan.teinte = sf::Color(r, g, b, a);
            }

            if (!plan.cheminImage.empty()) {
                plan.texture = cacheSprites.obtenirTexture(plan.cheminImage);
                if (plan.texture != nullptr) {
                    const_cast<sf::Texture*>(plan.texture)->setSmooth(false);
                }
            }

            m_plansParallaxe.push_back(plan);
        }
    }

    // 3. Chargement des couches de tuiles
    auto lireCouche = [&](const char* nomCouche, std::vector<TuilePlacee>& dest) {
        if (!donnees.contains("couches") || !donnees["couches"].contains(nomCouche)) {
            return;
        }
        const json& tableau = donnees["couches"][nomCouche];
        if (!tableau.is_array()) {
            return;
        }
        for (const auto& obj : tableau) {
            TuilePlacee t;
            t.idTileset = obj.value("tileset", "");
            t.idTuile = obj.value("idTuile", 0);
            t.gx = obj.value("gx", 0);
            t.gy = obj.value("gy", 0);
            dest.push_back(t);
        }
        };

    lireCouche("fond", m_tuilesFond);
    lireCouche("collisions", m_tuilesCollisions);
    lireCouche("premierPlan", m_tuilesPremierPlan);

    // 4. Chargement des objets / declencheurs
    if (donnees.contains("objets") && donnees["objets"].is_array()) {
        for (const auto& obj : donnees["objets"]) {
            ObjetNiveau o;
            o.type = obj.value("type", "");
            o.x = obj.value("x", 0.0f);
            o.y = obj.value("y", 0.0f);
            o.largeur = obj.value("largeur", 0.0f);
            o.hauteur = obj.value("hauteur", 0.0f);
            o.rayonActivation = obj.value("rayonActivation", 0.0f);
            o.espece = obj.value("espece", "");
            o.boss = obj.value("boss", "");
            o.quantite = obj.value("quantite", 0);
            m_objets.push_back(o);
        }
    }

    reconstruireRenduEtCollisions();
    return true;
}

bool CarteNiveau::sauvegarderVersJson(const std::string& cheminJson) const {
    json donnees;
    donnees["id"] = m_id;
    donnees["nomAffichage"] = m_nomAffichage;
    donnees["largeurTuiles"] = m_largeurTuiles;
    donnees["hauteurTuiles"] = m_hauteurTuiles;
    donnees["tailleTuileRendu"] = m_tailleTuileRendu;
    donnees["limiteChuteY"] = m_limiteChuteY;
    donnees["tilesets"] = m_cheminsTilesets;

    json arrParallaxe = json::array();
    for (const auto& plan : m_plansParallaxe) {
        arrParallaxe.push_back({
            { "cheminImage", plan.cheminImage },
            { "facteurVitesse", plan.facteurVitesse },
            { "decalageY", plan.decalageY },
            { "teinte",{ plan.teinte.r, plan.teinte.g, plan.teinte.b, plan.teinte.a } }
            });
    }
    donnees["parallaxe"] = arrParallaxe;

    auto serialiserCouche = [](const std::vector<TuilePlacee>& src) -> json {
        json arr = json::array();
        for (const auto& t : src) {
            arr.push_back({
                { "tileset", t.idTileset },
                { "idTuile", t.idTuile },
                { "gx", t.gx },
                { "gy", t.gy }
                });
        }
        return arr;
        };

    donnees["couches"] = {
        { "fond", serialiserCouche(m_tuilesFond) },
        { "collisions", serialiserCouche(m_tuilesCollisions) },
        { "premierPlan", serialiserCouche(m_tuilesPremierPlan) }
    };

    json arrObjets = json::array();
    for (const auto& o : m_objets) {
        json obj = {
            { "type", o.type },
            { "x", o.x },
            { "y", o.y }
        };
        if (o.largeur > 0.0f) obj["largeur"] = o.largeur;
        if (o.hauteur > 0.0f) obj["hauteur"] = o.hauteur;
        if (o.rayonActivation > 0.0f) obj["rayonActivation"] = o.rayonActivation;
        if (!o.espece.empty()) obj["espece"] = o.espece;
        if (!o.boss.empty()) obj["boss"] = o.boss;
        if (o.quantite > 0) obj["quantite"] = o.quantite;
        arrObjets.push_back(obj);
    }
    donnees["objets"] = arrObjets;

    std::ofstream fichier(cheminJson);
    if (!fichier.is_open()) {
        std::cerr << "[CarteNiveau] Impossible d'ecrire : " << cheminJson << std::endl;
        return false;
    }

    fichier << donnees.dump(2);
    return true;
}

void CarteNiveau::construireLotsPourCouche(const std::vector<TuilePlacee>& tuiles, std::vector<LotRenduTileset>& lotsOut) {
    lotsOut.clear();
    std::unordered_map<const sf::Texture*, std::size_t> indexParTexture;

    const float taille = static_cast<float>(m_tailleTuileRendu);

    for (const auto& t : tuiles) {
        const InterpreteurTileset* interp = getTileset(t.idTileset);
        if (!interp || !interp->getTexture()) {
            continue;
        }
        const DefinitionTuile* def = interp->getTuile(t.idTuile);
        if (!def) {
            continue;
        }

        const sf::Texture* tex = interp->getTexture();
        std::size_t idxLot = 0;
        auto it = indexParTexture.find(tex);
        if (it == indexParTexture.end()) {
            LotRenduTileset lot;
            lot.texture = tex;
            lot.sommets.setPrimitiveType(sf::Quads);
            idxLot = lotsOut.size();
            lotsOut.push_back(std::move(lot));
            indexParTexture[tex] = idxLot;
        }
        else {
            idxLot = it->second;
        }

        float px = static_cast<float>(t.gx) * taille;
        float py = static_cast<float>(t.gy) * taille;
        float u = static_cast<float>(def->rect.left);
        float v = static_cast<float>(def->rect.top);
        float w = static_cast<float>(def->rect.width);
        float h = static_cast<float>(def->rect.height);

        sf::VertexArray& va = lotsOut[idxLot].sommets;
        va.append(sf::Vertex(sf::Vector2f(px, py), sf::Vector2f(u, v)));
        va.append(sf::Vertex(sf::Vector2f(px + taille, py), sf::Vector2f(u + w, v)));
        va.append(sf::Vertex(sf::Vector2f(px + taille, py + taille), sf::Vector2f(u + w, v + h)));
        va.append(sf::Vertex(sf::Vector2f(px, py + taille), sf::Vector2f(u, v + h)));
    }
}

void CarteNiveau::reconstruireRenduEtCollisions() {
    construireLotsPourCouche(m_tuilesFond, m_lotsFond);
    construireLotsPourCouche(m_tuilesCollisions, m_lotsCollisions);
    construireLotsPourCouche(m_tuilesPremierPlan, m_lotsPremierPlan);

    m_collisionsSolides.clear();
    m_plateformes.clear();
    m_zonesMortelles.clear();

    const float taille = static_cast<float>(m_tailleTuileRendu);

    for (const auto& t : m_tuilesCollisions) {
        const InterpreteurTileset* interp = getTileset(t.idTileset);
        if (!interp) {
            continue;
        }
        TypeCollisionTuile type = interp->getType(t.idTuile);
        sf::FloatRect rect(
            static_cast<float>(t.gx) * taille,
            static_cast<float>(t.gy) * taille,
            taille,
            taille
        );

        switch (type) {
        case TypeCollisionTuile::Solide:
            m_collisionsSolides.push_back(rect);
            break;
        case TypeCollisionTuile::Plateforme:
            m_plateformes.push_back(rect);
            break;
        case TypeCollisionTuile::Mortel:
            m_zonesMortelles.push_back(rect);
            break;
        case TypeCollisionTuile::Decor:
        default:
            break;
        }
    }
}

void CarteNiveau::placerTuile(CoucheCarte couche, const TuilePlacee& tuile) {
    auto& vec = obtenirVecteurCouche(couche);
    for (auto& existante : vec) {
        if (existante.gx == tuile.gx && existante.gy == tuile.gy) {
            existante = tuile;
            return;
        }
    }
    vec.push_back(tuile);
}

bool CarteNiveau::retirerTuile(CoucheCarte couche, int gx, int gy) {
    auto& vec = obtenirVecteurCouche(couche);
    auto it = std::remove_if(vec.begin(), vec.end(), [gx, gy](const TuilePlacee& t) {
        return t.gx == gx && t.gy == gy;
        });
    if (it == vec.end()) {
        return false;
    }
    vec.erase(it, vec.end());
    return true;
}

void CarteNiveau::ajouterObjet(const ObjetNiveau& objet) {
    m_objets.push_back(objet);
}

void CarteNiveau::definirSpawnHero(float x, float y) {
    for (auto& obj : m_objets) {
        if (obj.type == "spawn_hero") {
            obj.x = x;
            obj.y = y;
            return;
        }
    }
    ObjetNiveau spawn;
    spawn.type = "spawn_hero";
    spawn.x = x;
    spawn.y = y;
    m_objets.push_back(spawn);
}

bool CarteNiveau::retirerObjetProche(float x, float y, float rayonMax) {
    float meilleureDist2 = rayonMax * rayonMax;
    int meilleurIdx = -1;

    for (std::size_t i = 0; i < m_objets.size(); ++i) {
        float dx = m_objets[i].x - x;
        float dy = m_objets[i].y - y;
        float d2 = dx * dx + dy * dy;
        if (d2 <= meilleureDist2) {
            meilleureDist2 = d2;
            meilleurIdx = static_cast<int>(i);
        }
    }

    if (meilleurIdx < 0) {
        return false;
    }
    m_objets.erase(m_objets.begin() + meilleurIdx);
    return true;
}

void CarteNiveau::dessinerParallaxe(sf::RenderTarget& cible, float cameraCentreX, float largeurVue, float hauteurVue) const {
    float bordGaucheVue = cameraCentreX - largeurVue * 0.5f;
    float bordDroitVue = cameraCentreX + largeurVue * 0.5f;

    for (const auto& plan : m_plansParallaxe) {
        if (!plan.texture) {
            continue;
        }
        sf::Vector2u sz = plan.texture->getSize();
        if (sz.x == 0 || sz.y == 0) {
            continue;
        }

        float echelle = hauteurVue / static_cast<float>(sz.y);
        float largeurBande = static_cast<float>(sz.x) * echelle;
        if (largeurBande <= 1.0f) {
            continue;
        }

        float decalageX = std::fmod(cameraCentreX * (1.0f - plan.facteurVitesse), largeurBande);
        if (decalageX < 0.0f) {
            decalageX += largeurBande;
        }

        float debutX = std::floor((bordGaucheVue - decalageX) / largeurBande) * largeurBande + decalageX;
        for (float x = debutX; x < bordDroitVue + largeurBande; x += largeurBande) {
            sf::Sprite spr(*plan.texture);
            spr.setScale(echelle, echelle);
            spr.setPosition(std::round(x), std::round(plan.decalageY));
            spr.setColor(plan.teinte);
            cible.draw(spr);
        }
    }
}

void CarteNiveau::dessinerCouche(sf::RenderTarget& cible, CoucheCarte couche) const {
    const auto& lots = obtenirLotsCouche(couche);
    for (const auto& lot : lots) {
        if (lot.texture && lot.sommets.getVertexCount() > 0) {
            sf::RenderStates states;
            states.texture = lot.texture;
            cible.draw(lot.sommets, states);
        }
    }
}

void CarteNiveau::dessinerHitboxes(sf::RenderTarget& cible) const {
    auto dessinerListe = [&](const std::vector<sf::FloatRect>& rects, sf::Color contour, sf::Color remplissage) {
        for (const auto& r : rects) {
            sf::RectangleShape forme(sf::Vector2f(r.width, r.height));
            forme.setPosition(r.left, r.top);
            forme.setFillColor(remplissage);
            forme.setOutlineThickness(1.0f);
            forme.setOutlineColor(contour);
            cible.draw(forme);
        }
        };

    dessinerListe(m_collisionsSolides, sf::Color(80, 220, 120), sf::Color(80, 220, 120, 50));
    dessinerListe(m_plateformes, sf::Color(255, 200, 50), sf::Color(255, 200, 50, 50));
    dessinerListe(m_zonesMortelles, sf::Color(255, 70, 70), sf::Color(255, 70, 70, 65));
}

void CarteNiveau::dessinerObjets(sf::RenderTarget& cible) const {
    for (const auto& o : m_objets) {
        if (o.type == "spawn_hero") {
            sf::CircleShape marqueur(11.0f);
            marqueur.setOrigin(11.0f, 11.0f);
            marqueur.setPosition(o.x, o.y);
            marqueur.setFillColor(sf::Color(70, 200, 255, 110));
            marqueur.setOutlineThickness(2.0f);
            marqueur.setOutlineColor(sf::Color(70, 200, 255));
            cible.draw(marqueur);

            // Croix centrale
            sf::Vertex croix[] = {
                sf::Vertex(sf::Vector2f(o.x - 6.0f, o.y), sf::Color::White),
                sf::Vertex(sf::Vector2f(o.x + 6.0f, o.y), sf::Color::White),
                sf::Vertex(sf::Vector2f(o.x, o.y - 6.0f), sf::Color::White),
                sf::Vertex(sf::Vector2f(o.x, o.y + 6.0f), sf::Color::White)
            };
            cible.draw(croix, 4, sf::Lines);
        }
        else if (o.type == "zone_spawn_minion") {
            if (o.rayonActivation > 0.0f) {
                sf::CircleShape rayon(o.rayonActivation);
                rayon.setOrigin(o.rayonActivation, o.rayonActivation);
                rayon.setPosition(o.x, o.y);
                rayon.setFillColor(sf::Color(255, 110, 60, 18));
                rayon.setOutlineThickness(1.0f);
                rayon.setOutlineColor(sf::Color(255, 110, 60, 95));
                cible.draw(rayon);
            }

            sf::CircleShape marqueur(10.0f, 4); // Losange
            marqueur.setOrigin(10.0f, 10.0f);
            marqueur.setPosition(o.x, o.y);
            marqueur.setFillColor(sf::Color(255, 110, 60, 130));
            marqueur.setOutlineThickness(2.0f);
            marqueur.setOutlineColor(sf::Color(255, 160, 80));
            cible.draw(marqueur);
        }
        else {
            sf::RectangleShape marqueur(sf::Vector2f(16.0f, 16.0f));
            marqueur.setOrigin(8.0f, 8.0f);
            marqueur.setPosition(o.x, o.y);
            marqueur.setFillColor(sf::Color(200, 130, 255, 120));
            marqueur.setOutlineThickness(2.0f);
            marqueur.setOutlineColor(sf::Color(220, 170, 255));
            cible.draw(marqueur);
        }
    }
}

void CarteNiveau::dessiner(sf::RenderTarget& cible, float cameraCentreX, float largeurVue, float hauteurVue, bool afficherHitboxes) const {
    dessinerParallaxe(cible, cameraCentreX, largeurVue, hauteurVue);
    dessinerCouche(cible, CoucheCarte::Fond);
    dessinerCouche(cible, CoucheCarte::Collisions);
    dessinerCouche(cible, CoucheCarte::PremierPlan);

    if (afficherHitboxes) {
        dessinerHitboxes(cible);
    }
}