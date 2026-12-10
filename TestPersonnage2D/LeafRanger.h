#pragma once
#include <vector>
#include <string>
#include "Personnage.h"

class LeafRanger : public Personnage {
public:
    LeafRanger();

    bool initialiser(const sf::Font& police) override;
    TypeHeros getTypeHeros() const override { return TypeHeros::LeafRanger; }
    std::string getNomAffichage() const override { return "LEAF RANGER"; }
    void definirPositionCibleCombat(float cibleX, float cibleY) override;

    void attaquer(int numeroAttaque) override;
    bool verifierEtRecupererProjectile(EmissionProjectileHeros& outEmission) override;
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
    bool aUneAnimationChute() const override { return true; }
    bool peutParer() const override { return true; }
    float getReductionDegatsParade() const override;
    bool peutEsquiver() const override { return true; }
    float getVitesseEsquive() const override;
    float getCoutEnduranceEsquive() const override;
    std::string getNomEsquive() const override { return "GLISSADE SYLVESTRE"; }
    void mettreAJourSprite() override;

private:
    void calculerAncrageFixeLigne(int ligneCible, int nbPlansLigne, float& outPivotX, float& outBasPiedsY) const;

private:
    float m_pivotFixeX;
    float m_basPiedsFixeY;

    bool m_flecheDejaTiree;
    bool m_flechePrete;

    float m_cibleCombatX;
    float m_cibleCombatY;
    bool m_voleeDeclenchee;

    EmissionProjectileHeros m_prochaineFleche;
};