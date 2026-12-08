#include "DecorArene.h"
#include "AppConstants.h"
#include <algorithm>
#include <cmath>

DecorArene::DecorArene()
    : m_aBgPixelArt(false)
    , m_aFondForetSombre(false)
    , m_aSpritesEclairage(false)
    , m_cielDegradeSecours(sf::Quads, 8)
    , m_tempsAnimationDecor(0.0f)
{
}

DefinitionNiveau DecorArene::creerDefinitionNiveauCiteDefaut() {
    DefinitionNiveau def;
    def.typeArene = TypeArene::RempartsCite;
    def.id = "cite_crepuscule";
    def.nomAffichage = "Remparts de la Cite";
    def.cheminBg01 = AppConstants::DECOR_BG_01;
    def.cheminBg02 = AppConstants::DECOR_BG_02;
    def.cheminBg03 = AppConstants::DECOR_BG_03_CITE;
    def.cheminBg04 = AppConstants::DECOR_BG_04;
    def.cheminBg05 = AppConstants::DECOR_BG_05;
    def.cheminTileSol = AppConstants::CHEMIN_TILE_1;
    def.cheminTileMurGauche = AppConstants::CHEMIN_TILE_0;
    def.cheminTileMurDroit = AppConstants::CHEMIN_TILE_2;
    def.positionSolY = AppConstants::POSITION_SOL_Y;
    def.plateformes = {
        sf::FloatRect(
            AppConstants::PLATEFORME_REPLI_X,
            AppConstants::PLATEFORME_REPLI_Y,
            AppConstants::PLATEFORME_REPLI_LARGEUR,
            AppConstants::PLATEFORME_REPLI_HAUTEUR
        )
    };
    def.teinteAmbiante = sf::Color::White;
    def.avecEclairageInterieur = false;
    return def;
}

DefinitionNiveau DecorArene::creerDefinitionNiveauCrypteDonjon() {
    DefinitionNiveau def;
    def.typeArene = TypeArene::CrypteDonjon;
    def.id = "crypte_donjon";
    def.nomAffichage = "Crypte du Donjon";
    def.cheminTileSol = AppConstants::CHEMIN_TILE_1;
    def.cheminTileMurGauche = AppConstants::CHEMIN_TILE_0;
    def.cheminTileMurDroit = AppConstants::CHEMIN_TILE_2;
    def.positionSolY = AppConstants::POSITION_SOL_Y;
    def.plateformes = {
        sf::FloatRect(
            AppConstants::CRYPTE_PLAT_BASSE_X,
            AppConstants::CRYPTE_PLAT_BASSE_Y,
            AppConstants::CRYPTE_PLAT_BASSE_LARGEUR,
            AppConstants::CRYPTE_PLAT_BASSE_HAUTEUR
        ),
        sf::FloatRect(
            AppConstants::CRYPTE_PLAT_HAUTE_X,
            AppConstants::CRYPTE_PLAT_HAUTE_Y,
            AppConstants::CRYPTE_PLAT_HAUTE_LARGEUR,
            AppConstants::CRYPTE_PLAT_HAUTE_HAUTEUR
        )
    };
    def.teinteAmbiante = sf::Color(200, 195, 225);
    def.avecEclairageInterieur = true;
    return def;
}

DefinitionNiveau DecorArene::creerDefinitionNiveauCimesRocheuses() {
    DefinitionNiveau def;
    def.typeArene = TypeArene::CimesRocheuses;
    def.id = "cimes_rocheuses";
    def.nomAffichage = "Cimes Rocheuses";
    def.cheminBg01 = AppConstants::DECOR_BG_01;
    def.cheminBg02 = AppConstants::DECOR_BG_02;
    def.cheminBg03 = AppConstants::DECOR_BG_03_MONTAGNES;
    def.cheminBg04 = AppConstants::DECOR_BG_04;
    def.cheminBg05 = AppConstants::DECOR_BG_05;
    def.cheminTileSol = AppConstants::CHEMIN_TILE_1;
    def.cheminTileMurGauche = AppConstants::CHEMIN_TILE_0;
    def.cheminTileMurDroit = AppConstants::CHEMIN_TILE_2;
    def.positionSolY = AppConstants::POSITION_SOL_Y;
    def.plateformes = {
        sf::FloatRect(140.0f, 440.0f, 256.0f, 28.0f),
        sf::FloatRect(884.0f, 440.0f, 256.0f, 28.0f)
    };
    def.teinteAmbiante = sf::Color(215, 232, 255);
    def.avecEclairageInterieur = false;
    return def;
}

