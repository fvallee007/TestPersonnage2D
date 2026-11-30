#include "GestionnaireAudio.h"
#include "AppConstants.h"
#include <algorithm>
#include <cmath>
#include <random>

namespace {
    constexpr double PI = 3.14159265358979323846;

    sf::Int16 convertirEchantillon(double valeurNormalisee) {
        double clampVal = std::clamp(valeurNormalisee, -1.0, 1.0);
        return static_cast<sf::Int16>(clampVal * 32767.0);
    }
}

GestionnaireAudio::GestionnaireAudio()
    : m_indexCanalCourant(0)
    , m_utiliseMusiqueFichier(false)
    , m_volumeMusique(AppConstants::VOLUME_MUSIQUE_DEFAUT)
    , m_volumeSfxGlobal(AppConstants::VOLUME_SFX_GLOBAL_DEFAUT)
{
    m_balancesIndividuelles.fill(1.0f);

    // Pré-réglages de l'égaliseur individuel pour équilibrer les fréquences et intensités
    m_balancesIndividuelles[static_cast<std::size_t>(IdSon::EpeeAttaque1)] = 0.75f;
    m_balancesIndividuelles[static_cast<std::size_t>(IdSon::EpeeAttaque2)] = 0.85f;
    m_balancesIndividuelles[static_cast<std::size_t>(IdSon::EpeeAttaque3)] = 1.05f;
    m_balancesIndividuelles[static_cast<std::size_t>(IdSon::ImpactEpeeChair)] = 1.00f;
    m_balancesIndividuelles[static_cast<std::size_t>(IdSon::ParadeBouclier)] = 1.15f;
    m_balancesIndividuelles[static_cast<std::size_t>(IdSon::RouladeEsquive)] = 0.75f;
    m_balancesIndividuelles[static_cast<std::size_t>(IdSon::SautHero)] = 0.65f;
    m_balancesIndividuelles[static_cast<std::size_t>(IdSon::AtterrissageHero)] = 0.60f;
    m_balancesIndividuelles[static_cast<std::size_t>(IdSon::BlessureHero)] = 1.05f;
    m_balancesIndividuelles[static_cast<std::size_t>(IdSon::EnduranceEpuisee)] = 0.65f;
    m_balancesIndividuelles[static_cast<std::size_t>(IdSon::TirBouleDeFeu)] = 0.85f;
    m_balancesIndividuelles[static_cast<std::size_t>(IdSon::ExplosionBouleDeFeu)] = 0.95f;
    m_balancesIndividuelles[static_cast<std::size_t>(IdSon::ChargeAuraPsychique)] = 0.80f;
    m_balancesIndividuelles[static_cast<std::size_t>(IdSon::OndePsychiqueExplosion)] = 1.10f;
    m_balancesIndividuelles[static_cast<std::size_t>(IdSon::StunWormRoulade)] = 0.95f;
    m_balancesIndividuelles[static_cast<std::size_t>(IdSon::FinDuel)] = 1.00f;
    m_balancesIndividuelles[static_cast<std::size_t>(IdSon::TorrentFlammeWizard)] = 0.95f;
    m_balancesIndividuelles[static_cast<std::size_t>(IdSon::ChampMagnetiqueWizard)] = 0.88f;
    m_balancesIndividuelles[static_cast<std::size_t>(IdSon::LevitationWizard)] = 0.55f;
    m_balancesIndividuelles[static_cast<std::size_t>(IdSon::OrbeArcaniqueSorciere)] = 0.88f;
    m_balancesIndividuelles[static_cast<std::size_t>(IdSon::ZoneFoudreSorciere)] = 1.00f;
    m_balancesIndividuelles[static_cast<std::size_t>(IdSon::PiqueChauveSouris)] = 0.82f;
    m_balancesIndividuelles[static_cast<std::size_t>(IdSon::TropheeDebloque)] = 1.05f;
}

