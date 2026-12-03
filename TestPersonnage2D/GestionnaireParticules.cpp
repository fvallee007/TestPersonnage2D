#include "GestionnaireParticules.h"
#include "AppConstants.h"
#include <cmath>
#include <algorithm>

GestionnaireParticules::GestionnaireParticules()
    : m_generateur(std::random_device{}())
{
    m_particules.reserve(256);
}

float GestionnaireParticules::aleatoire(float min, float max) {
    std::uniform_real_distribution<float> dist(min, max);
    return dist(m_generateur);
}

void GestionnaireParticules::emettre(sf::Vector2f origine, TypeImpactParticule type, int directionHorizontale) {
    int nombre = 16;
    if (type == TypeImpactParticule::OndePsychique) {
        nombre = 28;
    }
    else if (type == TypeImpactParticule::Etourdissement) {
        nombre = 22;
    }
    else if (type == TypeImpactParticule::ParadeBouclier) {
        nombre = 14;
    }
    else if (type == TypeImpactParticule::LevitationWizard) {
        nombre = 20;
    }

    constexpr float PI = 3.14159265f;

    for (int i = 0; i < nombre; ++i) {
        Particule p;
        p.position = origine + sf::Vector2f(aleatoire(-6.0f, 6.0f), aleatoire(-8.0f, 8.0f));
        p.tempsEcoule = 0.0f;
        p.dureeVie = aleatoire(AppConstants::DUREE_VIE_PARTICULE_MIN, AppConstants::DUREE_VIE_PARTICULE_MAX);
        p.tailleInitiale = aleatoire(AppConstants::TAILLE_PARTICULE_MIN, AppConstants::TAILLE_PARTICULE_MAX);
        p.rotation = aleatoire(0.0f, 360.0f);
        p.vitesseRotation = aleatoire(-540.0f, 540.0f);
        p.affecteeParGravite = true;

        float angleRad = 0.0f;
        float vitesseNorme = aleatoire(140.0f, 390.0f);

        switch (type) {
        case TypeImpactParticule::EpeeVersEnnemi: {
            // Gerbe d'étincelles vives projetées dans le sens du coup d'épée
            float baseAngle = (directionHorizontale >= 0) ? 0.0f : PI;
            angleRad = baseAngle + aleatoire(-0.95f, 0.95f);
            vitesseNorme = aleatoire(180.0f, 440.0f);

            int nuance = i % 3;
            if (nuance == 0) p.couleur = sf::Color(255, 245, 175);
            else if (nuance == 1) p.couleur = sf::Color(255, 195, 55);
            else p.couleur = sf::Color(255, 135, 35);
            break;
        }
        case TypeImpactParticule::FeuVersHero: {
            // Braises et flammèches ardentes
            angleRad = aleatoire(0.0f, 2.0f * PI);
            vitesseNorme = aleatoire(130.0f, 340.0f);

            int nuance = i % 3;
            if (nuance == 0) p.couleur = sf::Color(255, 95, 35);
            else if (nuance == 1) p.couleur = sf::Color(255, 175, 45);
            else p.couleur = sf::Color(220, 45, 30);
            break;
        }
        case TypeImpactParticule::ParadeBouclier: {
            // Éclats bleu acier / cyan sur le bouclier
            float baseAngle = (directionHorizontale >= 0) ? PI : 0.0f;
            angleRad = baseAngle + aleatoire(-1.15f, 1.15f);
            vitesseNorme = aleatoire(150.0f, 360.0f);

            int nuance = i % 3;
            if (nuance == 0) p.couleur = sf::Color(210, 245, 255);
            else if (nuance == 1) p.couleur = sf::Color(110, 205, 255);
            else p.couleur = sf::Color(70, 150, 245);
            break;
        }
        case TypeImpactParticule::OndePsychique: {
            // Anneau expansif violet / magenta sans gravité
            angleRad = (2.0f * PI * static_cast<float>(i)) / static_cast<float>(nombre) + aleatoire(-0.12f, 0.12f);
            vitesseNorme = aleatoire(220.0f, 410.0f);
            p.affecteeParGravite = false;
            p.dureeVie = aleatoire(0.28f, 0.48f);

            int nuance = i % 3;
            if (nuance == 0) p.couleur = sf::Color(235, 165, 255);
            else if (nuance == 1) p.couleur = sf::Color(185, 90, 255);
            else p.couleur = sf::Color(135, 65, 235);
            break;
        }
        case TypeImpactParticule::Etourdissement: {
            // Étoiles dorées tournoyantes au-dessus du Worm étourdi
            angleRad = aleatoire(-PI, 0.0f);
            vitesseNorme = aleatoire(110.0f, 260.0f);
            p.affecteeParGravite = false;
            p.dureeVie = aleatoire(0.35f, 0.60f);

            int nuance = i % 2;
            p.couleur = (nuance == 0) ? sf::Color(255, 240, 110) : sf::Color(255, 195, 45);
            break;
        }
        case TypeImpactParticule::InvocationSlime: {
            angleRad = aleatoire(-PI, 0.0f);
            vitesseNorme = aleatoire(90.0f, 210.0f);
            p.affecteeParGravite = false;
            p.couleur = sf::Color(110, 250, 95);
            break;
        }
        case TypeImpactParticule::LevitationWizard: {
            // Gerbe blanc, or et rouge projetée vers le bas et les côtés sous les pieds de l'Evil Wizard
            p.position = origine + sf::Vector2f(aleatoire(-18.0f, 18.0f), aleatoire(-4.0f, 4.0f));
            angleRad = (PI * 0.5f) + aleatoire(-0.95f, 0.95f);
            vitesseNorme = aleatoire(120.0f, 290.0f);
            p.affecteeParGravite = false;
            p.dureeVie = aleatoire(0.24f, 0.44f);
            p.tailleInitiale = aleatoire(5.0f, 9.5f);

            int nuance = i % 3;
            if (nuance == 0) p.couleur = sf::Color(255, 250, 235);      // Blanc incandescent
            else if (nuance == 1) p.couleur = sf::Color(255, 205, 65);  // Or (Gold)
            else p.couleur = sf::Color(225, 45, 35);                    // Rouge ardent
            break;
        }
        }

        p.vitesse = sf::Vector2f(std::cos(angleRad) * vitesseNorme, std::sin(angleRad) * vitesseNorme);
        m_particules.push_back(p);
    }
}