DefinitionNiveau DecorArene::creerDefinitionNiveauForetSombre() {
    DefinitionNiveau def;
    def.typeArene = TypeArene::ForetSombre;
    def.id = "foret_sombre";
    def.nomAffichage = "Foret Sombre";
    def.cheminTileSol = AppConstants::CHEMIN_TILE_1;
    def.cheminTileMurGauche = AppConstants::CHEMIN_TILE_0;
    def.cheminTileMurDroit = AppConstants::CHEMIN_TILE_2;
    def.positionSolY = AppConstants::POSITION_SOL_Y;
    // 4 plateformes :
    // - 2 basses (Y=445) accessibles directement depuis le sol (Y=580, saut max ~156 px)
    // - 2 hautes (Y=310) hors de portée depuis le sol, accessibles uniquement depuis les 2 basses
    def.plateformes = {
        sf::FloatRect(110.0f, 445.0f, 224.0f, 28.0f),
        sf::FloatRect(946.0f, 445.0f, 224.0f, 28.0f),
        sf::FloatRect(334.0f, 310.0f, 224.0f, 28.0f),
        sf::FloatRect(722.0f, 310.0f, 224.0f, 28.0f)
    };
    def.teinteAmbiante = sf::Color(195, 200, 225);
    def.avecEclairageInterieur = false;
    return def;
}

bool DecorArene::initialiser() {
    return chargerArene(TypeArene::RempartsCite);
}

bool DecorArene::chargerArene(TypeArene typeArene) {
    if (typeArene == TypeArene::CrypteDonjon) {
        return chargerNiveau(creerDefinitionNiveauCrypteDonjon());
    }
    if (typeArene == TypeArene::CimesRocheuses) {
        return chargerNiveau(creerDefinitionNiveauCimesRocheuses());
    }
    if (typeArene == TypeArene::ForetSombre) {
        return chargerNiveau(creerDefinitionNiveauForetSombre());
    }
    return chargerNiveau(creerDefinitionNiveauCiteDefaut());
}

void DecorArene::assemblerCouchesArrierePlan(float largeurFenetre, float hauteurSol) {
    m_spritesArrierePlan.clear();

    auto ajouterCoucheRepetee = [&](const sf::Texture& tex, sf::Color teinte, float decalageBasY) {
        sf::Vector2u sz = tex.getSize();
        if (sz.x == 0 || sz.y == 0) {
            return;
        }

        float echelle = hauteurSol / static_cast<float>(sz.y);
        float largeurTuile = static_cast<float>(sz.x) * echelle;
        int nbRepetitions = static_cast<int>(std::ceil(largeurFenetre / largeurTuile)) + 1;

        for (int i = 0; i < nbRepetitions; ++i) {
            sf::Sprite spr(tex);
            spr.setScale(echelle, echelle);
            spr.setPosition(
                std::round(static_cast<float>(i) * largeurTuile),
                std::round(decalageBasY)
            );
            spr.setColor(teinte);
            m_spritesArrierePlan.push_back(spr);
        }
        };

    bool estCimes = (m_definitionCourante.typeArene == TypeArene::CimesRocheuses);
    ajouterCoucheRepetee(m_texBg01, m_definitionCourante.teinteAmbiante, 0.0f);
    ajouterCoucheRepetee(m_texBg02, estCimes ? sf::Color(205, 222, 248) : sf::Color(235, 225, 230), 0.0f);
    ajouterCoucheRepetee(m_texBg03, estCimes ? sf::Color(220, 235, 255) : sf::Color(245, 238, 240), 0.0f);
    ajouterCoucheRepetee(m_texBg04, estCimes ? sf::Color(195, 215, 235) : sf::Color(225, 230, 225), 4.0f);
    ajouterCoucheRepetee(m_texBg05, estCimes ? sf::Color(185, 208, 228) : sf::Color(215, 225, 215), 8.0f);
}