void GestionnaireAudio::initialiser() {
    chargerOuSynthetiserSon(IdSon::EpeeAttaque1, "epee_attaque_1");
    chargerOuSynthetiserSon(IdSon::EpeeAttaque2, "epee_attaque_2");
    chargerOuSynthetiserSon(IdSon::EpeeAttaque3, "epee_attaque_3");
    chargerOuSynthetiserSon(IdSon::ImpactEpeeChair, "impact_epee");
    chargerOuSynthetiserSon(IdSon::ParadeBouclier, "parade_bouclier");
    chargerOuSynthetiserSon(IdSon::RouladeEsquive, "roulade");
    chargerOuSynthetiserSon(IdSon::SautHero, "saut");
    chargerOuSynthetiserSon(IdSon::AtterrissageHero, "atterrissage");
    chargerOuSynthetiserSon(IdSon::BlessureHero, "blessure_hero");
    chargerOuSynthetiserSon(IdSon::EnduranceEpuisee, "endurance_epuisee");
    chargerOuSynthetiserSon(IdSon::TirBouleDeFeu, "tir_boule_feu");
    chargerOuSynthetiserSon(IdSon::ExplosionBouleDeFeu, "explosion_feu");
    chargerOuSynthetiserSon(IdSon::ChargeAuraPsychique, "charge_psychique");
    chargerOuSynthetiserSon(IdSon::OndePsychiqueExplosion, "onde_psychique");
    chargerOuSynthetiserSon(IdSon::StunWormRoulade, "stun_worm");
    chargerOuSynthetiserSon(IdSon::FinDuel, "fin_duel");
    chargerOuSynthetiserSon(IdSon::TorrentFlammeWizard, "torrent_flamme_wizard");
    chargerOuSynthetiserSon(IdSon::ChampMagnetiqueWizard, "champ_magnetique_wizard");
    chargerOuSynthetiserSon(IdSon::LevitationWizard, "levitation_wizard");
    chargerOuSynthetiserSon(IdSon::OrbeArcaniqueSorciere, "orbe_arcanique_sorciere");
    chargerOuSynthetiserSon(IdSon::ZoneFoudreSorciere, "zone_foudre_sorciere");
    chargerOuSynthetiserSon(IdSon::PiqueChauveSouris, "pique_chauve_souris");
    chargerOuSynthetiserSon(IdSon::TropheeDebloque, "trophee_debloque");

    // Tentative de chargement de la musique d'arène sur disque (.ogg puis .wav), sinon boucle procédurale
    if (m_musiqueFichier.openFromFile(AppConstants::DOSSIER_AUDIO + "musique_arene.ogg") ||
        m_musiqueFichier.openFromFile(AppConstants::DOSSIER_AUDIO + "musique_arene.wav")) {
        m_utiliseMusiqueFichier = true;
        m_musiqueFichier.setLoop(true);
    }
    else {
        m_utiliseMusiqueFichier = false;
        std::vector<sf::Int16> echantillonsMusique;
        genererBoucleMusiqueSecours(echantillonsMusique);
        if (m_bufferMusiqueSecours.loadFromSamples(
            echantillonsMusique.data(), echantillonsMusique.size(), 1, AppConstants::FREQUENCE_ECHANTILLONNAGE_AUDIO)) {
            m_musiqueSecours.setBuffer(m_bufferMusiqueSecours);
            m_musiqueSecours.setLoop(true);
        }
    }

    appliquerVolumesActifs();
}

bool GestionnaireAudio::chargerOuSynthetiserSon(IdSon id, const std::string& nomFichierBase) {
    std::size_t index = static_cast<std::size_t>(id);
    std::string cheminWav = AppConstants::DOSSIER_AUDIO + nomFichierBase + ".wav";
    std::string cheminOgg = AppConstants::DOSSIER_AUDIO + nomFichierBase + ".ogg";

    if (m_buffers[index].loadFromFile(cheminWav) || m_buffers[index].loadFromFile(cheminOgg)) {
        return true;
    }

    std::vector<sf::Int16> echantillons;
    synthetiserSon(id, echantillons);
    return m_buffers[index].loadFromSamples(
        echantillons.data(), echantillons.size(), 1, AppConstants::FREQUENCE_ECHANTILLONNAGE_AUDIO
    );
}

