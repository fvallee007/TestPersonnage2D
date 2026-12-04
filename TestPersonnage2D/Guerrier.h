#pragma once
#include <vector>
#include <string>
#include "Personnage.h"

class Guerrier : public Personnage {
public:
    Guerrier();

    bool initialiser(const sf::Font& police) override;
    TypeHeros getTypeHeros() const override { return TypeHeros::Guerrier; }
    std::string getNomAffichage() const override { return "GUERRIER"; }

    void attaquer(int numeroAttaque) override;
    bool aUneAttaqueActive() const override;
    int getDegatsAttaqueActive() const override;
    sf::FloatRect getHurtbox() const override;
    sf::FloatRect getHitboxAttaque() const override;

protected:
    float getOffsetBarreVieY() const override;
    bool aUneAnimationChute() const override { return true; }
    bool peutParer() const override { return true; }
    float getReductionDegatsParade() const override { return 0.65f; }
    bool peutEsquiver() const override { return false; }
    void mettreAJourSprite() override;

private:
    void calculerPivotsCorporels(const std::string& cheminFichier, int nbPlans, bool ignorerPixelsBlancs, std::vector<float>& outPivotsX) const;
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