void DecorArene::construireFondCrypteDonjon(float largeurFenetre, float hauteurSol) {
    m_elementsFondCrypte.clear();
    m_spritesArchitectureCrypte.clear();

    sf::RectangleShape fondCrypte(sf::Vector2f(largeurFenetre, hauteurSol));
    fondCrypte.setPosition(0.0f, 0.0f);
    fondCrypte.setFillColor(sf::Color(15, 14, 22));
    m_elementsFondCrypte.push_back(fondCrypte);

    sf::RectangleShape vouteHaute(sf::Vector2f(largeurFenetre, 38.0f));
    vouteHaute.setPosition(0.0f, 0.0f);
    vouteHaute.setFillColor(sf::Color(10, 10, 16));
    m_elementsFondCrypte.push_back(vouteHaute);

    bool okBuild = m_texMainLevBuild.loadFromFile(AppConstants::DECOR_MAIN_LEV_BUILD);
    bool okDecor = m_texOtherDecorative.loadFromFile(AppConstants::DECOR_OTHER_DECORATIVE);

    if (okBuild) {
        m_texMainLevBuild.setSmooth(false);
        sf::Vector2u szB = m_texMainLevBuild.getSize();

        sf::IntRect rectMurBriques(
            static_cast<int>(szB.x * 0.548f),
            static_cast<int>(szB.y * 0.072f),
            static_cast<int>(szB.x * 0.088f),
            static_cast<int>(szB.y * 0.082f)
        );
        sf::IntRect rectFenetresArches(
            static_cast<int>(szB.x * 0.518f),
            static_cast<int>(szB.y * 0.185f),
            static_cast<int>(szB.x * 0.085f),
            static_cast<int>(szB.y * 0.105f)
        );
        sf::IntRect rectPilierPierre(
            static_cast<int>(szB.x * 0.396f),
            static_cast<int>(szB.y * 0.085f),
            static_cast<int>(szB.x * 0.026f),
            static_cast<int>(szB.y * 0.145f)
        );

        const float echelleBrique = 2.3f;
        float largBrique = static_cast<float>(rectMurBriques.width) * echelleBrique;
        float hautBrique = static_cast<float>(rectMurBriques.height) * echelleBrique;
        if (largBrique > 8.0f && hautBrique > 8.0f) {
            int nbCols = static_cast<int>(std::ceil(largeurFenetre / largBrique)) + 1;
            int nbLignes = static_cast<int>(std::ceil(hauteurSol / hautBrique)) + 1;
            for (int r = 0; r < nbLignes; ++r) {
                for (int c = 0; c < nbCols; ++c) {
                    sf::Sprite brique(m_texMainLevBuild, rectMurBriques);
                    brique.setScale(echelleBrique, echelleBrique);
                    brique.setPosition(static_cast<float>(c) * largBrique, static_cast<float>(r) * hautBrique);
                    brique.setColor(sf::Color(150, 145, 175, 225));
                    m_spritesArchitectureCrypte.push_back(brique);
                }
            }
        }

        const float posArchesX[3] = { 290.0f, 640.0f, 990.0f };
        for (int i = 0; i < 3; ++i) {
            sf::Sprite arche(m_texMainLevBuild, rectFenetresArches);
            sf::FloatRect lb = arche.getLocalBounds();
            arche.setOrigin(lb.width * 0.5f, 0.0f);
            arche.setScale(2.35f, 2.35f);
            arche.setPosition(posArchesX[i], 96.0f);
            arche.setColor(sf::Color(185, 190, 225, 235));
            m_spritesArchitectureCrypte.push_back(arche);
        }

        const float posColonnesX[4] = { 130.0f, 465.0f, 815.0f, 1150.0f };
        for (int i = 0; i < 4; ++i) {
            float hautPilier = static_cast<float>(rectPilierPierre.height) * 2.5f;
            if (hautPilier > 10.0f) {
                int nbSegments = static_cast<int>(std::ceil(hauteurSol / hautPilier));
                for (int s = 0; s < nbSegments; ++s) {
                    sf::Sprite pilier(m_texMainLevBuild, rectPilierPierre);
                    sf::FloatRect lb = pilier.getLocalBounds();
                    pilier.setOrigin(lb.width * 0.5f, 0.0f);
                    pilier.setScale(2.5f, 2.5f);
                    pilier.setPosition(posColonnesX[i], static_cast<float>(s) * hautPilier);
                    pilier.setColor(sf::Color(185, 180, 210));
                    m_spritesArchitectureCrypte.push_back(pilier);
                }
            }
        }
    }

    if (okDecor) {
        m_texOtherDecorative.setSmooth(false);
        sf::Vector2u szD = m_texOtherDecorative.getSize();

        sf::IntRect rectEtagereAlchimie(
            static_cast<int>(szD.x * 0.020f),
            static_cast<int>(szD.y * 0.095f),
            static_cast<int>(szD.x * 0.062f),
            static_cast<int>(szD.y * 0.110f)
        );
        sf::IntRect rectRatelierArmes(
            static_cast<int>(szD.x * 0.145f),
            static_cast<int>(szD.y * 0.365f),
            static_cast<int>(szD.x * 0.065f),
            static_cast<int>(szD.y * 0.095f)
        );
        sf::IntRect rectBannierePourpre(
            static_cast<int>(szD.x * 0.525f),
            static_cast<int>(szD.y * 0.025f),
            static_cast<int>(szD.x * 0.075f),
            static_cast<int>(szD.y * 0.125f)
        );

        const float posBannieresX[2] = { 465.0f, 815.0f };
        for (int i = 0; i < 2; ++i) {
            sf::Sprite banniere(m_texOtherDecorative, rectBannierePourpre);
            sf::FloatRect lb = banniere.getLocalBounds();
            banniere.setOrigin(lb.width * 0.5f, 0.0f);
            banniere.setScale(2.2f, 2.2f);
            banniere.setPosition(posBannieresX[i], 28.0f);
            banniere.setColor(sf::Color(215, 200, 225, 235));
            m_spritesArchitectureCrypte.push_back(banniere);
        }

        {
            sf::Sprite etagere(m_texOtherDecorative, rectEtagereAlchimie);
            sf::FloatRect lb = etagere.getLocalBounds();
            etagere.setOrigin(lb.width * 0.5f, lb.height);
            etagere.setScale(2.15f, 2.15f);
            etagere.setPosition(1045.0f, hauteurSol);
            etagere.setColor(sf::Color(200, 195, 215));
            m_spritesArchitectureCrypte.push_back(etagere);
        }

        {
            sf::Sprite ratelier(m_texOtherDecorative, rectRatelierArmes);
            sf::FloatRect lb = ratelier.getLocalBounds();
            ratelier.setOrigin(lb.width * 0.5f, lb.height);
            ratelier.setScale(2.15f, 2.15f);
            ratelier.setPosition(235.0f, hauteurSol);
            ratelier.setColor(sf::Color(200, 195, 215));
            m_spritesArchitectureCrypte.push_back(ratelier);
        }
    }
}

