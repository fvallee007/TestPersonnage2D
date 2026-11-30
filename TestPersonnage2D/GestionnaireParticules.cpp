#include "GestionnaireParticules.h"
#include "AppConstants.h"
#include <algorithm>
#include <cmath>

GestionnaireParticules::GestionnaireParticules()
    : m_generateur(std::random_device{}())
{
}

void GestionnaireParticules::emettreImpact(const sf::Vector2f& position, TypeImpactParticule type, bool versLaDroite, int intensite) {
    int nombreParticules = 10 + intensite * 6;
    float angleCentral = versLaDroite ? 0.0f : 3.14159265f;

    std::uniform_real_distribution<float> distAngle(angleCentral - 1.15f, angleCentral + 1.15f);
    std::uniform_real_distribution<float> distVitesse(140.0f + intensite * 35.0f, 340.0f + intensite * 65.0f);
    std::uniform_real_distribution<float> distDuree(AppConstants::DUREE_VIE_PARTICULE_MIN, AppConstants::DUREE_VIE_PARTICULE_MAX);
    std::uniform_real_distribution<float> distTaille(AppConstants::TAILLE_PARTICULE_MIN, AppConstants::TAILLE_PARTICULE_MAX);
    std::uniform_real_distribution<float> distRotation(-540.0f, 540.0f);
    std::uniform_int_distribution<int> distVariante(0, 2);

    for (int i = 0; i < nombreParticules; ++i) {
        float angle = distAngle(m_generateur);
        float vitesse = distVitesse(m_generateur);

        Particule p;
        p.position = position;
        p.velocite = sf::Vector2f(std::cos(angle) * vitesse, std::sin(angle) * vitesse - 75.0f);
        p.tailleInitiale = distTaille(m_generateur);
        p.dureeVieMax = distDuree(m_generateur);
        p.tempsRestant = p.dureeVieMax;
        p.rotation = distRotation(m_generateur) * 0.2f;
        p.vitesseRotation = distRotation(m_generateur);
        p.soumiseGravite = true;

        int variante = distVariante(m_generateur);
        if (type == TypeImpactParticule::CoupEpee) {
            if (variante == 0) {
                p.couleurInitiale = sf::Color(255, 240, 170);
            }
            else if (variante == 1) {
                p.couleurInitiale = sf::Color(255, 195, 75);
            }
            else {
                p.couleurInitiale = sf::Color(255, 95, 75);
            }
        }
        else if (type == TypeImpactParticule::ParadeBouclier) {
            if (variante == 0) {
                p.couleurInitiale = sf::Color(210, 245, 255);
            }
            else if (variante == 1) {
                p.couleurInitiale = sf::Color(95, 195, 255);
            }
            else {
                p.couleurInitiale = sf::Color(255, 255, 255);
            }
        }
        else {
            if (variante == 0) {
                p.couleurInitiale = sf::Color(255, 210, 65);
            }
            else if (variante == 1) {
                p.couleurInitiale = sf::Color(255, 115, 35);
            }
            else {
                p.couleurInitiale = sf::Color(225, 45, 35);
            }
        }

        m_particules.push_back(p);
    }
}

void GestionnaireParticules::emettreOndePsychique(const sf::Vector2f& centre, float rayonMax) {
    OndePsychiqueVisuelle onde;
    onde.centre = centre;
    onde.rayonMax = rayonMax;
    onde.dureeMax = 0.42f;
    onde.tempsEcoule = 0.0f;
    m_ondesPsychiques.push_back(onde);

    std::uniform_real_distribution<float> distAngle(0.0f, 6.2831853f);
    std::uniform_real_distribution<float> distVitesse(240.0f, 460.0f);
    std::uniform_real_distribution<float> distDuree(0.32f, 0.55f);
    std::uniform_real_distribution<float> distTaille(6.0f, 11.5f);
    std::uniform_real_distribution<float> distRotation(-620.0f, 620.0f);
    std::uniform_int_distribution<int> distVariante(0, 2);

    for (int i = 0; i < 34; ++i) {
        float angle = distAngle(m_generateur);
        float vitesse = distVitesse(m_generateur);

        Particule p;
        p.position = centre + sf::Vector2f(std::cos(angle) * 20.0f, std::sin(angle) * 20.0f);
        p.velocite = sf::Vector2f(std::cos(angle) * vitesse, std::sin(angle) * vitesse);
        p.tailleInitiale = distTaille(m_generateur);
        p.dureeVieMax = distDuree(m_generateur);
        p.tempsRestant = p.dureeVieMax;
        p.rotation = distRotation(m_generateur) * 0.2f;
        p.vitesseRotation = distRotation(m_generateur);
        p.soumiseGravite = false;

        int variante = distVariante(m_generateur);
        if (variante == 0) {
            p.couleurInitiale = sf::Color(225, 130, 255);
        }
        else if (variante == 1) {
            p.couleurInitiale = sf::Color(155, 70, 245);
        }
        else {
            p.couleurInitiale = sf::Color(115, 225, 255);
        }

        m_particules.push_back(p);
    }
}

