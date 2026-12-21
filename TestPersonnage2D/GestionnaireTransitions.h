#pragma once
#include <SFML/Graphics.hpp>
#include "AppConstants.h"
#include "GestionnaireAudio.h"
#include "GestionnaireAffichage.h"

enum class ActionTransitionNoir {
    Aucune = 0,
    NouveauMatch,
    MancheSuivante,
    MatchEnLigneAutoritaire,
    RetourEcranTitre
};

class GestionnaireTransitions {
public:
    GestionnaireTransitions();

    void declencher(ActionTransitionNoir action, GestionnaireAudio& audio);
    void demarrerOuverture(float duree = AppConstants::DUREE_FONDU_TRANSITION_OUVERTURE);

    // Retourne l'action à exécuter lorsque la fermeture au noir vient de se terminer
    ActionTransitionNoir mettreAJour(float dt);

    void dessiner(sf::RenderWindow& fenetre, const GestionnaireAffichage& affichage) const;

    bool estEnFermeture() const { return m_transitionEnFermeture; }
    bool estActive() const { return m_timerTransitionNoir > 0.0f; }

private:
    ActionTransitionNoir m_actionTransitionNoir;
    bool m_transitionEnFermeture;
    float m_timerTransitionNoir;
    float m_dureeTransitionNoirTotale;
};