void DecorArene::construireFondForetSombre(float largeurFenetre, float hauteurSol) {
    m_spritesForetSombre.clear();
    m_aFondForetSombre = false;

    if (!m_texForetLune.loadFromFile(AppConstants::DECOR_FORET_BG)) {
        return;
    }
    m_texForetLune.setSmooth(false);

    const char* cheminsArbres[5] = {
        AppConstants::DECOR_FORET_TREE1,
        AppConstants::DECOR_FORET_TREE2,
        AppConstants::DECOR_FORET_TREE3,
        AppConstants::DECOR_FORET_TREE4,
        AppConstants::DECOR_FORET_TREE5
    };

    for (int i = 0; i < 5; ++i) {
        if (!m_texForetArbres[i].loadFromFile(cheminsArbres[i])) {
            return;
        }
        m_texForetArbres[i].setSmooth(false);
    }

    // 1. Ciel nocturne et pleine lune (main_background.png)
    sf::Vector2u szBg = m_texForetLune.getSize();
    if (szBg.x > 0 && szBg.y > 0) {
        float scaleX = largeurFenetre / static_cast<float>(szBg.x);
        float scaleY = hauteurSol / static_cast<float>(szBg.y);
        sf::Sprite ciel(m_texForetLune);
        ciel.setScale(scaleX, scaleY);
        ciel.setPosition(0.0f, 0.0f);
        m_spritesForetSombre.push_back(ciel);
    }

    // 2. Plans d'arbres tordus empilés de l'arrière-plan vers le premier plan
    auto ajouterPlanArbres = [&](const sf::Texture& tex, float hauteurCible, float offsetBasY, sf::Color teinte) {
        sf::Vector2u sz = tex.getSize();
        if (sz.x == 0 || sz.y == 0) {
            return;
        }
        float echelle = hauteurCible / static_cast<float>(sz.y);
        float largeurBande = static_cast<float>(sz.x) * echelle;
        int nbRep = static_cast<int>(std::ceil(largeurFenetre / largeurBande)) + 1;

        for (int i = 0; i < nbRep; ++i) {
            sf::Sprite spr(tex);
            spr.setOrigin(0.0f, static_cast<float>(sz.y));
            spr.setScale(echelle, echelle);
            spr.setPosition(
                std::round(static_cast<float>(i) * largeurBande),
                std::round(hauteurSol + offsetBasY)
            );
            spr.setColor(teinte);
            m_spritesForetSombre.push_back(spr);
        }
        };

    ajouterPlanArbres(m_texForetArbres[0], 245.0f, 4.0f, sf::Color(88, 92, 118, 215));
    ajouterPlanArbres(m_texForetArbres[1], 295.0f, 5.0f, sf::Color(72, 74, 98, 230));
    ajouterPlanArbres(m_texForetArbres[2], 325.0f, 6.0f, sf::Color(56, 56, 76, 240));
    ajouterPlanArbres(m_texForetArbres[3], 355.0f, 7.0f, sf::Color(40, 38, 52, 248));
    ajouterPlanArbres(m_texForetArbres[4], 385.0f, 8.0f, sf::Color(26, 24, 34, 255));

    m_aFondForetSombre = true;
}

