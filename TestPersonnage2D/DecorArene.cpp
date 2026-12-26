#include "DecorArene.h"
#include "AppConstants.h"
#include "GestionnaireSprites.h"
#include <algorithm>
#include <cmath>


DecorArene::DecorArene()
    : m_cacheSprites(std::make_unique<GestionnaireSprites>())
    , m_cielDegradeSecours(sf::Quads, 8)
    , m_utiliserCielDegradeSecours(false)
    , m_framesLanterne{ nullptr, nullptr, nullptr, nullptr }
    , m_framesTorcheA{ nullptr, nullptr, nullptr, nullptr }
    , m_framesTorcheB{ nullptr, nullptr, nullptr, nullptr }
    , m_framesTorcheC{ nullptr, nullptr, nullptr, nullptr }
    , m_aSpritesEclairage(false)
    , m_tempsAnimationDecor(0.0f)
{
}

DecorArene::~DecorArene() = default;

void DecorArene::reinitialiserCouches() {
    m_elementsFondFormes.clear();
    m_coucheFondSprites.clear();
    m_couchePremierPlanSprites.clear();
    m_tuilesSol.clear();
    m_tuilesPlateformes.clear();
    m_borduresPlateformes.clear();
    m_sourcesLumiere.clear();
    m_braises.clear();
    m_utiliserCielDegradeSecours = false;
    m_aSpritesEclairage = false;
}

const sf::Texture* DecorArene::chargerTextureDecor(const std::string& chemin) {
    const sf::Texture* tex = m_cacheSprites->obtenirTexture(chemin);
    if (tex != nullptr) {
        const_cast<sf::Texture*>(tex)->setSmooth(false);
    }
    return tex;
}

void DecorArene::construireCielDegradeSecours(float largeurMonde, float hauteurSol, sf::Color haut, sf::Color milieu, sf::Color horizon) {
    float hauteurHorizon = hauteurSol * 0.68f;
    m_cielDegradeSecours[0] = sf::Vertex(sf::Vector2f(0.0f, 0.0f), haut);
    m_cielDegradeSecours[1] = sf::Vertex(sf::Vector2f(largeurMonde, 0.0f), haut);
    m_cielDegradeSecours[2] = sf::Vertex(sf::Vector2f(largeurMonde, hauteurHorizon), milieu);
    m_cielDegradeSecours[3] = sf::Vertex(sf::Vector2f(0.0f, hauteurHorizon), milieu);

    m_cielDegradeSecours[4] = sf::Vertex(sf::Vector2f(0.0f, hauteurHorizon), milieu);
    m_cielDegradeSecours[5] = sf::Vertex(sf::Vector2f(largeurMonde, hauteurHorizon), milieu);
    m_cielDegradeSecours[6] = sf::Vertex(sf::Vector2f(largeurMonde, hauteurSol), horizon);
    m_cielDegradeSecours[7] = sf::Vertex(sf::Vector2f(0.0f, hauteurSol), horizon);
}

DefinitionNiveau DecorArene::creerDefinitionNiveauCaverneFantastique() {
    DefinitionNiveau def;
    def.typeArene = TypeArene::CaverneFantastique;
    def.id = "caverne_fantastique";
    def.nomAffichage = "Caverne Fantastique";
    def.positionSolY = AppConstants::POSITION_SOL_Y;
    // Zone centrale recentrée (+640 px) + 2 passerelles latérales dans les ailes gauche/droite
    def.plateformes = {
        sf::FloatRect(785.0f, 442.0f, 224.0f, 24.0f),
        sf::FloatRect(1551.0f, 442.0f, 224.0f, 24.0f),
        sf::FloatRect(1152.0f, 312.0f, 256.0f, 28.0f),
        sf::FloatRect(210.0f, 442.0f, 224.0f, 24.0f),
        sf::FloatRect(2126.0f, 442.0f, 224.0f, 24.0f)
    };
    def.teinteAmbiante = sf::Color::White;
    def.avecEclairageInterieur = true;
    return def;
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
        sf::FloatRect(780.0f, 440.0f, 256.0f, 28.0f),
        sf::FloatRect(1524.0f, 440.0f, 256.0f, 28.0f),
        sf::FloatRect(200.0f, 440.0f, 256.0f, 28.0f),
        sf::FloatRect(2104.0f, 440.0f, 256.0f, 28.0f)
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
    def.plateformes = {
        sf::FloatRect(750.0f, 445.0f, 224.0f, 28.0f),
        sf::FloatRect(1586.0f, 445.0f, 224.0f, 28.0f),
        sf::FloatRect(974.0f, 310.0f, 224.0f, 28.0f),
        sf::FloatRect(1362.0f, 310.0f, 224.0f, 28.0f),
        sf::FloatRect(210.0f, 445.0f, 224.0f, 28.0f),
        sf::FloatRect(2126.0f, 445.0f, 224.0f, 28.0f)
    };
    def.teinteAmbiante = sf::Color(195, 200, 225);
    def.avecEclairageInterieur = false;
    return def;
}

DefinitionNiveau DecorArene::creerDefinitionNiveauGouffreRocheux() {
    DefinitionNiveau def;
    def.typeArene = TypeArene::GouffreRocheux;
    def.id = "gouffre_rocheux";
    def.nomAffichage = "Gouffre Rocheux";
    def.positionSolY = AppConstants::POSITION_SOL_Y;
    // Zone centrale recentrée (+640 px) + 2 corniches latérales dans les ailes
    def.plateformes = {
        sf::FloatRect(790.0f, 442.0f, 224.0f, 28.0f),
        sf::FloatRect(1546.0f, 442.0f, 224.0f, 28.0f),
        sf::FloatRect(1152.0f, 312.0f, 256.0f, 24.0f),
        sf::FloatRect(220.0f, 442.0f, 224.0f, 28.0f),
        sf::FloatRect(2116.0f, 442.0f, 224.0f, 28.0f)
    };
    def.teinteAmbiante = sf::Color::White;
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
    if (typeArene == TypeArene::GouffreRocheux) {
        return chargerNiveau(creerDefinitionNiveauGouffreRocheux());
    }
    if (typeArene == TypeArene::CaverneFantastique) {
        return chargerNiveau(creerDefinitionNiveauCaverneFantastique());
    }
    return chargerNiveau(creerDefinitionNiveauCiteDefaut());
}

