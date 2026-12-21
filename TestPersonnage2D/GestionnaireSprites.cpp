#include "GestionnaireSprites.h"
#include "AppConstants.h"
#include "Projectile.h"
#include <algorithm>
#include <iostream>

const sf::Texture* GestionnaireSprites::obtenirTexture(const std::string& chemin) {
    if (chemin.empty()) {
        return nullptr;
    }

    auto it = m_cacheTextures.find(chemin);
    if (it != m_cacheTextures.end()) {
        return it->second.get();
    }

    auto texture = std::make_unique<sf::Texture>();
    if (!texture->loadFromFile(chemin)) {
        std::cerr << "[GestionnaireSprites] Impossible de charger : " << chemin << std::endl;
        return nullptr;
    }

    const sf::Texture* ptr = texture.get();
    m_cacheTextures.emplace(chemin, std::move(texture));
    return ptr;
}

void GestionnaireSprites::prechargerTexture(const std::string& chemin) {
    obtenirTexture(chemin);
}

void GestionnaireSprites::viderCache() {
    m_cacheTextures.clear();
}

DefinitionSpriteIdleMinion GestionnaireSprites::getDefinitionIdleMinion(TypeMinionAssignation type) {
    DefinitionSpriteIdleMinion def;

    switch (type) {
    case TypeMinionAssignation::ChauveSouris:
        def.mode = ModeChargementSprite::PlancheHorizontale;
        def.chemin = AppConstants::CHEMIN_BAT_FLY;
        def.nbPlans = AppConstants::NB_PLANS_BAT_FLY;
        def.dureePlan = AppConstants::DUREE_PLAN_BAT_FLY;
        def.echellePortrait = 1.45f;
        def.decalageYPortrait = -8.0f;
        break;

    case TypeMinionAssignation::Slime:
        def.mode = ModeChargementSprite::PlancheHorizontale;
        def.chemin = AppConstants::CHEMIN_SLIME_IDLE;
        def.nbPlans = AppConstants::NB_PLANS_SLIME_IDLE;
        def.dureePlan = AppConstants::DUREE_PLAN_SLIME_IDLE;
        def.echellePortrait = 1.20f;
        def.decalageYPortrait = -12.0f;
        break;

    case TypeMinionAssignation::Rat:
        def.mode = ModeChargementSprite::PlancheHorizontale;
        def.chemin = AppConstants::CHEMIN_RAT_IDLE;
        def.nbPlans = AppConstants::NB_PLANS_RAT_IDLE;
        def.dureePlan = AppConstants::DUREE_PLAN_RAT_IDLE;
        def.echellePortrait = 1.25f;
        def.decalageYPortrait = -6.0f;
        break;

    case TypeMinionAssignation::Mimic:
        def.mode = ModeChargementSprite::PlancheHorizontale;
        def.chemin = AppConstants::CHEMIN_MIMIC_IDLE_TRANSFORMED;
        def.nbPlans = AppConstants::NB_PLANS_MIMIC_IDLE_TRANSFORMED;
        def.dureePlan = AppConstants::DUREE_PLAN_MIMIC_IDLE_TRANSFORMED;
        def.echellePortrait = 1.35f;
        def.decalageYPortrait = -6.0f;
        break;

    case TypeMinionAssignation::Squelette:
        def.mode = ModeChargementSprite::PlancheHorizontale;
        def.chemin = AppConstants::CHEMIN_SQUELETTE_IDLE;
        def.nbPlans = AppConstants::NB_PLANS_SQUELETTE_IDLE;
        def.dureePlan = AppConstants::DUREE_PLAN_SQUELETTE_IDLE;
        def.echellePortrait = 1.50f;
        def.decalageYPortrait = 0.0f;
        break;

    case TypeMinionAssignation::Undead:
        def.mode = ModeChargementSprite::LigneGrille;
        def.chemin = AppConstants::CHEMIN_UNDEAD_SHEET;
        def.colonnes = AppConstants::COLONNES_UNDEAD_SHEET;
        def.lignes = AppConstants::LIGNES_UNDEAD_SHEET;
        def.ligneCible = AppConstants::LIGNE_UNDEAD_IDLE;
        def.nbPlans = AppConstants::NB_PLANS_UNDEAD_IDLE;
        def.dureePlan = AppConstants::DUREE_PLAN_UNDEAD_IDLE;
        def.echellePortrait = 1.35f;
        def.decalageYPortrait = 0.0f;
        break;

    case TypeMinionAssignation::FireDemon:
        def.mode = ModeChargementSprite::SequenceNumerotee;
        def.chemin = AppConstants::CHEMIN_FIRE_DEMON_IDLE;
        def.nbPlans = AppConstants::NB_PLANS_FIRE_DEMON_IDLE;
        def.indexDepartSequence = 1;
        def.nbChiffresSequence = 3;
        def.dureePlan = AppConstants::DUREE_PLAN_FIRE_DEMON_IDLE;
        def.echellePortrait = 0.72f;
        def.decalageYPortrait = 0.0f;
        def.regardeGaucheParDefaut = true;
        break;

    case TypeMinionAssignation::LittleWorm:
        def.mode = ModeChargementSprite::LigneGrille;
        def.chemin = "assets/Monsters/LittleWorm/Worm Sprite Sheet - Right.png";
        def.colonnes = 8;
        def.lignes = 8;
        def.ligneCible = 0;
        def.nbPlans = 8;
        def.dureePlan = 0.12f;
        def.echellePortrait = 1.75f;
        def.decalageYPortrait = -10.0f;
        break;

    case TypeMinionAssignation::Minotaure:
        def.mode = ModeChargementSprite::LigneGrille;
        def.chemin = "assets/Monsters/Minotaure/minotaur_288x160_SpriteSheet.png";
        def.colonnes = 16;
        def.lignes = 3;
        def.ligneCible = 0;
        def.nbPlans = 16;
        def.dureePlan = 0.08f;
        def.echellePortrait = 0.56f;
        def.decalageYPortrait = 0.0f;
        def.regardeGaucheParDefaut = true;
        break;

    default:
        break;
    }

    return def;
}

bool GestionnaireSprites::chargerAnimationIdleMinion(Animation& anim, TypeMinionAssignation type) {
    const DefinitionSpriteIdleMinion def = getDefinitionIdleMinion(type);
    if (def.chemin.empty()) {
        return false;
    }

    switch (def.mode) {
    case ModeChargementSprite::PlancheHorizontale:
        return anim.chargerPlanche(def.chemin, def.nbPlans, def.dureePlan, true);
    case ModeChargementSprite::LigneGrille:
        return anim.chargerLigneGrille(def.chemin, def.colonnes, def.lignes, def.ligneCible, def.nbPlans, def.dureePlan, true);
    case ModeChargementSprite::SequenceNumerotee:
        return anim.chargerSequenceNumerotee(
            def.chemin,
            def.nbPlans,
            def.indexDepartSequence,
            def.nbChiffresSequence,
            def.dureePlan,
            true
        );
    default:
        return false;
    }
}

