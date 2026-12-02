#include "Trophee.h"
#include <algorithm>

Trophee::Trophee(
    CategorieTrophee categorie,
    const std::string& cleConfig,
    const std::string& titre,
    const std::string& description,
    const std::vector<int>& paliers
)
    : m_categorie(categorie)
    , m_cleConfig(cleConfig)
    , m_titre(titre)
    , m_description(description)
    , m_paliers(paliers)
    , m_compteur(0)
{
}

bool Trophee::ajouterProgression(int delta, int& outPalierAtteint) {
    outPalierAtteint = 0;
    if (delta <= 0) {
        return false;
    }

    int ancienPalier = getPalierActuel();
    m_compteur += delta;
    int nouveauPalier = getPalierActuel();

    if (nouveauPalier > ancienPalier) {
        outPalierAtteint = nouveauPalier;
        return true;
    }
    return false;
}

void Trophee::definirCompteur(int valeur) {
    m_compteur = std::max(0, valeur);
}

int Trophee::getPalierActuel() const {
    int palierAtteint = 0;
    for (int seuil : m_paliers) {
        if (m_compteur >= seuil) {
            palierAtteint = seuil;
        }
        else {
            break;
        }
    }
    return palierAtteint;
}

int Trophee::getProchainPalier() const {
    for (int seuil : m_paliers) {
        if (m_compteur < seuil) {
            return seuil;
        }
    }
    return 0;
}

NiveauPalierTrophee Trophee::getNiveauActuel() const {
    std::size_t niveau = 0;
    for (std::size_t i = 0; i < m_paliers.size(); ++i) {
        if (m_compteur >= m_paliers[i]) {
            niveau = i + 1;
        }
    }
    if (niveau >= 4) return NiveauPalierTrophee::Platine;
    if (niveau == 3) return NiveauPalierTrophee::Or;
    if (niveau == 2) return NiveauPalierTrophee::Argent;
    if (niveau == 1) return NiveauPalierTrophee::Bronze;
    return NiveauPalierTrophee::Aucun;
}

std::string Trophee::getNomNiveauActuel() const {
    switch (getNiveauActuel()) {
    case NiveauPalierTrophee::Bronze:  return "BRONZE";
    case NiveauPalierTrophee::Argent:  return "ARGENT";
    case NiveauPalierTrophee::Or:      return "OR";
    case NiveauPalierTrophee::Platine: return "PLATINE";
    default:                           return "AUCUN";
    }
}

sf::Color Trophee::getCouleurNiveauActuel() const {
    switch (getNiveauActuel()) {
    case NiveauPalierTrophee::Bronze:  return sf::Color(225, 145, 75);
    case NiveauPalierTrophee::Argent:  return sf::Color(215, 232, 250);
    case NiveauPalierTrophee::Or:      return sf::Color(255, 215, 65);
    case NiveauPalierTrophee::Platine: return sf::Color(155, 245, 255);
    default:                           return sf::Color(200, 205, 220);
    }
}

std::string Trophee::getNomNiveauPourPalier(int palier, const std::vector<int>& paliers) {
    for (std::size_t i = 0; i < paliers.size(); ++i) {
        if (paliers[i] == palier) {
            if (i == 0) return "BRONZE";
            if (i == 1) return "ARGENT";
            if (i == 2) return "OR";
            return "PLATINE";
        }
    }
    return "AUCUN";
}

sf::Color Trophee::getCouleurNiveauPourPalier(int palier, const std::vector<int>& paliers) {
    for (std::size_t i = 0; i < paliers.size(); ++i) {
        if (paliers[i] == palier) {
            if (i == 0) return sf::Color(225, 145, 75);
            if (i == 1) return sf::Color(215, 232, 250);
            if (i == 2) return sf::Color(255, 215, 65);
            return sf::Color(155, 245, 255);
        }
    }
    return sf::Color(200, 205, 220);
}