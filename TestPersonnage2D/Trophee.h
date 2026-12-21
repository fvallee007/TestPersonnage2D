#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

enum class CategorieTrophee {
    ChauveSouris = 0,
    Slime,
    Rat,
    Mimic,
    Squelette,
    Undead,
    FireDemon,
    LittleWorm,
    Minotaure,
    MinionsGlobal,
    VictoiresMatch,
    NombreCategories
};

enum class NiveauPalierTrophee {
    Aucun = 0,
    Bronze = 1,
    Argent = 2,
    Or = 3,
    Platine = 4
};

class Trophee {
public:
    Trophee(
        CategorieTrophee categorie,
        const std::string& cleConfig,
        const std::string& titre,
        const std::string& description,
        const std::vector<int>& paliers
    );

    // Ajoute une progression (ex: +1 élimination) et renvoie vrai si un nouveau palier vient d'être franchi
    bool ajouterProgression(int delta, int& outPalierAtteint);

    // Définit directement le compteur (ex: lors du chargement depuis config.cfg)
    void definirCompteur(int valeur);

    CategorieTrophee getCategorie() const { return m_categorie; }
    const std::string& getCleConfig() const { return m_cleConfig; }
    const std::string& getTitre() const { return m_titre; }
    const std::string& getDescription() const { return m_description; }
    int getCompteur() const { return m_compteur; }

    int getPalierActuel() const;
    int getProchainPalier() const;
    NiveauPalierTrophee getNiveauActuel() const;
    std::string getNomNiveauActuel() const;
    sf::Color getCouleurNiveauActuel() const;

    static std::string getNomNiveauPourPalier(int palier, const std::vector<int>& paliers);
    static sf::Color getCouleurNiveauPourPalier(int palier, const std::vector<int>& paliers);

private:
    CategorieTrophee m_categorie;
    std::string m_cleConfig;
    std::string m_titre;
    std::string m_description;
    std::vector<int> m_paliers;
    int m_compteur;
};