void DecorArene::assemblerCouchesArrierePlan(
    float largeurMonde,
    float hauteurSol,
    const sf::Texture* tex01,
    const sf::Texture* tex02,
    const sf::Texture* tex03,
    const sf::Texture* tex04,
    const sf::Texture* tex05)
{
    m_coucheFondSprites.clear();

    auto ajouterCoucheRepetee = [&](const sf::Texture* tex, sf::Color teinte, float decalageBasY) {
        if (!tex) {
            return;
        }
        sf::Vector2u sz = tex->getSize();
        if (sz.x == 0 || sz.y == 0) {
            return;
        }

        float echelle = hauteurSol / static_cast<float>(sz.y);
        float largeurTuile = static_cast<float>(sz.x) * echelle;
        float pas = std::max(1.0f, largeurTuile - 1.0f);
        int nbRepetitions = static_cast<int>(std::ceil(largeurMonde / pas)) + 1;

        for (int i = 0; i < nbRepetitions; ++i) {
            sf::Sprite spr(*tex);
            spr.setScale(echelle, echelle);
            spr.setPosition(
                std::round(static_cast<float>(i) * pas),
                std::round(decalageBasY)
            );
            spr.setColor(teinte);
            m_coucheFondSprites.push_back(spr);
        }
        };

    bool estCimes = (m_definitionCourante.typeArene == TypeArene::CimesRocheuses);
    ajouterCoucheRepetee(tex01, m_definitionCourante.teinteAmbiante, 0.0f);
    ajouterCoucheRepetee(tex02, estCimes ? sf::Color(205, 222, 248) : sf::Color(235, 225, 230), 0.0f);
    ajouterCoucheRepetee(tex03, estCimes ? sf::Color(220, 235, 255) : sf::Color(245, 238, 240), 0.0f);
    ajouterCoucheRepetee(tex04, estCimes ? sf::Color(195, 215, 235) : sf::Color(225, 230, 225), 4.0f);
    ajouterCoucheRepetee(tex05, estCimes ? sf::Color(185, 208, 228) : sf::Color(215, 225, 215), 8.0f);
}

