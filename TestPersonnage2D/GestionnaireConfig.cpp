#include "GestionnaireConfig.h"
#include "AppConstants.h"
#include <fstream>
#include <sstream>
#include <vector>
#include <algorithm>

bool GestionnaireConfig::charger(
    const std::string& cheminFichier,
    GestionnaireAudio& audio,
    GestionnaireManette& manette,
    GestionnaireTrophees& trophees,
    ParametresGameplay& outGameplay)
{
    outGameplay.modeMinion = ModeAttributionMinion::Fixe;
    outGameplay.modeJeu = ModeJeu::Solo;
    outGameplay.iaEnnemiActive = true;
    outGameplay.maxMinionsEcran = AppConstants::DEFAUT_MAX_MINIONS_ECRAN;
    outGameplay.maxInvocationsManche = AppConstants::DEFAUT_MAX_INVOCATIONS_MANCHE;
    outGameplay.choixBoss1v1 = ChoixBoss1v1::Aleatoire;
    outGameplay.choixHeros = TypeHeros::HeroKnight;
    outGameplay.choixArene = ChoixArene::ProgressionManche;

    std::ifstream fichier(cheminFichier);
    if (!fichier.is_open()) {
        return false;
    }

    bool globalPresentDansFichier = false;
    std::string ligne;
    while (std::getline(fichier, ligne)) {
        if (ligne.empty() || ligne[0] == '#') {
            continue;
        }

        std::size_t posEgal = ligne.find('=');
        if (posEgal == std::string::npos) {
            continue;
        }

        std::string cle = ligne.substr(0, posEgal);
        std::string valeurStr = ligne.substr(posEgal + 1);

        try {
            if (cle == "volume_musique") {
                audio.setVolumeMusique(std::stof(valeurStr));
            }
            else if (cle == "volume_sfx_global") {
                audio.setVolumeSfxGlobal(std::stof(valeurStr));
            }
            else if (cle == AppConstants::CLE_CONFIG_MODE_ATTRIBUTION_MINION) {
                if (valeurStr == "aleatoire" || valeurStr == "1") {
                    outGameplay.modeMinion = ModeAttributionMinion::Aleatoire;
                }
                else {
                    outGameplay.modeMinion = ModeAttributionMinion::Fixe;
                }
            }
            else if (cle == AppConstants::CLE_CONFIG_MODE_JEU) {
                if (valeurStr == "1v1_clavier_manette" || valeurStr == "1") {
                    outGameplay.modeJeu = ModeJeu::UnContreUnClavierManette;
                }
                else if (valeurStr == "1v1_manette_manette" || valeurStr == "2") {
                    outGameplay.modeJeu = ModeJeu::UnContreUnDeuxManettes;
                }
                else {
                    outGameplay.modeJeu = ModeJeu::Solo;
                }
            }
            else if (cle == AppConstants::CLE_CONFIG_IA_ENNEMI_ACTIVE) {
                outGameplay.iaEnnemiActive = (valeurStr != "0" && valeurStr != "false" && valeurStr != "off");
            }
            else if (cle == AppConstants::CLE_CONFIG_MAX_MINIONS_ECRAN) {
                outGameplay.maxMinionsEcran = std::clamp(
                    std::stoi(valeurStr),
                    AppConstants::MIN_MINIONS_SIMULTANES,
                    AppConstants::MAX_MINIONS_SIMULTANES_CONFIG
                );
            }
            else if (cle == AppConstants::CLE_CONFIG_MAX_MINIONS_MANCHE) {
                outGameplay.maxInvocationsManche = std::clamp(
                    std::stoi(valeurStr),
                    AppConstants::MIN_INVOCATIONS_MANCHE,
                    AppConstants::MAX_INVOCATIONS_MANCHE
                );
            }
            else if (cle == AppConstants::CLE_CONFIG_CHOIX_BOSS_1V1) {
                int valBoss = std::clamp(std::stoi(valeurStr), 0, AppConstants::NB_CHOIX_BOSS_1V1 - 1);
                outGameplay.choixBoss1v1 = static_cast<ChoixBoss1v1>(valBoss);
            }
            else if (cle == AppConstants::CLE_CONFIG_CHOIX_HEROS) {
                int valHeros = std::clamp(std::stoi(valeurStr), 0, AppConstants::NB_HEROS_JOUABLES - 1);
                outGameplay.choixHeros = static_cast<TypeHeros>(valHeros);
            }
            else if (cle == AppConstants::CLE_CONFIG_CHOIX_ARENE) {
                int valArene = std::clamp(std::stoi(valeurStr), 0, AppConstants::NB_CHOIX_ARENE - 1);
                outGameplay.choixArene = static_cast<ChoixArene>(valArene);
            }
            else if (cle.rfind("balance_son_", 0) == 0) {
                int indexSon = std::stoi(cle.substr(12));
                if (indexSon >= 0 && indexSon < static_cast<int>(IdSon::NombreSons)) {
                    audio.setBalanceSon(static_cast<IdSon>(indexSon), std::stof(valeurStr));
                }
            }
            else if (cle.rfind("bouton_action_", 0) == 0) {
                int indexAction = std::stoi(cle.substr(14));
                unsigned int bouton = static_cast<unsigned int>(std::stoul(valeurStr));
                ActionManette action = static_cast<ActionManette>(indexAction);
                if (action != ActionManette::Aucune && action != ActionManette::Pause) {
                    manette.assignerBoutonAction(action, bouton);
                }
            }
            else {
                int valeurInt = std::max(0, std::stoi(valeurStr));
                if (trophees.chargerDepuisCleValeur(cle, valeurInt) && cle == "minions_global_abattus") {
                    globalPresentDansFichier = true;
                }
            }
        }
        catch (...) {
        }
    }

    if (!globalPresentDansFichier) {
        const Trophee* tBat = trophees.getTrophee(CategorieTrophee::ChauveSouris);
        const Trophee* tSlime = trophees.getTrophee(CategorieTrophee::Slime);
        const Trophee* tRat = trophees.getTrophee(CategorieTrophee::Rat);
        const Trophee* tMimic = trophees.getTrophee(CategorieTrophee::Mimic);
        const Trophee* tSquelette = trophees.getTrophee(CategorieTrophee::Squelette);
        Trophee* tGlobal = trophees.getTropheeMutable(CategorieTrophee::MinionsGlobal);
        if (tGlobal != nullptr) {
            int total = (tBat ? tBat->getCompteur() : 0) +
                (tSlime ? tSlime->getCompteur() : 0) +
                (tRat ? tRat->getCompteur() : 0) +
                (tMimic ? tMimic->getCompteur() : 0) +
                (tSquelette ? tSquelette->getCompteur() : 0);
            tGlobal->definirCompteur(total);
        }
    }

    return true;
}


