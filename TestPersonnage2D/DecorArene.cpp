#include "DecorArene.h"
#include "AppConstants.h"
#include <cmath>
#include <algorithm>

DecorArene::DecorArene()
    : m_cielDegrade(sf::Quads, 8)
    , m_tempsAnimationDecor(0.0f)
    , m_hitboxPlateformeRepli(
        AppConstants::PLATEFORME_REPLI_X,
        AppConstants::PLATEFORME_REPLI_Y,
        AppConstants::PLATEFORME_REPLI_LARGEUR,
        AppConstants::PLATEFORME_REPLI_HAUTEUR
    )
{
}

bool DecorArene::initialiser() {
    if (!m_textureTile1.loadFromFile(AppConstants::CHEMIN_TILE_1)) {
        return false;
    }

    // Chargement des autres tuiles d'environnement
    bool aTile0 = m_textureTile0.loadFromFile(AppConstants::CHEMIN_TILE_0);
    bool aTile2 = m_textureTile2.loadFromFile(AppConstants::CHEMIN_TILE_2);
    m_textureTile3.loadFromFile(AppConstants::CHEMIN_TILE_3);

    m_textureTile1.setSmooth(false);
    if (aTile0) {
        m_textureTile0.setSmooth(false);
    }
    if (aTile2) {
        m_textureTile2.setSmooth(false);
    }

    float largeurFenetre = static_cast<float>(AppConstants::LARGEUR_FENETRE);
    float hauteurSol = AppConstants::POSITION_SOL_Y;
    float hauteurHorizon = hauteurSol * 0.68f;

    // 0. Ciel crépusculaire en dégradé à deux bandes (voûte nocturne -> lueur ambrée à l'horizon)
    sf::Color couleurHaut(12, 14, 24);
    sf::Color couleurMilieu(22, 20, 32);
    sf::Color couleurHorizon(42, 25, 22);

    m_cielDegrade[0] = sf::Vertex(sf::Vector2f(0.0f, 0.0f), couleurHaut);
    m_cielDegrade[1] = sf::Vertex(sf::Vector2f(largeurFenetre, 0.0f), couleurHaut);
    m_cielDegrade[2] = sf::Vertex(sf::Vector2f(largeurFenetre, hauteurHorizon), couleurMilieu);
    m_cielDegrade[3] = sf::Vertex(sf::Vector2f(0.0f, hauteurHorizon), couleurMilieu);

    m_cielDegrade[4] = sf::Vertex(sf::Vector2f(0.0f, hauteurHorizon), couleurMilieu);
    m_cielDegrade[5] = sf::Vertex(sf::Vector2f(largeurFenetre, hauteurHorizon), couleurMilieu);
    m_cielDegrade[6] = sf::Vertex(sf::Vector2f(largeurFenetre, hauteurSol), couleurHorizon);
    m_cielDegrade[7] = sf::Vertex(sf::Vector2f(0.0f, hauteurSol), couleurHorizon);

    // 0b. Architecture de fond : linteau supérieur et 4 piliers en pierre sombre
    m_elementsArchitectureFond.clear();
    m_torches.clear();
    m_braises.clear();

    sf::RectangleShape linteauHaut(sf::Vector2f(largeurFenetre, 34.0f));
    linteauHaut.setPosition(0.0f, 0.0f);
    linteauHaut.setFillColor(sf::Color(16, 16, 22));
    m_elementsArchitectureFond.push_back(linteauHaut);

    sf::RectangleShape friseLinteau(sf::Vector2f(largeurFenetre, 4.0f));
    friseLinteau.setPosition(0.0f, 34.0f);
    friseLinteau.setFillColor(sf::Color(48, 36, 28));
    m_elementsArchitectureFond.push_back(friseLinteau);

    const float positionsPiliersX[4] = { 210.0f, 510.0f, 810.0f, 1110.0f };
    for (int i = 0; i < 4; ++i) {
        float centreX = positionsPiliersX[i];
        float largeurPilier = 56.0f;

        // Fût principal du pilier
        sf::RectangleShape fut(sf::Vector2f(largeurPilier, hauteurSol));
        fut.setPosition(centreX - largeurPilier / 2.0f, 0.0f);
        fut.setFillColor(sf::Color(20, 20, 27));
        fut.setOutlineThickness(1.0f);
        fut.setOutlineColor(sf::Color(32, 30, 38));
        m_elementsArchitectureFond.push_back(fut);

        // Rainure verticale centrale pour donner du relief
        sf::RectangleShape rainure(sf::Vector2f(10.0f, hauteurSol - 48.0f));
        rainure.setPosition(centreX - 5.0f, 36.0f);
        rainure.setFillColor(sf::Color(14, 14, 20));
        m_elementsArchitectureFond.push_back(rainure);

        // Chapiteau haut et base du pilier
        sf::RectangleShape chapiteau(sf::Vector2f(largeurPilier + 18.0f, 16.0f));
        chapiteau.setPosition(centreX - (largeurPilier + 18.0f) / 2.0f, 34.0f);
        chapiteau.setFillColor(sf::Color(28, 26, 34));
        m_elementsArchitectureFond.push_back(chapiteau);

        sf::RectangleShape basePilier(sf::Vector2f(largeurPilier + 22.0f, 18.0f));
        basePilier.setPosition(centreX - (largeurPilier + 22.0f) / 2.0f, hauteurSol - 18.0f);
        basePilier.setFillColor(sf::Color(28, 26, 34));
        m_elementsArchitectureFond.push_back(basePilier);

        // Support métallique de torche fixé sur chaque pilier
        float torcheY = 265.0f;
        sf::RectangleShape supportTorche(sf::Vector2f(8.0f, 22.0f));
        supportTorche.setPosition(centreX - 4.0f, torcheY);
        supportTorche.setFillColor(sf::Color(58, 44, 34));
        m_elementsArchitectureFond.push_back(supportTorche);

        sf::RectangleShape vasqueTorche(sf::Vector2f(16.0f, 6.0f));
        vasqueTorche.setPosition(centreX - 8.0f, torcheY - 4.0f);
        vasqueTorche.setFillColor(sf::Color(85, 62, 42));
        m_elementsArchitectureFond.push_back(vasqueTorche);

        TorcheAmbiance torche;
        torche.position = sf::Vector2f(centreX, torcheY - 8.0f);
        torche.phase = static_cast<float>(i) * 1.65f;
        m_torches.push_back(torche);

        // Pré-remplissage de quelques braises par torche
        for (int b = 0; b < 3; ++b) {
            BraiseAmbiance braise;
            braise.dureeVie = 1.4f + 0.35f * static_cast<float>(b);
            braise.tempsVie = braise.dureeVie * (0.25f * static_cast<float>(b + 1));
            braise.position = torche.position + sf::Vector2f(static_cast<float>((b - 1) * 4), -14.0f * static_cast<float>(b));
            braise.velocite = sf::Vector2f(static_cast<float>((b - 1) * 6), -24.0f - 5.0f * static_cast<float>(b));
            m_braises.push_back(braise);
        }
    }

    // 0c. Bordures murales latérales assemblées avec Tile_0.png et Tile_2.png
    m_mursLateraux.clear();
    if (aTile0) {
        sf::Vector2u taille0 = m_textureTile0.getSize();
        float largeur0 = static_cast<float>(taille0.x) * AppConstants::ECHELLE_TUILES_DECOR;
        float hauteur0 = static_cast<float>(taille0.y) * AppConstants::ECHELLE_TUILES_DECOR;
        int nbY = static_cast<int>(std::ceil(hauteurSol / hauteur0));
        for (int y = 0; y < nbY; ++y) {
            sf::Sprite murGauche;
            murGauche.setTexture(m_textureTile0);
            murGauche.setScale(AppConstants::ECHELLE_TUILES_DECOR, AppConstants::ECHELLE_TUILES_DECOR);
            // Aligne la bordure visible de Tile_0 sur le bord gauche de l'écran
            murGauche.setPosition(largeur0 - static_cast<float>(taille0.x) * AppConstants::ECHELLE_TUILES_DECOR - (largeur0 * 0.72f), static_cast<float>(y) * hauteur0);
            murGauche.setColor(sf::Color(195, 185, 175));
            m_mursLateraux.push_back(murGauche);
        }
    }

    if (aTile2) {
        sf::Vector2u taille2 = m_textureTile2.getSize();
        float largeur2 = static_cast<float>(taille2.x) * AppConstants::ECHELLE_TUILES_DECOR;
        float hauteur2 = static_cast<float>(taille2.y) * AppConstants::ECHELLE_TUILES_DECOR;
        int nbY = static_cast<int>(std::ceil(hauteurSol / hauteur2));
        for (int y = 0; y < nbY; ++y) {
            sf::Sprite murDroit;
            murDroit.setTexture(m_textureTile2);
            murDroit.setScale(AppConstants::ECHELLE_TUILES_DECOR, AppConstants::ECHELLE_TUILES_DECOR);
            murDroit.setPosition(largeurFenetre - largeur2, static_cast<float>(y) * hauteur2);
            murDroit.setColor(sf::Color(195, 185, 175));
            m_mursLateraux.push_back(murDroit);
        }
    }

    sf::Vector2u tailleTex = m_textureTile1.getSize();
    float largeurTuile = static_cast<float>(tailleTex.x) * AppConstants::ECHELLE_TUILES_DECOR;

    // 1. Remblai sombre sous la couche de tuiles du sol jusqu'en bas de l'écran
    m_remblaiSousSol.setSize(sf::Vector2f(
        largeurFenetre,
        static_cast<float>(AppConstants::HAUTEUR_FENETRE) - AppConstants::POSITION_SOL_Y
    ));
    m_remblaiSousSol.setPosition(0.0f, AppConstants::POSITION_SOL_Y);
    m_remblaiSousSol.setFillColor(sf::Color(24, 23, 18));

    // 2. Sol pleine largeur assemblé avec Tile_1.png
    m_tuilesSol.clear();
    int nbTuilesSol = static_cast<int>(std::ceil(largeurFenetre / largeurTuile)) + 1;
    for (int i = 0; i < nbTuilesSol; ++i) {
        sf::Sprite tuile;
        tuile.setTexture(m_textureTile1);
        tuile.setScale(AppConstants::ECHELLE_TUILES_DECOR, AppConstants::ECHELLE_TUILES_DECOR);
        tuile.setPosition(static_cast<float>(i) * largeurTuile, AppConstants::POSITION_SOL_Y);
        m_tuilesSol.push_back(tuile);
    }

    // 3. Plateforme de repli surélevée assemblée avec la bordure supérieure de Tile_1.png
    m_tuilesPlateforme.clear();
    int hauteurSlicePlateforme = static_cast<int>(std::round(AppConstants::PLATEFORME_REPLI_HAUTEUR / AppConstants::ECHELLE_TUILES_DECOR));
    hauteurSlicePlateforme = std::min(hauteurSlicePlateforme, static_cast<int>(tailleTex.y));

    int nbTuilesPlateforme = static_cast<int>(std::ceil(AppConstants::PLATEFORME_REPLI_LARGEUR / largeurTuile));
    for (int i = 0; i < nbTuilesPlateforme; ++i) {
        sf::Sprite tuile;
        tuile.setTexture(m_textureTile1);
        tuile.setTextureRect(sf::IntRect(0, 0, static_cast<int>(tailleTex.x), hauteurSlicePlateforme));
        tuile.setScale(AppConstants::ECHELLE_TUILES_DECOR, AppConstants::ECHELLE_TUILES_DECOR);
        tuile.setPosition(
            AppConstants::PLATEFORME_REPLI_X + static_cast<float>(i) * largeurTuile,
            AppConstants::PLATEFORME_REPLI_Y
        );
        m_tuilesPlateforme.push_back(tuile);
    }

    // Finition nette du dessous et des côtés de la plateforme flottante
    m_bordurePlateforme.setSize(sf::Vector2f(
        static_cast<float>(nbTuilesPlateforme) * largeurTuile,
        static_cast<float>(hauteurSlicePlateforme) * AppConstants::ECHELLE_TUILES_DECOR
    ));
    m_bordurePlateforme.setPosition(AppConstants::PLATEFORME_REPLI_X, AppConstants::PLATEFORME_REPLI_Y);
    m_bordurePlateforme.setFillColor(sf::Color::Transparent);
    m_bordurePlateforme.setOutlineThickness(1.5f);
    m_bordurePlateforme.setOutlineColor(sf::Color(55, 42, 22));

    m_hitboxPlateformeRepli.width = static_cast<float>(nbTuilesPlateforme) * largeurTuile;
    m_hitboxPlateformeRepli.height = static_cast<float>(hauteurSlicePlateforme) * AppConstants::ECHELLE_TUILES_DECOR;

    return true;
}