sf::Vector2f GestionnaireSprites::mesurerCentreRectangle(const sf::Image& img, const sf::IntRect& rect) {
    if (rect.width <= 0 || rect.height <= 0) {
        return sf::Vector2f(128.0f, 64.0f);
    }

    unsigned int debutX = static_cast<unsigned int>(std::max(0, rect.left));
    unsigned int debutY = static_cast<unsigned int>(std::max(0, rect.top));
    unsigned int finX = std::min(img.getSize().x, debutX + static_cast<unsigned int>(rect.width));
    unsigned int finY = std::min(img.getSize().y, debutY + static_cast<unsigned int>(rect.height));

    unsigned int minLocalX = static_cast<unsigned int>(rect.width);
    unsigned int maxLocalX = 0;
    unsigned int minLocalY = static_cast<unsigned int>(rect.height);
    unsigned int maxLocalY = 0;
    bool trouve = false;

    for (unsigned int y = debutY; y < finY; ++y) {
        for (unsigned int x = debutX; x < finX; ++x) {
            if (img.getPixel(x, y).a > 15) {
                unsigned int lx = x - debutX;
                unsigned int ly = y - debutY;
                if (lx < minLocalX) minLocalX = lx;
                if (lx > maxLocalX) maxLocalX = lx;
                if (ly < minLocalY) minLocalY = ly;
                if (ly > maxLocalY) maxLocalY = ly;
                trouve = true;
            }
        }
    }

    if (!trouve) {
        return sf::Vector2f(static_cast<float>(rect.width) * 0.5f, static_cast<float>(rect.height) * 0.5f);
    }

    return sf::Vector2f(
        (static_cast<float>(minLocalX) + static_cast<float>(maxLocalX)) * 0.5f,
        (static_cast<float>(minLocalY) + static_cast<float>(maxLocalY)) * 0.5f
    );
}

sf::Vector2f GestionnaireSprites::mesurerAncrageGaucheRectangle(const sf::Image& img, const sf::IntRect& rect) {
    if (rect.width <= 0 || rect.height <= 0) {
        return sf::Vector2f(128.0f, 64.0f);
    }

    unsigned int debutX = static_cast<unsigned int>(std::max(0, rect.left));
    unsigned int debutY = static_cast<unsigned int>(std::max(0, rect.top));
    unsigned int finX = std::min(img.getSize().x, debutX + static_cast<unsigned int>(rect.width));
    unsigned int finY = std::min(img.getSize().y, debutY + static_cast<unsigned int>(rect.height));

    unsigned int minLocalX = static_cast<unsigned int>(rect.width);
    unsigned int minLocalY = static_cast<unsigned int>(rect.height);
    unsigned int maxLocalY = 0;
    bool trouve = false;

    for (unsigned int y = debutY; y < finY; ++y) {
        for (unsigned int x = debutX; x < finX; ++x) {
            if (img.getPixel(x, y).a > 15) {
                unsigned int lx = x - debutX;
                unsigned int ly = y - debutY;
                if (lx < minLocalX) minLocalX = lx;
                if (ly < minLocalY) minLocalY = ly;
                if (ly > maxLocalY) maxLocalY = ly;
                trouve = true;
            }
        }
    }

    if (!trouve) {
        return sf::Vector2f(static_cast<float>(rect.width) * 0.5f, static_cast<float>(rect.height) * 0.5f);
    }

    return sf::Vector2f(
        static_cast<float>(minLocalX),
        (static_cast<float>(minLocalY) + static_cast<float>(maxLocalY)) * 0.5f
    );
}

void GestionnaireSprites::calculerPivotsVisiblesHorizontaux(const std::string& cheminFichier, int nbPlans, bool ignorerJetFlammeAvant, std::vector<float>& outPivotsX) {
    outPivotsX.clear();

    sf::Image img;
    if (!img.loadFromFile(cheminFichier) || nbPlans <= 0) {
        return;
    }

    unsigned int largeurTotale = img.getSize().x;
    unsigned int hauteurTotale = img.getSize().y;
    unsigned int largeurCase = largeurTotale / static_cast<unsigned int>(nbPlans);

    for (int i = 0; i < nbPlans; ++i) {
        unsigned int debutX = static_cast<unsigned int>(i) * largeurCase;
        unsigned int finX = debutX + largeurCase;

        unsigned int minX = finX;
        unsigned int maxX = debutX;
        bool pixelTrouve = false;

        for (unsigned int y = 0; y < hauteurTotale; ++y) {
            for (unsigned int x = debutX; x < finX; ++x) {
                if (img.getPixel(x, y).a > 15) {
                    if (x < minX) minX = x;
                    if (x > maxX) maxX = x;
                    pixelTrouve = true;
                }
            }
        }

        if (!pixelTrouve) {
            outPivotsX.push_back(static_cast<float>(largeurCase) / 2.0f);
            continue;
        }

        float minLocalX = static_cast<float>(minX - debutX);
        float maxLocalX = static_cast<float>(maxX - debutX);

        if (ignorerJetFlammeAvant) {
            float largeurSilhouette = std::min(maxLocalX - minLocalX, 48.0f);
            outPivotsX.push_back(minLocalX + largeurSilhouette * 0.52f);
        }
        else {
            outPivotsX.push_back((minLocalX + maxLocalX) / 2.0f);
        }
    }
}

void GestionnaireSprites::calculerPivotsEtBasPiedsVisibles(
    const std::string& cheminFichier,
    int nbPlans,
    bool ancrerSurCorpsAvantEffet,
    std::vector<float>& outPivotsX,
    std::vector<float>& outBasPiedsY)
{
    outPivotsX.clear();
    outBasPiedsY.clear();

    sf::Image img;
    if (!img.loadFromFile(cheminFichier) || nbPlans <= 0) {
        return;
    }

    unsigned int largeurTotale = img.getSize().x;
    unsigned int hauteurTotale = img.getSize().y;
    unsigned int largeurCase = largeurTotale / static_cast<unsigned int>(nbPlans);

    for (int i = 0; i < nbPlans; ++i) {
        unsigned int debutX = static_cast<unsigned int>(i) * largeurCase;
        unsigned int finX = debutX + largeurCase;

        unsigned int minY = hauteurTotale;
        unsigned int maxY = 0;
        bool pixelTrouve = false;

        for (unsigned int y = 0; y < hauteurTotale; ++y) {
            for (unsigned int x = debutX; x < finX; ++x) {
                if (img.getPixel(x, y).a > 15) {
                    if (y < minY) minY = y;
                    if (y > maxY) maxY = y;
                    pixelTrouve = true;
                }
            }
        }

        if (!pixelTrouve) {
            outPivotsX.push_back(static_cast<float>(largeurCase) / 2.0f);
            outBasPiedsY.push_back(static_cast<float>(hauteurTotale));
            continue;
        }

        float basLocalY = static_cast<float>(maxY + 1);
        unsigned int hauteurVisible = (maxY >= minY) ? (maxY - minY + 1) : 1;
        // Mesure le centre horizontal sur les 38 % inférieurs de la hauteur visible (jambes et bas de robe),
        // afin d'ignorer la flamme haute du bâton et les arcs d'attaque qui décentraient la hurtbox.
        unsigned int debutBandeBasseY = (maxY > static_cast<unsigned int>(hauteurVisible * 0.38f))
            ? (maxY - static_cast<unsigned int>(hauteurVisible * 0.38f))
            : minY;

        unsigned int minBandeX = finX;
        unsigned int maxBandeX = debutX;
        bool pixelBandeTrouve = false;

        for (unsigned int y = debutBandeBasseY; y <= maxY; ++y) {
            for (unsigned int x = debutX; x < finX; ++x) {
                if (img.getPixel(x, y).a > 15) {
                    if (x < minBandeX) minBandeX = x;
                    if (x > maxBandeX) maxBandeX = x;
                    pixelBandeTrouve = true;
                }
            }
        }

        if (!pixelBandeTrouve) {
            outPivotsX.push_back(static_cast<float>(largeurCase) / 2.0f);
            outBasPiedsY.push_back(basLocalY);
            continue;
        }

        float minLocalX = static_cast<float>(minBandeX - debutX);
        float maxLocalX = static_cast<float>(maxBandeX - debutX);

        if (ancrerSurCorpsAvantEffet) {
            // Sur Attack2, l'arc inférieur descend jusqu'aux pieds à droite : on borne à la largeur de la robe (~26 px)
            float largeurRobe = std::min(maxLocalX - minLocalX, 26.0f);
            outPivotsX.push_back(minLocalX + largeurRobe * 0.50f);
        }
        else {
            outPivotsX.push_back((minLocalX + maxLocalX) / 2.0f);
        }

        outBasPiedsY.push_back(basLocalY);
    }
}

