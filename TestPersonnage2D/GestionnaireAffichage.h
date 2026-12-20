#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include "InterfacePixel.h"

struct DonneesHudCombat {
    bool estEnLigne = false;
    bool estHote = false;
    int mancheActuelle = 1;
    int victoiresHero = 0;
    int victoiresAdversaire = 0;
    std::string nomArene;
    std::string nomGauche;
    std::string etiquetteGauche;
    std::string nomDroite;
    std::string infoMinionDroite;
    std::string libellePause;
};

class GestionnaireAffichage {
public:
    GestionnaireAffichage();

    bool initialiser();

    void mettreAJourVueFenetre(sf::RenderWindow& fenetre, unsigned int largeurFenetre, unsigned int hauteurFenetre);
    sf::Vector2f convertirSourisVersLogique(const sf::RenderWindow& fenetre, int pixelX, int pixelY) const;
    void mettreAJourCameraMonde(float dt, bool centrerSurCombattants, float posHeroX, float posAdversaireX);

    const sf::View& getVueLogique() const { return m_vueLogique; }
    const sf::View& getVueMonde() const { return m_vueMonde; }
    float getCameraCentreX() const { return m_cameraCentreX; }

    void mettreAJourTexteHud(bool estEnLigne, bool estHote, bool manetteConnectee);
    void mettreAJourScoreHud(const std::string& texteScore);
    void reinitialiserVoileFonduFinMatch();
    void setAlphaVoileFonduFinMatch(sf::Uint8 alpha);

    const sf::Font& getPoliceHud() const { return m_policeHud; }
    std::string getTexteHud() const { return m_texteHud.getString().toAnsiString(); }

    void dessinerHudCombat(sf::RenderWindow& fenetre, const InterfacePixel& kitUi, const DonneesHudCombat& donnees) const;
    void dessinerBandeauPauseReseau(sf::RenderWindow& fenetre, const InterfacePixel& kitUi) const;
    void dessinerVoileFonduFinMatch(sf::RenderWindow& fenetre) const;
    void dessinerTransitionNoir(sf::RenderWindow& fenetre, float timerTransitionNoir, float dureeTotale, bool enFermeture) const;
    void dessinerCadreFenetre(sf::RenderWindow& fenetre, bool pleinEcran) const;

private:
    sf::View m_vueLogique;
    sf::View m_vueMonde;
    float m_cameraCentreX;

    sf::Font m_policeHud;
    sf::Text m_texteHud;
    sf::RectangleShape m_fondHud;

    sf::Text m_texteScoreMatch;
    sf::RectangleShape m_fondScoreMatch;

    sf::RectangleShape m_voileFonduFinMatch;
};