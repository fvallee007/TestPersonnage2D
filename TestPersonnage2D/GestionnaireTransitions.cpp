#include "GestionnaireTransitions.h"
#include <algorithm>

GestionnaireTransitions::GestionnaireTransitions()
    : m_actionTransitionNoir(ActionTransitionNoir::Aucune)
    , m_transitionEnFermeture(false)
    , m_timerTransitionNoir(0.0f)
    , m_dureeTransitionNoirTotale(AppConstants::DUREE_FONDU_TRANSITION_OUVERTURE)
{
}

void GestionnaireTransitions::declencher(ActionTransitionNoir action, GestionnaireAudio& audio) {
    if (m_transitionEnFermeture) {
        return;
    }

    m_actionTransitionNoir = action;
    m_transitionEnFermeture = true;
    m_dureeTransitionNoirTotale = AppConstants::DUREE_FONDU_TRANSITION_FERMETURE;
    m_timerTransitionNoir = m_dureeTransitionNoirTotale;
    audio.jouerSon(IdSon::ParadeBouclier);
}

void GestionnaireTransitions::demarrerOuverture(float duree) {
    m_transitionEnFermeture = false;
    m_actionTransitionNoir = ActionTransitionNoir::Aucune;
    m_dureeTransitionNoirTotale = duree;
    m_timerTransitionNoir = m_dureeTransitionNoirTotale;
}

ActionTransitionNoir GestionnaireTransitions::mettreAJour(float dt) {
    if (m_timerTransitionNoir <= 0.0f) {
        return ActionTransitionNoir::Aucune;
    }

    m_timerTransitionNoir = std::max(0.0f, m_timerTransitionNoir - dt);
    if (m_transitionEnFermeture && m_timerTransitionNoir <= 0.0f) {
        ActionTransitionNoir actionAExecuter = m_actionTransitionNoir;
        m_actionTransitionNoir = ActionTransitionNoir::Aucune;
        m_transitionEnFermeture = false;
        return actionAExecuter;
    }

    return ActionTransitionNoir::Aucune;
}

void GestionnaireTransitions::dessiner(sf::RenderWindow& fenetre, const GestionnaireAffichage& affichage) const {
    affichage.dessinerTransitionNoir(
        fenetre,
        m_timerTransitionNoir,
        m_dureeTransitionNoirTotale,
        m_transitionEnFermeture
    );
}