void GestionnaireSprites::calculerPivotsEtBasPiedsSorciere(
    const std::string& cheminFichier,
    int nbPlans,
    bool ancrerSurCorpsAvantProjection,
    std::vector<float>& outPivotsX,
    std::vector<float>& outBasPiedsY)
{
    outPivotsX.clear();
    outBasPiedsY.clear();

    sf::Image img;
    if (!img.loadFromFile(cheminFichier) || nbPlans <= 0) {
        return;
    }

    unsigned int largeurTotale = img.getSize().x;
    unsigned int hauteurTotale = img.getSize().y;
    unsigned int largeurCase = largeurTotale / static_cast<unsigned int>(nbPlans);

    for (int i = 0; i < nbPlans; ++i) {
        unsigned int debutX = static_cast<unsigned int>(i) * largeurCase;
        unsigned int finX = debutX + largeurCase;

        unsigned int minX = finX;
        unsigned int maxX = debutX;
        unsigned int maxY = 0;
        bool pixelTrouve = false;

        for (unsigned int y = 0; y < hauteurTotale; ++y) {
            for (unsigned int x = debutX; x < finX; ++x) {
                if (img.getPixel(x, y).a > 15) {
                    if (x < minX) minX = x;
                    if (x > maxX) maxX = x;
                    if (y > maxY) maxY = y;
                    pixelTrouve = true;
                }
            }
        }

        if (!pixelTrouve) {
            outPivotsX.push_back(static_cast<float>(largeurCase) / 2.0f);
            outBasPiedsY.push_back(static_cast<float>(hauteurTotale));
            continue;
        }

        float minLocalX = static_cast<float>(minX - debutX);
        float maxLocalX = static_cast<float>(maxX - debutX);
        float basLocalY = static_cast<float>(maxY + 1);

        if (ancrerSurCorpsAvantProjection) {
            float largeurCorps = std::min(maxLocalX - minLocalX, 36.0f);
            outPivotsX.push_back(minLocalX + largeurCorps * 0.50f);
        }
        else {
            outPivotsX.push_back((minLocalX + maxLocalX) / 2.0f);
        }

        outBasPiedsY.push_back(basLocalY);
    }
}

void GestionnaireSprites::calculerPivotsSegmentsGrille(
    const sf::Image& img,
    int colonnes,
    int lignes,
    const std::vector<std::pair<int, int>>& segments,
    std::vector<float>& outPivotsX,
    std::vector<float>& outBasPiedsY)
{
    outPivotsX.clear();
    outBasPiedsY.clear();

    if (colonnes <= 0 || lignes <= 0 || segments.empty()) {
        return;
    }

    unsigned int largeurCase = img.getSize().x / static_cast<unsigned int>(colonnes);
    unsigned int hauteurCase = img.getSize().y / static_cast<unsigned int>(lignes);

    std::vector<float> pivotsMesuresX;
    std::vector<float> basMesuresY;
    int totalPlans = 0;

    for (const auto& seg : segments) {
        int ligneCible = seg.first;
        int nbPlansLigne = seg.second;
        if (ligneCible < 0 || ligneCible >= lignes || nbPlansLigne <= 0) {
            continue;
        }

        unsigned int debutY = static_cast<unsigned int>(ligneCible) * hauteurCase;
        unsigned int finY = debutY + hauteurCase;
        int nbCols = std::min(nbPlansLigne, colonnes);

        for (int col = 0; col < nbCols; ++col) {
            totalPlans++;
            unsigned int debutX = static_cast<unsigned int>(col) * largeurCase;
            unsigned int finX = debutX + largeurCase;

            unsigned int minY = finY;
            unsigned int maxY = debutY;
            bool pixelTrouve = false;

            for (unsigned int y = debutY; y < finY; ++y) {
                for (unsigned int x = debutX; x < finX; ++x) {
                    if (img.getPixel(x, y).a > 15) {
                        if (y < minY) minY = y;
                        if (y > maxY) maxY = y;
                        pixelTrouve = true;
                    }
                }
            }

            if (!pixelTrouve) {
                continue;
            }

            float basLocalY = static_cast<float>((maxY - debutY) + 1);
            unsigned int hauteurVisible = (maxY >= minY) ? (maxY - minY + 1) : 1;
            unsigned int debutBandeBasseY = (maxY > debutY + static_cast<unsigned int>(hauteurVisible * 0.40f))
                ? (maxY - static_cast<unsigned int>(hauteurVisible * 0.40f))
                : minY;

            unsigned int minBandeX = finX;
            unsigned int maxBandeX = debutX;
            bool pixelBandeTrouve = false;

            for (unsigned int y = debutBandeBasseY; y <= maxY; ++y) {
                for (unsigned int x = debutX; x < finX; ++x) {
                    if (img.getPixel(x, y).a > 15) {
                        if (x < minBandeX) minBandeX = x;
                        if (x > maxBandeX) maxBandeX = x;
                        pixelBandeTrouve = true;
                    }
                }
            }

            if (pixelBandeTrouve) {
                float minLocalX = static_cast<float>(minBandeX - debutX);
                float maxLocalX = static_cast<float>(maxBandeX - debutX);
                pivotsMesuresX.push_back((minLocalX + maxLocalX) * 0.5f);
            }
            basMesuresY.push_back(basLocalY);
        }
    }

    float pivotFixeX = static_cast<float>(largeurCase) * 0.5f;
    if (!pivotsMesuresX.empty()) {
        std::sort(pivotsMesuresX.begin(), pivotsMesuresX.end());
        pivotFixeX = pivotsMesuresX[pivotsMesuresX.size() / 2];
    }

    float basFixeY = static_cast<float>(hauteurCase) * 0.72f;
    if (!basMesuresY.empty()) {
        basFixeY = *std::max_element(basMesuresY.begin(), basMesuresY.end());
    }

    outPivotsX.assign(static_cast<std::size_t>(std::max(1, totalPlans)), pivotFixeX);
    outBasPiedsY.assign(static_cast<std::size_t>(std::max(1, totalPlans)), basFixeY);
}

