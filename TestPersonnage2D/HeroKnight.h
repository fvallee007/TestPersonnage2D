#pragma once
#include "Personnage.h"

class HeroKnight : public Personnage {
public:
    HeroKnight();

    bool initialiser(const sf::Font& police) override;
    TypeHeros getTypeHeros() const override { return TypeHeros::HeroKnight; }
    std::string getNomAffichage() const override { return "CHEVALIER"; }

    bool peutEtourdirParRoulade() const override;
    bool aUneAttaqueActive() const override;
    int getDegatsAttaqueActive() const override;

protected:
    bool peutParer() const override { return true; }
    float getReductionDegatsParade() const override { return 1.0f; }
    bool peutEsquiver() const override { return true; }
    std::string getNomEsquive() const override { return "ROULADE D'ESQUIVE"; }
    void mettreAJourSprite() override;
};