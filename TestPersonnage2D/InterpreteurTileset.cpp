#include "InterpreteurTileset.h"
#include "GestionnaireSprites.h"
#include <nlohmann/json.hpp>
#include <fstream>
#include <iostream>

using json = nlohmann::json;

InterpreteurTileset::InterpreteurTileset()
    : m_tailleTuile(16)
    , m_marge(0)
    , m_espacement(0)
    , m_texture(nullptr)
{
}

TypeCollisionTuile InterpreteurTileset::chaineVersType(const std::string& texte) {
    if (texte == "solide") {
        return TypeCollisionTuile::Solide;
    }
    if (texte == "plateforme") {
        return TypeCollisionTuile::Plateforme;
    }
    if (texte == "mortel") {
        return TypeCollisionTuile::Mortel;
    }
    return TypeCollisionTuile::Decor;
}

std::string InterpreteurTileset::typeVersChaine(TypeCollisionTuile type) {
    switch (type) {
    case TypeCollisionTuile::Solide:
        return "solide";
    case TypeCollisionTuile::Plateforme:
        return "plateforme";
    case TypeCollisionTuile::Mortel:
        return "mortel";
    case TypeCollisionTuile::Decor:
    default:
        return "decor";
    }
}

bool InterpreteurTileset::chargerDepuisJson(const std::string& cheminJson, GestionnaireSprites& cacheSprites) {
    std::ifstream fichier(cheminJson);
    if (!fichier.is_open()) {
        std::cerr << "[InterpreteurTileset] Impossible d'ouvrir : " << cheminJson << std::endl;
        return false;
    }

    json donnees;
    try {
        fichier >> donnees;
    }
    catch (const json::parse_error& e) {
        std::cerr << "[InterpreteurTileset] Erreur JSON (" << cheminJson << ") : " << e.what() << std::endl;
        return false;
    }

    m_tuiles.clear();
    m_id = donnees.value("id", "");
    m_cheminImage = donnees.value("cheminImage", "");
    m_tailleTuile = donnees.value("tailleTuile", 16);
    m_marge = donnees.value("marge", 0);
    m_espacement = donnees.value("espacement", 0);

    if (m_cheminImage.empty()) {
        std::cerr << "[InterpreteurTileset] cheminImage manquant dans : " << cheminJson << std::endl;
        return false;
    }

    m_texture = cacheSprites.obtenirTexture(m_cheminImage);
    if (m_texture == nullptr) {
        std::cerr << "[InterpreteurTileset] Impossible de charger la texture : " << m_cheminImage << std::endl;
        return false;
    }
    const_cast<sf::Texture*>(m_texture)->setSmooth(false);

    if (donnees.contains("tuiles") && donnees["tuiles"].is_object()) {
        for (auto it = donnees["tuiles"].begin(); it != donnees["tuiles"].end(); ++it) {
            int idTuile = std::stoi(it.key());
            const json& obj = it.value();

            DefinitionTuile def;
            def.id = idTuile;
            def.nom = obj.value("nom", "");
            def.type = chaineVersType(obj.value("type", "decor"));

            if (obj.contains("rect") && obj["rect"].is_array() && obj["rect"].size() == 4) {
                def.rect = sf::IntRect(
                    obj["rect"][0].get<int>(),
                    obj["rect"][1].get<int>(),
                    obj["rect"][2].get<int>(),
                    obj["rect"][3].get<int>()
                );
            }

            m_tuiles[idTuile] = def;
        }
    }

    return true;
}

bool InterpreteurTileset::chargerDepuisImage(const std::string& id, const std::string& cheminImage, int tailleTuile, GestionnaireSprites& cacheSprites) {
    if (id.empty() || cheminImage.empty()) {
        return false;
    }

    const sf::Texture* tex = cacheSprites.obtenirTexture(cheminImage);
    if (tex == nullptr) {
        std::cerr << "[InterpreteurTileset] Impossible de charger la texture : " << cheminImage << std::endl;
        return false;
    }
    const_cast<sf::Texture*>(tex)->setSmooth(false);

    m_tuiles.clear();
    m_id = id;
    m_cheminImage = cheminImage;
    m_tailleTuile = (tailleTuile > 0) ? tailleTuile : 16;
    m_marge = 0;
    m_espacement = 0;
    m_texture = tex;
    return true;
}

bool InterpreteurTileset::sauvegarderVersJson(const std::string& cheminJson) const {
    json donnees;
    donnees["id"] = m_id;
    donnees["cheminImage"] = m_cheminImage;
    donnees["tailleTuile"] = m_tailleTuile;
    donnees["marge"] = m_marge;
    donnees["espacement"] = m_espacement;

    json objTuiles = json::object();
    for (const auto& paire : m_tuiles) {
        const DefinitionTuile& def = paire.second;
        objTuiles[std::to_string(def.id)] = {
            { "nom", def.nom },
            { "rect",{ def.rect.left, def.rect.top, def.rect.width, def.rect.height } },
            { "type", typeVersChaine(def.type) }
        };
    }
    donnees["tuiles"] = objTuiles;

    std::ofstream fichier(cheminJson);
    if (!fichier.is_open()) {
        std::cerr << "[InterpreteurTileset] Impossible d'ecrire : " << cheminJson << std::endl;
        return false;
    }

    fichier << donnees.dump(2);
    return true;
}

void InterpreteurTileset::definirTuile(const DefinitionTuile& tuile) {
    m_tuiles[tuile.id] = tuile;
}

const DefinitionTuile* InterpreteurTileset::getTuile(int idTuile) const {
    auto it = m_tuiles.find(idTuile);
    if (it == m_tuiles.end()) {
        return nullptr;
    }
    return &it->second;
}

sf::IntRect InterpreteurTileset::getRect(int idTuile) const {
    const DefinitionTuile* def = getTuile(idTuile);
    if (def == nullptr) {
        return sf::IntRect();
    }
    return def->rect;
}

TypeCollisionTuile InterpreteurTileset::getType(int idTuile) const {
    const DefinitionTuile* def = getTuile(idTuile);
    if (def == nullptr) {
        return TypeCollisionTuile::Decor;
    }
    return def->type;
}