void DecorArene::mettreAJour(float dt) {
    m_tempsAnimationDecor += dt;

    for (std::size_t i = 0; i < m_braises.size(); ++i) {
        auto& braise = m_braises[i];
        braise.tempsVie -= dt;
        braise.position += braise.velocite * dt;
        braise.position.x += std::sin(m_tempsAnimationDecor * 4.5f + static_cast<float>(i)) * 8.0f * dt;

        if (braise.tempsVie <= 0.0f && !m_torches.empty()) {
            const auto& torche = m_torches[i % m_torches.size()];
            braise.tempsVie = braise.dureeVie;
            braise.position = torche.position + sf::Vector2f(std::sin(m_tempsAnimationDecor * 7.0f + static_cast<float>(i)) * 5.0f, -2.0f);
        }
    }
}

sf::FloatRect DecorArene::getHitboxPlateformeRepli() const {
    return m_hitboxPlateformeRepli;
}

void DecorArene::dessiner(sf::RenderWindow& fenetre, bool afficherHitboxes) const {
    // 1. Ciel en dégradé
    fenetre.draw(m_cielDegrade);

    // 2. Piliers et architecture de fond
    for (const auto& element : m_elementsArchitectureFond) {
        fenetre.draw(element);
    }

    // 3. Torches murales et halos lumineux d'ambiance
    for (const auto& torche : m_torches) {
        float vacillement = 0.85f + 0.15f * std::sin(m_tempsAnimationDecor * 13.0f + torche.phase)
            * std::cos(m_tempsAnimationDecor * 7.5f + torche.phase);

        // Halo externe doux
        float rayonHalo = 54.0f * vacillement;
        sf::CircleShape haloExterne(rayonHalo);
        haloExterne.setOrigin(rayonHalo, rayonHalo);
        haloExterne.setPosition(torche.position);
        haloExterne.setFillColor(sf::Color(255, 130, 35, 22));
        fenetre.draw(haloExterne);

        // Halo interne chaud
        float rayonCoeurHalo = 24.0f * vacillement;
        sf::CircleShape haloInterne(rayonCoeurHalo);
        haloInterne.setOrigin(rayonCoeurHalo, rayonCoeurHalo);
        haloInterne.setPosition(torche.position);
        haloInterne.setFillColor(sf::Color(255, 175, 55, 42));
        fenetre.draw(haloInterne);

        // Flamme pixel-art à deux couches
        float hauteurFlamme = 15.0f * vacillement;
        sf::RectangleShape flammeExterne(sf::Vector2f(10.0f, hauteurFlamme));
        flammeExterne.setOrigin(5.0f, hauteurFlamme);
        flammeExterne.setPosition(torche.position.x, torche.position.y + 4.0f);
        flammeExterne.setFillColor(sf::Color(255, 125, 30, 235));
        fenetre.draw(flammeExterne);

        float hauteurCoeur = 9.0f * vacillement;
        sf::RectangleShape flammeCoeur(sf::Vector2f(5.0f, hauteurCoeur));
        flammeCoeur.setOrigin(2.5f, hauteurCoeur);
        flammeCoeur.setPosition(torche.position.x, torche.position.y + 3.0f);
        flammeCoeur.setFillColor(sf::Color(255, 235, 135, 245));
        fenetre.draw(flammeCoeur);
    }

    for (const auto& braise : m_braises) {
        float ratio = std::clamp(braise.tempsVie / braise.dureeVie, 0.0f, 1.0f);
        sf::Uint8 alpha = static_cast<sf::Uint8>(210.0f * ratio);
        sf::RectangleShape pointBraise(sf::Vector2f(3.0f, 3.0f));
        pointBraise.setPosition(braise.position);
        pointBraise.setFillColor(sf::Color(255, 185, 65, alpha));
        fenetre.draw(pointBraise);
    }

    // 4. Bordures murales latérales (Tile_0 et Tile_2)
    for (const auto& mur : m_mursLateraux) {
        fenetre.draw(mur);
    }

    // 5. Sol texturé et plateforme de repli
    fenetre.draw(m_remblaiSousSol);

    for (const auto& tuile : m_tuilesSol) {
        fenetre.draw(tuile);
    }

    for (const auto& tuile : m_tuilesPlateforme) {
        fenetre.draw(tuile);
    }
    fenetre.draw(m_bordurePlateforme);

    if (afficherHitboxes) {
        sf::RectangleShape rectPlat(sf::Vector2f(m_hitboxPlateformeRepli.width, m_hitboxPlateformeRepli.height));
        rectPlat.setPosition(m_hitboxPlateformeRepli.left, m_hitboxPlateformeRepli.top);
        rectPlat.setFillColor(sf::Color(255, 200, 50, 45));
        rectPlat.setOutlineThickness(1.5f);
        rectPlat.setOutlineColor(sf::Color(255, 200, 50));
        fenetre.draw(rectPlat);
    }
}