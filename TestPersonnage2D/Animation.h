#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <memory>

class Animation {
public:
    Animation();

    // Méthode 1 : Charge une séquence d'images distinctes (ex: "assets/Idle/HeroKnight_Idle_0.png")
    bool charger(const std::string& prefixeChemin, int nombrePlans, float dureeParPlan, bool enBoucle, const std::string& extension = ".png");

    // Méthode 2 : Charge une planche horizontale unique et la découpe en rectangles égaux
    bool chargerPlanche(const std::string& cheminFichier, int nombrePlans, float dureeParPlan, bool enBoucle);

    // Méthode 3 : Charge une grille 2D (colonnes x lignes) en limitant éventuellement au nombre exact de plans actifs
    bool chargerGrille(const std::string& cheminFichier, int colonnes, int lignes, int nombrePlansActifs, float dureeParPlan, bool enBoucle);

    // Méthode 4 : Charge une ligne précise d'une grille 2D (colonnes x lignes) sur nombrePlansLigne colonnes
    bool chargerLigneGrille(const std::string& cheminFichier, int colonnes, int lignes, int ligneCible, int nombrePlansLigne, float dureeParPlan, bool enBoucle);

    // Méthode 5 : Charge et enchaîne plusieurs segments (ligne, nbPlans) d'une même grille 2D
    bool chargerSegmentsGrille(const std::string& cheminFichier, int colonnes, int lignes, const std::vector<std::pair<int, int>>& segmentsLignePlans, float dureeParPlan, bool enBoucle);

    bool chargerSequenceNumerotee(
        const std::string& prefixeChemin,
        int nombrePlans,
        int indexDepart,
        int nbChiffres,
        float dureeParPlan,
        bool enBoucle = true,
        const std::string& extension = ".png"
    );
    
    // Met à jour le chronomètre et change de plan si nécessaire
    void mettreAJour(float dt);

    // Remet l'animation au plan 0
    void reinitialiser();

    // Permet de modifier dynamiquement la vitesse d'animation (utile pour Marche vs Course)
    void setDureeParPlan(float nouvelleDuree);

    // Accesseurs
    const sf::Texture& getTextureActuelle() const;
    sf::IntRect getRectActuel() const;
    std::size_t getIndexActuel() const;
    bool estTerminee() const;

private:
    std::vector<std::unique_ptr<sf::Texture>> m_textures;
    std::vector<sf::IntRect> m_rectangles;
    bool m_estPlancheUnique;

    float m_dureeParPlan;
    float m_tempsEcoule;
    std::size_t m_indexActuel;
    bool m_enBoucle;
    bool m_terminee;
};