#pragma once
#include <SFML/Graphics.hpp>
#include <vector>

class DecorArene {
public:
    DecorArene();

    // Charge les tuiles de décor et assemble l'arrière-plan, le sol pleine largeur et la plateforme de repli
    bool initialiser();

    // Anime les torches murales et les braises d'ambiance
    void mettreAJour(float dt);

    // Renvoie le rectangle de collision de la plateforme de repli du Chevalier
    sf::FloatRect getHitboxPlateformeRepli() const;

    // Dessine le fond atmosphérique, le sol texturé, la plateforme de repli et optionnellement la hitbox
    void dessiner(sf::RenderWindow& fenetre, bool afficherHitboxes = false) const;

private:
    struct TorcheAmbiance {
        sf::Vector2f position;
        float phase;
    };

    struct BraiseAmbiance {
        sf::Vector2f position;
        sf::Vector2f velocite;
        float tempsVie;
        float dureeVie;
    };

private:
    sf::Texture m_textureTile0;
    sf::Texture m_textureTile1;
    sf::Texture m_textureTile2;
    sf::Texture m_textureTile3;

    // Arrière-plan atmosphérique et architecture
    sf::VertexArray m_cielDegrade;
    std::vector<sf::RectangleShape> m_elementsArchitectureFond;
    std::vector<sf::Sprite> m_mursLateraux;
    std::vector<TorcheAmbiance> m_torches;
    std::vector<BraiseAmbiance> m_braises;
    float m_tempsAnimationDecor;

    // Sol et plateforme de repli
    sf::RectangleShape m_remblaiSousSol;
    std::vector<sf::Sprite> m_tuilesSol;
    std::vector<sf::Sprite> m_tuilesPlateforme;
    sf::RectangleShape m_bordurePlateforme;
    sf::FloatRect m_hitboxPlateformeRepli;
};