void GestionnaireParticules::emettreLevitationWizard(const sf::Vector2f& positionPieds, bool deplacementVerticalActif) {
    // Nuage permanent doux au repos (au-dessus du plancher), amplifié lors des déplacements verticaux
    int nb = deplacementVerticalActif ? 5 : 2;
    float amplitudeX = deplacementVerticalActif ? 46.0f : 26.0f;
    float amplitudeY = deplacementVerticalActif ? 6.0f : 2.5f;
    float vitesseXMax = deplacementVerticalActif ? 40.0f : 16.0f;
    float vitesseYMin = deplacementVerticalActif ? -28.0f : -22.0f;
    float vitesseYMax = deplacementVerticalActif ? 22.0f : 6.0f;

    std::uniform_real_distribution<float> distX(-amplitudeX, amplitudeX);
    std::uniform_real_distribution<float> distY(-amplitudeY, amplitudeY);
    std::uniform_real_distribution<float> distVx(-vitesseXMax, vitesseXMax);
    std::uniform_real_distribution<float> distVy(vitesseYMin, vitesseYMax);
    std::uniform_real_distribution<float> distDuree(
        deplacementVerticalActif ? 0.28f : 0.22f,
        deplacementVerticalActif ? 0.44f : 0.34f
    );
    std::uniform_real_distribution<float> distTaille(
        deplacementVerticalActif ? 5.0f : 3.8f,
        deplacementVerticalActif ? 8.5f : 6.2f
    );
    std::uniform_int_distribution<int> distVariante(0, 2);

    float plafondSol = AppConstants::POSITION_SOL_Y - 2.0f;

    for (int i = 0; i < nb; ++i) {
        Particule p;
        p.position = positionPieds + sf::Vector2f(distX(m_generateur), distY(m_generateur));
        p.position.y = std::min(p.position.y, plafondSol);
        p.velocite = sf::Vector2f(distVx(m_generateur), distVy(m_generateur));
        p.tailleInitiale = distTaille(m_generateur);
        p.dureeVieMax = distDuree(m_generateur);
        p.tempsRestant = p.dureeVieMax;
        p.rotation = 0.0f;
        p.vitesseRotation = deplacementVerticalActif ? 340.0f : 210.0f;
        p.soumiseGravite = false;

        int variante = distVariante(m_generateur);
        if (variante == 0) {
            p.couleurInitiale = sf::Color(195, 110, 255, deplacementVerticalActif ? 240 : 185);
        }
        else if (variante == 1) {
            p.couleurInitiale = sf::Color(110, 210, 255, deplacementVerticalActif ? 240 : 185);
        }
        else {
            p.couleurInitiale = sf::Color(225, 175, 255, deplacementVerticalActif ? 235 : 170);
        }
        m_particules.push_back(p);
    }
}

void GestionnaireParticules::emettreChampMagnetique(const sf::Vector2f& cibleHero, const sf::Vector2f& sourceWizard) {
    std::uniform_real_distribution<float> distAngle(0.0f, 6.2831853f);
    std::uniform_real_distribution<float> distRayon(22.0f, 54.0f);
    std::uniform_real_distribution<float> distDuree(0.18f, 0.30f);
    std::uniform_real_distribution<float> distTaille(4.5f, 7.5f);

    sf::Vector2f dirVersWizard = sourceWizard - cibleHero;
    float norme = std::sqrt(dirVersWizard.x * dirVersWizard.x + dirVersWizard.y * dirVersWizard.y);
    if (norme > 1.0f) {
        dirVersWizard /= norme;
    }

    for (int i = 0; i < 4; ++i) {
        float angle = distAngle(m_generateur);
        float rayon = distRayon(m_generateur);
        sf::Vector2f depart = cibleHero + sf::Vector2f(std::cos(angle) * rayon, std::sin(angle) * rayon);

        Particule p;
        p.position = depart;
        p.velocite = dirVersWizard * 260.0f;
        p.tailleInitiale = distTaille(m_generateur);
        p.dureeVieMax = distDuree(m_generateur);
        p.tempsRestant = p.dureeVieMax;
        p.rotation = 45.0f;
        p.vitesseRotation = 380.0f;
        p.soumiseGravite = false;
        p.couleurInitiale = (i % 2 == 0)
            ? sf::Color(135, 225, 255)
            : sf::Color(215, 130, 255);
        m_particules.push_back(p);
    }
}