void GestionnaireSprites::calculerPivotsLigneGrille(
    const sf::Image& img,
    int colonnes,
    int lignes,
    int ligneCible,
    int nbPlansLigne,
    std::vector<float>& outPivotsX,
    std::vector<float>& outBasPiedsY)
{
    outPivotsX.clear();
    outBasPiedsY.clear();

    if (colonnes <= 0 || lignes <= 0 || ligneCible < 0 || ligneCible >= lignes || nbPlansLigne <= 0) {
        return;
    }

    unsigned int largeurTotale = img.getSize().x;
    unsigned int hauteurTotale = img.getSize().y;
    unsigned int largeurCase = largeurTotale / static_cast<unsigned int>(colonnes);
    unsigned int hauteurCase = hauteurTotale / static_cast<unsigned int>(lignes);
    unsigned int debutY = static_cast<unsigned int>(ligneCible) * hauteurCase;
    unsigned int finY = debutY + hauteurCase;

    std::vector<float> pivotsMesuresX;
    std::vector<float> basMesuresY;
    pivotsMesuresX.reserve(nbPlansLigne);
    basMesuresY.reserve(nbPlansLigne);

    for (int col = 0; col < nbPlansLigne; ++col) {
        unsigned int debutX = static_cast<unsigned int>(col) * largeurCase;
        unsigned int finX = debutX + largeurCase;

        unsigned int minY = finY;
        unsigned int maxY = debutY;
        bool pixelTrouve = false;

        for (unsigned int y = debutY; y < finY; ++y) {
            for (unsigned int x = debutX; x < finX; ++x) {
                if (img.getPixel(x, y).a > 15) {
                    if (y < minY) minY = y;
                    if (y > maxY) maxY = y;
                    pixelTrouve = true;
                }
            }
        }

        if (!pixelTrouve) {
            continue;
        }

        float basLocalY = static_cast<float>((maxY - debutY) + 1);
        unsigned int hauteurVisible = (maxY >= minY) ? (maxY - minY + 1) : 1;
        unsigned int debutBandeBasseY = (maxY > debutY + static_cast<unsigned int>(hauteurVisible * 0.40f))
            ? (maxY - static_cast<unsigned int>(hauteurVisible * 0.40f))
            : minY;

        unsigned int minBandeX = finX;
        unsigned int maxBandeX = debutX;
        bool pixelBandeTrouve = false;

        for (unsigned int y = debutBandeBasseY; y <= maxY; ++y) {
            for (unsigned int x = debutX; x < finX; ++x) {
                if (img.getPixel(x, y).a > 15) {
                    if (x < minBandeX) minBandeX = x;
                    if (x > maxBandeX) maxBandeX = x;
                    pixelBandeTrouve = true;
                }
            }
        }

        if (pixelBandeTrouve) {
            float minLocalX = static_cast<float>(minBandeX - debutX);
            float maxLocalX = static_cast<float>(maxBandeX - debutX);
            pivotsMesuresX.push_back((minLocalX + maxLocalX) * 0.5f);
        }
        basMesuresY.push_back(basLocalY);
    }

    // Axe horizontal et ligne de base fixes pour toute la séquence afin d'éviter toute oscillation en X/Y
    float pivotFixeX = static_cast<float>(largeurCase) * 0.5f;
    if (!pivotsMesuresX.empty()) {
        std::sort(pivotsMesuresX.begin(), pivotsMesuresX.end());
        pivotFixeX = pivotsMesuresX[pivotsMesuresX.size() / 2];
    }

    float basFixeY = static_cast<float>(hauteurCase) * 0.78f;
    if (!basMesuresY.empty()) {
        basFixeY = *std::max_element(basMesuresY.begin(), basMesuresY.end());
    }

    outPivotsX.assign(nbPlansLigne, pivotFixeX);
    outBasPiedsY.assign(nbPlansLigne, basFixeY);
}

