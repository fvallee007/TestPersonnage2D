#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <unordered_map>

class GestionnaireSprites;

enum class TypeCollisionTuile {
    Decor = 0,
    Solide = 1,
    Plateforme = 2,
    Mortel = 3
};

struct DefinitionTuile {
    int id = 0;
    std::string nom;
    sf::IntRect rect;
    TypeCollisionTuile type = TypeCollisionTuile::Decor;
};

class InterpreteurTileset {
public:
    InterpreteurTileset();
    ~InterpreteurTileset() = default;

    // Charge un fichier tileset.json et recupere sa texture via le cache GestionnaireSprites
    bool chargerDepuisJson(const std::string& cheminJson, GestionnaireSprites& cacheSprites);

    // Charge directement une image (.png) sans JSON prealable
    bool chargerDepuisImage(const std::string& id, const std::string& cheminImage, int tailleTuile, GestionnaireSprites& cacheSprites);

    // Sauvegarde la definition courante vers un fichier tileset.json
    bool sauvegarderVersJson(const std::string& cheminJson) const;

    // Ajout / mise a jour d'une tuile (utile pour l'editeur maison)
    void definirTuile(const DefinitionTuile& tuile);

    const std::string& getId() const { return m_id; }
    const std::string& getCheminImage() const { return m_cheminImage; }
    int getTailleTuile() const { return m_tailleTuile; }
    int getMarge() const { return m_marge; }
    int getEspacement() const { return m_espacement; }

    const sf::Texture* getTexture() const { return m_texture; }
    const DefinitionTuile* getTuile(int idTuile) const;
    sf::IntRect getRect(int idTuile) const;
    TypeCollisionTuile getType(int idTuile) const;

    const std::unordered_map<int, DefinitionTuile>& getToutesLesTuiles() const { return m_tuiles; }

private:
    static TypeCollisionTuile chaineVersType(const std::string& texte);
    static std::string typeVersChaine(TypeCollisionTuile type);

private:
    std::string m_id;
    std::string m_cheminImage;
    int m_tailleTuile = 16;
    int m_marge = 0;
    int m_espacement = 0;

    const sf::Texture* m_texture = nullptr;
    std::unordered_map<int, DefinitionTuile> m_tuiles;
};