void GestionnaireAudio::jouerSon(IdSon id, float pitch) {
    std::size_t indexSon = static_cast<std::size_t>(id);
    if (indexSon >= NB_SONS || m_buffers[indexSon].getSampleCount() == 0) {
        return;
    }

    float volumeFinal = std::clamp(m_volumeSfxGlobal * m_balancesIndividuelles[indexSon], 0.0f, 100.0f);
    if (volumeFinal <= 0.01f) {
        return;
    }

    sf::Sound& canal = m_canauxSfx[m_indexCanalCourant];
    m_indexCanalCourant = (m_indexCanalCourant + 1) % NB_CANAUX_SIMULTANES;

    canal.setBuffer(m_buffers[indexSon]);
    canal.setVolume(volumeFinal);
    canal.setPitch(pitch);
    canal.play();
}

void GestionnaireAudio::demarrerMusique() {
    if (m_utiliseMusiqueFichier) {
        if (m_musiqueFichier.getStatus() != sf::SoundSource::Playing) {
            m_musiqueFichier.play();
        }
    }
    else {
        if (m_musiqueSecours.getStatus() != sf::SoundSource::Playing) {
            m_musiqueSecours.play();
        }
    }
}

void GestionnaireAudio::mettreEnPauseMusique(bool pause) {
    if (m_utiliseMusiqueFichier) {
        if (pause && m_musiqueFichier.getStatus() == sf::SoundSource::Playing) {
            m_musiqueFichier.pause();
        }
        else if (!pause && m_musiqueFichier.getStatus() == sf::SoundSource::Paused) {
            m_musiqueFichier.play();
        }
    }
    else {
        if (pause && m_musiqueSecours.getStatus() == sf::SoundSource::Playing) {
            m_musiqueSecours.pause();
        }
        else if (!pause && m_musiqueSecours.getStatus() == sf::SoundSource::Paused) {
            m_musiqueSecours.play();
        }
    }
}

void GestionnaireAudio::arreterMusique() {
    if (m_utiliseMusiqueFichier) {
        m_musiqueFichier.stop();
    }
    else {
        m_musiqueSecours.stop();
    }
}

void GestionnaireAudio::setVolumeMusique(float volume) {
    m_volumeMusique = std::clamp(volume, 0.0f, 100.0f);
    appliquerVolumesActifs();
}

float GestionnaireAudio::getVolumeMusique() const {
    return m_volumeMusique;
}

void GestionnaireAudio::setVolumeSfxGlobal(float volume) {
    m_volumeSfxGlobal = std::clamp(volume, 0.0f, 100.0f);
}

float GestionnaireAudio::getVolumeSfxGlobal() const {
    return m_volumeSfxGlobal;
}

void GestionnaireAudio::setBalanceSon(IdSon id, float multiplicateur) {
    std::size_t index = static_cast<std::size_t>(id);
    if (index < NB_SONS) {
        m_balancesIndividuelles[index] = std::clamp(multiplicateur, 0.0f, 1.5f);
    }
}

float GestionnaireAudio::getBalanceSon(IdSon id) const {
    std::size_t index = static_cast<std::size_t>(id);
    if (index < NB_SONS) {
        return m_balancesIndividuelles[index];
    }
    return 1.0f;
}