const OriginesProjectileCache& GestionnaireSprites::obtenirOriginesProjectile(TypeProjectile type) {
    static std::unordered_map<int, OriginesProjectileCache> s_cacheOrigines;

    const int cle = static_cast<int>(type);
    auto it = s_cacheOrigines.find(cle);
    if (it != s_cacheOrigines.end()) {
        return it->second;
    }

    OriginesProjectileCache cache;

    if (type == TypeProjectile::BrasGolem) {
        sf::Image imgBras;
        if (imgBras.loadFromFile(AppConstants::CHEMIN_GOLEM_ARM_PROJECTILE)) {
            int largCase = static_cast<int>(imgBras.getSize().x) / AppConstants::COLONNES_GOLEM_ARM_PROJ;
            int hautCase = static_cast<int>(imgBras.getSize().y) / AppConstants::LIGNES_GOLEM_ARM_PROJ;
            for (int i = 0; i < AppConstants::NB_PLANS_GOLEM_ARM_PROJ; ++i) {
                int col = i % AppConstants::COLONNES_GOLEM_ARM_PROJ;
                int lig = i / AppConstants::COLONNES_GOLEM_ARM_PROJ;
                cache.deplacement.push_back(mesurerCentreRectangle(imgBras, sf::IntRect(col * largCase, lig * hautCase, largCase, hautCase)));
            }
        }
        sf::Image imgExpl;
        if (imgExpl.loadFromFile(AppConstants::CHEMIN_ORBE_SORCIERE_EXPLOSION) && AppConstants::NB_PLANS_ORBE_SORCIERE_EXPLOSION > 0) {
            int largCaseExpl = static_cast<int>(imgExpl.getSize().x) / AppConstants::NB_PLANS_ORBE_SORCIERE_EXPLOSION;
            int hautCaseExpl = static_cast<int>(imgExpl.getSize().y);
            for (int i = 0; i < AppConstants::NB_PLANS_ORBE_SORCIERE_EXPLOSION; ++i) {
                cache.explosion.push_back(mesurerCentreRectangle(imgExpl, sf::IntRect(i * largCaseExpl, 0, largCaseExpl, hautCaseExpl)));
            }
        }
        cache.aOriginePersonnalisee = (!cache.deplacement.empty() && !cache.explosion.empty());
    }
    else if (type == TypeProjectile::FlecheLeafRanger) {
        sf::Image img;
        if (img.loadFromFile(AppConstants::CHEMIN_LEAF_RANGER_PROJECTILES)) {
            int largeurCase = static_cast<int>(img.getSize().x) / AppConstants::COLONNES_LEAF_RANGER_PROJ;
            int hauteurCase = static_cast<int>(img.getSize().y) / AppConstants::LIGNES_LEAF_RANGER_PROJ;

            cache.deplacement.push_back(mesurerCentreRectangle(img, sf::IntRect(0, 0, largeurCase, hauteurCase)));
            for (int col = 0; col < 6; ++col) {
                cache.deplacement.push_back(mesurerCentreRectangle(img, sf::IntRect(col * largeurCase, hauteurCase, largeurCase, hauteurCase)));
            }

            float ancrageYFixe = mesurerCentreRectangle(img, sf::IntRect(0, 3 * hauteurCase, largeurCase, hauteurCase)).y;
            for (int col = 0; col < 7; ++col) {
                sf::Vector2f bordGauche = mesurerAncrageGaucheRectangle(img, sf::IntRect(col * largeurCase, 3 * hauteurCase, largeurCase, hauteurCase));
                cache.explosion.emplace_back(bordGauche.x + 32.0f, ancrageYFixe);
            }
        }
        else {
            cache.explosion.assign(7, sf::Vector2f(128.0f, 64.0f));
        }
        cache.aOriginePersonnalisee = true;
    }
    else if (type == TypeProjectile::VoleeFlechesLeafRanger) {
        sf::Vector2f centreVolee(128.0f, 64.0f);
        sf::Image img;
        if (img.loadFromFile(AppConstants::CHEMIN_LEAF_RANGER_PROJECTILES)) {
            int largeurCase = static_cast<int>(img.getSize().x) / AppConstants::COLONNES_LEAF_RANGER_PROJ;
            int hauteurCase = static_cast<int>(img.getSize().y) / AppConstants::LIGNES_LEAF_RANGER_PROJ;
            centreVolee = mesurerCentreRectangle(img, sf::IntRect(4 * largeurCase, 7 * hauteurCase, largeurCase, hauteurCase));
        }
        sf::Vector2f ancrageVolee(centreVolee.x, 118.0f);
        cache.deplacement.assign(10, ancrageVolee);
        cache.explosion.assign(10, ancrageVolee);
        cache.aOriginePersonnalisee = true;
    }
    else if (type == TypeProjectile::OrbeArcaniqueSorciere || type == TypeProjectile::OrbeNecromancien) {
        sf::Image imgMove;
        if (imgMove.loadFromFile(AppConstants::CHEMIN_ORBE_SORCIERE_MOVE) && AppConstants::NB_PLANS_ORBE_SORCIERE_MOVE > 0) {
            int largCaseMove = static_cast<int>(imgMove.getSize().x) / AppConstants::NB_PLANS_ORBE_SORCIERE_MOVE;
            int hautCaseMove = static_cast<int>(imgMove.getSize().y);
            for (int i = 0; i < AppConstants::NB_PLANS_ORBE_SORCIERE_MOVE; ++i) {
                cache.deplacement.push_back(mesurerCentreRectangle(imgMove, sf::IntRect(i * largCaseMove, 0, largCaseMove, hautCaseMove)));
            }
        }

        sf::Image imgExpl;
        if (imgExpl.loadFromFile(AppConstants::CHEMIN_ORBE_SORCIERE_EXPLOSION) && AppConstants::NB_PLANS_ORBE_SORCIERE_EXPLOSION > 0) {
            int largCaseExpl = static_cast<int>(imgExpl.getSize().x) / AppConstants::NB_PLANS_ORBE_SORCIERE_EXPLOSION;
            int hautCaseExpl = static_cast<int>(imgExpl.getSize().y);
            for (int i = 0; i < AppConstants::NB_PLANS_ORBE_SORCIERE_EXPLOSION; ++i) {
                cache.explosion.push_back(mesurerCentreRectangle(imgExpl, sf::IntRect(i * largCaseExpl, 0, largCaseExpl, hautCaseExpl)));
            }
        }

        cache.aOriginePersonnalisee = (!cache.deplacement.empty() && !cache.explosion.empty());
    }

    auto res = s_cacheOrigines.emplace(cle, std::move(cache));
    return res.first->second;
}

const PivotsEvilWizardCache& GestionnaireSprites::obtenirPivotsEvilWizard() {
    static PivotsEvilWizardCache s_cachePivots;
    static bool s_initialise = false;

    if (!s_initialise) {
        calculerPivotsVisiblesHorizontaux(AppConstants::CHEMIN_WIZARD_IDLE, AppConstants::NB_PLANS_WIZARD_IDLE, false, s_cachePivots.idle);
        calculerPivotsVisiblesHorizontaux(AppConstants::CHEMIN_WIZARD_MOVE, AppConstants::NB_PLANS_WIZARD_MOVE, false, s_cachePivots.move);
        calculerPivotsVisiblesHorizontaux(AppConstants::CHEMIN_WIZARD_ATTACK, AppConstants::NB_PLANS_WIZARD_ATTACK, true, s_cachePivots.attack);
        calculerPivotsVisiblesHorizontaux(AppConstants::CHEMIN_WIZARD_TAKE_HIT, AppConstants::NB_PLANS_WIZARD_TAKE_HIT, false, s_cachePivots.takeHit);
        calculerPivotsVisiblesHorizontaux(AppConstants::CHEMIN_WIZARD_DEATH, AppConstants::NB_PLANS_WIZARD_DEATH, false, s_cachePivots.death);
        s_initialise = true;
    }

    return s_cachePivots;
}

const PivotsEvilWizard2Cache& GestionnaireSprites::obtenirPivotsEvilWizard2() {
    static PivotsEvilWizard2Cache s_cachePivots;
    static bool s_initialise = false;

    if (!s_initialise) {
        calculerPivotsEtBasPiedsVisibles(AppConstants::CHEMIN_WIZARD2_IDLE, AppConstants::NB_PLANS_WIZARD2_IDLE, false, s_cachePivots.pivotsIdleX, s_cachePivots.basIdleY);
        calculerPivotsEtBasPiedsVisibles(AppConstants::CHEMIN_WIZARD2_RUN, AppConstants::NB_PLANS_WIZARD2_RUN, false, s_cachePivots.pivotsRunX, s_cachePivots.basRunY);
        calculerPivotsEtBasPiedsVisibles(AppConstants::CHEMIN_WIZARD2_JUMP, AppConstants::NB_PLANS_WIZARD2_JUMP, false, s_cachePivots.pivotsJumpX, s_cachePivots.basJumpY);
        calculerPivotsEtBasPiedsVisibles(AppConstants::CHEMIN_WIZARD2_FALL, AppConstants::NB_PLANS_WIZARD2_FALL, false, s_cachePivots.pivotsFallX, s_cachePivots.basFallY);
        calculerPivotsEtBasPiedsVisibles(AppConstants::CHEMIN_WIZARD2_ATTACK1, AppConstants::NB_PLANS_WIZARD2_ATTACK1, true, s_cachePivots.pivotsAttack1X, s_cachePivots.basAttack1Y);
        calculerPivotsEtBasPiedsVisibles(AppConstants::CHEMIN_WIZARD2_ATTACK2, AppConstants::NB_PLANS_WIZARD2_ATTACK2, true, s_cachePivots.pivotsAttack2X, s_cachePivots.basAttack2Y);
        calculerPivotsEtBasPiedsVisibles(AppConstants::CHEMIN_WIZARD2_TAKE_HIT, AppConstants::NB_PLANS_WIZARD2_TAKE_HIT, false, s_cachePivots.pivotsTakeHitX, s_cachePivots.basTakeHitY);
        calculerPivotsEtBasPiedsVisibles(AppConstants::CHEMIN_WIZARD2_DEATH, AppConstants::NB_PLANS_WIZARD2_DEATH, false, s_cachePivots.pivotsDeathX, s_cachePivots.basDeathY);
        s_initialise = true;
    }

    return s_cachePivots;
}