bool DecorArene::chargerNiveau(const DefinitionNiveau& definition) {
    m_definitionCourante = definition;
    m_plateformes = definition.plateformes;

    std::string cheminSol = definition.cheminTileSol.empty()
        ? std::string(AppConstants::CHEMIN_TILE_1)
        : definition.cheminTileSol;

    if (!m_textureTile1.loadFromFile(cheminSol)) {
        return false;
    }
    m_textureTile1.setSmooth(false);

    bool aTile0 = !definition.cheminTileMurGauche.empty() && m_textureTile0.loadFromFile(definition.cheminTileMurGauche);
    bool aTile2 = !definition.cheminTileMurDroit.empty() && m_textureTile2.loadFromFile(definition.cheminTileMurDroit);
    m_textureTile3.loadFromFile(AppConstants::CHEMIN_TILE_3);

    if (aTile0) {
        m_textureTile0.setSmooth(false);
    }
    if (aTile2) {
        m_textureTile2.setSmooth(false);
    }

    float largeurFenetre = static_cast<float>(AppConstants::LARGEUR_FENETRE);
    float hauteurSol = definition.positionSolY;

    m_spritesArrierePlan.clear();
    m_elementsFondCrypte.clear();
    m_spritesArchitectureCrypte.clear();
    m_spritesForetSombre.clear();
    m_aBgPixelArt = false;
    m_aFondForetSombre = false;

    if (definition.typeArene == TypeArene::CrypteDonjon) {
        construireFondCrypteDonjon(largeurFenetre, hauteurSol);
    }
    else if (definition.typeArene == TypeArene::ForetSombre) {
        construireFondForetSombre(largeurFenetre, hauteurSol);
        if (!m_aFondForetSombre) {
            float hauteurHorizon = hauteurSol * 0.68f;
            sf::Color couleurHaut(14, 15, 24);
            sf::Color couleurMilieu(28, 27, 36);
            sf::Color couleurHorizon(48, 44, 48);

            m_cielDegradeSecours[0] = sf::Vertex(sf::Vector2f(0.0f, 0.0f), couleurHaut);
            m_cielDegradeSecours[1] = sf::Vertex(sf::Vector2f(largeurFenetre, 0.0f), couleurHaut);
            m_cielDegradeSecours[2] = sf::Vertex(sf::Vector2f(largeurFenetre, hauteurHorizon), couleurMilieu);
            m_cielDegradeSecours[3] = sf::Vertex(sf::Vector2f(0.0f, hauteurHorizon), couleurMilieu);

            m_cielDegradeSecours[4] = sf::Vertex(sf::Vector2f(0.0f, hauteurHorizon), couleurMilieu);
            m_cielDegradeSecours[5] = sf::Vertex(sf::Vector2f(largeurFenetre, hauteurHorizon), couleurMilieu);
            m_cielDegradeSecours[6] = sf::Vertex(sf::Vector2f(largeurFenetre, hauteurSol), couleurHorizon);
            m_cielDegradeSecours[7] = sf::Vertex(sf::Vector2f(0.0f, hauteurSol), couleurHorizon);
        }
    }
    else {
        auto chargerPlanBg = [](sf::Texture& tex, const std::string& chemin) -> bool {
            if (chemin.empty() || !tex.loadFromFile(chemin)) {
                return false;
            }
            tex.setSmooth(false);
            return true;
            };

        bool okBg01 = chargerPlanBg(m_texBg01, definition.cheminBg01);
        bool okBg02 = chargerPlanBg(m_texBg02, definition.cheminBg02);
        bool okBg03 = chargerPlanBg(m_texBg03, definition.cheminBg03);
        bool okBg04 = chargerPlanBg(m_texBg04, definition.cheminBg04);
        bool okBg05 = chargerPlanBg(m_texBg05, definition.cheminBg05);

        m_aBgPixelArt = okBg01 && okBg02 && okBg03 && okBg04 && okBg05;

        if (m_aBgPixelArt) {
            assemblerCouchesArrierePlan(largeurFenetre, hauteurSol);
        }
        else {
            float hauteurHorizon = hauteurSol * 0.68f;
            sf::Color couleurHaut(12, 14, 24);
            sf::Color couleurMilieu(22, 20, 32);
            sf::Color couleurHorizon(42, 25, 22);

            m_cielDegradeSecours[0] = sf::Vertex(sf::Vector2f(0.0f, 0.0f), couleurHaut);
            m_cielDegradeSecours[1] = sf::Vertex(sf::Vector2f(largeurFenetre, 0.0f), couleurHaut);
            m_cielDegradeSecours[2] = sf::Vertex(sf::Vector2f(largeurFenetre, hauteurHorizon), couleurMilieu);
            m_cielDegradeSecours[3] = sf::Vertex(sf::Vector2f(0.0f, hauteurHorizon), couleurMilieu);

            m_cielDegradeSecours[4] = sf::Vertex(sf::Vector2f(0.0f, hauteurHorizon), couleurMilieu);
            m_cielDegradeSecours[5] = sf::Vertex(sf::Vector2f(largeurFenetre, hauteurHorizon), couleurMilieu);
            m_cielDegradeSecours[6] = sf::Vertex(sf::Vector2f(largeurFenetre, hauteurSol), couleurHorizon);
            m_cielDegradeSecours[7] = sf::Vertex(sf::Vector2f(0.0f, hauteurSol), couleurHorizon);
        }
    }

    m_mursLateraux.clear();
    float largeurMurGaucheVisible = 0.0f;
    float largeurMurDroitVisible = 0.0f;

    sf::Color teinteMurs = sf::Color(205, 195, 190);
    if (definition.typeArene == TypeArene::CrypteDonjon) {
        teinteMurs = sf::Color(165, 165, 195);
    }
    else if (definition.typeArene == TypeArene::CimesRocheuses) {
        teinteMurs = sf::Color(185, 202, 222);
    }
    else if (definition.typeArene == TypeArene::ForetSombre) {
        teinteMurs = sf::Color(145, 142, 162);
    }

    if (aTile0) {
        sf::Vector2u taille0 = m_textureTile0.getSize();
        float largeur0 = static_cast<float>(taille0.x) * AppConstants::ECHELLE_TUILES_DECOR;
        float hauteur0 = static_cast<float>(taille0.y) * AppConstants::ECHELLE_TUILES_DECOR;
        float decalageX = largeur0 - static_cast<float>(taille0.x) * AppConstants::ECHELLE_TUILES_DECOR - (largeur0 * 0.72f);
        largeurMurGaucheVisible = std::max(0.0f, decalageX + largeur0);

        int nbY = static_cast<int>(std::ceil(hauteurSol / hauteur0));
        for (int y = 0; y < nbY; ++y) {
            sf::Sprite murGauche;
            murGauche.setTexture(m_textureTile0);
            murGauche.setScale(AppConstants::ECHELLE_TUILES_DECOR, AppConstants::ECHELLE_TUILES_DECOR);
            murGauche.setPosition(decalageX, static_cast<float>(y) * hauteur0);
            murGauche.setColor(teinteMurs);
            m_mursLateraux.push_back(murGauche);
        }
    }

    if (aTile2) {
        sf::Vector2u taille2 = m_textureTile2.getSize();
        float largeur2 = static_cast<float>(taille2.x) * AppConstants::ECHELLE_TUILES_DECOR;
        float hauteur2 = static_cast<float>(taille2.y) * AppConstants::ECHELLE_TUILES_DECOR;
        largeurMurDroitVisible = largeur2;

        int nbY = static_cast<int>(std::ceil(hauteurSol / hauteur2));
        for (int y = 0; y < nbY; ++y) {
            sf::Sprite murDroit;
            murDroit.setTexture(m_textureTile2);
            murDroit.setScale(AppConstants::ECHELLE_TUILES_DECOR, AppConstants::ECHELLE_TUILES_DECOR);
            murDroit.setPosition(largeurFenetre - largeur2, static_cast<float>(y) * hauteur2);
            murDroit.setColor(teinteMurs);
            m_mursLateraux.push_back(murDroit);
        }
    }

    m_sourcesLumiere.clear();
    m_braises.clear();
    m_aSpritesEclairage = false;

    if (definition.avecEclairageInterieur) {
        auto chargerSequence4 = [](std::array<sf::Texture, 4>& seq, const char* c0, const char* c1, const char* c2, const char* c3) -> bool {
            const char* chemins[4] = { c0, c1, c2, c3 };
            for (int i = 0; i < 4; ++i) {
                if (!seq[i].loadFromFile(chemins[i])) {
                    return false;
                }
                seq[i].setSmooth(false);
            }
            return true;
            };

        bool okLanterne = chargerSequence4(
            m_framesLanterne,
            AppConstants::DECOR_LIGHT_01,
            AppConstants::DECOR_LIGHT_02,
            AppConstants::DECOR_LIGHT_03,
            AppConstants::DECOR_LIGHT_04
        );
        bool okTorcheA = chargerSequence4(
            m_framesTorcheA,
            AppConstants::DECOR_TORCH_A_01,
            AppConstants::DECOR_TORCH_A_02,
            AppConstants::DECOR_TORCH_A_03,
            AppConstants::DECOR_TORCH_A_04
        );
        bool okTorcheB = chargerSequence4(
            m_framesTorcheB,
            AppConstants::DECOR_TORCH_B_01,
            AppConstants::DECOR_TORCH_B_02,
            AppConstants::DECOR_TORCH_B_03,
            AppConstants::DECOR_TORCH_B_04
        );
        bool okTorcheC = chargerSequence4(
            m_framesTorcheC,
            AppConstants::DECOR_TORCH_C_01,
            AppConstants::DECOR_TORCH_C_02,
            AppConstants::DECOR_TORCH_C_03,
            AppConstants::DECOR_TORCH_C_04
        );
        m_aSpritesEclairage = okLanterne && okTorcheA && okTorcheB && okTorcheC;

        if (m_aSpritesEclairage) {
            SourceLumiereDecor tGauche;
            tGauche.type = TypeEclairageDecor::TorcheMuraleGauche;
            tGauche.position = sf::Vector2f(std::max(34.0f, largeurMurGaucheVisible + 14.0f), 295.0f);
            tGauche.phase = 0.4f;
            tGauche.echelle = 2.7f;
            m_sourcesLumiere.push_back(tGauche);

            SourceLumiereDecor tDroite;
            tDroite.type = TypeEclairageDecor::TorcheMuraleDroite;
            tDroite.position = sf::Vector2f(std::min(largeurFenetre - 34.0f, largeurFenetre - largeurMurDroitVisible - 14.0f), 295.0f);
            tDroite.phase = 2.1f;
            tDroite.echelle = 2.7f;
            m_sourcesLumiere.push_back(tDroite);

            const float posTorchesSolX[2] = { 360.0f, 920.0f };
            for (int i = 0; i < 2; ++i) {
                SourceLumiereDecor tSol;
                tSol.type = TypeEclairageDecor::TorcheVerticale;
                tSol.position = sf::Vector2f(posTorchesSolX[i], hauteurSol);
                tSol.phase = 1.1f + static_cast<float>(i) * 1.9f;
                tSol.echelle = 2.6f;
                m_sourcesLumiere.push_back(tSol);
            }

            const float posLanternesX[3] = { 290.0f, 640.0f, 990.0f };
            for (int i = 0; i < 3; ++i) {
                SourceLumiereDecor lanterne;
                lanterne.type = TypeEclairageDecor::LanterneSuspendue;
                lanterne.position = sf::Vector2f(posLanternesX[i], 0.0f);
                lanterne.phase = 0.8f + static_cast<float>(i) * 1.7f;
                lanterne.echelle = 2.4f;
                m_sourcesLumiere.push_back(lanterne);
            }

            for (std::size_t s = 0; s < m_sourcesLumiere.size(); ++s) {
                if (m_sourcesLumiere[s].type == TypeEclairageDecor::LanterneSuspendue) {
                    continue;
                }
                sf::Vector2f foyer = m_sourcesLumiere[s].position;
                foyer.y -= (m_sourcesLumiere[s].type == TypeEclairageDecor::TorcheVerticale) ? 52.0f : 14.0f;

                for (int b = 0; b < 3; ++b) {
                    BraiseAmbiance braise;
                    braise.dureeVie = 1.4f + 0.35f * static_cast<float>(b);
                    braise.tempsVie = braise.dureeVie * (0.25f * static_cast<float>(b + 1));
                    braise.position = foyer + sf::Vector2f(static_cast<float>((b - 1) * 4), -12.0f * static_cast<float>(b));
                    braise.velocite = sf::Vector2f(static_cast<float>((b - 1) * 6), -22.0f - 5.0f * static_cast<float>(b));
                    m_braises.push_back(braise);
                }
            }
        }
    }

    sf::Vector2u tailleTex = m_textureTile1.getSize();
    float largeurTuile = static_cast<float>(tailleTex.x) * AppConstants::ECHELLE_TUILES_DECOR;

    sf::Color teinteTuiles(0, 0, 0,255);
    sf::Color couleurSousSol(24, 23, 18);
    sf::Color couleurBordure(55, 42, 22);

    if (definition.typeArene == TypeArene::CrypteDonjon) {
        teinteTuiles = sf::Color(185, 190, 220);
        couleurSousSol = sf::Color(16, 16, 24);
        couleurBordure = sf::Color(48, 52, 78);
    }
    else if (definition.typeArene == TypeArene::CimesRocheuses) {
        teinteTuiles = sf::Color(200, 218, 238);
        couleurSousSol = sf::Color(20, 25, 34);
        couleurBordure = sf::Color(46, 58, 74);
    }
    else if (definition.typeArene == TypeArene::ForetSombre) {
        teinteTuiles = sf::Color(162, 165, 185);
        couleurSousSol = sf::Color(15, 15, 22);
        couleurBordure = sf::Color(44, 42, 58);
    }

    m_remblaiSousSol.setSize(sf::Vector2f(
        largeurFenetre,
        static_cast<float>(AppConstants::HAUTEUR_FENETRE) - hauteurSol
    ));
    m_remblaiSousSol.setPosition(0.0f, hauteurSol);
    m_remblaiSousSol.setFillColor(couleurSousSol);

    m_tuilesSol.clear();
    int nbTuilesSol = static_cast<int>(std::ceil(largeurFenetre / largeurTuile)) + 1;
    for (int i = 0; i < nbTuilesSol; ++i) {
        sf::Sprite tuile;
        tuile.setTexture(m_textureTile1);
        tuile.setScale(AppConstants::ECHELLE_TUILES_DECOR, AppConstants::ECHELLE_TUILES_DECOR);
        tuile.setPosition(static_cast<float>(i) * largeurTuile, hauteurSol);
        tuile.setColor(teinteTuiles);
        m_tuilesSol.push_back(tuile);
    }

    m_tuilesPlateformes.clear();
    m_borduresPlateformes.clear();

    for (std::size_t p = 0; p < m_plateformes.size(); ++p) {
        sf::FloatRect& plat = m_plateformes[p];
        int hauteurSlice = static_cast<int>(std::round(plat.height / AppConstants::ECHELLE_TUILES_DECOR));
        hauteurSlice = std::clamp(hauteurSlice, 1, static_cast<int>(tailleTex.y));

        int nbTuilesPlat = std::max(1, static_cast<int>(std::ceil(plat.width / largeurTuile)));
        for (int i = 0; i < nbTuilesPlat; ++i) {
            sf::Sprite tuile;
            tuile.setTexture(m_textureTile1);
            tuile.setTextureRect(sf::IntRect(0, 0, static_cast<int>(tailleTex.x), hauteurSlice));
            tuile.setScale(AppConstants::ECHELLE_TUILES_DECOR, AppConstants::ECHELLE_TUILES_DECOR);
            tuile.setPosition(
                plat.left + static_cast<float>(i) * largeurTuile,
                plat.top
            );
            tuile.setColor(teinteTuiles);
            
            m_tuilesPlateformes.push_back(tuile);
        }

        plat.width = static_cast<float>(nbTuilesPlat) * largeurTuile;
        plat.height = static_cast<float>(hauteurSlice) * AppConstants::ECHELLE_TUILES_DECOR;

        sf::RectangleShape bordure(sf::Vector2f(plat.width, plat.height));
        bordure.setPosition(plat.left, plat.top);
        bordure.setFillColor(sf::Color::Transparent);
        bordure.setOutlineThickness(1.5f);
        bordure.setOutlineColor(couleurBordure);
        m_borduresPlateformes.push_back(bordure);
    }

    return true;
}