std::string GestionnaireAudio::getNomSon(IdSon id) {
    switch (id) {
    case IdSon::EpeeAttaque1:           return "Epee - Attaque 1";
    case IdSon::EpeeAttaque2:           return "Epee - Attaque 2";
    case IdSon::EpeeAttaque3:           return "Epee - Attaque 3";
    case IdSon::ImpactEpeeChair:        return "Impact Epee";
    case IdSon::ParadeBouclier:         return "Parade Bouclier";
    case IdSon::RouladeEsquive:         return "Roulade Esquive";
    case IdSon::SautHero:               return "Saut Chevalier";
    case IdSon::AtterrissageHero:       return "Atterrissage";
    case IdSon::BlessureHero:           return "Blessure Chevalier";
    case IdSon::EnduranceEpuisee:       return "Endurance Epuisee";
    case IdSon::TirBouleDeFeu:          return "Tir Boule de Feu";
    case IdSon::ExplosionBouleDeFeu:    return "Explosion Feu";
    case IdSon::ChargeAuraPsychique:    return "Charge Aura Psychique";
    case IdSon::OndePsychiqueExplosion: return "Onde Psychique";
    case IdSon::StunWormRoulade:        return "Stun Worm (Roulade)";
    case IdSon::FinDuel:                return "Fin de Duel";
    case IdSon::TorrentFlammeWizard:    return "Torrent Flammes Wizard";
    case IdSon::ChampMagnetiqueWizard:  return "Attraction Magnetique";
    case IdSon::LevitationWizard:       return "Levitation Wizard";
    case IdSon::OrbeArcaniqueSorciere:  return "Orbe Arcanique Sorciere";
    case IdSon::ZoneFoudreSorciere:     return "Faille Foudre Sorciere";
    case IdSon::PiqueChauveSouris:      return "Pique Chauve-Souris";
    case IdSon::TropheeDebloque:        return "Trophee Debloque";
    default:                            return "Son Inconnu";
    }
}

void GestionnaireAudio::appliquerVolumesActifs() {
    if (m_utiliseMusiqueFichier) {
        m_musiqueFichier.setVolume(m_volumeMusique);
    }
    else {
        m_musiqueSecours.setVolume(m_volumeMusique);
    }
}