const PivotsGolemCache& GestionnaireSprites::obtenirPivotsGolem() {
    static PivotsGolemCache s_cachePivots;
    static bool s_initialise = false;

    if (!s_initialise) {
        const int cols = AppConstants::COLONNES_GOLEM_SHEET;
        const int ligs = AppConstants::LIGNES_GOLEM_SHEET;

        sf::Image imgGolem;
        if (imgGolem.loadFromFile(AppConstants::CHEMIN_GOLEM_SHEET)) {
            const std::vector<std::pair<int, int>> segIdle = {
                { AppConstants::LIGNE_GOLEM_IDLE, AppConstants::NB_PLANS_GOLEM_IDLE }
            };
            const std::vector<std::pair<int, int>> segMove = {
                { AppConstants::LIGNE_GOLEM_MOVE, AppConstants::NB_PLANS_GOLEM_MOVE }
            };
            const std::vector<std::pair<int, int>> segAttack1 = {
                { AppConstants::LIGNE_GOLEM_MELEE, AppConstants::NB_PLANS_GOLEM_MELEE }
            };
            const std::vector<std::pair<int, int>> segAttack2 = {
                { AppConstants::LIGNE_GOLEM_GLOW, AppConstants::NB_PLANS_GOLEM_GLOW },
                { AppConstants::LIGNE_GOLEM_SHOOT_ARM, AppConstants::NB_PLANS_GOLEM_SHOOT_ARM }
            };
            const std::vector<std::pair<int, int>> segAttack3 = {
                { AppConstants::LIGNE_GOLEM_GLOW, AppConstants::NB_PLANS_GOLEM_GLOW },
                { AppConstants::LIGNE_GOLEM_LASER_POSE, AppConstants::NB_PLANS_GOLEM_LASER_POSE }
            };
            const std::vector<std::pair<int, int>> segForteresse = {
                { AppConstants::LIGNE_GOLEM_GLOW, AppConstants::NB_PLANS_GOLEM_GLOW },
                { AppConstants::LIGNE_GOLEM_BLOCK, AppConstants::NB_PLANS_GOLEM_BLOCK }
            };
            const std::vector<std::pair<int, int>> segDeath = {
                { AppConstants::LIGNE_GOLEM_DEATH_1, AppConstants::NB_PLANS_GOLEM_DEATH_1 },
                { AppConstants::LIGNE_GOLEM_DEATH_2, AppConstants::NB_PLANS_GOLEM_DEATH_2 }
            };

            calculerPivotsSegmentsGrille(imgGolem, cols, ligs, segIdle, s_cachePivots.pivotsIdleX, s_cachePivots.basIdleY);
            calculerPivotsSegmentsGrille(imgGolem, cols, ligs, segMove, s_cachePivots.pivotsMoveX, s_cachePivots.basMoveY);
            calculerPivotsSegmentsGrille(imgGolem, cols, ligs, segAttack1, s_cachePivots.pivotsAttack1X, s_cachePivots.basAttack1Y);
            calculerPivotsSegmentsGrille(imgGolem, cols, ligs, segAttack2, s_cachePivots.pivotsAttack2X, s_cachePivots.basAttack2Y);
            calculerPivotsSegmentsGrille(imgGolem, cols, ligs, segAttack3, s_cachePivots.pivotsAttack3X, s_cachePivots.basAttack3Y);
            calculerPivotsSegmentsGrille(imgGolem, cols, ligs, segForteresse, s_cachePivots.pivotsForteresseX, s_cachePivots.basForteresseY);
            calculerPivotsSegmentsGrille(imgGolem, cols, ligs, segDeath, s_cachePivots.pivotsDeathX, s_cachePivots.basDeathY);
        }

        // Calibre le pivot fixe unique sur le cœur du faisceau (ligne 10 de la grille 1x15)
        sf::Image imgLaser;
        if (imgLaser.loadFromFile(AppConstants::CHEMIN_GOLEM_LASER_SHEET)) {
            unsigned int caseW = imgLaser.getSize().x;
            unsigned int caseH = imgLaser.getSize().y / static_cast<unsigned int>(AppConstants::LIGNES_GOLEM_LASER_SHEET);
            unsigned int debY = 10 * caseH;
            unsigned int finY = debY + caseH;
            unsigned int minX = caseW;
            unsigned int minY = finY;
            unsigned int maxY = debY;
            bool trouve = false;

            for (unsigned int y = debY; y < finY; ++y) {
                for (unsigned int x = 0; x < caseW; ++x) {
                    if (imgLaser.getPixel(x, y).a > 15) {
                        if (x < minX) minX = x;
                        if (y < minY) minY = y;
                        if (y > maxY) maxY = y;
                        trouve = true;
                    }
                }
            }
            if (trouve) {
                s_cachePivots.origineLaserX = static_cast<float>(minX) + 8.0f;
                s_cachePivots.origineLaserY = (static_cast<float>(minY - debY) + static_cast<float>(maxY - debY)) * 0.5f;
            }
        }

        s_initialise = true;
    }

    return s_cachePivots;
}

const PivotsSorciereCache& GestionnaireSprites::obtenirPivotsSorciere() {
    static PivotsSorciereCache s_cachePivots;
    static bool s_initialise = false;

    if (!s_initialise) {
        calculerPivotsEtBasPiedsSorciere(AppConstants::CHEMIN_SORCIERE_IDLE, AppConstants::NB_PLANS_SORCIERE_IDLE, false, s_cachePivots.pivotsIdleX, s_cachePivots.basIdleY);
        calculerPivotsEtBasPiedsSorciere(AppConstants::CHEMIN_SORCIERE_WALK, AppConstants::NB_PLANS_SORCIERE_WALK, false, s_cachePivots.pivotsWalkX, s_cachePivots.basWalkY);
        calculerPivotsEtBasPiedsSorciere(AppConstants::CHEMIN_SORCIERE_RUN, AppConstants::NB_PLANS_SORCIERE_RUN, false, s_cachePivots.pivotsRunX, s_cachePivots.basRunY);
        calculerPivotsEtBasPiedsSorciere(AppConstants::CHEMIN_SORCIERE_JUMP, AppConstants::NB_PLANS_SORCIERE_JUMP, false, s_cachePivots.pivotsJumpX, s_cachePivots.basJumpY);
        calculerPivotsEtBasPiedsSorciere(AppConstants::CHEMIN_SORCIERE_ATTACK, AppConstants::NB_PLANS_SORCIERE_ATTACK, true, s_cachePivots.pivotsAttackX, s_cachePivots.basAttackY);
        calculerPivotsEtBasPiedsSorciere(AppConstants::CHEMIN_SORCIERE_GET_HIT, AppConstants::NB_PLANS_SORCIERE_GET_HIT, false, s_cachePivots.pivotsGetHitX, s_cachePivots.basGetHitY);
        calculerPivotsEtBasPiedsSorciere(AppConstants::CHEMIN_SORCIERE_DEATH, AppConstants::NB_PLANS_SORCIERE_DEATH, false, s_cachePivots.pivotsDeathX, s_cachePivots.basDeathY);
        s_initialise = true;
    }

    return s_cachePivots;
}