void DecorArene::mettreAJour(float dt) {
    m_tempsAnimationDecor += dt;

    if (m_braises.empty()) {
        return;
    }

    std::vector<sf::Vector2f> foyersBraises;
    for (const auto& src : m_sourcesLumiere) {
        if (src.type == TypeEclairageDecor::LanterneSuspendue) {
            continue;
        }
        sf::Vector2f pos = src.position;
        pos.y -= (src.type == TypeEclairageDecor::TorcheVerticale) ? 52.0f : 14.0f;
        foyersBraises.push_back(pos);
    }

    for (std::size_t i = 0; i < m_braises.size(); ++i) {
        auto& braise = m_braises[i];
        braise.tempsVie -= dt;
        braise.position += braise.velocite * dt;
        braise.position.x += std::sin(m_tempsAnimationDecor * 4.5f + static_cast<float>(i)) * 8.0f * dt;

        if (braise.tempsVie <= 0.0f && !foyersBraises.empty()) {
            const sf::Vector2f& foyer = foyersBraises[i % foyersBraises.size()];
            braise.tempsVie = braise.dureeVie;
            braise.position = foyer + sf::Vector2f(std::sin(m_tempsAnimationDecor * 7.0f + static_cast<float>(i)) * 5.0f, -2.0f);
        }
    }
}