void GestionnaireAudio::synthetiserSon(IdSon id, std::vector<sf::Int16>& echantillons) {
    const double sr = static_cast<double>(AppConstants::FREQUENCE_ECHANTILLONNAGE_AUDIO);
    std::mt19937 rng(static_cast<unsigned int>(id) * 1337u + 42u);
    std::uniform_real_distribution<double> bruitDist(-1.0, 1.0);

    auto allouerDuree = [&](double dureeSec) {
        std::size_t nb = static_cast<std::size_t>(dureeSec * sr);
        echantillons.assign(nb, 0);
        return nb;
        };

    switch (id) {
    case IdSon::EpeeAttaque1:
    case IdSon::EpeeAttaque2:
    case IdSon::EpeeAttaque3: {
        double duree = (id == IdSon::EpeeAttaque3) ? 0.26 : ((id == IdSon::EpeeAttaque2) ? 0.20 : 0.16);
        double freqBase = (id == IdSon::EpeeAttaque3) ? 190.0 : ((id == IdSon::EpeeAttaque2) ? 280.0 : 370.0);
        std::size_t nb = allouerDuree(duree);
        double filtre = 0.0;
        for (std::size_t i = 0; i < nb; ++i) {
            double t = static_cast<double>(i) / sr;
            double u = t / duree;
            double env = std::sin(PI * std::pow(u, 0.65));
            double bruit = bruitDist(rng);
            filtre = 0.72 * filtre + 0.28 * bruit;
            double sifflement = std::sin(2.0 * PI * (freqBase * (1.3 - 0.8 * u)) * t);
            echantillons[i] = convertirEchantillon((filtre * 0.65 + sifflement * 0.35) * env * 0.85);
        }
        break;
    }

    case IdSon::ImpactEpeeChair: {
        double duree = 0.22;
        std::size_t nb = allouerDuree(duree);
        for (std::size_t i = 0; i < nb; ++i) {
            double t = static_cast<double>(i) / sr;
            double env = std::exp(-t * 22.0);
            double grave = std::sin(2.0 * PI * (145.0 * std::exp(-t * 9.0)) * t);
            double tranchant = bruitDist(rng) * std::exp(-t * 35.0);
            echantillons[i] = convertirEchantillon((grave * 0.65 + tranchant * 0.45) * env * 0.95);
        }
        break;
    }

    case IdSon::ParadeBouclier: {
        double duree = 0.42;
        std::size_t nb = allouerDuree(duree);
        for (std::size_t i = 0; i < nb; ++i) {
            double t = static_cast<double>(i) / sr;
            double env = std::exp(-t * 9.5);
            double h1 = std::sin(2.0 * PI * 980.0 * t);
            double h2 = std::sin(2.0 * PI * 1475.0 * t) * 0.7;
            double h3 = std::sin(2.0 * PI * 2340.0 * t) * 0.45;
            double choc = bruitDist(rng) * std::exp(-t * 60.0) * 0.6;
            echantillons[i] = convertirEchantillon(((h1 + h2 + h3) * 0.42 + choc) * env * 0.90);
        }
        break;
    }

    case IdSon::RouladeEsquive: {
        double duree = 0.28;
        std::size_t nb = allouerDuree(duree);
        double filtre = 0.0;
        for (std::size_t i = 0; i < nb; ++i) {
            double t = static_cast<double>(i) / sr;
            double u = t / duree;
            double env = std::sin(PI * u);
            filtre = 0.85 * filtre + 0.15 * bruitDist(rng);
            double souffle = std::sin(2.0 * PI * (120.0 + 70.0 * std::sin(PI * u)) * t);
            echantillons[i] = convertirEchantillon((filtre * 0.75 + souffle * 0.25) * env * 0.80);
        }
        break;
    }

    case IdSon::SautHero: {
        double duree = 0.15;
        std::size_t nb = allouerDuree(duree);
        for (std::size_t i = 0; i < nb; ++i) {
            double t = static_cast<double>(i) / sr;
            double u = t / duree;
            double env = (1.0 - u) * std::min(1.0, u * 12.0);
            double freq = 180.0 + 260.0 * u;
            echantillons[i] = convertirEchantillon(std::sin(2.0 * PI * freq * t) * env * 0.65);
        }
        break;
    }

    case IdSon::AtterrissageHero: {
        double duree = 0.12;
        std::size_t nb = allouerDuree(duree);
        for (std::size_t i = 0; i < nb; ++i) {
            double t = static_cast<double>(i) / sr;
            double env = std::exp(-t * 34.0);
            double thud = std::sin(2.0 * PI * (95.0 * std::exp(-t * 14.0)) * t);
            echantillons[i] = convertirEchantillon((thud * 0.8 + bruitDist(rng) * 0.2) * env * 0.75);
        }
        break;
    }

    case IdSon::BlessureHero: {
        double duree = 0.30;
        std::size_t nb = allouerDuree(duree);
        for (std::size_t i = 0; i < nb; ++i) {
            double t = static_cast<double>(i) / sr;
            double env = std::exp(-t * 12.0);
            double onde = std::sin(2.0 * PI * (165.0 - 75.0 * (t / duree)) * t);
            double metal = std::sin(2.0 * PI * 540.0 * t) * std::exp(-t * 25.0) * 0.4;
            echantillons[i] = convertirEchantillon((onde * 0.7 + metal + bruitDist(rng) * 0.25) * env * 0.90);
        }
        break;
    }

    case IdSon::EnduranceEpuisee: {
        double duree = 0.14;
        std::size_t nb = allouerDuree(duree);
        for (std::size_t i = 0; i < nb; ++i) {
            double t = static_cast<double>(i) / sr;
            double env = std::exp(-t * 26.0);
            double bip = std::sin(2.0 * PI * 150.0 * t) + 0.5 * std::sin(2.0 * PI * 225.0 * t);
            echantillons[i] = convertirEchantillon(bip * 0.45 * env);
        }
        break;
    }

    case IdSon::TirBouleDeFeu: {
        double duree = 0.32;
        std::size_t nb = allouerDuree(duree);
        double filtre = 0.0;
        for (std::size_t i = 0; i < nb; ++i) {
            double t = static_cast<double>(i) / sr;
            double u = t / duree;
            double env = std::sin(PI * std::pow(u, 0.5)) * std::exp(-t * 4.5);
            filtre = 0.65 * filtre + 0.35 * bruitDist(rng);
            double flamme = std::sin(2.0 * PI * (240.0 - 110.0 * u) * t);
            echantillons[i] = convertirEchantillon((filtre * 0.7 + flamme * 0.3) * env * 0.90);
        }
        break;
    }

    case IdSon::ExplosionBouleDeFeu: {
        double duree = 0.45;
        std::size_t nb = allouerDuree(duree);
        double filtre = 0.0;
        for (std::size_t i = 0; i < nb; ++i) {
            double t = static_cast<double>(i) / sr;
            double env = std::exp(-t * 8.5);
            filtre = 0.82 * filtre + 0.18 * bruitDist(rng);
            double boom = std::sin(2.0 * PI * (82.0 * std::exp(-t * 5.0)) * t);
            echantillons[i] = convertirEchantillon((filtre * 0.65 + boom * 0.55) * env * 0.95);
        }
        break;
    }

    case IdSon::ChargeAuraPsychique: {
        double duree = 0.46;
        std::size_t nb = allouerDuree(duree);
        for (std::size_t i = 0; i < nb; ++i) {
            double t = static_cast<double>(i) / sr;
            double u = t / duree;
            double env = u * (1.0 - 0.15 * std::sin(2.0 * PI * 28.0 * t));
            double freq = 140.0 + 340.0 * u * u;
            double onde = std::sin(2.0 * PI * freq * t) + 0.4 * std::sin(2.0 * PI * (freq * 1.5) * t);
            echantillons[i] = convertirEchantillon(onde * 0.55 * env);
        }
        break;
    }

    case IdSon::OndePsychiqueExplosion: {
        double duree = 0.55;
        std::size_t nb = allouerDuree(duree);
        for (std::size_t i = 0; i < nb; ++i) {
            double t = static_cast<double>(i) / sr;
            double env = std::exp(-t * 6.0);
            double sub = std::sin(2.0 * PI * (110.0 * std::exp(-t * 3.5)) * t);
            double mod = std::sin(2.0 * PI * 420.0 * t) * std::sin(2.0 * PI * 24.0 * t) * 0.45;
            echantillons[i] = convertirEchantillon((sub * 0.65 + mod + bruitDist(rng) * 0.25) * env * 0.95);
        }
        break;
    }

    case IdSon::StunWormRoulade: {
        double duree = 0.34;
        std::size_t nb = allouerDuree(duree);
        for (std::size_t i = 0; i < nb; ++i) {
            double t = static_cast<double>(i) / sr;
            double env = std::exp(-t * 10.0);
            double choc = std::sin(2.0 * PI * 130.0 * t);
            double cloche = std::sin(2.0 * PI * (680.0 + 40.0 * std::sin(2.0 * PI * 18.0 * t)) * t) * 0.5;
            echantillons[i] = convertirEchantillon((choc * 0.6 + cloche) * env * 0.85);
        }
        break;
    }

    case IdSon::FinDuel: {
        double duree = 0.90;
        std::size_t nb = allouerDuree(duree);
        const double notes[3] = { 261.63, 329.63, 392.00 }; // Do - Mi - Sol
        for (std::size_t i = 0; i < nb; ++i) {
            double t = static_cast<double>(i) / sr;
            int idxNote = std::min(2, static_cast<int>(t / 0.18));
            double tNote = t - idxNote * 0.18;
            double env = std::exp(-tNote * 4.5);
            double sig = std::sin(2.0 * PI * notes[idxNote] * t) + 0.35 * std::sin(2.0 * PI * notes[idxNote] * 2.0 * t);
            echantillons[i] = convertirEchantillon(sig * 0.55 * env);
        }
        break;
    }

    case IdSon::TorrentFlammeWizard: {
        double duree = 0.52;
        std::size_t nb = allouerDuree(duree);
        double filtre = 0.0;
        for (std::size_t i = 0; i < nb; ++i) {
            double t = static_cast<double>(i) / sr;
            double u = t / duree;
            double attaque = std::min(1.0, u * 7.0);
            double relache = std::pow(std::max(0.0, 1.0 - u), 1.4);
            double env = attaque * relache;
            filtre = 0.58 * filtre + 0.42 * bruitDist(rng);
            double grondement = std::sin(2.0 * PI * (125.0 + 45.0 * std::sin(2.0 * PI * 14.0 * t)) * t);
            double crepitement = std::sin(2.0 * PI * 520.0 * t) * std::sin(2.0 * PI * 37.0 * t) * 0.25;
            echantillons[i] = convertirEchantillon((filtre * 0.68 + grondement * 0.32 + crepitement) * env * 0.92);
        }
        break;
    }

    case IdSon::ChampMagnetiqueWizard: {
        double duree = 0.72;
        std::size_t nb = allouerDuree(duree);
        for (std::size_t i = 0; i < nb; ++i) {
            double t = static_cast<double>(i) / sr;
            double u = t / duree;
            double env = std::sin(PI * std::pow(u, 0.55)) * (0.82 + 0.18 * std::sin(2.0 * PI * 11.0 * t));
            double freqBase = 95.0 + 195.0 * u;
            double vrombissement = std::sin(2.0 * PI * freqBase * t) + 0.55 * std::sin(2.0 * PI * (freqBase * 2.0) * t);
            double harmonique = std::sin(2.0 * PI * (380.0 + 260.0 * u) * t) * std::sin(2.0 * PI * 18.0 * t) * 0.32;
            echantillons[i] = convertirEchantillon((vrombissement * 0.58 + harmonique) * env * 0.85);
        }
        break;
    }

    case IdSon::LevitationWizard: {
        double duree = 0.30;
        std::size_t nb = allouerDuree(duree);
        double filtre = 0.0;
        for (std::size_t i = 0; i < nb; ++i) {
            double t = static_cast<double>(i) / sr;
            double u = t / duree;
            double env = std::sin(PI * u);
            filtre = 0.88 * filtre + 0.12 * bruitDist(rng);
            double souffleArcanique = std::sin(2.0 * PI * (160.0 + 85.0 * std::sin(2.0 * PI * 6.0 * t)) * t) * 0.35;
            echantillons[i] = convertirEchantillon((filtre * 0.65 + souffleArcanique) * env * 0.65);
        }
        break;
    }

    case IdSon::OrbeArcaniqueSorciere: {
        double duree = 0.34;
        std::size_t nb = allouerDuree(duree);
        for (std::size_t i = 0; i < nb; ++i) {
            double t = static_cast<double>(i) / sr;
            double u = t / duree;
            double env = std::exp(-t * 8.5) * std::min(1.0, u * 18.0);
            double freq = 620.0 - 340.0 * std::pow(u, 0.7);
            double cristal = std::sin(2.0 * PI * freq * t) + 0.45 * std::sin(2.0 * PI * (freq * 1.5) * t);
            double etincelle = bruitDist(rng) * std::exp(-t * 24.0) * 0.35;
            echantillons[i] = convertirEchantillon((cristal * 0.65 + etincelle) * env * 0.88);
        }
        break;
    }

    case IdSon::ZoneFoudreSorciere: {
        double duree = 0.50;
        std::size_t nb = allouerDuree(duree);
        for (std::size_t i = 0; i < nb; ++i) {
            double t = static_cast<double>(i) / sr;
            double env = std::exp(-t * 6.5);
            double impactGrave = std::sin(2.0 * PI * (92.0 * std::exp(-t * 4.5)) * t);
            double arcElectrique = std::sin(2.0 * PI * 740.0 * t) * std::sin(2.0 * PI * 43.0 * t) * 0.45;
            double crepitement = bruitDist(rng) * std::exp(-t * 14.0) * 0.45;
            echantillons[i] = convertirEchantillon((impactGrave * 0.60 + arcElectrique + crepitement) * env * 0.94);
        }
        break;
    }

    case IdSon::PiqueChauveSouris: {
        double duree = 0.28;
        std::size_t nb = allouerDuree(duree);
        double filtre = 0.0;
        for (std::size_t i = 0; i < nb; ++i) {
            double t = static_cast<double>(i) / sr;
            double u = t / duree;
            double env = std::sin(PI * std::pow(u, 0.55));
            filtre = 0.75 * filtre + 0.25 * bruitDist(rng);
            double cri = std::sin(2.0 * PI * (1250.0 - 520.0 * u) * t) * 0.42;
            echantillons[i] = convertirEchantillon((filtre * 0.60 + cri) * env * 0.82);
        }
        break;
    }

    case IdSon::TropheeDebloque: {
        double duree = 0.95;
        std::size_t nb = allouerDuree(duree);
        const double notes[4] = { 392.00, 493.88, 587.33, 783.99 }; // Sol4 - Si4 - Ré5 - Sol5
        for (std::size_t i = 0; i < nb; ++i) {
            double t = static_cast<double>(i) / sr;
            int idxNote = std::min(3, static_cast<int>(t / 0.14));
            double tNote = t - idxNote * 0.14;
            double env = std::exp(-tNote * 3.8) * std::min(1.0, tNote * 45.0);
            double sig = std::sin(2.0 * PI * notes[idxNote] * t) + 0.40 * std::sin(2.0 * PI * notes[idxNote] * 2.0 * t);
            echantillons[i] = convertirEchantillon(sig * 0.55 * env);
        }
        break;
    }

    default:
        allouerDuree(0.05);
        break;
    }
}

