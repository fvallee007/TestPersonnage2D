#include "Jeu.h"
#include "EditeurNiveau.h"
#include "CarteNiveau.h"
#include "GestionnaireSprites.h"
#include "GestionnaireManette.h"
#include "HeroKnight.h"
#include "AppConstants.h"
#include <SFML/Graphics.hpp>
#include <algorithm>
#include <cmath>
#include <iostream>
#include <string>
#include <vector>

int main(int argc, char* argv[]) {
    bool lancerEditeur = false;
    bool lancerTestNiveau = false;

    for (int i = 1; i < argc; ++i) {
        std::string arg(argv[i]);
        if (arg == "--editeur") {
            lancerEditeur = true;
        }
        else if (arg == "--test-niveau") {
            lancerTestNiveau = true;
        }
    }

    if (lancerEditeur) {
        sf::RenderWindow fenetre(sf::VideoMode(1280, 720), "Editeur de Niveau - Test Personnage 2D");
        fenetre.setFramerateLimit(60);

        GestionnaireSprites cacheSprites;
        EditeurNiveau editeur;
        editeur.setCheminTilesetActif("dungeon_main", "assets/Decor/Dungeon/tileset_dungeon.json");

        if (!editeur.chargerNiveau("assets/Decor/Dungeon/niveau_test_dungeon.json", cacheSprites)) {
            std::cerr << "Echec du chargement de assets/Decor/Dungeon/niveau_test_dungeon.json" << std::endl;
            return -1;
        }

        sf::Clock horloge;
        while (fenetre.isOpen()) {
            float dt = std::min(horloge.restart().asSeconds(), 0.05f);

            sf::Event evenement;
            while (fenetre.pollEvent(evenement)) {
                if (evenement.type == sf::Event::Closed) {
                    fenetre.close();
                }
                else if (evenement.type == sf::Event::KeyPressed && evenement.key.code == sf::Keyboard::Escape) {
                    fenetre.close();
                }
                editeur.traiterEvenement(evenement, fenetre);
            }

            editeur.mettreAJour(dt, fenetre);

            fenetre.clear(sf::Color(12, 14, 24));
            editeur.dessiner(fenetre);
            fenetre.display();
        }
        return 0;
    }

    if (lancerTestNiveau) {
        constexpr float LARGEUR_VUE = 1280.0f;
        constexpr float HAUTEUR_VUE = 720.0f;

        sf::RenderWindow fenetre(sf::VideoMode(1280, 720), "Test Niveau - Test Personnage 2D");
        fenetre.setFramerateLimit(60);
        fenetre.setKeyRepeatEnabled(false);

        GestionnaireSprites cacheSprites;
        CarteNiveau carte;
        if (!carte.chargerDepuisJson("assets/Decor/Dungeon/niveau_test_dungeon.json", cacheSprites)) {
            std::cerr << "Echec du chargement de assets/Decor/Dungeon/niveau_test_dungeon.json" << std::endl;
            return -1;
        }

        sf::Font policeVide;
        HeroKnight hero;
        if (!hero.initialiser(policeVide)) {
            std::cerr << "Echec de l'initialisation de HeroKnight." << std::endl;
            return -1;
        }

        GestionnaireManette manette;
        manette.initialiser(-1);

        // Recherche du spawn_hero defini dans l'editeur
        sf::Vector2f pointSpawn(180.0f, 400.0f);
        for (const auto& obj : carte.getObjets()) {
            if (obj.type == "spawn_hero") {
                pointSpawn = sf::Vector2f(obj.x, obj.y);
                break;
            }
        }

        auto replacerAuSpawn = [&]() {
            hero.reinitialiserCombat();
            hero.setPositionX(pointSpawn.x);
            hero.setPositionY(pointSpawn.y);
            };
        replacerAuSpawn();

        // Combine solides (faces superieures) + plateformes pour le support des pieds dans Personnage::mettreAJour
        std::vector<sf::FloatRect> supportsPieds;
        auto rafraichirSupports = [&]() {
            supportsPieds.clear();
            const auto& solides = carte.getCollisionsSolides();
            const auto& plateformes = carte.getPlateformes();
            supportsPieds.insert(supportsPieds.end(), solides.begin(), solides.end());
            supportsPieds.insert(supportsPieds.end(), plateformes.begin(), plateformes.end());
            };
        rafraichirSupports();

        bool afficherHitboxes = true;
        float cameraX = std::max(LARGEUR_VUE * 0.5f, pointSpawn.x);

        sf::Clock horloge;
        while (fenetre.isOpen()) {
            float dt = std::min(horloge.restart().asSeconds(), 0.05f);
            manette.setFenetreActive(fenetre.hasFocus());

            sf::Event evenement;
            while (fenetre.pollEvent(evenement)) {
                if (evenement.type == sf::Event::Closed) {
                    fenetre.close();
                }
                else if (evenement.type == sf::Event::KeyPressed) {
                    if (evenement.key.code == sf::Keyboard::Escape) {
                        fenetre.close();
                    }
                    else if (evenement.key.code == sf::Keyboard::H || evenement.key.code == sf::Keyboard::F1) {
                        afficherHitboxes = !afficherHitboxes;
                    }
                    else if (evenement.key.code == sf::Keyboard::R) {
                        replacerAuSpawn();
                    }
                    else if (evenement.key.code == sf::Keyboard::Space || evenement.key.code == sf::Keyboard::W || evenement.key.code == sf::Keyboard::Up) {
                        hero.sauter();
                    }
                    else if (evenement.key.code == sf::Keyboard::J) {
                        hero.attaquer(1);
                    }
                    else if (evenement.key.code == sf::Keyboard::K) {
                        hero.attaquer(2);
                    }
                    else if (evenement.key.code == sf::Keyboard::L) {
                        hero.attaquer(3);
                    }
                    else if (evenement.key.code == sf::Keyboard::LShift) {
                        hero.rouler(manette);
                    }
                }
                else if (evenement.type == sf::Event::JoystickButtonPressed) {
                    ActionManette act = manette.traduireBoutonPresse(evenement);
                    if (act == ActionManette::Sauter) hero.sauter();
                    else if (act == ActionManette::Attaque1) hero.attaquer(1);
                    else if (act == ActionManette::Attaque2) hero.attaquer(2);
                    else if (act == ActionManette::Attaque3) hero.attaquer(3);
                }
            }

            float ancienX = hero.getPositionX();
            hero.mettreAJour(dt, fenetre.hasFocus(), supportsPieds, manette);

            // Resolution horizontale simple contre les tuiles solides (murs / obstacles)
            sf::FloatRect hurt = hero.getHurtbox();
            for (const auto& mur : carte.getCollisionsSolides()) {
                if (hurt.intersects(mur)) {
                    // Ignore le contact pur avec le dessus du sol
                    if (hurt.top + hurt.height <= mur.top + 8.0f) {
                        continue;
                    }
                    hero.setPositionX(ancienX);
                    break;
                }
            }

            // Verification des zones mortelles (pics) et de la limite de chute
            bool toucheMortel = false;
            hurt = hero.getHurtbox();
            for (const auto& zone : carte.getZonesMortelles()) {
                if (hurt.intersects(zone)) {
                    toucheMortel = true;
                    break;
                }
            }
            if (toucheMortel || hero.getPositionY() > carte.getLimiteChuteY()) {
                replacerAuSpawn();
            }

            // Camera horizontale qui suit le heros dans les bornes de la carte
            float demiVue = LARGEUR_VUE * 0.5f;
            float maxCamX = std::max(demiVue, carte.getLargeurMondePx() - demiVue);
            cameraX = std::clamp(hero.getPositionX(), demiVue, maxCamX);

            sf::View vueMonde(sf::FloatRect(cameraX - demiVue, 0.0f, LARGEUR_VUE, HAUTEUR_VUE));
            fenetre.clear(sf::Color(12, 14, 24));
            fenetre.setView(vueMonde);

            carte.dessiner(fenetre, cameraX, LARGEUR_VUE, HAUTEUR_VUE, afficherHitboxes);
            if (afficherHitboxes) {
                carte.dessinerObjets(fenetre);
            }
            hero.dessiner(fenetre, afficherHitboxes);

            fenetre.display();
        }
        return 0;
    }

    Jeu jeu;

    if (!jeu.initialiser()) {
        std::cerr << "Echec de l'initialisation du jeu. Verifiez les chemins des sprites dans assets/." << std::endl;
        return -1;
    }

    jeu.executer();
    return 0;
}