bool DecorArene::chargerEclairageInterieur(float hauteurSol, bool modeCaverne) {
    auto chargerSequence4 = [this](std::array<const sf::Texture*, 4>& seq, const char* c0, const char* c1, const char* c2, const char* c3) -> bool {
        const char* chemins[4] = { c0, c1, c2, c3 };
        for (int i = 0; i < 4; ++i) {
            seq[i] = chargerTextureDecor(chemins[i]);
            if (!seq[i]) {
                return false;
            }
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

    if (!m_aSpritesEclairage) {
        return false;
    }

    if (modeCaverne) {
        const float posLanternesCaveX[5] = { 290.0f, 895.0f, 1280.0f, 1665.0f, 2270.0f };
        for (int i = 0; i < 5; ++i) {
            SourceLumiereDecor lanterne;
            lanterne.type = TypeEclairageDecor::LanterneSuspendue;
            lanterne.position = sf::Vector2f(posLanternesCaveX[i], 0.0f);
            lanterne.phase = 0.6f + static_cast<float>(i) * 1.5f;
            lanterne.echelle = 2.35f;
            m_sourcesLumiere.push_back(lanterne);
        }
    }
    else {
        const float posTorchesSolX[4] = { 360.0f, 1000.0f, 1560.0f, 2200.0f };
        for (int i = 0; i < 4; ++i) {
            SourceLumiereDecor tSol;
            tSol.type = TypeEclairageDecor::TorcheVerticale;
            tSol.position = sf::Vector2f(posTorchesSolX[i], hauteurSol);
            tSol.phase = 1.1f + static_cast<float>(i) * 1.9f;
            tSol.echelle = 2.6f;
            m_sourcesLumiere.push_back(tSol);
        }

        const float posLanternesX[5] = { 290.0f, 930.0f, 1280.0f, 1630.0f, 2270.0f };
        for (int i = 0; i < 5; ++i) {
            SourceLumiereDecor lanterne;
            lanterne.type = TypeEclairageDecor::LanterneSuspendue;
            lanterne.position = sf::Vector2f(posLanternesX[i], 0.0f);
            lanterne.phase = 0.8f + static_cast<float>(i) * 1.7f;
            lanterne.echelle = 2.4f;
            m_sourcesLumiere.push_back(lanterne);
        }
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

    return true;
}

bool DecorArene::construireSolEtPlateformesTuiles(float largeurMonde, float hauteurSol) {
    std::string cheminSol = m_definitionCourante.cheminTileSol.empty()
        ? std::string(AppConstants::CHEMIN_TILE_1)
        : m_definitionCourante.cheminTileSol;

    const sf::Texture* texTileSol = chargerTextureDecor(cheminSol);
    if (!texTileSol) {
        return false;
    }

    sf::Vector2u tailleTex = texTileSol->getSize();
    float largeurTuile = static_cast<float>(tailleTex.x) * AppConstants::ECHELLE_TUILES_DECOR;

    sf::Color teinteTuiles = sf::Color::White;
    sf::Color couleurSousSol(24, 23, 18);
    sf::Color couleurBordure(55, 42, 22);

    if (m_definitionCourante.typeArene == TypeArene::CrypteDonjon) {
        teinteTuiles = sf::Color(185, 190, 220);
        couleurSousSol = sf::Color(16, 16, 24);
        couleurBordure = sf::Color(48, 52, 78);
    }
    else if (m_definitionCourante.typeArene == TypeArene::CimesRocheuses) {
        teinteTuiles = sf::Color(200, 218, 238);
        couleurSousSol = sf::Color(20, 25, 34);
        couleurBordure = sf::Color(46, 58, 74);
    }
    else if (m_definitionCourante.typeArene == TypeArene::ForetSombre) {
        teinteTuiles = sf::Color(162, 165, 185);
        couleurSousSol = sf::Color(15, 15, 22);
        couleurBordure = sf::Color(44, 42, 58);
    }

    m_remblaiSousSol.setSize(sf::Vector2f(
        largeurMonde,
        static_cast<float>(AppConstants::HAUTEUR_FENETRE) - hauteurSol
    ));
    m_remblaiSousSol.setPosition(0.0f, hauteurSol);
    m_remblaiSousSol.setFillColor(couleurSousSol);

    int nbTuilesSol = static_cast<int>(std::ceil(largeurMonde / largeurTuile)) + 1;
    for (int i = 0; i < nbTuilesSol; ++i) {
        sf::Sprite tuile;
        tuile.setTexture(*texTileSol);
        tuile.setScale(AppConstants::ECHELLE_TUILES_DECOR, AppConstants::ECHELLE_TUILES_DECOR);
        tuile.setPosition(static_cast<float>(i) * largeurTuile, hauteurSol);
        tuile.setColor(teinteTuiles);
        m_tuilesSol.push_back(tuile);
    }

    for (std::size_t p = 0; p < m_plateformes.size(); ++p) {
        sf::FloatRect& plat = m_plateformes[p];
        int hauteurSlice = static_cast<int>(std::round(plat.height / AppConstants::ECHELLE_TUILES_DECOR));
        hauteurSlice = std::clamp(hauteurSlice, 1, static_cast<int>(tailleTex.y));

        int nbTuilesPlat = std::max(1, static_cast<int>(std::ceil(plat.width / largeurTuile)));
        for (int i = 0; i < nbTuilesPlat; ++i) {
            sf::Sprite tuile;
            tuile.setTexture(*texTileSol);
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

bool DecorArene::construireAreneCaverneFantastique(float largeurMonde, float hauteurSol) {
    const sf::Texture* texMain = chargerTextureDecor(AppConstants::DECOR_CAVE_MAIN_BUILD);
    const sf::Texture* texProps1 = chargerTextureDecor(AppConstants::DECOR_CAVE_PROPS1);
    const sf::Texture* texProps2 = chargerTextureDecor(AppConstants::DECOR_CAVE_PROPS2);

    if (!texMain || !texProps1 || !texProps2) {
        return false;
    }

    sf::Vector2u szMain = texMain->getSize();
    sf::Vector2u szP1 = texProps1->getSize();
    sf::Vector2u szP2 = texProps2->getSize();

    // 1. Fond caverneux profond + voûte rocheuse
    sf::RectangleShape fondGrotte(sf::Vector2f(largeurMonde, hauteurSol));
    fondGrotte.setPosition(0.0f, 0.0f);
    fondGrotte.setFillColor(sf::Color(12, 13, 20));
    m_elementsFondFormes.push_back(fondGrotte);

    sf::RectangleShape vouteGrotte(sf::Vector2f(largeurMonde, 34.0f));
    vouteGrotte.setPosition(0.0f, 0.0f);
    vouteGrotte.setFillColor(sf::Color(8, 9, 14));
    m_elementsFondFormes.push_back(vouteGrotte);

    // 2. Colonnes rocheuses modulaires en arrière-plan lointain (props1.png moitié basse)
    sf::IntRect rectColonne1(
        static_cast<int>(szP1.x * 0.025f),
        static_cast<int>(szP1.y * 0.515f),
        static_cast<int>(szP1.x * 0.135f),
        static_cast<int>(szP1.y * 0.480f)
    );
    sf::IntRect rectColonne2(
        static_cast<int>(szP1.x * 0.225f),
        static_cast<int>(szP1.y * 0.455f),
        static_cast<int>(szP1.x * 0.165f),
        static_cast<int>(szP1.y * 0.405f)
    );

    const float colsX[8] = { 175.0f, 475.0f, 815.0f, 1115.0f, 1445.0f, 1745.0f, 2085.0f, 2385.0f };
    for (int i = 0; i < 8; ++i) {
        const sf::IntRect& rCol = (i % 2 == 0) ? rectColonne1 : rectColonne2;
        sf::Sprite col(*texProps1, rCol);
        sf::FloatRect lb = col.getLocalBounds();
        col.setOrigin(lb.width * 0.5f, lb.height);
        float scaleY = (hauteurSol + 12.0f) / std::max(1.0f, lb.height);
        col.setScale(1.15f, scaleY);
        col.setPosition(colsX[i], hauteurSol);
        col.setColor(sf::Color(115, 120, 145, 195));
        m_coucheFondSprites.push_back(col);
    }

    // 3. Stalactites suspendues au plafond (props1.png rangée inversée du haut)
    sf::IntRect rectStalactiteA(
        static_cast<int>(szP1.x * 0.015f),
        static_cast<int>(szP1.y * 0.132f),
        static_cast<int>(szP1.x * 0.115f),
        static_cast<int>(szP1.y * 0.118f)
    );
    sf::IntRect rectStalactiteB(
        static_cast<int>(szP1.x * 0.545f),
        static_cast<int>(szP1.y * 0.132f),
        static_cast<int>(szP1.x * 0.095f),
        static_cast<int>(szP1.y * 0.095f)
    );
    const float stalX[9] = { 150.0f, 430.0f, 750.0f, 1005.0f, 1280.0f, 1555.0f, 1810.0f, 2130.0f, 2410.0f };
    for (int i = 0; i < 9; ++i) {
        const sf::IntRect& rStal = (i % 2 == 0) ? rectStalactiteA : rectStalactiteB;
        sf::Sprite stal(*texProps1, rStal);
        sf::FloatRect lb = stal.getLocalBounds();
        stal.setOrigin(lb.width * 0.5f, 0.0f);
        stal.setScale(1.25f, 1.25f);
        stal.setPosition(stalX[i], 24.0f);
        stal.setColor(sf::Color(150, 155, 180, 225));
        m_coucheFondSprites.push_back(stal);
    }

    // 4. Massifs rocheux moussus et arbres d'oasis souterraine au second plan (props2.png)
    sf::IntRect rectMassifMousse(
        static_cast<int>(szP2.x * 0.020f),
        static_cast<int>(szP2.y * 0.805f),
        static_cast<int>(szP2.x * 0.355f),
        static_cast<int>(szP2.y * 0.185f)
    );
    sf::IntRect rectGrandMassif(
        static_cast<int>(szP2.x * 0.420f),
        static_cast<int>(szP2.y * 0.720f),
        static_cast<int>(szP2.x * 0.565f),
        static_cast<int>(szP2.y * 0.270f)
    );
    sf::IntRect rectArbreOasis(
        static_cast<int>(szP2.x * 0.375f),
        static_cast<int>(szP2.y * 0.025f),
        static_cast<int>(szP2.x * 0.225f),
        static_cast<int>(szP2.y * 0.165f)
    );
    sf::IntRect rectBuissonOasis(
        static_cast<int>(szP2.x * 0.665f),
        static_cast<int>(szP2.y * 0.095f),
        static_cast<int>(szP2.x * 0.115f),
        static_cast<int>(szP2.y * 0.095f)
    );

    {
        sf::Sprite massifGauche(*texProps2, rectMassifMousse);
        sf::FloatRect lbG = massifGauche.getLocalBounds();
        massifGauche.setOrigin(lbG.width * 0.5f, lbG.height);
        massifGauche.setScale(1.15f, 1.15f);
        massifGauche.setPosition(870.0f, hauteurSol + 2.0f);
        massifGauche.setColor(sf::Color(155, 165, 175, 225));
        m_coucheFondSprites.push_back(massifGauche);

        sf::Sprite massifDroite(*texProps2, rectGrandMassif);
        sf::FloatRect lbD = massifDroite.getLocalBounds();
        massifDroite.setOrigin(lbD.width * 0.5f, lbD.height);
        massifDroite.setScale(0.95f, 0.95f);
        massifDroite.setPosition(1620.0f, hauteurSol + 2.0f);
        massifDroite.setColor(sf::Color(145, 150, 170, 220));
        m_coucheFondSprites.push_back(massifDroite);

        sf::Sprite arbre(*texProps2, rectArbreOasis);
        sf::FloatRect lbA = arbre.getLocalBounds();
        arbre.setOrigin(lbA.width * 0.5f, lbA.height);
        arbre.setScale(1.30f, 1.30f);
        arbre.setPosition(1280.0f, hauteurSol + 2.0f);
        arbre.setColor(sf::Color(150, 175, 165, 215));
        m_coucheFondSprites.push_back(arbre);

        const float buissonsX[5] = { 260.0f, 755.0f, 1165.0f, 1785.0f, 2300.0f };
        for (int i = 0; i < 5; ++i) {
            sf::Sprite buisson(*texProps2, rectBuissonOasis);
            sf::FloatRect lbB = buisson.getLocalBounds();
            buisson.setOrigin(lbB.width * 0.5f, lbB.height);
            buisson.setScale(1.25f, 1.25f);
            buisson.setPosition(buissonsX[i], hauteurSol + 2.0f);
            buisson.setColor(sf::Color(165, 190, 175, 235));
            m_couchePremierPlanSprites.push_back(buisson);
        }
    }

    // 5. Découpes sur mainlev_build.png : sol rocheux sombre, sous-sol, passerelle bois et corniche pierre
    sf::IntRect rectSolRocheCave(
        static_cast<int>(szMain.x * 0.145f),
        static_cast<int>(szMain.y * 0.278f),
        static_cast<int>(szMain.x * 0.088f),
        static_cast<int>(szMain.y * 0.032f)
    );
    sf::IntRect rectSousSolCave(
        static_cast<int>(szMain.x * 0.215f),
        static_cast<int>(szMain.y * 0.715f),
        static_cast<int>(szMain.x * 0.098f),
        static_cast<int>(szMain.y * 0.068f)
    );
    sf::IntRect rectPasserelleBois(
        static_cast<int>(szMain.x * 0.732f),
        static_cast<int>(szMain.y * 0.015f),
        static_cast<int>(szMain.x * 0.182f),
        static_cast<int>(szMain.y * 0.022f)
    );
    sf::IntRect rectCornicheCave(
        static_cast<int>(szMain.x * 0.015f),
        static_cast<int>(szMain.y * 0.232f),
        static_cast<int>(szMain.x * 0.052f),
        static_cast<int>(szMain.y * 0.032f)
    );

    const float echelleSol = 2.1f;

    m_remblaiSousSol.setSize(sf::Vector2f(
        largeurMonde,
        static_cast<float>(AppConstants::HAUTEUR_FENETRE) - hauteurSol
    ));
    m_remblaiSousSol.setPosition(0.0f, hauteurSol);
    m_remblaiSousSol.setFillColor(sf::Color(14, 13, 18));

    float largSousSol = static_cast<float>(rectSousSolCave.width) * echelleSol;
    if (largSousSol > 8.0f) {
        int nbSousSol = static_cast<int>(std::ceil(largeurMonde / largSousSol)) + 1;
        for (int i = 0; i < nbSousSol; ++i) {
            sf::Sprite sousSol(*texMain, rectSousSolCave);
            sousSol.setScale(echelleSol, 2.1f);
            sousSol.setPosition(static_cast<float>(i) * largSousSol, hauteurSol + 30.0f);
            sousSol.setColor(sf::Color(175, 170, 190));
            m_tuilesSol.push_back(sousSol);
        }
    }

    float largTuileSol = static_cast<float>(rectSolRocheCave.width) * echelleSol;
    if (largTuileSol > 8.0f) {
        int nbTuilesSol = static_cast<int>(std::ceil(largeurMonde / largTuileSol)) + 1;
        for (int i = 0; i < nbTuilesSol; ++i) {
            sf::Sprite tuile(*texMain, rectSolRocheCave);
            tuile.setScale(echelleSol, echelleSol);
            tuile.setPosition(static_cast<float>(i) * largTuileSol, hauteurSol);
            tuile.setColor(sf::Color(210, 215, 235));
            m_tuilesSol.push_back(tuile);
        }
    }

    // 6. Assemblage des plateformes :
    // - Plateformes latérales (p != 2) : passerelles en bois de mine
    // - Plateforme 2 (haute centrale) : corniche rocheuse suspendue
    for (std::size_t p = 0; p < m_plateformes.size(); ++p) {
        sf::FloatRect& plat = m_plateformes[p];

        if (p != 2) {
            float largSeg = static_cast<float>(rectPasserelleBois.width) * 1.25f;
            int nbSeg = std::max(1, static_cast<int>(std::round(plat.width / std::max(16.0f, largSeg))));
            plat.width = static_cast<float>(nbSeg) * largSeg;
            plat.height = std::max(18.0f, static_cast<float>(rectPasserelleBois.height) * 1.25f);

            for (int i = 0; i < nbSeg; ++i) {
                sf::Sprite passerelle(*texMain, rectPasserelleBois);
                passerelle.setScale(1.25f, 1.25f);
                passerelle.setPosition(
                    plat.left + static_cast<float>(i) * largSeg,
                    plat.top
                );
                m_tuilesPlateformes.push_back(passerelle);
            }
        }
        else {
            float largSeg = static_cast<float>(rectCornicheCave.width) * 1.9f;
            int nbSeg = std::max(1, static_cast<int>(std::round(plat.width / std::max(16.0f, largSeg))));
            plat.width = static_cast<float>(nbSeg) * largSeg;
            plat.height = std::max(22.0f, static_cast<float>(rectCornicheCave.height) * 1.6f);

            for (int i = 0; i < nbSeg; ++i) {
                sf::Sprite corniche(*texMain, rectCornicheCave);
                corniche.setScale(1.9f, 1.6f);
                corniche.setPosition(
                    plat.left + static_cast<float>(i) * largSeg,
                    plat.top
                );
                m_tuilesPlateformes.push_back(corniche);
            }
        }
    }

    return true;
}

void DecorArene::construireFondCrypteDonjon(float largeurMonde, float hauteurSol) {
    sf::RectangleShape fondCrypte(sf::Vector2f(largeurMonde, hauteurSol));
    fondCrypte.setPosition(0.0f, 0.0f);
    fondCrypte.setFillColor(sf::Color(15, 14, 22));
    m_elementsFondFormes.push_back(fondCrypte);

    sf::RectangleShape vouteHaute(sf::Vector2f(largeurMonde, 38.0f));
    vouteHaute.setPosition(0.0f, 0.0f);
    vouteHaute.setFillColor(sf::Color(10, 10, 16));
    m_elementsFondFormes.push_back(vouteHaute);

    const sf::Texture* texBuild = chargerTextureDecor(AppConstants::DECOR_MAIN_LEV_BUILD);
    const sf::Texture* texDecor = chargerTextureDecor(AppConstants::DECOR_OTHER_DECORATIVE);

    if (texBuild) {
        sf::Vector2u szB = texBuild->getSize();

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
            int nbCols = static_cast<int>(std::ceil(largeurMonde / largBrique)) + 1;
            int nbLignes = static_cast<int>(std::ceil(hauteurSol / hautBrique)) + 1;
            for (int r = 0; r < nbLignes; ++r) {
                for (int c = 0; c < nbCols; ++c) {
                    sf::Sprite brique(*texBuild, rectMurBriques);
                    brique.setScale(echelleBrique, echelleBrique);
                    brique.setPosition(static_cast<float>(c) * largBrique, static_cast<float>(r) * hautBrique);
                    brique.setColor(sf::Color(150, 145, 175, 225));
                    m_coucheFondSprites.push_back(brique);
                }
            }
        }

        const float posArchesX[6] = { 290.0f, 640.0f, 930.0f, 1280.0f, 1630.0f, 2270.0f };
        for (int i = 0; i < 6; ++i) {
            sf::Sprite arche(*texBuild, rectFenetresArches);
            sf::FloatRect lb = arche.getLocalBounds();
            arche.setOrigin(lb.width * 0.5f, 0.0f);
            arche.setScale(2.35f, 2.35f);
            arche.setPosition(posArchesX[i], 96.0f);
            arche.setColor(sf::Color(185, 190, 225, 235));
            m_coucheFondSprites.push_back(arche);
        }

        const float posColonnesX[8] = { 130.0f, 465.0f, 770.0f, 1105.0f, 1455.0f, 1790.0f, 2095.0f, 2430.0f };
        for (int i = 0; i < 8; ++i) {
            float hautPilier = static_cast<float>(rectPilierPierre.height) * 2.5f;
            if (hautPilier > 10.0f) {
                int nbSegments = static_cast<int>(std::ceil(hauteurSol / hautPilier));
                for (int s = 0; s < nbSegments; ++s) {
                    sf::Sprite pilier(*texBuild, rectPilierPierre);
                    sf::FloatRect lb = pilier.getLocalBounds();
                    pilier.setOrigin(lb.width * 0.5f, 0.0f);
                    pilier.setScale(2.5f, 2.5f);
                    pilier.setPosition(posColonnesX[i], static_cast<float>(s) * hautPilier);
                    pilier.setColor(sf::Color(185, 180, 210));
                    m_coucheFondSprites.push_back(pilier);
                }
            }
        }
    }

    if (texDecor) {
        sf::Vector2u szD = texDecor->getSize();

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

        const float posBannieresX[4] = { 465.0f, 1105.0f, 1455.0f, 2095.0f };
        for (int i = 0; i < 4; ++i) {
            sf::Sprite banniere(*texDecor, rectBannierePourpre);
            sf::FloatRect lb = banniere.getLocalBounds();
            banniere.setOrigin(lb.width * 0.5f, 0.0f);
            banniere.setScale(2.2f, 2.2f);
            banniere.setPosition(posBannieresX[i], 28.0f);
            banniere.setColor(sf::Color(215, 200, 225, 235));
            m_coucheFondSprites.push_back(banniere);
        }

        {
            sf::Sprite etagere(*texDecor, rectEtagereAlchimie);
            sf::FloatRect lb = etagere.getLocalBounds();
            etagere.setOrigin(lb.width * 0.5f, lb.height);
            etagere.setScale(2.15f, 2.15f);
            etagere.setPosition(1685.0f, hauteurSol);
            etagere.setColor(sf::Color(200, 195, 215));
            m_coucheFondSprites.push_back(etagere);
        }

        {
            sf::Sprite ratelier(*texDecor, rectRatelierArmes);
            sf::FloatRect lb = ratelier.getLocalBounds();
            ratelier.setOrigin(lb.width * 0.5f, lb.height);
            ratelier.setScale(2.15f, 2.15f);
            ratelier.setPosition(875.0f, hauteurSol);
            ratelier.setColor(sf::Color(200, 195, 215));
            m_coucheFondSprites.push_back(ratelier);
        }
    }
}

void DecorArene::construireFondForetSombre(float largeurMonde, float hauteurSol) {
    const sf::Texture* texLune = chargerTextureDecor(AppConstants::DECOR_FORET_BG);
    if (!texLune) {
        m_utiliserCielDegradeSecours = true;
        construireCielDegradeSecours(largeurMonde, hauteurSol, sf::Color(14, 15, 24), sf::Color(28, 27, 36), sf::Color(48, 44, 48));
        return;
    }

    const char* cheminsArbres[5] = {
        AppConstants::DECOR_FORET_TREE1,
        AppConstants::DECOR_FORET_TREE2,
        AppConstants::DECOR_FORET_TREE3,
        AppConstants::DECOR_FORET_TREE4,
        AppConstants::DECOR_FORET_TREE5
    };

    std::array<const sf::Texture*, 5> texArbres{ nullptr, nullptr, nullptr, nullptr, nullptr };
    for (int i = 0; i < 5; ++i) {
        texArbres[i] = chargerTextureDecor(cheminsArbres[i]);
        if (!texArbres[i]) {
            m_utiliserCielDegradeSecours = true;
            construireCielDegradeSecours(largeurMonde, hauteurSol, sf::Color(14, 15, 24), sf::Color(28, 27, 36), sf::Color(48, 44, 48));
            return;
        }
    }

    sf::Vector2u szBg = texLune->getSize();
    if (szBg.x > 0 && szBg.y > 0) {
        float scaleX = largeurMonde / static_cast<float>(szBg.x);
        float scaleY = hauteurSol / static_cast<float>(szBg.y);
        sf::Sprite ciel(*texLune);
        ciel.setScale(scaleX, scaleY);
        ciel.setPosition(0.0f, 0.0f);
        m_coucheFondSprites.push_back(ciel);
    }

    auto ajouterPlanArbres = [&](const sf::Texture* tex, float hauteurCible, float offsetBasY, sf::Color teinte) {
        if (!tex) {
            return;
        }
        sf::Vector2u sz = tex->getSize();
        if (sz.x == 0 || sz.y == 0) {
            return;
        }
        float echelle = hauteurCible / static_cast<float>(sz.y);
        float largeurBande = static_cast<float>(sz.x) * echelle;
        int nbRep = static_cast<int>(std::ceil(largeurMonde / largeurBande)) + 1;

        for (int i = 0; i < nbRep; ++i) {
            sf::Sprite spr(*tex);
            spr.setOrigin(0.0f, static_cast<float>(sz.y));
            spr.setScale(echelle, echelle);
            spr.setPosition(
                std::round(static_cast<float>(i) * largeurBande),
                std::round(hauteurSol + offsetBasY)
            );
            spr.setColor(teinte);
            m_coucheFondSprites.push_back(spr);
        }
        };

    ajouterPlanArbres(texArbres[0], 245.0f, 4.0f, sf::Color(88, 92, 118, 215));
    ajouterPlanArbres(texArbres[1], 295.0f, 5.0f, sf::Color(72, 74, 98, 230));
    ajouterPlanArbres(texArbres[2], 325.0f, 6.0f, sf::Color(56, 56, 76, 240));
    ajouterPlanArbres(texArbres[3], 355.0f, 7.0f, sf::Color(40, 38, 52, 248));
    ajouterPlanArbres(texArbres[4], 385.0f, 8.0f, sf::Color(26, 24, 34, 255));
}

bool DecorArene::construireAreneGouffreRocheux(float largeurMonde, float hauteurSol) {
    const sf::Texture* texBg[3] = {
        chargerTextureDecor(AppConstants::DECOR_ROCKY_BG1),
        chargerTextureDecor(AppConstants::DECOR_ROCKY_BG2),
        chargerTextureDecor(AppConstants::DECOR_ROCKY_BG3)
    };
    if (!texBg[0] || !texBg[1] || !texBg[2]) {
        return false;
    }

    const sf::Texture* texMain = chargerTextureDecor(AppConstants::DECOR_ROCKY_MAIN_BUILD);
    const sf::Texture* texOther = chargerTextureDecor(AppConstants::DECOR_ROCKY_OTHER_BUILD);
    if (!texMain || !texOther) {
        return false;
    }

    // 1. Arrière-plan 3 plans (ciel brumeux -> pitons lointains -> falaises sombres)
    auto ajouterCoucheBgRocky = [&](const sf::Texture* tex, sf::Color teinte, float offsetBasY) {
        sf::Vector2u sz = tex->getSize();
        if (sz.x == 0 || sz.y == 0) {
            return;
        }
        float echelle = hauteurSol / static_cast<float>(sz.y);
        float largeurBande = static_cast<float>(sz.x) * echelle;
        int nbRep = static_cast<int>(std::ceil(largeurMonde / largeurBande)) + 1;
        for (int i = 0; i < nbRep; ++i) {
            sf::Sprite spr(*tex);
            spr.setScale(echelle, echelle);
            spr.setPosition(std::round(static_cast<float>(i) * largeurBande), std::round(offsetBasY));
            spr.setColor(teinte);
            m_coucheFondSprites.push_back(spr);
        }
        };

    ajouterCoucheBgRocky(texBg[0], sf::Color(225, 235, 232), 0.0f);
    ajouterCoucheBgRocky(texBg[1], sf::Color(215, 228, 224), 0.0f);
    ajouterCoucheBgRocky(texBg[2], sf::Color(225, 222, 228), 6.0f);

    // Découpes sur grille 16x16 de main_lev_build.png (1024x1024)
    const sf::IntRect rectSolRoche(112, 32, 256, 32);
    const sf::IntRect rectSousSolRoche(144, 64, 192, 64);
    const sf::IntRect rectCornicheRoche(496, 32, 80, 16);
    const sf::IntRect rectPontBois(624, 48, 96, 64);
    const sf::IntRect rectHerbeSeche(624, 256, 48, 16);
    const sf::IntRect rectCristauxBleus(320, 0, 32, 16);

    const float echelleRoche = 2.0f;

    // 2. Remblai minéral texturé sous le plancher jusqu'en bas de l'écran
    m_remblaiSousSol.setSize(sf::Vector2f(
        largeurMonde,
        static_cast<float>(AppConstants::HAUTEUR_FENETRE) - hauteurSol
    ));
    m_remblaiSousSol.setPosition(0.0f, hauteurSol);
    m_remblaiSousSol.setFillColor(sf::Color(11, 13, 18));

    float largSousSol = static_cast<float>(rectSousSolRoche.width) * echelleRoche;
    int nbSousSol = static_cast<int>(std::ceil(largeurMonde / largSousSol)) + 1;
    for (int i = 0; i < nbSousSol; ++i) {
        sf::Sprite sousSol(*texMain, rectSousSolRoche);
        sousSol.setScale(echelleRoche, 2.2f);
        sousSol.setPosition(static_cast<float>(i) * largSousSol, hauteurSol + 32.0f);
        m_tuilesSol.push_back(sousSol);
    }

    // 3. Plancher rocheux pleine largeur à Y = hauteurSol (sans murs latéraux gauche ni droit)
    float largTuileSol = static_cast<float>(rectSolRoche.width) * echelleRoche;
    int nbTuilesSol = static_cast<int>(std::ceil(largeurMonde / largTuileSol)) + 1;
    for (int i = 0; i < nbTuilesSol; ++i) {
        sf::Sprite tuile(*texMain, rectSolRoche);
        tuile.setScale(echelleRoche, echelleRoche);
        tuile.setPosition(static_cast<float>(i) * largTuileSol, hauteurSol);
        m_tuilesSol.push_back(tuile);
    }

    // 4. Stalactites en voûte et arbustes issus de other_lev_build.png (sans éperons muraux latéraux)
    const sf::IntRect rectStalactite1(112, 16, 96, 64);
    const sf::IntRect rectStalactite2(224, 16, 64, 64);
    const sf::IntRect rectStalactite3(352, 16, 64, 64);
    const sf::IntRect rectArbusteNoir(48, 368, 80, 112);

    {
        const float stalX[8] = { 210.0f, 520.0f, 850.0f, 1110.0f, 1390.0f, 1650.0f, 2040.0f, 2350.0f };
        const sf::IntRect stalRects[8] = {
            rectStalactite1, rectStalactite2, rectStalactite3, rectStalactite1,
            rectStalactite2, rectStalactite3, rectStalactite1, rectStalactite2
        };
        for (int i = 0; i < 8; ++i) {
            sf::Sprite stal(*texOther, stalRects[i]);
            stal.setScale(1.9f, 1.9f);
            stal.setPosition(stalX[i], 76.0f);
            stal.setColor(sf::Color(185, 195, 205, 235));
            m_coucheFondSprites.push_back(stal);
        }

        const float arbustesX[4] = { 140.0f, 732.0f, 1750.0f, 2420.0f };
        for (int i = 0; i < 4; ++i) {
            sf::Sprite arb(*texOther, rectArbusteNoir);
            arb.setOrigin(40.0f, 112.0f);
            arb.setScale(1.45f, 1.45f);
            arb.setPosition(arbustesX[i], hauteurSol + 4.0f);
            arb.setColor(sf::Color(165, 175, 180, 225));
            m_coucheFondSprites.push_back(arb);
        }
    }

    // Touffes d'herbe sèche et éclats de cristaux posés sur le plancher rocheux
    const float herbesX[9] = { 180.0f, 480.0f, 820.0f, 1060.0f, 1280.0f, 1500.0f, 1700.0f, 2080.0f, 2380.0f };
    for (int i = 0; i < 9; ++i) {
        sf::Sprite herbe(*texMain, rectHerbeSeche);
        herbe.setOrigin(24.0f, 16.0f);
        herbe.setScale(2.0f, 2.0f);
        herbe.setPosition(herbesX[i], hauteurSol + 2.0f);
        m_couchePremierPlanSprites.push_back(herbe);
    }

    const float cristauxX[5] = { 320.0f, 955.0f, 1395.0f, 1620.0f, 2240.0f };
    for (int i = 0; i < 5; ++i) {
        sf::Sprite cristal(*texMain, rectCristauxBleus);
        cristal.setOrigin(16.0f, 16.0f);
        cristal.setScale(2.0f, 2.0f);
        cristal.setPosition(cristauxX[i], hauteurSol + 2.0f);
        m_couchePremierPlanSprites.push_back(cristal);
    }

    // 5. Assemblage des plateformes du Gouffre Rocheux :
    // - Plateformes latérales (p != 2) : corniches rocheuses
    // - Plateforme 2 (haute centrale) : pont suspendu en bois avec rambarde
    for (std::size_t p = 0; p < m_plateformes.size(); ++p) {
        sf::FloatRect& plat = m_plateformes[p];

        if (p == 2) {
            float largSeg = static_cast<float>(rectPontBois.width) * 1.35f;
            int nbSeg = std::max(1, static_cast<int>(std::round(plat.width / largSeg)));
            plat.width = static_cast<float>(nbSeg) * largSeg;
            plat.height = 22.0f;

            for (int i = 0; i < nbSeg; ++i) {
                sf::Sprite pont(*texMain, rectPontBois);
                pont.setScale(1.35f, 1.35f);
                pont.setPosition(
                    plat.left + static_cast<float>(i) * largSeg,
                    plat.top - 48.0f * 1.35f
                );
                m_tuilesPlateformes.push_back(pont);
            }
        }
        else {
            float largTuilePlat = static_cast<float>(rectCornicheRoche.width) * echelleRoche;
            int nbTuilesPlat = std::max(1, static_cast<int>(std::round(plat.width / largTuilePlat)));
            plat.width = static_cast<float>(nbTuilesPlat) * largTuilePlat;
            plat.height = static_cast<float>(rectCornicheRoche.height) * echelleRoche;

            for (int i = 0; i < nbTuilesPlat; ++i) {
                sf::Sprite corniche(*texMain, rectCornicheRoche);
                corniche.setScale(echelleRoche, echelleRoche);
                corniche.setPosition(
                    plat.left + static_cast<float>(i) * largTuilePlat,
                    plat.top
                );
                m_tuilesPlateformes.push_back(corniche);
            }
        }
    }

    return true;
}

bool DecorArene::construireArene(float largeurMonde, float hauteurSol) {
    if (m_definitionCourante.typeArene == TypeArene::GouffreRocheux) {
        return construireAreneGouffreRocheux(largeurMonde, hauteurSol);
    }

    if (m_definitionCourante.typeArene == TypeArene::CaverneFantastique) {
        if (!construireAreneCaverneFantastique(largeurMonde, hauteurSol)) {
            return false;
        }
        if (m_definitionCourante.avecEclairageInterieur) {
            chargerEclairageInterieur(hauteurSol, true);
        }
        return true;
    }

    if (m_definitionCourante.typeArene == TypeArene::CrypteDonjon) {
        construireFondCrypteDonjon(largeurMonde, hauteurSol);
    }
    else if (m_definitionCourante.typeArene == TypeArene::ForetSombre) {
        construireFondForetSombre(largeurMonde, hauteurSol);
    }
    else {
        const sf::Texture* texBg01 = chargerTextureDecor(m_definitionCourante.cheminBg01);
        const sf::Texture* texBg02 = chargerTextureDecor(m_definitionCourante.cheminBg02);
        const sf::Texture* texBg03 = chargerTextureDecor(m_definitionCourante.cheminBg03);
        const sf::Texture* texBg04 = chargerTextureDecor(m_definitionCourante.cheminBg04);
        const sf::Texture* texBg05 = chargerTextureDecor(m_definitionCourante.cheminBg05);

        if (texBg01 && texBg02 && texBg03 && texBg04 && texBg05) {
            assemblerCouchesArrierePlan(largeurMonde, hauteurSol, texBg01, texBg02, texBg03, texBg04, texBg05);
        }
        else {
            m_utiliserCielDegradeSecours = true;
            construireCielDegradeSecours(largeurMonde, hauteurSol, sf::Color(12, 14, 24), sf::Color(22, 20, 32), sf::Color(42, 25, 22));
        }
    }

    if (m_definitionCourante.avecEclairageInterieur) {
        chargerEclairageInterieur(hauteurSol, false);
    }

    return construireSolEtPlateformesTuiles(largeurMonde, hauteurSol);
}

bool DecorArene::chargerNiveau(const DefinitionNiveau& definition) {
    m_definitionCourante = definition;
    m_plateformes = definition.plateformes;

    const float largeurMonde = static_cast<float>(AppConstants::LARGEUR_MONDE);
    const float hauteurSol = definition.positionSolY;

    reinitialiserCouches();
    return construireArene(largeurMonde, hauteurSol);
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

void DecorArene::dessiner(sf::RenderTarget& cible, bool afficherHitboxes) const {
    if (m_utiliserCielDegradeSecours) {
        cible.draw(m_cielDegradeSecours);
    }
    else {
        for (const auto& forme : m_elementsFondFormes) {
            cible.draw(forme);
        }
        for (const auto& spr : m_coucheFondSprites) {
            cible.draw(spr);
        }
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
                texFrame = m_framesLanterne[frameIdx];
                origine = sf::Vector2f(static_cast<float>(texFrame->getSize().x) * 0.5f, 0.0f);
                break;
            case TypeEclairageDecor::TorcheMuraleGauche:
                texFrame = m_framesTorcheB[frameIdx];
                origine = sf::Vector2f(0.0f, static_cast<float>(texFrame->getSize().y) * 0.65f);
                break;
            case TypeEclairageDecor::TorcheMuraleDroite:
                texFrame = m_framesTorcheA[frameIdx];
                origine = sf::Vector2f(static_cast<float>(texFrame->getSize().x), static_cast<float>(texFrame->getSize().y) * 0.65f);
                break;
            case TypeEclairageDecor::TorcheVerticale:
            default:
                texFrame = m_framesTorcheC[frameIdx];
                origine = sf::Vector2f(static_cast<float>(texFrame->getSize().x) * 0.5f, static_cast<float>(texFrame->getSize().y));
                break;
            }

            sf::Sprite spr(*texFrame);
            spr.setOrigin(origine);
            spr.setScale(src.echelle, src.echelle);
            spr.setPosition(std::round(src.position.x), std::round(src.position.y));
            cible.draw(spr);
        }

        for (const auto& braise : m_braises) {
            float ratio = std::clamp(braise.tempsVie / braise.dureeVie, 0.0f, 1.0f);
            sf::Uint8 alpha = static_cast<sf::Uint8>(210.0f * ratio);
            sf::RectangleShape pointBraise(sf::Vector2f(3.0f, 3.0f));
            pointBraise.setPosition(braise.position);
            pointBraise.setFillColor(sf::Color(255, 195, 95, alpha));
            cible.draw(pointBraise);
        }
    }

    cible.draw(m_remblaiSousSol);

    for (const auto& tuile : m_tuilesSol) {
        cible.draw(tuile);
    }

    for (const auto& spr : m_couchePremierPlanSprites) {
        cible.draw(spr);
    }

    for (const auto& tuile : m_tuilesPlateformes) {
        cible.draw(tuile);
    }
    for (const auto& bordure : m_borduresPlateformes) {
        cible.draw(bordure);
    }

    if (afficherHitboxes) {
        for (const auto& plat : m_plateformes) {
            sf::RectangleShape rectPlat(sf::Vector2f(plat.width, plat.height));
            rectPlat.setPosition(plat.left, plat.top);
            rectPlat.setFillColor(sf::Color(255, 200, 50, 45));
            rectPlat.setOutlineThickness(1.5f);
            rectPlat.setOutlineColor(sf::Color(255, 200, 50));
            cible.draw(rectPlat);
        }
    }
}