void GestionnaireAudio::genererBoucleMusiqueSecours(std::vector<sf::Int16>& echantillons) {
    // Boucle musicale sombre de 8 secondes (120 BPM, 4 mesures en Ré mineur)
    const double sr = static_cast<double>(AppConstants::FREQUENCE_ECHANTILLONNAGE_AUDIO);
    const double dureeBoucle = 8.0;
    std::size_t nb = static_cast<std::size_t>(dureeBoucle * sr);
    echantillons.resize(nb);

    // Notes de basse par temps (16 temps de 0.5s) : Ré2, Ré2, Fa2, Sol2, La2, La2, Sib2, La2...
    const double basseNotes[16] = {
        73.42, 73.42, 87.31, 98.00,
        110.00, 110.00, 116.54, 110.00,
        73.42, 73.42, 87.31, 98.00,
        110.00, 98.00, 87.31, 82.41
    };

    // Arpège discret en arrière-plan (32 croches de 0.25s)
    const double arpegeNotes[8] = { 293.66, 349.23, 440.00, 349.23, 329.63, 392.00, 440.00, 329.63 };

    for (std::size_t i = 0; i < nb; ++i) {
        double t = static_cast<double>(i) / sr;
        int idxTemps = static_cast<int>(t / 0.5) % 16;
        double tTemps = std::fmod(t, 0.5);
        double envBasse = std::exp(-tTemps * 4.2) * std::min(1.0, tTemps * 40.0);

        double freqBasse = basseNotes[idxTemps];
        double basse = (std::sin(2.0 * PI * freqBasse * t) * 0.7 +
            std::sin(2.0 * PI * freqBasse * 2.0 * t) * 0.25) * envBasse;

        int idxCroche = static_cast<int>(t / 0.25) % 8;
        double tCroche = std::fmod(t, 0.25);
        double envArp = std::exp(-tCroche * 9.0) * std::min(1.0, tCroche * 60.0);
        double arpege = std::sin(2.0 * PI * arpegeNotes[idxCroche] * t) * envArp * 0.22;

        // Nappe grave continue très douce
        double nappe = std::sin(2.0 * PI * 146.83 * t) * 0.10;

        echantillons[i] = convertirEchantillon((basse * 0.55 + arpege + nappe) * 0.65);
    }
}