void GestionnaireParticules::emettreInvocationSlime(sf::Vector2f positionSol, float progression) {
    float p = std::clamp(progression, 0.0f, 1.0f);
    int nombre = 2 + static_cast<int>(p * 3.0f);

    for (int i = 0; i < nombre; ++i) {
        Particule particule;
        float decalageX = aleatoire(-28.0f, 28.0f) * (1.15f - 0.55f * p);
        particule.position = sf::Vector2f(positionSol.x + decalageX, positionSol.y - aleatoire(2.0f, 10.0f));

        // Tourbillon ascendant de bulles acides vertes et ambrées depuis le sol
        float vx = -decalageX * aleatoire(1.4f, 2.6f) + aleatoire(-24.0f, 24.0f);
        float vy = -aleatoire(65.0f, 155.0f) * (0.75f + 0.5f * p);
        particule.vitesse = sf::Vector2f(vx, vy);

        int nuance = static_cast<int>(aleatoire(0.0f, 3.0f));
        if (nuance == 0) {
            particule.couleur = sf::Color(85, 245, 95);     // Vert acide vif
        }
        else if (nuance == 1) {
            particule.couleur = sf::Color(175, 255, 70);    // Vert lime luminescent
        }
        else {
            particule.couleur = sf::Color(255, 165, 45);    // Braise ambrée du Fire Worm
        }

        particule.tailleInitiale = aleatoire(4.5f, 9.5f) * (0.8f + 0.4f * p);
        particule.rotation = aleatoire(0.0f, 360.0f);
        particule.vitesseRotation = aleatoire(-360.0f, 360.0f);
        particule.tempsEcoule = 0.0f;
        particule.dureeVie = aleatoire(0.24f, 0.42f);
        particule.affecteeParGravite = false;

        m_particules.push_back(particule);
    }
}

void GestionnaireParticules::emettreTraineeLevitationWizard(sf::Vector2f positionPieds) {
    for (int i = 0; i < 2; ++i) {
        Particule p;
        p.position = positionPieds + sf::Vector2f(aleatoire(-16.0f, 16.0f), aleatoire(-4.0f, 6.0f));
        p.vitesse = sf::Vector2f(aleatoire(-28.0f, 28.0f), aleatoire(35.0f, 95.0f));

        int nuance = static_cast<int>(aleatoire(0.0f, 3.0f));
        if (nuance == 0) {
            p.couleur = sf::Color(255, 250, 235);   // Blanc incandescent
        }
        else if (nuance == 1) {
            p.couleur = sf::Color(255, 205, 65);    // Or (Gold)
        }
        else {
            p.couleur = sf::Color(225, 45, 35);     // Rouge ardent
        }

        p.tailleInitiale = aleatoire(4.0f, 7.5f);
        p.rotation = aleatoire(0.0f, 360.0f);
        p.vitesseRotation = aleatoire(-320.0f, 320.0f);
        p.tempsEcoule = 0.0f;
        p.dureeVie = aleatoire(0.20f, 0.36f);
        p.affecteeParGravite = false;

        m_particules.push_back(p);
    }
}

void GestionnaireParticules::mettreAJour(float dt) {
    for (auto& p : m_particules) {
        p.tempsEcoule += dt;
        if (p.affecteeParGravite) {
            p.vitesse.y += AppConstants::GRAVITE_PARTICULES * dt;
        }
        p.position += p.vitesse * dt;
        p.rotation += p.vitesseRotation * dt;
    }

    m_particules.erase(
        std::remove_if(m_particules.begin(), m_particules.end(),
            [](const Particule& p) { return p.tempsEcoule >= p.dureeVie; }),
        m_particules.end()
    );
}

void GestionnaireParticules::dessiner(sf::RenderTarget& cible) const {
    for (const auto& p : m_particules) {
        float ratioRestant = std::max(0.0f, 1.0f - (p.tempsEcoule / p.dureeVie));
        float tailleActuelle = std::max(1.5f, p.tailleInitiale * ratioRestant);

        sf::RectangleShape forme(sf::Vector2f(tailleActuelle, tailleActuelle));
        forme.setOrigin(tailleActuelle / 2.0f, tailleActuelle / 2.0f);
        forme.setPosition(p.position);
        forme.setRotation(p.rotation);

        sf::Color couleur = p.couleur;
        couleur.a = static_cast<sf::Uint8>(ratioRestant * 255.0f);
        forme.setFillColor(couleur);

        cible.draw(forme);
    }
}

void GestionnaireParticules::vider() {
    m_particules.clear();
}