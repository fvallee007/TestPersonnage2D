#pragma once
#include <SFML/Audio.hpp>
#include <array>
#include <string>
#include <vector>

enum class IdSon {
    EpeeAttaque1 = 0,
    EpeeAttaque2,
    EpeeAttaque3,
    ImpactEpeeChair,
    ParadeBouclier,
    RouladeEsquive,
    SautHero,
    AtterrissageHero,
    BlessureHero,
    EnduranceEpuisee,
    TirBouleDeFeu,
    ExplosionBouleDeFeu,
    ChargeAuraPsychique,
    OndePsychiqueExplosion,
    StunWormRoulade,
    FinDuel,
    TorrentFlammeWizard,
    ChampMagnetiqueWizard,
    LevitationWizard,
    OrbeArcaniqueSorciere,
    ZoneFoudreSorciere,
    PiqueChauveSouris,
    TropheeDebloque,
    NombreSons
};

class GestionnaireAudio {
public:
    GestionnaireAudio();

    // Charge les fichiers audio sur disque si présents, sinon synthétise des équivalents rétro en mémoire
    void initialiser();

    // Lecture d'un effet sonore (avec légère variation de hauteur optionnelle pour éviter la répétition)
    void jouerSon(IdSon id, float pitch = 1.0f);

    // Contrôle de la musique d'arène
    void demarrerMusique();
    void mettreEnPauseMusique(bool pause);
    void arreterMusique();

    // Réglages globaux (destinés au menu Pause)
    void setVolumeMusique(float volume);
    float getVolumeMusique() const;

    void setVolumeSfxGlobal(float volume);
    float getVolumeSfxGlobal() const;

    // Égaliseur / Balance individuelle par effet sonore (multiplicateur de 0.0f à 1.5f par rapport au volume SFX global)
    void setBalanceSon(IdSon id, float multiplicateur);
    float getBalanceSon(IdSon id) const;
    static std::string getNomSon(IdSon id);

private:
    bool chargerOuSynthetiserSon(IdSon id, const std::string& nomFichierBase);
    void synthetiserSon(IdSon id, std::vector<sf::Int16>& echantillons);
    void genererBoucleMusiqueSecours(std::vector<sf::Int16>& echantillons);
    void appliquerVolumesActifs();

private:
    static constexpr std::size_t NB_SONS = static_cast<std::size_t>(IdSon::NombreSons);
    static constexpr std::size_t NB_CANAUX_SIMULTANES = 16;

    std::array<sf::SoundBuffer, NB_SONS> m_buffers;
    std::array<float, NB_SONS> m_balancesIndividuelles;
    std::array<sf::Sound, NB_CANAUX_SIMULTANES> m_canauxSfx;
    std::size_t m_indexCanalCourant;

    sf::Music m_musiqueFichier;
    bool m_utiliseMusiqueFichier;
    sf::SoundBuffer m_bufferMusiqueSecours;
    sf::Sound m_musiqueSecours;

    float m_volumeMusique;
    float m_volumeSfxGlobal;
};