void GestionnaireParticules::emettreZoneFoudreSorciere(const sf::Vector2f& centreSol, float rayon) {
    OndePsychiqueVisuelle onde;
    onde.centre = sf::Vector2f(centreSol.x, centreSol.y - 24.0f);
    onde.rayonMax = rayon;
    onde.dureeMax = 0.36f;
    onde.tempsEcoule = 0.0f;
    m_ondesPsychiques.push_back(onde);

    std::uniform_real_distribution<float> distX(-rayon * 0.85f, rayon * 0.85f);
    std::uniform_real_distribution<float> distHauteur(0.0f, 155.0f);
    std::uniform_real_distribution<float> distVx(-55.0f, 55.0f);
    std::uniform_real_distribution<float> distVy(-360.0f, -150.0f);
    std::uniform_real_distribution<float> distDuree(0.26f, 0.48f);
    std::uniform_real_distribution<float> distTaille(5.5f, 10.5f);
    std::uniform_int_distribution<int> distVariante(0, 2);

    for (int i = 0; i < 38; ++i) {
        Particule p;
        p.position = sf::Vector2f(centreSol.x + distX(m_generateur), centreSol.y - distHauteur(m_generateur));
        p.velocite = sf::Vector2f(distVx(m_generateur), distVy(m_generateur));
        p.tailleInitiale = distTaille(m_generateur);
        p.dureeVieMax = distDuree(m_generateur);
        p.tempsRestant = p.dureeVieMax;
        p.rotation = 45.0f;
        p.vitesseRotation = 540.0f;
        p.soumiseGravite = false;

        int variante = distVariante(m_generateur);
        if (variante == 0) {
            p.couleurInitiale = sf::Color(145, 225, 255);
        }
        else if (variante == 1) {
            p.couleurInitiale = sf::Color(185, 115, 255);
        }
        else {
            p.couleurInitiale = sf::Color(240, 245, 255);
        }

        m_particules.push_back(p);
    }
}

void GestionnaireParticules::vider() {
    m_particules.clear();
    m_ondesPsychiques.clear();
}

void GestionnaireParticules::mettreAJour(float dt) {
    float plafondSol = AppConstants::POSITION_SOL_Y - 2.0f;

    for (auto& p : m_particules) {
        p.tempsRestant -= dt;
        if (p.soumiseGravite) {
            p.velocite.y += AppConstants::GRAVITE_PARTICULES * dt;
        }
        p.position += p.velocite * dt;
        if (!p.soumiseGravite && p.position.y > plafondSol) {
            p.position.y = plafondSol;
            if (p.velocite.y > 0.0f) {
                p.velocite.y = -p.velocite.y * 0.35f;
            }
        }
        p.rotation += p.vitesseRotation * dt;
    }

    m_particules.erase(
        std::remove_if(m_particules.begin(), m_particules.end(),
            [](const Particule& p) { return p.tempsRestant <= 0.0f; }),
        m_particules.end()
    );

    for (auto& onde : m_ondesPsychiques) {
        onde.tempsEcoule += dt;
    }

    m_ondesPsychiques.erase(
        std::remove_if(m_ondesPsychiques.begin(), m_ondesPsychiques.end(),
            [](const OndePsychiqueVisuelle& o) { return o.tempsEcoule >= o.dureeMax; }),
        m_ondesPsychiques.end()
    );
}

void GestionnaireParticules::dessiner(sf::RenderWindow& fenetre) const {
    for (const auto& onde : m_ondesPsychiques) {
        float progression = std::clamp(onde.tempsEcoule / onde.dureeMax, 0.0f, 1.0f);
        float rayonCourant = 24.0f + (onde.rayonMax - 24.0f) * progression;
        sf::Uint8 alpha = static_cast<sf::Uint8>(220.0f * (1.0f - progression));

        sf::CircleShape anneau(rayonCourant);
        anneau.setOrigin(rayonCourant, rayonCourant);
        anneau.setPosition(onde.centre);
        anneau.setFillColor(sf::Color(150, 75, 245, static_cast<sf::Uint8>(alpha * 0.18f)));
        anneau.setOutlineThickness(4.0f * (1.0f - progression * 0.5f));
        anneau.setOutlineColor(sf::Color(215, 130, 255, alpha));
        fenetre.draw(anneau);
    }

    for (const auto& p : m_particules) {
        float ratio = std::clamp(p.tempsRestant / p.dureeVieMax, 0.0f, 1.0f);
        float taille = p.tailleInitiale * (0.35f + 0.65f * ratio);

        sf::RectangleShape forme(sf::Vector2f(taille, taille));
        forme.setOrigin(taille / 2.0f, taille / 2.0f);
        forme.setPosition(p.position);
        forme.setRotation(p.rotation);

        sf::Color couleur = p.couleurInitiale;
        couleur.a = static_cast<sf::Uint8>(static_cast<float>(p.couleurInitiale.a) * ratio);
        forme.setFillColor(couleur);

        fenetre.draw(forme);
    }
}