const PivotsNecromancienCache& GestionnaireSprites::obtenirPivotsNecromancien() {
    static PivotsNecromancienCache s_cachePivots;
    static bool s_initialise = false;

    if (!s_initialise) {
        const int cols = AppConstants::COLONNES_NECROMANCIEN_SHEET;
        const int ligs = AppConstants::LIGNES_NECROMANCIEN_SHEET;

        sf::Image img;
        if (img.loadFromFile(AppConstants::CHEMIN_NECROMANCIEN_SHEET)) {
            calculerPivotsLigneGrille(img, cols, ligs, AppConstants::LIGNE_NECROMANCIEN_IDLE, AppConstants::NB_PLANS_NECROMANCIEN_IDLE, s_cachePivots.pivotsIdleX, s_cachePivots.basIdleY);
            calculerPivotsLigneGrille(img, cols, ligs, AppConstants::LIGNE_NECROMANCIEN_MOVE, AppConstants::NB_PLANS_NECROMANCIEN_MOVE, s_cachePivots.pivotsMoveX, s_cachePivots.basMoveY);
            calculerPivotsLigneGrille(img, cols, ligs, AppConstants::LIGNE_NECROMANCIEN_ATTACK1, AppConstants::NB_PLANS_NECROMANCIEN_ATTACK1, s_cachePivots.pivotsAttack1X, s_cachePivots.basAttack1Y);
            calculerPivotsLigneGrille(img, cols, ligs, AppConstants::LIGNE_NECROMANCIEN_ATTACK2, AppConstants::NB_PLANS_NECROMANCIEN_ATTACK2, s_cachePivots.pivotsAttack2X, s_cachePivots.basAttack2Y);
            calculerPivotsLigneGrille(img, cols, ligs, AppConstants::LIGNE_NECROMANCIEN_ATTACK3, AppConstants::NB_PLANS_NECROMANCIEN_ATTACK3, s_cachePivots.pivotsAttack3X, s_cachePivots.basAttack3Y);
            calculerPivotsLigneGrille(img, cols, ligs, AppConstants::LIGNE_NECROMANCIEN_TAKE_HIT, AppConstants::NB_PLANS_NECROMANCIEN_TAKE_HIT, s_cachePivots.pivotsTakeHitX, s_cachePivots.basTakeHitY);
            calculerPivotsLigneGrille(img, cols, ligs, AppConstants::LIGNE_NECROMANCIEN_DEATH, AppConstants::NB_PLANS_NECROMANCIEN_DEATH, s_cachePivots.pivotsDeathX, s_cachePivots.basDeathY);
        }

        s_initialise = true;
    }

    return s_cachePivots;
}

const std::vector<float>& GestionnaireSprites::obtenirPivotsVisiblesPersonnage(const std::string& cheminFichier, int nbPlans) {
    static std::unordered_map<std::string, std::vector<float>> s_cachePivots;

    const std::string cle = cheminFichier + "|" + std::to_string(nbPlans);
    auto it = s_cachePivots.find(cle);
    if (it != s_cachePivots.end()) {
        return it->second;
    }

    std::vector<float> pivotsX;
    sf::Image img;
    if (img.loadFromFile(cheminFichier) && nbPlans > 0) {
        unsigned int largeurTotale = img.getSize().x;
        unsigned int hauteurTotale = img.getSize().y;
        unsigned int largeurCase = largeurTotale / static_cast<unsigned int>(nbPlans);

        for (int i = 0; i < nbPlans; ++i) {
            unsigned int debutX = static_cast<unsigned int>(i) * largeurCase;
            unsigned int finX = debutX + largeurCase;

            unsigned int minX = finX;
            unsigned int maxX = debutX;
            bool pixelTrouve = false;

            for (unsigned int y = 0; y < hauteurTotale; ++y) {
                for (unsigned int x = debutX; x < finX; ++x) {
                    if (img.getPixel(x, y).a > 15) {
                        if (x < minX) minX = x;
                        if (x > maxX) maxX = x;
                        pixelTrouve = true;
                    }
                }
            }

            if (!pixelTrouve) {
                pivotsX.push_back(static_cast<float>(largeurCase) / 2.0f);
                continue;
            }

            float minLocalX = static_cast<float>(minX - debutX);
            float maxLocalX = static_cast<float>(maxX - debutX);
            float largeurCorporelle = std::min(maxLocalX - minLocalX, 34.0f);
            pivotsX.push_back(minLocalX + largeurCorporelle * 0.50f);
        }
    }

    auto res = s_cachePivots.emplace(cle, std::move(pivotsX));
    return res.first->second;
}

float GestionnaireSprites::obtenirOffsetSolDepuisPlanche(const std::string& cheminFichier, int nbPlans, float echelleSprite) {
    static std::unordered_map<std::string, float> s_cacheMargesPx;

    const std::string cle = cheminFichier + "|" + std::to_string(nbPlans);
    auto it = s_cacheMargesPx.find(cle);
    if (it != s_cacheMargesPx.end()) {
        return it->second * echelleSprite;
    }

    float margeTransparenteBasPx = 0.0f;
    sf::Image img;
    if (img.loadFromFile(cheminFichier) && nbPlans > 0) {
        unsigned int largeurTotale = img.getSize().x;
        unsigned int hauteurTotale = img.getSize().y;
        unsigned int largeurCase = largeurTotale / static_cast<unsigned int>(nbPlans);

        unsigned int maxYGlobal = 0;
        bool pixelTrouve = false;

        for (unsigned int y = 0; y < hauteurTotale; ++y) {
            for (unsigned int x = 0; x < largeurCase; ++x) {
                if (img.getPixel(x, y).a > 15) {
                    if (y > maxYGlobal) {
                        maxYGlobal = y;
                    }
                    pixelTrouve = true;
                }
            }
        }

        if (pixelTrouve && hauteurTotale > 0) {
            margeTransparenteBasPx = static_cast<float>((hauteurTotale - 1) - maxYGlobal);
        }
    }

    s_cacheMargesPx.emplace(cle, margeTransparenteBasPx);
    return margeTransparenteBasPx * echelleSprite;
}

const std::vector<float>& GestionnaireSprites::obtenirPivotsCorporelsDuelliste(const std::string& cheminFichier, int nbPlans) {
    static std::unordered_map<std::string, std::vector<float>> s_cachePivots;

    const std::string cle = cheminFichier + "|" + std::to_string(nbPlans);
    auto it = s_cachePivots.find(cle);
    if (it != s_cachePivots.end()) {
        return it->second;
    }

    std::vector<float> outPivotsX;
    sf::Image img;
    if (img.loadFromFile(cheminFichier) && nbPlans > 0) {
        unsigned int largeurTotale = img.getSize().x;
        unsigned int hauteurTotale = img.getSize().y;
        unsigned int largeurCase = largeurTotale / static_cast<unsigned int>(nbPlans);

        // Bande verticale du buste/épaules : ignore l'arc cyan en hauteur et le bas de cape/jambes écartées
        unsigned int bandeHautY = (hauteurTotale * 34) / 100;
        unsigned int bandeBasY = (hauteurTotale * 54) / 100;

        for (int i = 0; i < nbPlans; ++i) {
            unsigned int debutX = static_cast<unsigned int>(i) * largeurCase;
            unsigned int finX = debutX + largeurCase;

            unsigned int minX = finX;
            unsigned int maxX = debutX;
            bool pixelTrouve = false;

            for (unsigned int y = bandeHautY; y < bandeBasY; ++y) {
                for (unsigned int x = debutX; x < finX; ++x) {
                    sf::Color px = img.getPixel(x, y);
                    bool estEffetCyan = (px.g > 180 && px.b > 190);
                    bool estLameClaire = (px.r > 195 && px.g > 205 && px.b > 220);
                    if (px.a > 15 && !estEffetCyan && !estLameClaire) {
                        if (x < minX) minX = x;
                        if (x > maxX) maxX = x;
                        pixelTrouve = true;
                    }
                }
            }

            if (!pixelTrouve) {
                outPivotsX.push_back(static_cast<float>(largeurCase) / 2.0f);
                continue;
            }

            float minLocalX = static_cast<float>(minX - debutX);
            float maxLocalX = static_cast<float>(maxX - debutX);
            outPivotsX.push_back((minLocalX + maxLocalX) * 0.50f);
        }
    }

    auto res = s_cachePivots.emplace(cle, std::move(outPivotsX));
    return res.first->second;
}

