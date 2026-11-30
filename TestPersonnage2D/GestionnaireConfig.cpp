#include "GestionnaireConfig.h"
#include <fstream>
#include <sstream>
#include <vector>
#include <algorithm>

bool GestionnaireConfig::charger(const std::string& cheminFichier, GestionnaireAudio& audio, GestionnaireManette& manette, int& outChauvesSourisAbattues) {
    outChauvesSourisAbattues = 0;

    std::ifstream fichier(cheminFichier);
    if (!fichier.is_open()) {
        return false;
    }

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
            else if (cle == "chauves_souris_abattues") {
                outChauvesSourisAbattues = std::max(0, std::stoi(valeurStr));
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
        }
        catch (...) {
            // Ignore toute ligne corrompue sans bloquer le démarrage
        }
    }

    return true;
}

bool GestionnaireConfig::sauvegarder(const std::string& cheminFichier, const GestionnaireAudio& audio, const GestionnaireManette& manette, int chauvesSourisAbattues) {
    std::ofstream fichier(cheminFichier, std::ios::trunc);
    if (!fichier.is_open()) {
        return false;
    }

    fichier << "# Configuration sauvegardee automatiquement - Hero Knight vs Arene\n";
    fichier << "volume_musique=" << audio.getVolumeMusique() << "\n";
    fichier << "volume_sfx_global=" << audio.getVolumeSfxGlobal() << "\n";
    fichier << "chauves_souris_abattues=" << std::max(0, chauvesSourisAbattues) << "\n";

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