bool GestionnaireConfig::sauvegarder(
    const std::string& cheminFichier,
    const GestionnaireAudio& audio,
    const GestionnaireManette& manette,
    const GestionnaireTrophees& trophees,
    const ParametresGameplay& gameplay)
{
    std::ofstream fichier(cheminFichier, std::ios::trunc);
    if (!fichier.is_open()) {
        return false;
    }

    fichier << "# Configuration sauvegardee automatiquement - Hero Knight vs Arene\n";
    fichier << "volume_musique=" << audio.getVolumeMusique() << "\n";
    fichier << "volume_sfx_global=" << audio.getVolumeSfxGlobal() << "\n";
    fichier << AppConstants::CLE_CONFIG_MODE_ATTRIBUTION_MINION << "="
        << (gameplay.modeMinion == ModeAttributionMinion::Aleatoire ? "aleatoire" : "fixe") << "\n";

    std::string modeJeuStr = "solo";
    if (gameplay.modeJeu == ModeJeu::UnContreUnClavierManette) {
        modeJeuStr = "1v1_clavier_manette";
    }
    else if (gameplay.modeJeu == ModeJeu::UnContreUnDeuxManettes) {
        modeJeuStr = "1v1_manette_manette";
    }
    fichier << AppConstants::CLE_CONFIG_MODE_JEU << "=" << modeJeuStr << "\n";
    fichier << AppConstants::CLE_CONFIG_IA_ENNEMI_ACTIVE << "=" << (gameplay.iaEnnemiActive ? "1" : "0") << "\n";
    fichier << AppConstants::CLE_CONFIG_MAX_MINIONS_ECRAN << "=" << gameplay.maxMinionsEcran << "\n";
    fichier << AppConstants::CLE_CONFIG_MAX_MINIONS_MANCHE << "=" << gameplay.maxInvocationsManche << "\n";
    fichier << AppConstants::CLE_CONFIG_CHOIX_BOSS_1V1 << "=" << static_cast<int>(gameplay.choixBoss1v1) << "\n";
    fichier << AppConstants::CLE_CONFIG_CHOIX_HEROS << "=" << static_cast<int>(gameplay.choixHeros) << "\n";
    fichier << AppConstants::CLE_CONFIG_CHOIX_ARENE << "=" << static_cast<int>(gameplay.choixArene) << "\n";

    trophees.ecrireDansFluxConfig(fichier);

    constexpr std::size_t nbSons = static_cast<std::size_t>(IdSon::NombreSons);
    for (std::size_t i = 0; i < nbSons; ++i) {
        IdSon id = static_cast<IdSon>(i);
        fichier << "balance_son_" << i << "=" << audio.getBalanceSon(id) << "\n";
    }

    const std::vector<ActionManette> actionsSauvegardees = {
        ActionManette::Sauter,
        ActionManette::Roulade,
        ActionManette::Attaque1,
        ActionManette::Attaque2,
        ActionManette::Attaque3,
        ActionManette::SubirDegatTest,
        ActionManette::ChangerPersonnage
    };

    for (ActionManette act : actionsSauvegardees) {
        fichier << "bouton_action_" << static_cast<int>(act) << "=" << manette.getBoutonPourAction(act) << "\n";
    }

    return true;
}