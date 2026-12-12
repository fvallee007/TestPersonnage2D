#pragma once
#include <vector>
#include <string>
#include "Personnage.h"

class WaterPriestess : public Personnage {
public:
    WaterPriestess();

    bool initialiser(const sf::Font& police) override;
    TypeHeros getTypeHeros() const override { return TypeHeros::WaterPriestess; }
    std::string getNomAffichage() const override { return "WATER PRIESTESS"; }

    void rouler(const GestionnaireManette& manette, SourceControle source = SourceControle::ClavierEtManette) override;
    void attaquer(int numeroAttaque) override;
    bool aUneAttaqueActive() const override;
    int getDegatsAttaqueActive() const override;
    sf::FloatRect getHurtbox() const override;
    sf::FloatRect getHitboxAttaque() const override;

    void mettreAJour(
        float dt,
        bool estControle,
        const std::vector<sf::FloatRect>& plateformes,
        const GestionnaireManette& manette,
        SourceControle source = SourceControle::ClavierEtManette
    ) override;

protected:
    float getOffsetBarreVieY() const override;
    bool peutParer() const override { return false; }
    bool peutEsquiver() const override { return true; }
    float getVitesseEsquive() const override;
    float getCoutEnduranceEsquive() const override;
    std::string getNomEsquive() const override { return "REFLUX AQUATIQUE"; }
    void mettreAJourSprite() override;

private:
    void calculerAncrageFixeLigne(int ligneCible, int nbPlansLigne, float& outPivotX, float& outBasPiedsY) const;

private:
    float m_pivotFixeX;
    float m_basPiedsFixeY;
};