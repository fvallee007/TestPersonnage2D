#pragma once
#include "Entite.h"
#include "GestionnaireManette.h"
#include "GestionnaireAudio.h"

class ICommandeCombat {
public:
    virtual ~ICommandeCombat() = default;
    virtual void executer(Entite& cible, GestionnaireAudio& audio) = 0;
};

class CommandeSauter : public ICommandeCombat {
public:
    void executer(Entite& cible, GestionnaireAudio& audio) override {
        if (cible.sauter()) {
            audio.jouerSon(IdSon::SautHero);
        }
    }
};

class CommandeEsquiver : public ICommandeCombat {
public:
    CommandeEsquiver(const GestionnaireManette& manette, SourceControle source)
        : m_manette(manette)
        , m_source(source)
    {
    }

    void executer(Entite& cible, GestionnaireAudio& audio) override {
        cible.esquiverOuDefendre(m_manette, m_source);
        audio.jouerSon(IdSon::RouladeEsquive);
    }

private:
    const GestionnaireManette& m_manette;
    SourceControle m_source;
};

class CommandeAttaquer : public ICommandeCombat {
public:
    explicit CommandeAttaquer(int numeroAttaque)
        : m_numeroAttaque(numeroAttaque)
    {
    }

    void executer(Entite& cible, GestionnaireAudio& audio) override {
        cible.attaquer(m_numeroAttaque);
        if (m_numeroAttaque == 1) {
            audio.jouerSon(IdSon::EpeeAttaque1);
        }
        else if (m_numeroAttaque == 2) {
            audio.jouerSon(IdSon::EpeeAttaque2);
        }
        else {
            audio.jouerSon(IdSon::EpeeAttaque3);
        }
    }

private:
    int m_numeroAttaque;
};