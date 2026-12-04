#pragma once
#include <vector>
#include <string>
#include "Personnage.h"

class Duelliste : public Personnage {
public:
    Duelliste();

    bool initialiser(const sf::Font& police) override;
    TypeHeros getTypeHeros() const override { return TypeHeros::Duelliste; }
    std::string getNomAffichage() const override { return "DUELLISTE"; }

    void attaquer(int numeroAttaque) override;
    bool aUneAttaqueActive() const override;
    int getDegatsAttaqueActive() const override;
    sf::FloatRect getHurtbox() const override;
    sf::FloatRect getHitboxAttaque() const override;

protected:
    float getOffsetBarreVieY() const override;
    bool aUneAnimationChute() const override { return true; }
    bool peutParer() const override { return false; }
    bool peutEsquiver() const override { return true; }
    float getVitesseEsquive() const override;
    float getDureeEsquive() const override;
    float getCoutEnduranceEsquive() const override;
    std::string getNomEsquive() const override { return "RUEE D'OMBRE"; }
    void mettreAJourSprite() override;

private:
    void calculerPivotsCorporels(const std::string& cheminFichier, int nbPlans, std::vector<float>& outPivotsX) const;
    float getDecalageCorpsX() const;

private:
    std::vector<float> m_pivotsIdleX;
    std::vector<float> m_pivotsRunX;
    std::vector<float> m_pivotsJumpX;
    std::vector<float> m_pivotsFallX;
    std::vector<float> m_pivotsAttack1X;
    std::vector<float> m_pivotsAttack2X;
    std::vector<float> m_pivotsAttack3X;
    std::vector<float> m_pivotsHurtX;
    std::vector<float> m_pivotsDeathX;
};