const std::vector<float>& GestionnaireSprites::obtenirPivotsCorporelsGuerrier(const std::string& cheminFichier, int nbPlans, bool ignorerPixelsBlancs) {
    static std::unordered_map<std::string, std::vector<float>> s_cachePivots;

    const std::string cle = cheminFichier + "|" + std::to_string(nbPlans) + "|" + (ignorerPixelsBlancs ? "1" : "0");
    auto it = s_cachePivots.find(cle);
    if (it != s_cachePivots.end()) {
        return it->second;
    }

    std::vector<float> outPivotsX;
    sf::Image img;
    if (img.loadFromFile(cheminFichier) && nbPlans > 0) {
        unsigned int largeurTotale = img.getSize().x;
        unsigned int hauteurTotale = img.getSize().y;
        unsigned int largeurCase = largeurTotale / static_cast<unsigned int>(nbPlans);

        unsigned int bandeHautY = (hauteurTotale * 34) / 100;
        unsigned int bandeBasY = (hauteurTotale * 66) / 100;

        for (int i = 0; i < nbPlans; ++i) {
            unsigned int debutX = static_cast<unsigned int>(i) * largeurCase;
            unsigned int finX = debutX + largeurCase;

            unsigned int minX = finX;
            unsigned int maxX = debutX;
            bool pixelTrouve = false;

            for (unsigned int y = bandeHautY; y < bandeBasY; ++y) {
                for (unsigned int x = debutX; x < finX; ++x) {
                    sf::Color px = img.getPixel(x, y);
                    bool estEffetLame = ignorerPixelsBlancs && (px.r > 215 && px.g > 215 && px.b > 215);
                    if (px.a > 15 && !estEffetLame) {
                        if (x < minX) minX = x;
                        if (x > maxX) maxX = x;
                        pixelTrouve = true;
                    }
                }
            }

            if (!pixelTrouve) {
                outPivotsX.push_back(static_cast<float>(largeurCase) / 2.0f);
                continue;
            }

            float minLocalX = static_cast<float>(minX - debutX);
            float maxLocalX = static_cast<float>(maxX - debutX);
            outPivotsX.push_back((minLocalX + maxLocalX) * 0.50f);
        }
    }

    auto res = s_cachePivots.emplace(cle, std::move(outPivotsX));
    return res.first->second;
}

const AncrageFixeLigneCache& GestionnaireSprites::obtenirAncrageFixeLignePersonnage(
    const std::string& cheminFichier,
    int colonnes,
    int lignes,
    int ligneCible,
    int nbPlansLigne)
{
    static std::unordered_map<std::string, AncrageFixeLigneCache> s_cacheAncrages;

    const std::string cle = cheminFichier + "|" + std::to_string(colonnes) + "|" + std::to_string(lignes) + "|" + std::to_string(ligneCible) + "|" + std::to_string(nbPlansLigne);
    auto it = s_cacheAncrages.find(cle);
    if (it != s_cacheAncrages.end()) {
        return it->second;
    }

    AncrageFixeLigneCache ancrage;
    sf::Image img;
    if (img.loadFromFile(cheminFichier) && colonnes > 0 && lignes > 0 && nbPlansLigne > 0) {
        unsigned int largeurCase = img.getSize().x / static_cast<unsigned int>(colonnes);
        unsigned int hauteurCase = img.getSize().y / static_cast<unsigned int>(lignes);
        unsigned int debutY = static_cast<unsigned int>(ligneCible) * hauteurCase;
        unsigned int finY = debutY + hauteurCase;

        std::vector<float> pivotsMesuresX;
        std::vector<float> basMesuresY;
        pivotsMesuresX.reserve(nbPlansLigne);
        basMesuresY.reserve(nbPlansLigne);

        for (int col = 0; col < nbPlansLigne; ++col) {
            unsigned int debutX = static_cast<unsigned int>(col) * largeurCase;
            unsigned int finX = debutX + largeurCase;

            unsigned int minY = finY;
            unsigned int maxY = debutY;
            bool pixelTrouve = false;

            for (unsigned int y = debutY; y < finY; ++y) {
                for (unsigned int x = debutX; x < finX; ++x) {
                    if (img.getPixel(x, y).a > 15) {
                        if (y < minY) minY = y;
                        if (y > maxY) maxY = y;
                        pixelTrouve = true;
                    }
                }
            }

            if (!pixelTrouve) {
                continue;
            }

            float basLocalY = static_cast<float>((maxY - debutY) + 1);
            unsigned int hauteurVisible = (maxY >= minY) ? (maxY - minY + 1) : 1;
            unsigned int debutBandeBasseY = (maxY > debutY + static_cast<unsigned int>(hauteurVisible * 0.42f))
                ? (maxY - static_cast<unsigned int>(hauteurVisible * 0.42f))
                : minY;

            unsigned int minBandeX = finX;
            unsigned int maxBandeX = debutX;
            bool pixelBandeTrouve = false;

            for (unsigned int y = debutBandeBasseY; y <= maxY; ++y) {
                for (unsigned int x = debutX; x < finX; ++x) {
                    if (img.getPixel(x, y).a > 15) {
                        if (x < minBandeX) minBandeX = x;
                        if (x > maxBandeX) maxBandeX = x;
                        pixelBandeTrouve = true;
                    }
                }
            }

            if (pixelBandeTrouve) {
                float minLocalX = static_cast<float>(minBandeX - debutX);
                float maxLocalX = static_cast<float>(maxBandeX - debutX);
                pivotsMesuresX.push_back((minLocalX + maxLocalX) * 0.5f);
            }
            basMesuresY.push_back(basLocalY);
        }

        ancrage.pivotX = static_cast<float>(largeurCase) * 0.5f;
        if (!pivotsMesuresX.empty()) {
            std::sort(pivotsMesuresX.begin(), pivotsMesuresX.end());
            ancrage.pivotX = pivotsMesuresX[pivotsMesuresX.size() / 2];
        }

        ancrage.basPiedsY = static_cast<float>(hauteurCase);
        if (!basMesuresY.empty()) {
            ancrage.basPiedsY = *std::max_element(basMesuresY.begin(), basMesuresY.end());
        }
    }

    auto res = s_cacheAncrages.emplace(cle, ancrage);
    return res.first->second;
}