sf::FloatRect DecorArene::getHitboxPlateformeRepli() const {
    if (m_plateformes.empty()) {
        return sf::FloatRect();
    }
    return m_plateformes.front();
}

void DecorArene::dessiner(sf::RenderWindow& fenetre, bool afficherHitboxes) const {
    if (m_definitionCourante.typeArene == TypeArene::CrypteDonjon) {
        for (const auto& forme : m_elementsFondCrypte) {
            fenetre.draw(forme);
        }
        for (const auto& arch : m_spritesArchitectureCrypte) {
            fenetre.draw(arch);
        }
    }
    else if (m_definitionCourante.typeArene == TypeArene::ForetSombre && m_aFondForetSombre) {
        for (const auto& spr : m_spritesForetSombre) {
            fenetre.draw(spr);
        }
    }
    else if (m_aBgPixelArt) {
        for (const auto& couche : m_spritesArrierePlan) {
            fenetre.draw(couche);
        }
    }
    else {
        fenetre.draw(m_cielDegradeSecours);
    }

    for (const auto& mur : m_mursLateraux) {
        fenetre.draw(mur);
    }

    if (m_aSpritesEclairage && !m_sourcesLumiere.empty()) {
        for (const auto& src : m_sourcesLumiere) {
            int frameIdx = static_cast<int>(std::fmod((m_tempsAnimationDecor * 7.5f) + src.phase, 4.0f));
            if (frameIdx < 0) {
                frameIdx = 0;
            }

            const sf::Texture* texFrame = nullptr;
            sf::Vector2f origine(0.0f, 0.0f);

            switch (src.type) {
            case TypeEclairageDecor::LanterneSuspendue:
                texFrame = &m_framesLanterne[frameIdx];
                origine = sf::Vector2f(static_cast<float>(texFrame->getSize().x) * 0.5f, 0.0f);
                break;
            case TypeEclairageDecor::TorcheMuraleGauche:
                texFrame = &m_framesTorcheB[frameIdx];
                origine = sf::Vector2f(0.0f, static_cast<float>(texFrame->getSize().y) * 0.65f);
                break;
            case TypeEclairageDecor::TorcheMuraleDroite:
                texFrame = &m_framesTorcheA[frameIdx];
                origine = sf::Vector2f(static_cast<float>(texFrame->getSize().x), static_cast<float>(texFrame->getSize().y) * 0.65f);
                break;
            case TypeEclairageDecor::TorcheVerticale:
            default:
                texFrame = &m_framesTorcheC[frameIdx];
                origine = sf::Vector2f(static_cast<float>(texFrame->getSize().x) * 0.5f, static_cast<float>(texFrame->getSize().y));
                break;
            }

            sf::Sprite spr(*texFrame);
            spr.setOrigin(origine);
            spr.setScale(src.echelle, src.echelle);
            spr.setPosition(std::round(src.position.x), std::round(src.position.y));
            fenetre.draw(spr);
        }

        for (const auto& braise : m_braises) {
            float ratio = std::clamp(braise.tempsVie / braise.dureeVie, 0.0f, 1.0f);
            sf::Uint8 alpha = static_cast<sf::Uint8>(210.0f * ratio);
            sf::RectangleShape pointBraise(sf::Vector2f(3.0f, 3.0f));
            pointBraise.setPosition(braise.position);
            pointBraise.setFillColor(sf::Color(255, 195, 95, alpha));
            fenetre.draw(pointBraise);
        }
    }

    fenetre.draw(m_remblaiSousSol);

    for (const auto& tuile : m_tuilesSol) {
        fenetre.draw(tuile);
    }

    for (const auto& tuile : m_tuilesPlateformes) {
        fenetre.draw(tuile);
    }
    for (const auto& bordure : m_borduresPlateformes) {
        fenetre.draw(bordure);
    }

    if (afficherHitboxes) {
        for (const auto& plat : m_plateformes) {
            sf::RectangleShape rectPlat(sf::Vector2f(plat.width, plat.height));
            rectPlat.setPosition(plat.left, plat.top);
            rectPlat.setFillColor(sf::Color(255, 200, 50, 45));
            rectPlat.setOutlineThickness(1.5f);
            rectPlat.setOutlineColor(sf::Color(255, 200, 50));
            fenetre.draw(rectPlat);
        }
    }
}