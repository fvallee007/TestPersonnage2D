#pragma once
#include <string>

namespace AppConstants {

    // Transitions et Écrans de fin
    constexpr float DUREE_SPLASH_SCREEN = 3.40f;
    constexpr float DUREE_FONDU_TRANSITION_FERMETURE = 0.45f;
    constexpr float DUREE_FONDU_TRANSITION_OUVERTURE = 0.55f;
    constexpr float DUREE_DELAI_PANNEAU_FIN_MANCHE = 1.85f;
    constexpr float DUREE_FONDU_FIN_MATCH = 2.25f;
    constexpr float DUREE_ECRAN_SORTIE = 2.40f;


    // Effectifs centralisés du Roster, des Arènes et des Minions (évite les modulos/clamps en dur)
    constexpr int NB_HEROS_JOUABLES = 5;            // HeroKnight, Guerrier, Duelliste, LeafRanger, WaterPriestess
    constexpr int NB_ENNEMIS_BOSS = 6;              // FireWorm, EvilWizard, Sorciere, EvilWizard2, Necromancien, Golem
    constexpr int NB_CHOIX_BOSS_1V1 = NB_ENNEMIS_BOSS + 1; // + Aleatoire (0)
    constexpr int NB_ARENES = 6;                    // RempartsCite, CrypteDonjon, CimesRocheuses, ForetSombre, GouffreRocheux, CaverneFantastique
    constexpr int NB_CHOIX_ARENE = NB_ARENES + 2;   // + ProgressionManche (0) et Aleatoire (1)
    constexpr int NB_COMBATTANTS_RESEAU = NB_HEROS_JOUABLES + NB_ENNEMIS_BOSS;
    constexpr int NB_MINIONS_INVOCABLES_POOL = 6;   // ChauveSouris, Slime, Rat, Mimic, Undead, FireDemon (hors Squelette exclusif Nécromancien)

    // --- Assets Interface Pixel Art (MenuUI & Font) ---
    constexpr const char* UI_STONE_PANEL = "assets/MenuUI/Window/Stone/panel_48x48.png";
    constexpr const char* UI_STONE_INSET_PANEL = "assets/MenuUI/Window/Stone/inset_panel_32x32.png";
    constexpr const char* UI_STONE_BG_TILE = "assets/MenuUI/Window/Stone/bg_tile_16x16.png";
    constexpr const char* UI_STONE_HEADER_RIBBON = "assets/MenuUI/Window/Stone/header_ribbon_98x24.png";
    constexpr const char* UI_STONE_TITLE_BAR = "assets/MenuUI/Window/Stone/title_bar_80x16.png";
    constexpr const char* UI_STONE_DIVIDER = "assets/MenuUI/Window/Stone/divider_64x7.png";
    constexpr const char* UI_STONE_CORNER_1 = "assets/MenuUI/Window/Stone/corner_ornament_1_tl_16x16.png";
    constexpr const char* UI_STONE_CORNER_2 = "assets/MenuUI/Window/Stone/corner_ornament_2_tl_16x16.png";

    constexpr const char* UI_STONE_BTN_L_NORMAL = "assets/MenuUI/Buttons/Stone/button_L_normal.png";
    constexpr const char* UI_STONE_BTN_L_HOVER = "assets/MenuUI/Buttons/Stone/button_L_hover.png";
    constexpr const char* UI_STONE_BTN_L_FOCUSED = "assets/MenuUI/Buttons/Stone/button_L_focused.png";
    constexpr const char* UI_STONE_BTN_L_PRESSED = "assets/MenuUI/Buttons/Stone/button_L_pressed.png";
    constexpr const char* UI_STONE_BTN_L_DISABLED = "assets/MenuUI/Buttons/Stone/button_L_disabled.png";

    constexpr const char* UI_STONE_TOGGLE_OFF_NORMAL = "assets/MenuUI/Buttons/Stone/toggle_off_normal_24x12.png";
    constexpr const char* UI_STONE_TOGGLE_OFF_HOVER = "assets/MenuUI/Buttons/Stone/toggle_off_hover_24x12.png";
    constexpr const char* UI_STONE_TOGGLE_OFF_DISABLED = "assets/MenuUI/Buttons/Stone/toggle_off_disabled_24x12.png";
    constexpr const char* UI_STONE_TOGGLE_ON_NORMAL = "assets/MenuUI/Buttons/Stone/toggle_on_normal_24x12.png";
    constexpr const char* UI_STONE_TOGGLE_ON_HOVER = "assets/MenuUI/Buttons/Stone/toggle_on_hover_24x12.png";
    constexpr const char* UI_STONE_TOGGLE_ON_DISABLED = "assets/MenuUI/Buttons/Stone/toggle_on_disabled_24x12.png";

    constexpr const char* UI_STONE_STEPPER_MINUS_NORMAL = "assets/MenuUI/Buttons/Stone/stepper_minus_normal_12x14.png";
    constexpr const char* UI_STONE_STEPPER_MINUS_HOVER = "assets/MenuUI/Buttons/Stone/stepper_minus_hover_12x14.png";
    constexpr const char* UI_STONE_STEPPER_MINUS_PRESSED = "assets/MenuUI/Buttons/Stone/stepper_minus_pressed_12x14.png";
    constexpr const char* UI_STONE_STEPPER_MINUS_DISABLED = "assets/MenuUI/Buttons/Stone/stepper_minus_disabled_12x14.png";

    constexpr const char* UI_STONE_STEPPER_PLUS_NORMAL = "assets/MenuUI/Buttons/Stone/stepper_plus_normal_12x14.png";
    constexpr const char* UI_STONE_STEPPER_PLUS_HOVER = "assets/MenuUI/Buttons/Stone/stepper_plus_hover_12x14.png";
    constexpr const char* UI_STONE_STEPPER_PLUS_PRESSED = "assets/MenuUI/Buttons/Stone/stepper_plus_pressed_12x14.png";
    constexpr const char* UI_STONE_STEPPER_PLUS_DISABLED = "assets/MenuUI/Buttons/Stone/stepper_plus_disabled_12x14.png";

    constexpr const char* UI_STONE_STEPPER_VALUE_BOX = "assets/MenuUI/Buttons/Stone/stepper_value_box_24x14.png";

    constexpr const char* UI_STONE_TEXT_FIELD_EMPTY = "assets/MenuUI/Buttons/Stone/text_field_empty_80x16.png";
    constexpr const char* UI_STONE_TEXT_FIELD_FOCUSED = "assets/MenuUI/Buttons/Stone/text_field_focused_80x16.png";
    constexpr const char* UI_STONE_TEXT_FIELD_ERROR = "assets/MenuUI/Buttons/Stone/text_field_error_80x16.png";
    constexpr const char* UI_STONE_TEXT_FIELD_DISABLED = "assets/MenuUI/Buttons/Stone/text_field_disabled_80x16.png";
    constexpr const char* UI_STONE_TEXT_CARET = "assets/MenuUI/Buttons/Stone/text_caret_5x13_2f.png";

    constexpr const char* UI_STONE_SLIDER_TRACK = "assets/MenuUI/Buttons/Stone/slider_track_64x8.png";
    constexpr const char* UI_STONE_SLIDER_FILL = "assets/MenuUI/Buttons/Stone/slider_fill_64x8.png";
    constexpr const char* UI_STONE_SLIDER_KNOB_NORMAL = "assets/MenuUI/Buttons/Stone/slider_knob_normal_8x12.png";
    constexpr const char* UI_STONE_SLIDER_KNOB_HOVER = "assets/MenuUI/Buttons/Stone/slider_knob_hover_8x12.png";
    constexpr const char* UI_STONE_SLIDER_KNOB_PRESSED = "assets/MenuUI/Buttons/Stone/slider_knob_pressed_8x12.png";
    constexpr const char* UI_STONE_SLIDER_KNOB_DISABLED = "assets/MenuUI/Buttons/Stone/slider_knob_disabled_8x12.png";
    constexpr const char* UI_STONE_ICON_TROPHY = "assets/MenuUI/Buttons/Stone/trophy_12x12.png";

    constexpr const char* UI_PS4_ICONS_SHEET = "assets/MenuUI/Buttons/Ps4/PS4.png";

    // Lot 1 : Bannières HUD
    constexpr const char* HUD_BANNER_YOU_WIN = "assets/HUD/Banners/you_win.png";
    constexpr const char* HUD_BANNER_GAME_OVER = "assets/HUD/Banners/game_over.png";
    constexpr const char* HUD_BANNER_LEVEL_COMPLETE = "assets/HUD/Banners/level_complete.png";
    constexpr const char* HUD_BANNER_LOADING = "assets/HUD/Banners/loading.png";
    constexpr const char* HUD_BANNER_PAUSED = "assets/HUD/Banners/paused.png";
    constexpr const char* HUD_BANNER_VICTORY = "assets/HUD/Banners/victory.png";

    // Lot 2 : Barres et icônes de statut (Héros)
    constexpr const char* HUD_BAR_FRAME_64 = "assets/HUD/Bars/bar_frame_64.png";
    constexpr const char* HUD_BAR_FILL_HEALTH = "assets/HUD/Bars/bar_fill_health.png";
    constexpr const char* HUD_BAR_FILL_MANA = "assets/HUD/Bars/bar_fill_mana.png";
    constexpr const char* HUD_BAR_FILL_STAMINA = "assets/HUD/Bars/bar_fill_stamina.png";
    constexpr const char* HUD_ICON_HEALTH_10 = "assets/HUD/Bars/icon_health_10x10.png";
    constexpr const char* HUD_ICON_MANA_10 = "assets/HUD/Bars/icon_mana_10x10.png";
    constexpr const char* HUD_ICON_STAMINA_10 = "assets/HUD/Bars/icon_stamina_10x10.png";
    constexpr const char* HUD_ICON_XP_10 = "assets/HUD/Bars/icon_xp_10x10.png";

    // Lot 3 : Barre de Boss
    constexpr const char* HUD_BOSS_FRAME = "assets/HUD/Boss_Bar/boss_frame_160x18.png";
    constexpr const char* HUD_BOSS_DAMAGE_CHIP = "assets/HUD/Boss_Bar/boss_damage_chip_128x8.png";
    constexpr const char* HUD_BOSS_FILL = "assets/HUD/Boss_Bar/boss_fill_128x8.png";

    // Lot 4 : Chiffres pixel art 8x11
    constexpr const char* HUD_DIGITS_WHITE = "assets/HUD/Digits/hud_digits_white_8x11.png";
    constexpr const char* HUD_DIGITS_GOLD = "assets/HUD/Digits/hud_digits_gold_8x11.png";
    constexpr const char* HUD_DIGITS_GREEN = "assets/HUD/Digits/hud_digits_green_8x11.png";
    constexpr const char* HUD_DIGITS_RED = "assets/HUD/Digits/hud_digits_red_8x11.png";

    // Lot 5 : Cadres et invites écran titre
    constexpr const char* HUD_TITLE_FRAME_STONE = "assets/HUD/Title/logo_frame_stone_176x52.png";
    constexpr const char* HUD_TITLE_FRAME_ROYAL = "assets/HUD/Title/logo_frame_royal_176x52.png";
    constexpr const char* HUD_TITLE_FRAME_WOOD = "assets/HUD/Title/logo_frame_wood_178x54.png";
    constexpr const char* HUD_TITLE_PRESS_START = "assets/HUD/Title/press_start_blink_2f.png";
    constexpr const char* HUD_TITLE_PRESS_ANY_KEY = "assets/HUD/Title/press_any_key_blink_2f.png";

    constexpr const char* FONT_PIXEL_TITLE_FNT = "assets/Font/title_bmfont.fnt";
    constexpr const char* FONT_PIXEL_REGULAR_FNT = "assets/Font/regular_bmfont.fnt";
    constexpr const char* FONT_PIXEL_SMALL_FNT = "assets/Font/small_bmfont.fnt";


    // Fenêtre et Rendu
    constexpr unsigned int LARGEUR_FENETRE = 1280;
    constexpr unsigned int HAUTEUR_FENETRE = 720;
    constexpr unsigned int LARGEUR_MONDE = 2560; // 2 écrans de large (640 px de marge de chaque côté du centre)
    const std::string TITRE_FENETRE = "Hero Knight Arene";
    constexpr unsigned int FPS_LIMITE = 60;

    // Fichier de configuration persistante (Audio, Égaliseur, Manette PS4, Trophées, Options)
    const std::string CHEMIN_FICHIER_CONFIG = "config.cfg";
    const std::string CLE_CONFIG_MODE_ATTRIBUTION_MINION = "mode_attribution_minion";
    const std::string CLE_CONFIG_MODE_JEU = "mode_jeu";
    const std::string CLE_CONFIG_IA_ENNEMI_ACTIVE = "ia_ennemi_active";
    const std::string CLE_CONFIG_MAX_MINIONS_ECRAN = "max_minions_ecran";
    const std::string CLE_CONFIG_MAX_MINIONS_MANCHE = "max_minions_manche";
    const std::string CLE_CONFIG_CHOIX_BOSS_1V1 = "choix_boss_1v1";
    const std::string CLE_CONFIG_CHOIX_HEROS = "choix_heros";
    const std::string CLE_CONFIG_CHOIX_ARENE = "choix_arene";



    // Plafonds configurables des minions
    constexpr int MIN_MINIONS_SIMULTANES = 1;
    constexpr int MAX_MINIONS_SIMULTANES_CONFIG = 4;
    constexpr int DEFAUT_MAX_MINIONS_ECRAN = 2;

    constexpr int MIN_INVOCATIONS_MANCHE = 1;
    constexpr int MAX_INVOCATIONS_MANCHE = 10;
    constexpr int DEFAUT_MAX_INVOCATIONS_MANCHE = 4;

    // Règles du Match (Best of 3 : premier à 2 manches gagnées)
    constexpr int MANCHES_POUR_VICTOIRE = 2;


    // Physique et Monde
    constexpr float GRAVITE = 1800.0f;          // Pixels / seconde²
    constexpr float POSITION_SOL_Y = 580.0f;    // Hauteur du sol virtuel
    constexpr float FORCE_SAUT = -750.0f;       // Impulsion vers le haut (négatif en Y)

    // Décor de l'Arène et Plateforme de Repli
    const std::string CHEMIN_TILE_0 = "assets/EnvironmentTiles/Tile_0.png";
    const std::string CHEMIN_TILE_1 = "assets/EnvironmentTiles/Tile_1.png";
    const std::string CHEMIN_TILE_2 = "assets/EnvironmentTiles/Tile_2.png";
    const std::string CHEMIN_TILE_3 = "assets/EnvironmentTiles/Tile_3.png";


    // Décor Forêt Sombre (assets/Decor/DarkForest/)
    constexpr const char* DECOR_FORET_BG = "assets/Decor/DarkForest/main_background.png";
    constexpr const char* DECOR_FORET_TREE1 = "assets/Decor/DarkForest/bgrd_tree1.png";
    constexpr const char* DECOR_FORET_TREE2 = "assets/Decor/DarkForest/bgrd_tree2.png";
    constexpr const char* DECOR_FORET_TREE3 = "assets/Decor/DarkForest/bgrd_tree3.png";
    constexpr const char* DECOR_FORET_TREE4 = "assets/Decor/DarkForest/bgrd_tree4.png";
    constexpr const char* DECOR_FORET_TREE5 = "assets/Decor/DarkForest/bgrd_tree5.png";

    // Décor Gouffre Rocheux (assets/Decor/Rocky Level/)
    constexpr const char* DECOR_ROCKY_BG1 = "assets/Decor/Rocky Level/background1.png";
    constexpr const char* DECOR_ROCKY_BG2 = "assets/Decor/Rocky Level/background2.png";
    constexpr const char* DECOR_ROCKY_BG3 = "assets/Decor/Rocky Level/background3.png";
    constexpr const char* DECOR_ROCKY_MAIN_BUILD = "assets/Decor/Rocky Level/main_lev_build.png";
    constexpr const char* DECOR_ROCKY_OTHER_BUILD = "assets/Decor/Rocky Level/other_lev_build.png";

    // Décor Caverne Fantastique (assets/Decor/FantasyCave/)
    constexpr const char* DECOR_CAVE_MAIN_BUILD = "assets/Decor/FantasyCave/mainlev_build.png";
    constexpr const char* DECOR_CAVE_PROPS1 = "assets/Decor/FantasyCave/props1.png";
    constexpr const char* DECOR_CAVE_PROPS2 = "assets/Decor/FantasyCave/props2.png";

    // Décor PixelPlateformer (Arrière-plan multi-couches & éclairages animés)
    constexpr const char* DECOR_BG_01 = "assets/Decor/PixelPlateformer/01 background.png";
    constexpr const char* DECOR_BG_02 = "assets/Decor/PixelPlateformer/02 background.png";
    constexpr const char* DECOR_BG_03_MONTAGNES = "assets/Decor/PixelPlateformer/03 background A.png";
    constexpr const char* DECOR_BG_03_CITE = "assets/Decor/PixelPlateformer/03 background B.png";
    constexpr const char* DECOR_BG_04 = "assets/Decor/PixelPlateformer/04 background.png";
    constexpr const char* DECOR_BG_05 = "assets/Decor/PixelPlateformer/05 background.png";

    constexpr const char* DECOR_LIGHT_01 = "assets/Decor/PixelPlateformer/light-01.png";
    constexpr const char* DECOR_LIGHT_02 = "assets/Decor/PixelPlateformer/light-02.png";
    constexpr const char* DECOR_LIGHT_03 = "assets/Decor/PixelPlateformer/light-03.png";
    constexpr const char* DECOR_LIGHT_04 = "assets/Decor/PixelPlateformer/light-04.png";

    constexpr const char* DECOR_TORCH_A_01 = "assets/Decor/PixelPlateformer/torch-A-01.png";
    constexpr const char* DECOR_TORCH_A_02 = "assets/Decor/PixelPlateformer/torch-A-02.png";
    constexpr const char* DECOR_TORCH_A_03 = "assets/Decor/PixelPlateformer/torch-A-03.png";
    constexpr const char* DECOR_TORCH_A_04 = "assets/Decor/PixelPlateformer/torch-A-04.png";

    constexpr const char* DECOR_TORCH_B_01 = "assets/Decor/PixelPlateformer/torch-B-01.png";
    constexpr const char* DECOR_TORCH_B_02 = "assets/Decor/PixelPlateformer/torch-B-02.png";
    constexpr const char* DECOR_TORCH_B_03 = "assets/Decor/PixelPlateformer/torch-B-03.png";
    constexpr const char* DECOR_TORCH_B_04 = "assets/Decor/PixelPlateformer/torch-B-04.png";

    constexpr const char* DECOR_TORCH_C_01 = "assets/Decor/PixelPlateformer/torch-C-01.png";
    constexpr const char* DECOR_TORCH_C_02 = "assets/Decor/PixelPlateformer/torch-C-02.png";
    constexpr const char* DECOR_TORCH_C_03 = "assets/Decor/PixelPlateformer/torch-C-03.png";
    constexpr const char* DECOR_TORCH_C_04 = "assets/Decor/PixelPlateformer/torch-C-04.png";
    constexpr const char* DECOR_MAIN_LEV_BUILD = "assets/Decor/PixelPlateformer/main_lev_build.png";
    constexpr const char* DECOR_OTHER_DECORATIVE = "assets/Decor/PixelPlateformer/other_and_decorative.png";

    // Géométrie des 2 plateformes en escalier de la Crypte du Donjon (centrées sur LARGEUR_MONDE = 2560)
    // (Sol = 580 ; saut max = 156 px -> Plateforme basse à Y=445 atteignable depuis le sol,
    //  Plateforme haute à Y=310 atteignable uniquement depuis la plateforme basse)
    constexpr float CRYPTE_PLAT_BASSE_X = 790.0f;
    constexpr float CRYPTE_PLAT_BASSE_Y = 445.0f;
    constexpr float CRYPTE_PLAT_BASSE_LARGEUR = 260.0f;
    constexpr float CRYPTE_PLAT_BASSE_HAUTEUR = 28.0f;

    constexpr float CRYPTE_PLAT_HAUTE_X = 1120.0f;
    constexpr float CRYPTE_PLAT_HAUTE_Y = 310.0f;
    constexpr float CRYPTE_PLAT_HAUTE_LARGEUR = 240.0f;
    constexpr float CRYPTE_PLAT_HAUTE_HAUTEUR = 28.0f;


    constexpr float ECHELLE_TUILES_DECOR = 2.0f;
    constexpr float PLATEFORME_REPLI_X = 760.0f;
    constexpr float PLATEFORME_REPLI_Y = 435.0f;
    constexpr float PLATEFORME_REPLI_LARGEUR = 256.0f;
    constexpr float PLATEFORME_REPLI_HAUTEUR = 28.0f;

    // Déplacements et Roulade du Chevalier (Hero Knight)
    constexpr float POSITION_DEPART_HERO_X = 1020.0f;
    constexpr float VITESSE_MARCHE = 220.0f;    // Pixels / seconde
    constexpr float VITESSE_COURSE = 450.0f;    // Pixels / seconde
    constexpr float VITESSE_ROULADE = 580.0f;   // Impulsion horizontale de l'esquive
    constexpr float COOLDOWN_ROULADE = 0.65f;   // Temps de recharge entre deux roulades
    constexpr float ECHELLE_SPRITE = 2.5f;      // Agrandissement du chevalier à l'écran

    // Points de Vie, Endurance et Dégâts des Héros
    constexpr int PV_MAX_HERO = 100;
    constexpr int PV_MAX_GUERRIER = 110;
    constexpr int PV_MAX_DUELLISTE = 90;
    constexpr int PV_MAX_LEAF_RANGER = 95;
    constexpr int PV_MAX_WORM = 100;
    constexpr int PV_MAX_WIZARD = 100;
    constexpr int PV_MAX_SORCIERE = 95;
    constexpr int PV_MAX_WIZARD2 = 105;
    constexpr int PV_MAX_NECROMANCIEN = 100;
    constexpr int PV_MAX_CHAUVE_SOURIS = 35;
    constexpr int PV_MAX_SLIME = 40;
    constexpr int PV_MAX_RAT = 30;
    constexpr int PV_MAX_MIMIC = 45;
    constexpr int PV_MAX_SQUELETTE = 42;
    constexpr int PV_MAX_UNDEAD = 38;
    constexpr int PV_MAX_FIRE_DEMON = 46;
    constexpr float DELAI_REGEN_PV_HERO = 2.50f;    // Répit sans attaquer ni subir de coup avant régénération
    constexpr float VITESSE_REGEN_PV_HERO = 3.5f;   // PV régénérés par seconde au calme

    constexpr float ENDURANCE_MAX_HERO = 100.0f;
    constexpr float ENDURANCE_MAX_GUERRIER = 95.0f;
    constexpr float ENDURANCE_MAX_DUELLISTE = 120.0f;
    constexpr float ENDURANCE_MAX_LEAF_RANGER = 115.0f;
    constexpr float COUT_ENDURANCE_COURSE_SEC = 26.0f;
    constexpr float SEUIL_ENDURANCE_REPRISE_COURSE = 14.0f;
    constexpr float COUT_ENDURANCE_ROULADE = 32.0f;
    constexpr float COUT_ENDURANCE_ATTAQUE1 = 12.0f;
    constexpr float COUT_ENDURANCE_ATTAQUE2 = 18.0f;
    constexpr float COUT_ENDURANCE_ATTAQUE3 = 26.0f;
    constexpr float DELAI_REGEN_ENDURANCE = 0.55f;
    constexpr float VITESSE_REGEN_ENDURANCE = 24.0f;

    constexpr int DEGATS_ATTAQUE1 = 15;
    constexpr int DEGATS_ATTAQUE2 = 20;
    constexpr int DEGATS_ATTAQUE3 = 30;
    constexpr int DEGATS_GUERRIER_ATTAQUE1 = 16;
    constexpr int DEGATS_GUERRIER_ATTAQUE2 = 22;
    constexpr int DEGATS_GUERRIER_ATTAQUE3 = 32;
    constexpr int DEGATS_DUELLISTE_ATTAQUE1 = 14;
    constexpr int DEGATS_DUELLISTE_ATTAQUE2 = 19;
    constexpr int DEGATS_DUELLISTE_ATTAQUE3 = 28;
    constexpr int DEGATS_LEAF_RANGER_DAGUE = 13;
    constexpr int DEGATS_LEAF_RANGER_FLECHE = 18;
    constexpr int DEGATS_LEAF_RANGER_FLECHE_RONCE = 26;
    constexpr int DEGATS_FIREBALL = 20;
    constexpr int DEGATS_AURA_PSYCHIQUE = 5;
    constexpr int DEGATS_FLAMME_WIZARD = 18;
    constexpr int DEGATS_ATTRACTION_WIZARD = 4;
    constexpr int DEGATS_ORBE_SORCIERE = 16;
    constexpr int DEGATS_ZONE_FOUDRE_SORCIERE = 22;
    constexpr int DEGATS_SPECTRE_WIZARD2 = 18;
    constexpr int DEGATS_FAUCHEUSE_WIZARD2 = 24;
    constexpr int DEGATS_ORBE_NECROMANCIEN = 18;
    constexpr int DEGATS_MALEDICTION_NECROMANCIEN = 20;
    constexpr int DEGATS_MORSURE_CHAUVE_SOURIS = 12;
    constexpr int DEGATS_ATTAQUE_SLIME = 10;
    constexpr int DEGATS_MORSURE_RAT = 11;
    constexpr int DEGATS_ATTAQUE_MIMIC = 15;
    constexpr int DEGATS_HACHE_SQUELETTE = 16;
    constexpr int DEGATS_ATTAQUE_UNDEAD = 14;
    constexpr int DEGATS_ATTAQUE_FIRE_DEMON = 16;

    // Barres de vie / d'endurance flottantes et retours visuels de dégâts
    constexpr float BARRE_VIE_LARGEUR = 92.0f;
    constexpr float BARRE_VIE_HAUTEUR = 9.0f;
    constexpr float BARRE_VIE_CHAUVE_SOURIS_LARGEUR = 54.0f;
    constexpr float BARRE_VIE_CHAUVE_SOURIS_HAUTEUR = 6.0f;
    constexpr float BARRE_VIE_SLIME_LARGEUR = 56.0f;
    constexpr float BARRE_VIE_SLIME_HAUTEUR = 6.0f;
    constexpr float BARRE_VIE_RAT_LARGEUR = 50.0f;
    constexpr float BARRE_VIE_RAT_HAUTEUR = 6.0f;
    constexpr float BARRE_VIE_MIMIC_LARGEUR = 60.0f;
    constexpr float BARRE_VIE_MIMIC_HAUTEUR = 6.0f;
    constexpr float BARRE_VIE_SQUELETTE_LARGEUR = 58.0f;
    constexpr float BARRE_VIE_SQUELETTE_HAUTEUR = 6.0f;
    constexpr float BARRE_VIE_UNDEAD_LARGEUR = 54.0f;
    constexpr float BARRE_VIE_UNDEAD_HAUTEUR = 6.0f;
    constexpr float BARRE_VIE_FIRE_DEMON_LARGEUR = 60.0f;
    constexpr float BARRE_VIE_FIRE_DEMON_HAUTEUR = 6.0f;
    constexpr float BARRE_ENDURANCE_HAUTEUR = 5.0f;

    constexpr float ESPACEMENT_BARRES_HERO_Y = 3.0f;
    constexpr float OFFSET_BARRE_VIE_HERO_Y = 130.0f; // Au-dessus du casque du chevalier
    constexpr float OFFSET_BARRE_VIE_GRANDE_TAILLE_Y = 142.0f; // Au-dessus de la tête du Guerrier et du Duelliste
    constexpr float OFFSET_BARRE_VIE_LEAF_RANGER_Y = 140.0f; // Au-dessus de la capuche du Leaf Ranger
    constexpr float OFFSET_BARRE_VIE_WORM_Y = 172.0f; // Au-dessus de la flamme du Worm (compensant l'offset sol)
    constexpr float OFFSET_BARRE_VIE_WIZARD_Y = 154.0f; // Juste au-dessus de la tête de l'Evil Wizard
    constexpr float OFFSET_BARRE_VIE_SORCIERE_Y = 152.0f; // Au-dessus de la tête de la Sorcière
    constexpr float OFFSET_BARRE_VIE_WIZARD2_Y = 148.0f; // Au-dessus de la flamme d'ombre du Sorcier d'Ombre
    constexpr float OFFSET_BARRE_VIE_NECROMANCIEN_Y = 156.0f; // Au-dessus de la capuche du Nécromancien
    constexpr float OFFSET_BARRE_VIE_CHAUVE_SOURIS_Y = 44.0f; // Juste au-dessus de la Chauve-souris
    constexpr float OFFSET_BARRE_VIE_SLIME_Y = 44.0f; // Juste au-dessus du Slime
    constexpr float OFFSET_BARRE_VIE_RAT_Y = 58.0f; // Juste au-dessus du Rat
    constexpr float OFFSET_BARRE_VIE_MIMIC_Y = 74.0f; // Juste au-dessus du Mimic
    constexpr float OFFSET_BARRE_VIE_SQUELETTE_Y = 82.0f; // Juste au-dessus du crâne du Squelette
    constexpr float OFFSET_BARRE_VIE_UNDEAD_Y = 74.0f; // Juste au-dessus du NightBorne
    constexpr float OFFSET_BARRE_VIE_FIRE_DEMON_Y = 100.0f; // Juste au-dessus du FireDemon
    constexpr float DELAI_PAUSE_TRAINEE_DEGAT = 0.35f; // Temps avant que la zone rouge ne commence à fondre
    constexpr float VITESSE_FONTE_TRAINEE_DEGAT = 75.0f; // PV / seconde pour la résorption de la zone rouge
    constexpr float DELAI_PAUSE_TRAINEE_ENDURANCE = 0.25f;
    constexpr float VITESSE_FONTE_TRAINEE_ENDURANCE = 85.0f;
    constexpr float DUREE_AFFICHAGE_DEGAT_FLOTTANT = 0.85f;
    constexpr float VITESSE_MONTEE_DEGAT_FLOTTANT = 38.0f;
    constexpr float DUREE_AFFICHAGE_NOM_ATTAQUE = 0.95f;
    constexpr float VITESSE_MONTEE_NOM_ATTAQUE = 30.0f;

    // Particules d'impact et d'invocation
    constexpr float GRAVITE_PARTICULES = 420.0f;
    constexpr float DUREE_VIE_PARTICULE_MIN = 0.24f;
    constexpr float DUREE_VIE_PARTICULE_MAX = 0.45f;
    constexpr float TAILLE_PARTICULE_MIN = 5.0f;
    constexpr float TAILLE_PARTICULE_MAX = 10.5f;

    // Collisions et Combat du Chevalier
    constexpr float HURTBOX_HERO_LARGEUR = 44.0f;
    constexpr float HURTBOX_HERO_HAUTEUR = 96.0f;
    constexpr float HURTBOX_GRANDE_TAILLE_HAUTEUR = 114.0f;
    constexpr float HITBOX_EPEE_LARGEUR = 85.0f;
    constexpr float HITBOX_EPEE_HAUTEUR = 85.0f;
    constexpr float HITBOX_EPEE_DECALAGE_X = 48.0f;
    constexpr float RECUL_IMPACT_HERO = 45.0f;
    constexpr float RECUL_PARADE_HERO = 20.0f;
    constexpr float RECUL_PSYCHIQUE_HERO = 135.0f;
    constexpr float RECUL_PSYCHIQUE_BLOQUE_HERO = 75.0f;
    constexpr float DUREE_STUN_PSYCHIQUE = 2.0f;
    constexpr float DUREE_STUN_ROULADE_SUR_WORM = 1.10f;
    constexpr float DUREE_IMMUNITE_STUN_WORM = 3.50f;

    // Chemins et Paramètres des Animations du Chevalier (Hero Knight)
    const std::string CHEMIN_IDLE = "assets/Hero/Idle/HeroKnight_Idle_";
    constexpr int NB_PLANS_IDLE = 8;
    constexpr float DUREE_PLAN_IDLE = 0.10f;

    const std::string CHEMIN_RUN = "assets/Hero/Run/HeroKnight_Run_";
    constexpr int NB_PLANS_RUN = 10;
    constexpr float DUREE_PLAN_MARCHE = 0.09f;  // Cadence plus lente pour la marche
    constexpr float DUREE_PLAN_COURSE = 0.06f;  // Cadence rapide pour la course

    const std::string CHEMIN_JUMP = "assets/Hero/Jump/HeroKnight_Jump_";
    constexpr int NB_PLANS_JUMP = 3;
    constexpr float DUREE_PLAN_JUMP = 0.12f;

    const std::string CHEMIN_ROLL = "assets/Hero/Roll/HeroKnight_Roll_";
    constexpr int NB_PLANS_ROLL = 8;
    constexpr float DUREE_PLAN_ROLL = 0.045f;

    const std::string CHEMIN_ATTACK1 = "assets/Hero/Attack1/HeroKnight_Attack1_";
    constexpr int NB_PLANS_ATTACK1 = 6;
    constexpr float DUREE_PLAN_ATTACK1 = 0.05f;

    const std::string CHEMIN_ATTACK2 = "assets/Hero/Attack2/HeroKnight_Attack2_";
    constexpr int NB_PLANS_ATTACK2 = 6;
    constexpr float DUREE_PLAN_ATTACK2 = 0.05f;

    const std::string CHEMIN_ATTACK3 = "assets/Hero/Attack3/HeroKnight_Attack3_";
    constexpr int NB_PLANS_ATTACK3 = 8;
    constexpr float DUREE_PLAN_ATTACK3 = 0.05f;

    const std::string CHEMIN_BLOCK = "assets/Hero/Block/HeroKnight_Block_";
    constexpr int NB_PLANS_BLOCK = 5;
    constexpr float DUREE_PLAN_BLOCK = 0.05f;

    const std::string CHEMIN_BLOCK_IDLE = "assets/Hero/BlockIdle/HeroKnight_Block Idle_";
    constexpr int NB_PLANS_BLOCK_IDLE = 8;
    constexpr float DUREE_PLAN_BLOCK_IDLE = 0.10f;

    const std::string CHEMIN_HURT = "assets/Hero/Hurt/HeroKnight_Hurt_";
    constexpr int NB_PLANS_HURT = 3;
    constexpr float DUREE_PLAN_HURT = 0.08f;

    const std::string CHEMIN_DEATH = "assets/Hero/Death/HeroKnight_Death_";
    constexpr int NB_PLANS_DEATH = 10;
    constexpr float DUREE_PLAN_DEATH = 0.15f;

    // Chemins et Paramètres des Animations du Guerrier (assets/Warrior/Sprites/)
    constexpr float ECHELLE_GUERRIER = 2.65f;
    constexpr float VITESSE_MARCHE_GUERRIER = 205.0f;
    constexpr float VITESSE_COURSE_GUERRIER = 425.0f;

    const std::string CHEMIN_GUERRIER_IDLE = "assets/Warrior/Sprites/Idle.png";
    constexpr int NB_PLANS_GUERRIER_IDLE = 8;
    constexpr float DUREE_PLAN_GUERRIER_IDLE = 0.10f;

    const std::string CHEMIN_GUERRIER_RUN = "assets/Warrior/Sprites/Run.png";
    constexpr int NB_PLANS_GUERRIER_RUN = 8;
    constexpr float DUREE_PLAN_GUERRIER_MARCHE = 0.09f;
    constexpr float DUREE_PLAN_GUERRIER_COURSE = 0.06f;

    const std::string CHEMIN_GUERRIER_JUMP = "assets/Warrior/Sprites/Jump.png";
    constexpr int NB_PLANS_GUERRIER_JUMP = 2;
    constexpr float DUREE_PLAN_GUERRIER_JUMP = 0.11f;

    const std::string CHEMIN_GUERRIER_FALL = "assets/Warrior/Sprites/Fall.png";
    constexpr int NB_PLANS_GUERRIER_FALL = 2;
    constexpr float DUREE_PLAN_GUERRIER_FALL = 0.11f;

    const std::string CHEMIN_GUERRIER_ATTACK1 = "assets/Warrior/Sprites/Attack1.png";
    constexpr int NB_PLANS_GUERRIER_ATTACK1 = 4;
    constexpr float DUREE_PLAN_GUERRIER_ATTACK1 = 0.065f;

    const std::string CHEMIN_GUERRIER_ATTACK2 = "assets/Warrior/Sprites/Attack2.png";
    constexpr int NB_PLANS_GUERRIER_ATTACK2 = 4;
    constexpr float DUREE_PLAN_GUERRIER_ATTACK2 = 0.075f;

    const std::string CHEMIN_GUERRIER_ATTACK3 = "assets/Warrior/Sprites/Attack3.png";
    constexpr int NB_PLANS_GUERRIER_ATTACK3 = 4;
    constexpr float DUREE_PLAN_GUERRIER_ATTACK3 = 0.08f;

    const std::string CHEMIN_GUERRIER_HURT = "assets/Warrior/Sprites/Take Hit - white silhouette.png";
    constexpr int NB_PLANS_GUERRIER_HURT = 3;
    constexpr float DUREE_PLAN_GUERRIER_HURT = 0.08f;

    const std::string CHEMIN_GUERRIER_DEATH = "assets/Warrior/Sprites/Death.png";
    constexpr int NB_PLANS_GUERRIER_DEATH = 6;
    constexpr float DUREE_PLAN_GUERRIER_DEATH = 0.13f;

    // Chemins et Paramètres des Animations du Duelliste (assets/Warrior 2/Sprites/)
    constexpr float ECHELLE_DUELLISTE = 2.65f;
    constexpr float VITESSE_MARCHE_DUELLISTE = 255.0f;
    constexpr float VITESSE_COURSE_DUELLISTE = 510.0f;
    constexpr float VITESSE_DASH_DUELLISTE = 690.0f;
    constexpr float DUREE_DASH_DUELLISTE = 0.24f;
    constexpr float COUT_ENDURANCE_DASH_DUELLISTE = 24.0f;

    const std::string CHEMIN_DUELLISTE_IDLE = "assets/Warrior 2/Sprites/Idle.png";
    constexpr int NB_PLANS_DUELLISTE_IDLE = 10;
    constexpr float DUREE_PLAN_DUELLISTE_IDLE = 0.095f;

    const std::string CHEMIN_DUELLISTE_RUN = "assets/Warrior 2/Sprites/Run.png";
    constexpr int NB_PLANS_DUELLISTE_RUN = 8;
    constexpr float DUREE_PLAN_DUELLISTE_MARCHE = 0.085f;
    constexpr float DUREE_PLAN_DUELLISTE_COURSE = 0.055f;

    const std::string CHEMIN_DUELLISTE_JUMP = "assets/Warrior 2/Sprites/Jump.png";
    constexpr int NB_PLANS_DUELLISTE_JUMP = 3;
    constexpr float DUREE_PLAN_DUELLISTE_JUMP = 0.11f;

    const std::string CHEMIN_DUELLISTE_FALL = "assets/Warrior 2/Sprites/Fall.png";
    constexpr int NB_PLANS_DUELLISTE_FALL = 3;
    constexpr float DUREE_PLAN_DUELLISTE_FALL = 0.11f;

    const std::string CHEMIN_DUELLISTE_ATTACK1 = "assets/Warrior 2/Sprites/Attack1.png";
    constexpr int NB_PLANS_DUELLISTE_ATTACK1 = 7;
    constexpr float DUREE_PLAN_DUELLISTE_ATTACK1 = 0.058f;

    const std::string CHEMIN_DUELLISTE_ATTACK2 = "assets/Warrior 2/Sprites/Attack2.png";
    constexpr int NB_PLANS_DUELLISTE_ATTACK2 = 7;
    constexpr float DUREE_PLAN_DUELLISTE_ATTACK2 = 0.062f;

    const std::string CHEMIN_DUELLISTE_ATTACK3 = "assets/Warrior 2/Sprites/Attack3.png";
    constexpr int NB_PLANS_DUELLISTE_ATTACK3 = 8;
    constexpr float DUREE_PLAN_DUELLISTE_ATTACK3 = 0.058f;

    const std::string CHEMIN_DUELLISTE_HURT = "assets/Warrior 2/Sprites/Take hit.png";
    constexpr int NB_PLANS_DUELLISTE_HURT = 3;
    constexpr float DUREE_PLAN_DUELLISTE_HURT = 0.08f;

    const std::string CHEMIN_DUELLISTE_DEATH = "assets/Warrior 2/Sprites/Death.png";
    constexpr int NB_PLANS_DUELLISTE_DEATH = 7;
    constexpr float DUREE_PLAN_DUELLISTE_DEATH = 0.13f;

    // Chemins et Paramètres du Leaf Ranger (assets/Personnages/Leaf_Ranger/)
    // Grille 22 colonnes x 17 lignes (cellules 288x128)
    constexpr float ECHELLE_LEAF_RANGER = 2.45f;
    constexpr float VITESSE_MARCHE_LEAF_RANGER = 245.0f;
    constexpr float VITESSE_COURSE_LEAF_RANGER = 490.0f;
    constexpr float VITESSE_ROULADE_LEAF_RANGER = 630.0f;
    constexpr float COUT_ENDURANCE_GLISSADE_LEAF_RANGER = 24.0f;
    constexpr float REDUCTION_PARADE_LEAF_RANGER = 0.75f;
    constexpr float DECALAGE_TIR_LEAF_RANGER_X = 66.0f;
    constexpr float DECALAGE_TIR_LEAF_RANGER_Y = -72.0f;

    const std::string CHEMIN_LEAF_RANGER_SHEET = "assets/Personnages/Leaf_Ranger/Elementals_leaf_ranger_288x128_SpriteSheet.png";
    constexpr int COLONNES_LEAF_RANGER_SHEET = 22;
    constexpr int LIGNES_LEAF_RANGER_SHEET = 17;

    constexpr int LIGNE_LEAF_RANGER_IDLE = 0;
    constexpr int NB_PLANS_LEAF_RANGER_IDLE = 12;
    constexpr float DUREE_PLAN_LEAF_RANGER_IDLE = 0.095f;

    constexpr int LIGNE_LEAF_RANGER_RUN = 1;
    constexpr int NB_PLANS_LEAF_RANGER_RUN = 10;
    constexpr float DUREE_PLAN_LEAF_RANGER_MARCHE = 0.085f;
    constexpr float DUREE_PLAN_LEAF_RANGER_COURSE = 0.055f;

    constexpr int LIGNE_LEAF_RANGER_JUMP = 3;
    constexpr int NB_PLANS_LEAF_RANGER_JUMP = 3;
    constexpr float DUREE_PLAN_LEAF_RANGER_JUMP = 0.11f;

    constexpr int LIGNE_LEAF_RANGER_FALL = 5;
    constexpr int NB_PLANS_LEAF_RANGER_FALL = 3;
    constexpr float DUREE_PLAN_LEAF_RANGER_FALL = 0.11f;

    constexpr int LIGNE_LEAF_RANGER_ROLL = 8;
    constexpr int NB_PLANS_LEAF_RANGER_ROLL = 8;
    constexpr float DUREE_PLAN_LEAF_RANGER_ROLL = 0.045f;

    constexpr int LIGNE_LEAF_RANGER_DEFEND = 9;
    constexpr int NB_PLANS_LEAF_RANGER_DEFEND = 13;
    constexpr float DUREE_PLAN_LEAF_RANGER_DEFEND = 0.065f;

    constexpr int LIGNE_LEAF_RANGER_ATTACK1 = 10;
    constexpr int NB_PLANS_LEAF_RANGER_ATTACK1 = 10;
    constexpr float DUREE_PLAN_LEAF_RANGER_ATTACK1 = 0.052f;

    constexpr int LIGNE_LEAF_RANGER_ATTACK2 = 11;
    constexpr int NB_PLANS_LEAF_RANGER_ATTACK2 = 15;
    constexpr float DUREE_PLAN_LEAF_RANGER_ATTACK2 = 0.046f;
    constexpr std::size_t PLAN_TIR_FLECHE_LEAF_RANGER = 9;

    // Ligne 12 : Tir chargé à l'arc (12 plans, sans rayon laser parasite)
    constexpr int LIGNE_LEAF_RANGER_ATTACK3 = 12;
    constexpr int NB_PLANS_LEAF_RANGER_ATTACK3 = 12;
    constexpr float DUREE_PLAN_LEAF_RANGER_ATTACK3 = 0.055f;
    constexpr std::size_t PLAN_TIR_RONCE_LEAF_RANGER = 8;

    constexpr int LIGNE_LEAF_RANGER_HURT = 15;
    constexpr int NB_PLANS_LEAF_RANGER_HURT = 6;
    constexpr float DUREE_PLAN_LEAF_RANGER_HURT = 0.075f;

    constexpr int LIGNE_LEAF_RANGER_DEATH = 16;
    constexpr int NB_PLANS_LEAF_RANGER_DEATH = 19;
    constexpr float DUREE_PLAN_LEAF_RANGER_DEATH = 0.085f;

    // Planche des flèches et effets du Leaf Ranger (17 colonnes x 9 lignes, cellules 256x128)
    const std::string CHEMIN_LEAF_RANGER_PROJECTILES = "assets/Personnages/Leaf_Ranger/projectiles_and_effects_256x128_SpriteSheet.png";
    constexpr int COLONNES_LEAF_RANGER_PROJ = 17;
    constexpr int LIGNES_LEAF_RANGER_PROJ = 9;
    constexpr float VITESSE_FLECHE_LEAF_RANGER = 760.0f;
    constexpr float ECHELLE_FLECHE_LEAF_RANGER = 2.45f;

    // Chemins et Paramètres de la Water Priestess (assets/Personnages/Water_Priestess/)
    // Grille 32 colonnes x 15 lignes (cellules 288x128)
    constexpr int PV_MAX_WATER_PRIESTESS = 110;
    constexpr float ENDURANCE_MAX_WATER_PRIESTESS = 115.0f;
    constexpr float OFFSET_BARRE_VIE_WATER_PRIESTESS_Y = 128.0f;
    constexpr float ECHELLE_WATER_PRIESTESS = 2.45f;
    constexpr float VITESSE_MARCHE_WATER_PRIESTESS = 235.0f;
    constexpr float VITESSE_COURSE_WATER_PRIESTESS = 460.0f;
    constexpr float VITESSE_ESQUIVE_WATER_PRIESTESS = 560.0f;
    constexpr float COUT_ENDURANCE_ESQUIVE_WATER_PRIESTESS = 22.0f;

    const std::string CHEMIN_WATER_PRIESTESS_SHEET = "assets/Personnages/Water_Priestess/water_FREE_SpriteSheet_288x128.png";
    constexpr int COLONNES_WATER_PRIESTESS_SHEET = 32;
    constexpr int LIGNES_WATER_PRIESTESS_SHEET = 15;

    constexpr int LIGNE_WATER_PRIESTESS_IDLE = 0;
    constexpr int NB_PLANS_WATER_PRIESTESS_IDLE = 8;
    constexpr float DUREE_PLAN_WATER_PRIESTESS_IDLE = 0.095f;

    constexpr int LIGNE_WATER_PRIESTESS_RUN = 1;
    constexpr int NB_PLANS_WATER_PRIESTESS_RUN = 10;
    constexpr float DUREE_PLAN_WATER_PRIESTESS_MARCHE = 0.085f;
    constexpr float DUREE_PLAN_WATER_PRIESTESS_COURSE = 0.055f;

    // Ligne 2 : Surf / Reflux aquatique (esquive vers l'arrière)
    constexpr int LIGNE_WATER_PRIESTESS_ROLL = 2;
    constexpr int NB_PLANS_WATER_PRIESTESS_ROLL = 8;
    constexpr float DUREE_PLAN_WATER_PRIESTESS_ROLL = 0.052f;

    // Ligne 7 : Attack 1
    constexpr int LIGNE_WATER_PRIESTESS_ATTACK1 = 7;
    constexpr int NB_PLANS_WATER_PRIESTESS_ATTACK1 = 7;
    constexpr float DUREE_PLAN_WATER_PRIESTESS_ATTACK1 = 0.055f;

    // Ligne 8 : Attack 2
    constexpr int LIGNE_WATER_PRIESTESS_ATTACK2 = 8;
    constexpr int NB_PLANS_WATER_PRIESTESS_ATTACK2 = 21;
    constexpr float DUREE_PLAN_WATER_PRIESTESS_ATTACK2 = 0.044f;

    // Ligne 10 : Attack 3 (Sphère d'eau & Raz-de-marée devant elle)
    constexpr int LIGNE_WATER_PRIESTESS_ATTACK3 = 10;
    constexpr int NB_PLANS_WATER_PRIESTESS_ATTACK3 = 32;
    constexpr float DUREE_PLAN_WATER_PRIESTESS_ATTACK3 = 0.042f;

    constexpr int LIGNE_WATER_PRIESTESS_HURT = 13;
    constexpr int NB_PLANS_WATER_PRIESTESS_HURT = 7;
    constexpr float DUREE_PLAN_WATER_PRIESTESS_HURT = 0.070f;

    constexpr int LIGNE_WATER_PRIESTESS_DEATH = 14;
    constexpr int NB_PLANS_WATER_PRIESTESS_DEATH = 16;
    constexpr float DUREE_PLAN_WATER_PRIESTESS_DEATH = 0.085f;


    // Paramètres et Planches de Sprites du Worm
    constexpr float POSITION_DEPART_WORM_X = 1540.0f;
    constexpr float OFFSET_SOL_WORM_Y = 75.0f;  // Compense la marge transparente sous le Worm
    constexpr float VITESSE_WORM = 160.0f;
    constexpr float ECHELLE_WORM = 2.5f;
    constexpr float DELAI_RETOURNEMENT_WORM = 0.85f; // Temps de réaction avant de faire face au héros

    // Intelligence Artificielle, Invocation de Slimes et Attaque Psychique du Worm
    constexpr float DISTANCE_IA_WORM_MIN = 210.0f;   // En dessous : le Worm tente de reculer
    constexpr float DISTANCE_IA_WORM_MAX = 430.0f;   // Au-dessus : le Worm avance vers le héros
    constexpr float COOLDOWN_TIR_IA_WORM_MIN = 1.50f;
    constexpr float COOLDOWN_TIR_IA_WORM_MAX = 2.20f;
    constexpr float MARGE_BORD_RECUL_IA_WORM = 135.0f;
    constexpr int SEUIL_PV_RAGE_WORM = 35;
    constexpr float DELAI_RETOURNEMENT_WORM_RAGE = 0.50f;
    constexpr float ANGLE_MAX_TIR_DIAGONAL_DEG = 44.0f;
    constexpr float COOLDOWN_INVOCATION_SLIME_WORM = 6.50f;

    constexpr float DISTANCE_DECLENCHEMENT_PSYCHIQUE = 155.0f;
    constexpr float RAYON_ONDE_PSYCHIQUE = 190.0f;
    constexpr float DUREE_CHARGE_PSYCHIQUE = 0.48f;
    constexpr float DUREE_TOTALE_PSYCHIQUE = 0.85f;
    constexpr float COOLDOWN_PSYCHIQUE_WORM = 5.50f;

    // Double Hurtbox du Worm (Corps dressé à l'avant + Queue basse à l'arrière)
    constexpr float HURTBOX_WORM_CORPS_LARGEUR = 54.0f;
    constexpr float HURTBOX_WORM_CORPS_HAUTEUR = 72.0f;
    constexpr float HURTBOX_WORM_CORPS_DECALAGE_X = 14.0f;
    constexpr float HURTBOX_WORM_QUEUE_LARGEUR = 68.0f;
    constexpr float HURTBOX_WORM_QUEUE_HAUTEUR = 28.0f;
    constexpr float HURTBOX_WORM_QUEUE_DECALAGE_X = -46.0f;

    const std::string CHEMIN_WORM_IDLE = "assets/worm/Idle.png";
    constexpr int NB_PLANS_WORM_IDLE = 9;
    constexpr float DUREE_PLAN_WORM_IDLE = 0.10f;

    const std::string CHEMIN_WORM_WALK = "assets/worm/Walk.png";
    constexpr int NB_PLANS_WORM_WALK = 9;
    constexpr float DUREE_PLAN_WORM_WALK = 0.09f;

    const std::string CHEMIN_WORM_ATTACK = "assets/worm/Attack.png";
    constexpr int NB_PLANS_WORM_ATTACK = 16;
    constexpr float DUREE_PLAN_WORM_ATTACK = 0.06f;
    constexpr std::size_t PLAN_TIR_WORM = 11;    // Plan exact où la boule de feu sort de la gueule
    constexpr float DECALAGE_TIR_WORM_X = 55.0f;
    constexpr float DECALAGE_TIR_WORM_Y = -48.0f;

    const std::string CHEMIN_WORM_GET_HIT = "assets/worm/Get Hit.png";
    constexpr int NB_PLANS_WORM_GET_HIT = 3;
    constexpr float DUREE_PLAN_WORM_GET_HIT = 0.09f;

    const std::string CHEMIN_WORM_DEATH = "assets/worm/Death.png";
    constexpr int NB_PLANS_WORM_DEATH = 8;
    constexpr float DUREE_PLAN_WORM_DEATH = 0.10f;

    // Paramètres et Planches de Sprites du Slime (Invoqué par le Fire Worm)
    constexpr int MAX_SLIMES_SIMULTANES = 4;
    constexpr float DUREE_INVOCATION_SLIME = 0.85f;
    constexpr float POSITION_DEPART_SLIME_X = 760.0f;
    constexpr float OFFSET_SOL_SLIME_Y = 90.0f;
    constexpr float VITESSE_SLIME = 155.0f;
    constexpr float ECHELLE_SLIME = 1.35f;
    constexpr float HURTBOX_SLIME_LARGEUR = 46.0f;
    constexpr float HURTBOX_SLIME_HAUTEUR = 38.0f;
    constexpr float DISTANCE_ATTAQUE_SLIME = 78.0f;
    constexpr float HITBOX_ATTAQUE_SLIME_LARGEUR = 92.0f;
    constexpr float HITBOX_ATTAQUE_SLIME_HAUTEUR = 46.0f;
    constexpr float COOLDOWN_ATTAQUE_SLIME = 1.55f;
    constexpr float COOLDOWN_RESPAWN_SLIME = 8.50f;
    constexpr float DUREE_CADAVRE_SLIME = 1.15f;

    const std::string CHEMIN_SLIME_IDLE = "assets/Monsters/Slime/idle.png";
    constexpr int NB_PLANS_SLIME_IDLE = 14;
    constexpr float DUREE_PLAN_SLIME_IDLE = 0.09f;

    const std::string CHEMIN_SLIME_WALK = "assets/Monsters/Slime/walk.png";
    constexpr int NB_PLANS_SLIME_WALK = 6;
    constexpr float DUREE_PLAN_SLIME_WALK = 0.09f;

    const std::string CHEMIN_SLIME_ATTACK = "assets/Monsters/Slime/attack.png";
    constexpr int NB_PLANS_SLIME_ATTACK = 19;
    constexpr float DUREE_PLAN_SLIME_ATTACK = 0.05f;

    const std::string CHEMIN_SLIME_HURT = "assets/Monsters/Slime/hurt.png";
    constexpr int NB_PLANS_SLIME_HURT = 3;
    constexpr float DUREE_PLAN_SLIME_HURT = 0.085f;

    const std::string CHEMIN_SLIME_DEATH = "assets/Monsters/Slime/death.png";
    constexpr int NB_PLANS_SLIME_DEATH = 11;
    constexpr float DUREE_PLAN_SLIME_DEATH = 0.085f;

    // Paramètres et Planches de Sprites du Rat (Minion terrestre rapide)
    constexpr float POSITION_DEPART_RAT_X = 760.0f;
    constexpr float OFFSET_SOL_RAT_Y = 0.0f;
    constexpr float VITESSE_RAT = 245.0f;
    constexpr float ECHELLE_RAT = 2.0f;
    constexpr float HURTBOX_RAT_LARGEUR = 44.0f;
    constexpr float HURTBOX_RAT_HAUTEUR = 32.0f;
    constexpr float DISTANCE_ATTAQUE_RAT = 68.0f;
    constexpr float HITBOX_ATTAQUE_RAT_LARGEUR = 64.0f;
    constexpr float HITBOX_ATTAQUE_RAT_HAUTEUR = 36.0f;
    constexpr float COOLDOWN_ATTAQUE_RAT = 1.15f;
    constexpr float DUREE_CADAVRE_RAT = 1.10f;

    const std::string CHEMIN_RAT_IDLE = "assets/Monsters/Rat/idle.png";
    constexpr int NB_PLANS_RAT_IDLE = 10;
    constexpr float DUREE_PLAN_RAT_IDLE = 0.09f;

    const std::string CHEMIN_RAT_RUN = "assets/Monsters/Rat/run.png";
    constexpr int NB_PLANS_RAT_RUN = 8;
    constexpr float DUREE_PLAN_RAT_RUN = 0.065f;

    const std::string CHEMIN_RAT_ATTACK = "assets/Monsters/Rat/attack_bite.png";
    constexpr int NB_PLANS_RAT_ATTACK = 12;
    constexpr float DUREE_PLAN_RAT_ATTACK = 0.055f;

    const std::string CHEMIN_RAT_HURT = "assets/Monsters/Rat/hurt.png";
    constexpr int NB_PLANS_RAT_HURT = 3;
    constexpr float DUREE_PLAN_RAT_HURT = 0.08f;

    const std::string CHEMIN_RAT_DEATH = "assets/Monsters/Rat/rat-death.png";
    constexpr int NB_PLANS_RAT_DEATH = 6;
    constexpr float DUREE_PLAN_RAT_DEATH = 0.09f;

    // Paramètres et Planches de Sprites du Mimic (Minion coffre qui s'ouvre et se transforme)
    constexpr float POSITION_DEPART_MIMIC_X = 760.0f;
    constexpr float OFFSET_SOL_MIMIC_Y = 0.0f;
    constexpr float VITESSE_MIMIC = 145.0f;
    constexpr float ECHELLE_MIMIC = 2.1f;
    constexpr float HURTBOX_MIMIC_LARGEUR = 48.0f;
    constexpr float HURTBOX_MIMIC_HAUTEUR = 44.0f;
    constexpr float DISTANCE_EVEIL_MIMIC = 340.0f;
    constexpr float DISTANCE_ATTAQUE_MIMIC = 84.0f;
    constexpr float HITBOX_ATTAQUE_MIMIC_LARGEUR = 86.0f;
    constexpr float HITBOX_ATTAQUE_MIMIC_HAUTEUR = 50.0f;
    constexpr float COOLDOWN_ATTAQUE_MIMIC = 1.50f;
    constexpr float DUREE_CADAVRE_MIMIC = 1.25f;

    const std::string CHEMIN_MIMIC_IDLE_CLOSED = "assets/Monsters/Mimic/Idle_closed.png";
    constexpr int NB_PLANS_MIMIC_IDLE_CLOSED = 1;
    constexpr float DUREE_PLAN_MIMIC_IDLE_CLOSED = 0.12f;

    const std::string CHEMIN_MIMIC_OPENING = "assets/Monsters/Mimic/opening.png";
    constexpr int NB_PLANS_MIMIC_OPENING = 6;
    constexpr float DUREE_PLAN_MIMIC_OPENING = 0.075f;

    const std::string CHEMIN_MIMIC_IDLE_OPEN = "assets/Monsters/Mimic/idle_open.png";
    constexpr int NB_PLANS_MIMIC_IDLE_OPEN = 1;
    constexpr float DUREE_PLAN_MIMIC_IDLE_OPEN = 0.12f;

    const std::string CHEMIN_MIMIC_TRANSFORM = "assets/Monsters/Mimic/transform.png";
    constexpr int NB_PLANS_MIMIC_TRANSFORM = 7;
    constexpr float DUREE_PLAN_MIMIC_TRANSFORM = 0.07f;

    const std::string CHEMIN_MIMIC_IDLE_TRANSFORMED = "assets/Monsters/Mimic/idle_transformed.png";
    constexpr int NB_PLANS_MIMIC_IDLE_TRANSFORMED = 9;
    constexpr float DUREE_PLAN_MIMIC_IDLE_TRANSFORMED = 0.09f;

    const std::string CHEMIN_MIMIC_WALK = "assets/Monsters/Mimic/walk.png";
    constexpr int NB_PLANS_MIMIC_WALK = 6;
    constexpr float DUREE_PLAN_MIMIC_WALK = 0.09f;

    const std::string CHEMIN_MIMIC_ATTACK1 = "assets/Monsters/Mimic/attack_1.png";
    constexpr int NB_PLANS_MIMIC_ATTACK1 = 14;
    constexpr float DUREE_PLAN_MIMIC_ATTACK1 = 0.055f;

    const std::string CHEMIN_MIMIC_ATTACK2 = "assets/Monsters/Mimic/attack_2.png";
    constexpr int NB_PLANS_MIMIC_ATTACK2 = 13;
    constexpr float DUREE_PLAN_MIMIC_ATTACK2 = 0.055f;

    const std::string CHEMIN_MIMIC_HURT = "assets/Monsters/Mimic/hurt.png";
    constexpr int NB_PLANS_MIMIC_HURT = 3;
    constexpr float DUREE_PLAN_MIMIC_HURT = 0.08f;

    const std::string CHEMIN_MIMIC_DEATH = "assets/Monsters/Mimic/death.png";
    constexpr int NB_PLANS_MIMIC_DEATH = 6;
    constexpr float DUREE_PLAN_MIMIC_DEATH = 0.09f;

    // Paramètres et Planches de Sprites du Squelette à hache (Invoqué par le Nécromancien)
    constexpr float DUREE_INVOCATION_SQUELETTE = 0.72f;
    constexpr float POSITION_DEPART_SQUELETTE_X = 760.0f;
    constexpr float VITESSE_SQUELETTE = 165.0f;
    constexpr float ECHELLE_SQUELETTE = 2.45f;
    constexpr float HURTBOX_SQUELETTE_LARGEUR = 44.0f;
    constexpr float HURTBOX_SQUELETTE_HAUTEUR = 74.0f;
    constexpr float DISTANCE_ATTAQUE_SQUELETTE = 86.0f;
    constexpr float HITBOX_ATTAQUE_SQUELETTE_LARGEUR = 84.0f;
    constexpr float HITBOX_ATTAQUE_SQUELETTE_HAUTEUR = 76.0f;
    constexpr float COOLDOWN_ATTAQUE_SQUELETTE = 1.45f;
    constexpr float DUREE_CADAVRE_SQUELETTE = 1.25f;

    const std::string CHEMIN_SQUELETTE_IDLE = "assets/Ennemis/Necromancer/Skeleton/Skeleton Idle.png";
    constexpr int NB_PLANS_SQUELETTE_IDLE = 11;
    constexpr float DUREE_PLAN_SQUELETTE_IDLE = 0.09f;

    const std::string CHEMIN_SQUELETTE_WALK = "assets/Ennemis/Necromancer/Skeleton/Skeleton Walk.png";
    constexpr int NB_PLANS_SQUELETTE_WALK = 13;
    constexpr float DUREE_PLAN_SQUELETTE_WALK = 0.075f;

    const std::string CHEMIN_SQUELETTE_ATTACK = "assets/Ennemis/Necromancer/Skeleton/Skeleton Attack.png";
    constexpr int NB_PLANS_SQUELETTE_ATTACK = 18;
    constexpr float DUREE_PLAN_SQUELETTE_ATTACK = 0.052f;

    const std::string CHEMIN_SQUELETTE_HIT = "assets/Ennemis/Necromancer/Skeleton/Skeleton Hit.png";
    constexpr int NB_PLANS_SQUELETTE_HIT = 8;
    constexpr float DUREE_PLAN_SQUELETTE_HIT = 0.07f;

    const std::string CHEMIN_SQUELETTE_DEAD = "assets/Ennemis/Necromancer/Skeleton/Skeleton Dead.png";
    constexpr int NB_PLANS_SQUELETTE_DEAD = 15;
    constexpr float DUREE_PLAN_SQUELETTE_DEAD = 0.075f;

    const std::string CHEMIN_SQUELETTE_REACT = "assets/Ennemis/Necromancer/Skeleton/Skeleton React.png";
    constexpr int NB_PLANS_SQUELETTE_REACT = 4;
    constexpr float DUREE_PLAN_SQUELETTE_REACT = 0.09f;

    // Paramètres et Planche de Sprites de l'Undead / NightBorne (assets/Monsters/NightBorne/NightBorne.png)
    // Grille 23 colonnes x 5 lignes (cellules 80x80) :
    // Ligne 0: Idle (9), Ligne 1: Run (6), Ligne 2: Attack (12), Ligne 3: Hurt (5), Ligne 4: Death (23)
    constexpr float POSITION_DEPART_UNDEAD_X = 760.0f;
    constexpr float OFFSET_SOL_UNDEAD_Y = 0.0f;
    constexpr float VITESSE_UNDEAD = 215.0f;
    constexpr float ECHELLE_UNDEAD = 2.15f;
    constexpr float HURTBOX_UNDEAD_LARGEUR = 44.0f;
    constexpr float HURTBOX_UNDEAD_HAUTEUR = 64.0f;
    constexpr float DISTANCE_ATTAQUE_UNDEAD = 78.0f;
    constexpr float HITBOX_ATTAQUE_UNDEAD_LARGEUR = 76.0f;
    constexpr float HITBOX_ATTAQUE_UNDEAD_HAUTEUR = 66.0f;
    constexpr float COOLDOWN_ATTAQUE_UNDEAD = 1.25f;
    constexpr float DUREE_CADAVRE_UNDEAD = 0.45f;

    const std::string CHEMIN_UNDEAD_SHEET = "assets/Monsters/NightBorne/NightBorne.png";
    constexpr int COLONNES_UNDEAD_SHEET = 23;
    constexpr int LIGNES_UNDEAD_SHEET = 5;

    constexpr int LIGNE_UNDEAD_IDLE = 0;
    constexpr int NB_PLANS_UNDEAD_IDLE = 9;
    constexpr float DUREE_PLAN_UNDEAD_IDLE = 0.09f;

    constexpr int LIGNE_UNDEAD_RUN = 1;
    constexpr int NB_PLANS_UNDEAD_RUN = 6;
    constexpr float DUREE_PLAN_UNDEAD_RUN = 0.07f;

    constexpr int LIGNE_UNDEAD_ATTACK = 2;
    constexpr int NB_PLANS_UNDEAD_ATTACK = 12;
    constexpr float DUREE_PLAN_UNDEAD_ATTACK = 0.052f;

    constexpr int LIGNE_UNDEAD_HURT = 3;
    constexpr int NB_PLANS_UNDEAD_HURT = 5;
    constexpr float DUREE_PLAN_UNDEAD_HURT = 0.075f;

    constexpr int LIGNE_UNDEAD_DEATH = 4;
    constexpr int NB_PLANS_UNDEAD_DEATH = 23;
    constexpr float DUREE_PLAN_UNDEAD_DEATH = 0.045f;

    // Paramètres et Séquences de Sprites du FireDemon (assets/Monsters/FireDemon/)
    constexpr float POSITION_DEPART_FIRE_DEMON_X = 760.0f;
    constexpr float OFFSET_SOL_FIRE_DEMON_Y = 0.0f;
    constexpr float VITESSE_FIRE_DEMON = 195.0f;
    constexpr float ECHELLE_FIRE_DEMON = 1.0f;
    constexpr float HURTBOX_FIRE_DEMON_LARGEUR = 26.0f;
    constexpr float HURTBOX_FIRE_DEMON_HAUTEUR = 40.0f;
    constexpr float DISTANCE_ATTAQUE_FIRE_DEMON = 54.0f;
    constexpr float HITBOX_ATTAQUE_FIRE_DEMON_LARGEUR = 46.0f;
    constexpr float HITBOX_ATTAQUE_FIRE_DEMON_HAUTEUR = 40.0f;
    constexpr float COOLDOWN_ATTAQUE_FIRE_DEMON = 1.35f;
    constexpr float DUREE_CADAVRE_FIRE_DEMON = 0.55f;


    const std::string CHEMIN_FIRE_DEMON_IDLE = "assets/Monsters/FireDemon/Idle/";
    constexpr int NB_PLANS_FIRE_DEMON_IDLE = 6;
    constexpr float DUREE_PLAN_FIRE_DEMON_IDLE = 0.10f;

    const std::string CHEMIN_FIRE_DEMON_WALK = "assets/Monsters/FireDemon/Walk/";
    constexpr int NB_PLANS_FIRE_DEMON_WALK = 12;
    constexpr float DUREE_PLAN_FIRE_DEMON_WALK = 0.07f;

    const std::string CHEMIN_FIRE_DEMON_ATTACK = "assets/Monsters/FireDemon/Attack/";
    constexpr int NB_PLANS_FIRE_DEMON_ATTACK = 15;
    constexpr float DUREE_PLAN_FIRE_DEMON_ATTACK = 0.052f;

    const std::string CHEMIN_FIRE_DEMON_HURT = "assets/Monsters/FireDemon/Hurt/";
    constexpr int NB_PLANS_FIRE_DEMON_HURT = 5;
    constexpr float DUREE_PLAN_FIRE_DEMON_HURT = 0.075f;

    const std::string CHEMIN_FIRE_DEMON_DEATH = "assets/Monsters/FireDemon/Death/";
    constexpr int NB_PLANS_FIRE_DEMON_DEATH = 22;
    constexpr float DUREE_PLAN_FIRE_DEMON_DEATH = 0.05f;

    // Paramètres et Planche de Sprites du Nécromancien (assets/Ennemis/Necromancer/Necromancer_creativekind-Sheet.png)
    // Grille 17 colonnes x 7 lignes :
    // Ligne 0: Idle (8), Ligne 1: Move (8), Ligne 2: Attack1/Malediction (13),
    // Ligne 3: Attack2/Invocation (13), Ligne 4: Attack3/Orbe cramoisi (17),
    // Ligne 5: Take Hit (5), Ligne 6: Death (9)
    constexpr float POSITION_DEPART_NECROMANCIEN_X = 1545.0f;
    constexpr float VITESSE_MARCHE_NECROMANCIEN = 195.0f;
    constexpr float VITESSE_COURSE_NECROMANCIEN = 325.0f;
    constexpr float FORCE_SAUT_NECROMANCIEN = -730.0f;
    constexpr float ECHELLE_NECROMANCIEN = 2.45f;
    constexpr float HURTBOX_NECROMANCIEN_LARGEUR = 56.0f;
    constexpr float HURTBOX_NECROMANCIEN_HAUTEUR = 122.0f;
    constexpr float DISTANCE_FUITE_NECROMANCIEN = 250.0f;
    constexpr float DISTANCE_OPTIMALE_NECROMANCIEN = 480.0f;
    constexpr float COOLDOWN_TIR_NECROMANCIEN = 1.75f;
    constexpr float COOLDOWN_INVOCATION_NECROMANCIEN = 5.40f;
    constexpr float DECALAGE_TIR_NECROMANCIEN_X = 62.0f;
    constexpr float DECALAGE_TIR_NECROMANCIEN_Y = -88.0f;

    const std::string CHEMIN_NECROMANCIEN_SHEET = "assets/Ennemis/Necromancer/Necromancer_creativekind-Sheet.png";
    constexpr int COLONNES_NECROMANCIEN_SHEET = 17;
    constexpr int LIGNES_NECROMANCIEN_SHEET = 7;

    constexpr int LIGNE_NECROMANCIEN_IDLE = 0;
    constexpr int NB_PLANS_NECROMANCIEN_IDLE = 8;
    constexpr float DUREE_PLAN_NECROMANCIEN_IDLE = 0.10f;

    constexpr int LIGNE_NECROMANCIEN_MOVE = 1;
    constexpr int NB_PLANS_NECROMANCIEN_MOVE = 8;
    constexpr float DUREE_PLAN_NECROMANCIEN_MOVE = 0.085f;

    constexpr int LIGNE_NECROMANCIEN_ATTACK1 = 2;
    constexpr int NB_PLANS_NECROMANCIEN_ATTACK1 = 13;
    constexpr float DUREE_PLAN_NECROMANCIEN_ATTACK1 = 0.06f;

    constexpr int LIGNE_NECROMANCIEN_ATTACK2 = 3;
    constexpr int NB_PLANS_NECROMANCIEN_ATTACK2 = 13;
    constexpr float DUREE_PLAN_NECROMANCIEN_ATTACK2 = 0.065f;
    constexpr std::size_t PLAN_INVOCATION_NECROMANCIEN = 8;

    constexpr int LIGNE_NECROMANCIEN_ATTACK3 = 4;
    constexpr int NB_PLANS_NECROMANCIEN_ATTACK3 = 17;
    constexpr float DUREE_PLAN_NECROMANCIEN_ATTACK3 = 0.05f;
    constexpr std::size_t PLAN_TIR_NECROMANCIEN = 11;

    constexpr int LIGNE_NECROMANCIEN_TAKE_HIT = 5;
    constexpr int NB_PLANS_NECROMANCIEN_TAKE_HIT = 5;
    constexpr float DUREE_PLAN_NECROMANCIEN_TAKE_HIT = 0.075f;

    constexpr int LIGNE_NECROMANCIEN_DEATH = 6;
    constexpr int NB_PLANS_NECROMANCIEN_DEATH = 9;
    constexpr float DUREE_PLAN_NECROMANCIEN_DEATH = 0.10f;


    // VFX Foudre Nécrotique (assets/Ennemis/Necromancer/Thunderstrike w blur.png)
    const std::string CHEMIN_VFX_THUNDERSTRIKE_NECROMANCIEN = "assets/Ennemis/Necromancer/Thunderstrike w blur.png";
    constexpr int NB_PLANS_VFX_THUNDERSTRIKE = 13;
    constexpr float DUREE_PLAN_VFX_THUNDERSTRIKE = 0.055f;
    constexpr std::size_t PLAN_IMPACT_VFX_THUNDERSTRIKE = 6;
    constexpr float ECHELLE_VFX_THUNDERSTRIKE = 2.65f;


    // Paramètres et Planches de Sprites du Golem de Pierre (assets/Ennemis/Golem/)
    // Character_sheet.png : grille 10 colonnes x 10 lignes (cellules 100x100)
    // Ligne 0: Idle (4), Ligne 1: Charge runique (8), Ligne 2: Tir bras (9),
    // Ligne 3: Forteresse/Blocage (8), Ligne 4: Frappe melee (7), Ligne 5: Pose Laser (7),
    // Ligne 6: Marche (10), Lignes 7-8: Mort (10 + 4 = 14)
    constexpr int PV_MAX_GOLEM = 125;
    constexpr float OFFSET_BARRE_VIE_GOLEM_Y = 146.0f;
    constexpr float POSITION_DEPART_GOLEM_X = 1545.0f;
    constexpr float VITESSE_MARCHE_GOLEM = 145.0f;
    constexpr float FORCE_SAUT_GOLEM = -690.0f;
    constexpr float ECHELLE_GOLEM = 2.65f;
    constexpr float HURTBOX_GOLEM_LARGEUR = 68.0f;
    constexpr float HURTBOX_GOLEM_HAUTEUR = 118.0f;

    constexpr int DEGATS_MELEE_GOLEM = 20;
    constexpr int DEGATS_BRAS_GOLEM = 18;
    constexpr int DEGATS_LASER_GOLEM = 24;

    constexpr float DISTANCE_MELEE_GOLEM = 135.0f;
    constexpr float COOLDOWN_MELEE_GOLEM = 1.45f;
    constexpr float COOLDOWN_TIR_BRAS_GOLEM = 2.35f;
    constexpr float COOLDOWN_LASER_GOLEM = 3.80f;
    constexpr float COOLDOWN_FORTERESSE_GOLEM = 7.50f;
    constexpr float DUREE_INVINCIBILITE_GOLEM = 2.00f;

    constexpr float DECALAGE_TIR_BRAS_GOLEM_X = 68.0f;
    constexpr float DECALAGE_TIR_BRAS_GOLEM_Y = -74.0f;
    constexpr float VITESSE_BRAS_GOLEM = 560.0f;
    constexpr float ECHELLE_BRAS_GOLEM = 2.65f;

    const std::string CHEMIN_GOLEM_SHEET = "assets/Ennemis/Golem/Character_sheet.png";
    constexpr int COLONNES_GOLEM_SHEET = 10;
    constexpr int LIGNES_GOLEM_SHEET = 10;

    constexpr int LIGNE_GOLEM_IDLE = 0;
    constexpr int NB_PLANS_GOLEM_IDLE = 4;
    constexpr float DUREE_PLAN_GOLEM_IDLE = 0.12f;

    constexpr int LIGNE_GOLEM_GLOW = 1;
    constexpr int NB_PLANS_GOLEM_GLOW = 8;

    constexpr int LIGNE_GOLEM_SHOOT_ARM = 2;
    constexpr int NB_PLANS_GOLEM_SHOOT_ARM = 9;
    constexpr float DUREE_PLAN_GOLEM_SHOOT_ARM = 0.055f;
    constexpr std::size_t PLAN_TIR_BRAS_GOLEM = 15; // 8 plans charge + 7 plans tir

    constexpr int LIGNE_GOLEM_BLOCK = 3;
    constexpr int NB_PLANS_GOLEM_BLOCK = 8;
    constexpr float DUREE_PLAN_GOLEM_BLOCK = 0.06f;

    constexpr int LIGNE_GOLEM_MELEE = 4;
    constexpr int NB_PLANS_GOLEM_MELEE = 7;
    constexpr float DUREE_PLAN_GOLEM_MELEE = 0.065f;

    constexpr int LIGNE_GOLEM_LASER_POSE = 5;
    constexpr int NB_PLANS_GOLEM_LASER_POSE = 7;
    constexpr float DUREE_PLAN_GOLEM_LASER_POSE = 0.075f;

    constexpr int LIGNE_GOLEM_MOVE = 6;
    constexpr int NB_PLANS_GOLEM_MOVE = 10;
    constexpr float DUREE_PLAN_GOLEM_MOVE = 0.085f;

    constexpr int LIGNE_GOLEM_DEATH_1 = 7;
    constexpr int NB_PLANS_GOLEM_DEATH_1 = 10;
    constexpr int LIGNE_GOLEM_DEATH_2 = 8;
    constexpr int NB_PLANS_GOLEM_DEATH_2 = 4;
    constexpr float DUREE_PLAN_GOLEM_DEATH = 0.085f;

    // Projectile bras-roquette lumineux (grille 3x3, 6 plans actifs)
    const std::string CHEMIN_GOLEM_ARM_PROJECTILE = "assets/Ennemis/Golem/arm_projectile_glowing.png";
    constexpr int COLONNES_GOLEM_ARM_PROJ = 3;
    constexpr int LIGNES_GOLEM_ARM_PROJ = 3;
    constexpr int NB_PLANS_GOLEM_ARM_PROJ = 6;
    constexpr float DUREE_PLAN_GOLEM_ARM_PROJ = 0.055f;

    // Rayon Laser (grille 1 colonne x 14 lignes : 8 charge + 6 rayon)
    const std::string CHEMIN_GOLEM_LASER_SHEET = "assets/Ennemis/Golem/Laser_sheet.png";
    constexpr int COLONNES_GOLEM_LASER_SHEET = 1;
    constexpr int LIGNES_GOLEM_LASER_SHEET = 15;
    constexpr int NB_PLANS_GOLEM_LASER_SHEET = 14;
    constexpr float DUREE_PLAN_GOLEM_LASER_SHEET = 0.055f;

    // Paramètres et Planches de Sprites de l'Evil Wizard (Combattant rapproché + Lévitation + Champ Magnétique + Chauve-souris)
    constexpr float POSITION_DEPART_WIZARD_X = 1520.0f;
    constexpr float OFFSET_SOL_WIZARD_Y = 105.0f; // Lévitation équilibrée juste au-dessus du plancher
    constexpr float VITESSE_WIZARD_X = 215.0f;
    constexpr float VITESSE_WIZARD_LEVITATION_Y = 185.0f;
    constexpr float FORCE_IMPULSION_LEVITATION_WIZARD = -740.0f;
    constexpr float ECHELLE_WIZARD = 2.4f;
    constexpr float DISTANCE_ATTAQUE_WIZARD = 175.0f;
    constexpr float PORTEE_HITBOX_FLAMME_WIZARD = 130.0f;
    constexpr float HAUTEUR_HITBOX_FLAMME_WIZARD = 120.0f;
    constexpr float HURTBOX_WIZARD_LARGEUR = 50.0f;
    constexpr float HURTBOX_WIZARD_HAUTEUR = 120.0f;
    constexpr float COOLDOWN_ATTAQUE_WIZARD = 1.25f;
    constexpr float RAYON_CHAMP_MAGNETIQUE_WIZARD = 360.0f;
    constexpr float FORCE_ATTRACTION_MAGNETIQUE_WIZARD = 330.0f;
    constexpr float DUREE_CHAMP_MAGNETIQUE_WIZARD = 1.15f;
    constexpr float COOLDOWN_MAGNETIQUE_WIZARD = 5.20f;

    const std::string CHEMIN_WIZARD_IDLE = "assets/Evil Wizard/Idle.png";
    constexpr int NB_PLANS_WIZARD_IDLE = 8;
    constexpr float DUREE_PLAN_WIZARD_IDLE = 0.10f;

    const std::string CHEMIN_WIZARD_MOVE = "assets/Evil Wizard/Move.png";
    constexpr int NB_PLANS_WIZARD_MOVE = 8;
    constexpr float DUREE_PLAN_WIZARD_MOVE = 0.09f;

    const std::string CHEMIN_WIZARD_ATTACK = "assets/Evil Wizard/Attack.png";
    constexpr int NB_PLANS_WIZARD_ATTACK = 8;
    constexpr float DUREE_PLAN_WIZARD_ATTACK = 0.065f;

    const std::string CHEMIN_WIZARD_TAKE_HIT = "assets/Evil Wizard/Take Hit.png";
    constexpr int NB_PLANS_WIZARD_TAKE_HIT = 4;
    constexpr float DUREE_PLAN_WIZARD_TAKE_HIT = 0.075f;

    const std::string CHEMIN_WIZARD_DEATH = "assets/Evil Wizard/Death.png";
    constexpr int NB_PLANS_WIZARD_DEATH = 5;
    constexpr float DUREE_PLAN_WIZARD_DEATH = 0.12f;

    // Paramètres et Planches de Sprites de la Sorcière (Evil Wizard 3 : Distance + Contrôle de Zone + VFX Arcaniques)
    constexpr float POSITION_DEPART_SORCIERE_X = 1550.0f;
    constexpr float VITESSE_MARCHE_SORCIERE = 185.0f;
    constexpr float VITESSE_COURSE_SORCIERE = 340.0f;
    constexpr float FORCE_SAUT_SORCIERE = -730.0f;
    constexpr float ECHELLE_SORCIERE = 2.45f;
    constexpr float HURTBOX_SORCIERE_LARGEUR = 70.0f;
    constexpr float HURTBOX_SORCIERE_HAUTEUR = 124.0f;
    constexpr float DISTANCE_FUITE_SORCIERE = 260.0f;
    constexpr float DISTANCE_OPTIMALE_SORCIERE = 470.0f;
    constexpr float COOLDOWN_TIR_SORCIERE = 1.65f;
    constexpr float COOLDOWN_ZONE_FOUDRE_SORCIERE = 4.60f;
    constexpr float DUREE_PREAVIS_ZONE_FOUDRE = 0.65f;
    constexpr float RAYON_ZONE_FOUDRE_SORCIERE = 82.0f;
    constexpr float DECALAGE_TIR_SORCIERE_X = 96.0f;
    constexpr float DECALAGE_TIR_SORCIERE_Y = -95.0f;
    constexpr float DECALAGE_STAFF_CRANE_SORCIERE_X = 44.0f;
    constexpr float DECALAGE_STAFF_CRANE_SORCIERE_Y = -114.0f;

    const std::string CHEMIN_SORCIERE_IDLE = "assets/Evil Wizard 3/Sprites/Idle.png";
    constexpr int NB_PLANS_SORCIERE_IDLE = 10;
    constexpr float DUREE_PLAN_SORCIERE_IDLE = 0.10f;

    const std::string CHEMIN_SORCIERE_WALK = "assets/Evil Wizard 3/Sprites/Walk.png";
    constexpr int NB_PLANS_SORCIERE_WALK = 8;
    constexpr float DUREE_PLAN_SORCIERE_WALK = 0.09f;

    const std::string CHEMIN_SORCIERE_RUN = "assets/Evil Wizard 3/Sprites/Run.png";
    constexpr int NB_PLANS_SORCIERE_RUN = 8;
    constexpr float DUREE_PLAN_SORCIERE_RUN = 0.065f;

    const std::string CHEMIN_SORCIERE_JUMP = "assets/Evil Wizard 3/Sprites/Jump.png";
    constexpr int NB_PLANS_SORCIERE_JUMP = 3;
    constexpr float DUREE_PLAN_SORCIERE_JUMP = 0.11f;

    const std::string CHEMIN_SORCIERE_ATTACK = "assets/Evil Wizard 3/Sprites/Attack.png";
    constexpr int NB_PLANS_SORCIERE_ATTACK = 13;
    constexpr float DUREE_PLAN_SORCIERE_ATTACK = 0.055f;
    constexpr std::size_t PLAN_TIR_SORCIERE = 8;

    const std::string CHEMIN_SORCIERE_GET_HIT = "assets/Evil Wizard 3/Sprites/Get hit.png";
    constexpr int NB_PLANS_SORCIERE_GET_HIT = 3;
    constexpr float DUREE_PLAN_SORCIERE_GET_HIT = 0.085f;

    const std::string CHEMIN_SORCIERE_DEATH = "assets/Evil Wizard 3/Sprites/Death.png";
    constexpr int NB_PLANS_SORCIERE_DEATH = 18;
    constexpr float DUREE_PLAN_SORCIERE_DEATH = 0.08f;

    // VFX Arcaniques de la Sorcière (assets/Vfx/arcane-cast & arcane-rain)
    const std::string CHEMIN_VFX_ARCANE_CAST = "assets/Vfx/arcane-cast/sprite-sheet.png";
    constexpr int COLONNES_VFX_ARCANE_CAST = 8;
    constexpr int LIGNES_VFX_ARCANE_CAST = 2;
    constexpr int NB_PLANS_VFX_ARCANE_CAST = 12;
    constexpr float DUREE_PLAN_VFX_ARCANE_CAST = 0.07f;
    constexpr float PIVOT_VFX_ARCANE_CAST_X = 32.0f;
    constexpr float PIVOT_VFX_ARCANE_CAST_Y = 34.0f;
    constexpr float ECHELLE_VFX_ARCANE_CAST = 1.65f;

    const std::string CHEMIN_VFX_ARCANE_RAIN = "assets/Vfx/arcane-rain/sprite-sheet.png";
    constexpr int COLONNES_VFX_ARCANE_RAIN = 8;
    constexpr int LIGNES_VFX_ARCANE_RAIN = 3;
    constexpr int NB_PLANS_VFX_ARCANE_RAIN = 23;
    constexpr float DUREE_PLAN_VFX_ARCANE_RAIN = 0.06f;
    constexpr std::size_t PLAN_IMPACT_VFX_ARCANE_RAIN = 3;
    constexpr float PIVOT_VFX_ARCANE_RAIN_X = 64.0f;
    constexpr float PIVOT_VFX_ARCANE_RAIN_Y = 94.0f;
    constexpr float ECHELLE_VFX_ARCANE_RAIN = 1.75f;

    // Paramètres et Planches de Sprites du Sorcier d'Ombre (Evil Wizard 2 : Harceleur mobile + Spectre + Faucheuse)
    constexpr float POSITION_DEPART_WIZARD2_X = 1535.0f;
    constexpr float VITESSE_COURSE_WIZARD2 = 310.0f;
    constexpr float FORCE_SAUT_WIZARD2 = -740.0f;
    constexpr float ECHELLE_WIZARD2 = 2.40f;
    constexpr float HURTBOX_WIZARD2_LARGEUR = 64.0f;
    constexpr float HURTBOX_WIZARD2_HAUTEUR = 120.0f;
    constexpr float DISTANCE_FAUCHEUSE_WIZARD2 = 205.0f;
    constexpr float DISTANCE_SPECTRE_WIZARD2 = 325.0f;
    constexpr float PORTEE_HITBOX_SPECTRE_WIZARD2 = 235.0f;
    constexpr float HAUTEUR_HITBOX_SPECTRE_WIZARD2 = 96.0f;
    constexpr float PORTEE_HITBOX_FAUCHEUSE_WIZARD2 = 215.0f;
    constexpr float HAUTEUR_HITBOX_FAUCHEUSE_WIZARD2 = 152.0f;
    constexpr float COOLDOWN_ATTAQUE_WIZARD2 = 1.15f;

    const std::string CHEMIN_WIZARD2_IDLE = "assets/Evil Wizard 2/Sprites/Idle.png";
    constexpr int NB_PLANS_WIZARD2_IDLE = 8;
    constexpr float DUREE_PLAN_WIZARD2_IDLE = 0.095f;

    const std::string CHEMIN_WIZARD2_RUN = "assets/Evil Wizard 2/Sprites/Run.png";
    constexpr int NB_PLANS_WIZARD2_RUN = 8;
    constexpr float DUREE_PLAN_WIZARD2_RUN = 0.065f;

    const std::string CHEMIN_WIZARD2_JUMP = "assets/Evil Wizard 2/Sprites/Jump.png";
    constexpr int NB_PLANS_WIZARD2_JUMP = 2;
    constexpr float DUREE_PLAN_WIZARD2_JUMP = 0.11f;

    const std::string CHEMIN_WIZARD2_FALL = "assets/Evil Wizard 2/Sprites/Fall.png";
    constexpr int NB_PLANS_WIZARD2_FALL = 2;
    constexpr float DUREE_PLAN_WIZARD2_FALL = 0.11f;

    const std::string CHEMIN_WIZARD2_ATTACK1 = "assets/Evil Wizard 2/Sprites/Attack1.png";
    constexpr int NB_PLANS_WIZARD2_ATTACK1 = 8;
    constexpr float DUREE_PLAN_WIZARD2_ATTACK1 = 0.06f;

    const std::string CHEMIN_WIZARD2_ATTACK2 = "assets/Evil Wizard 2/Sprites/Attack2.png";
    constexpr int NB_PLANS_WIZARD2_ATTACK2 = 8;
    constexpr float DUREE_PLAN_WIZARD2_ATTACK2 = 0.06f;

    const std::string CHEMIN_WIZARD2_TAKE_HIT = "assets/Evil Wizard 2/Sprites/Take hit.png";
    constexpr int NB_PLANS_WIZARD2_TAKE_HIT = 3;
    constexpr float DUREE_PLAN_WIZARD2_TAKE_HIT = 0.08f;

    const std::string CHEMIN_WIZARD2_DEATH = "assets/Evil Wizard 2/Sprites/Death.png";
    constexpr int NB_PLANS_WIZARD2_DEATH = 7;
    constexpr float DUREE_PLAN_WIZARD2_DEATH = 0.10f;

    // Paramètres et Planches de Sprites de la Chauve-souris (Alliée volante de l'Evil Wizard + Trophées)
    constexpr float POSITION_DEPART_CHAUVE_SOURIS_X = 1000.0f;
    constexpr float ALTITUDE_PATROUILLE_CHAUVE_SOURIS_Y = 300.0f;
    constexpr float ALTITUDE_PATROUILLE_PLATEFORME_CHAUVE_SOURIS_Y = 150.0f;
    constexpr float VITESSE_VOL_CHAUVE_SOURIS = 250.0f;
    constexpr float VITESSE_PIQUE_CHAUVE_SOURIS = 560.0f;
    constexpr float ECHELLE_CHAUVE_SOURIS = 2.15f;
    constexpr float HURTBOX_CHAUVE_SOURIS_LARGEUR = 46.0f;
    constexpr float HURTBOX_CHAUVE_SOURIS_HAUTEUR = 38.0f;
    constexpr float HITBOX_MORSURE_CHAUVE_SOURIS_LARGEUR = 58.0f;
    constexpr float HITBOX_MORSURE_CHAUVE_SOURIS_HAUTEUR = 50.0f;
    constexpr float COOLDOWN_PIQUE_CHAUVE_SOURIS = 3.80f;
    constexpr float COOLDOWN_RESPAWN_CHAUVE_SOURIS = 9.00f;
    constexpr float DUREE_CADAVRE_CHAUVE_SOURIS = 1.45f;

    // Paliers des Trophées de Minions (Bronze, Argent, Or, Platine)
    constexpr int PALIER_TROPHEE_BRONZE = 10;
    constexpr int PALIER_TROPHEE_ARGENT = 25;
    constexpr int PALIER_TROPHEE_OR = 50;
    constexpr int PALIER_TROPHEE_PLATINE = 100;

    const std::string CHEMIN_BAT_FLY = "assets/Monsters/Bat/fly.png";
    constexpr int NB_PLANS_BAT_FLY = 11;
    constexpr float DUREE_PLAN_BAT_FLY = 0.065f;

    const std::string CHEMIN_BAT_FLY_TO_FALL = "assets/Monsters/Bat/fly-to-fall.png";
    constexpr int NB_PLANS_BAT_FLY_TO_FALL = 3;
    constexpr float DUREE_PLAN_BAT_FLY_TO_FALL = 0.065f;

    const std::string CHEMIN_BAT_FALL = "assets/Monsters/Bat/fall.png";
    constexpr int NB_PLANS_BAT_FALL = 5;
    constexpr float DUREE_PLAN_BAT_FALL = 0.06f;

    const std::string CHEMIN_BAT_ATTACK = "assets/Monsters/Bat/attack.png";
    constexpr int NB_PLANS_BAT_ATTACK = 11;
    constexpr float DUREE_PLAN_BAT_ATTACK = 0.05f;

    const std::string CHEMIN_BAT_HURT = "assets/Monsters/Bat/hurt.png";
    constexpr int NB_PLANS_BAT_HURT = 3;
    constexpr float DUREE_PLAN_BAT_HURT = 0.08f;

    const std::string CHEMIN_BAT_DEATH = "assets/Monsters/Bat/death.png";
    constexpr int NB_PLANS_BAT_DEATH = 4;
    constexpr float DUREE_PLAN_BAT_DEATH = 0.09f;

    // Paramètres et Planches des Projectiles (Boule de Feu du Worm & Orbe Arcanique de la Sorcière)
    constexpr float VITESSE_FIREBALL = 520.0f;
    constexpr float ECHELLE_FIREBALL = 2.5f;

    const std::string CHEMIN_FIREBALL_MOVE = "assets/worm/Fire Ball/Move.png";
    constexpr int NB_PLANS_FIREBALL_MOVE = 6;
    constexpr float DUREE_PLAN_FIREBALL_MOVE = 0.06f;

    const std::string CHEMIN_FIREBALL_EXPLOSION = "assets/worm/Fire Ball/Explosion.png";
    constexpr int NB_PLANS_FIREBALL_EXPLOSION = 7;
    constexpr float DUREE_PLAN_FIREBALL_EXPLOSION = 0.05f;

    constexpr float VITESSE_ORBE_SORCIERE = 590.0f;
    constexpr float ECHELLE_ORBE_SORCIERE = 2.4f;

    const std::string CHEMIN_ORBE_SORCIERE_MOVE = "assets/Evil Wizard 3/Sprites/Projectile/Moving.png";
    constexpr int NB_PLANS_ORBE_SORCIERE_MOVE = 4;
    constexpr float DUREE_PLAN_ORBE_SORCIERE_MOVE = 0.06f;

    const std::string CHEMIN_ORBE_SORCIERE_EXPLOSION = "assets/Evil Wizard 3/Sprites/Projectile/Explode.png";
    constexpr int NB_PLANS_ORBE_SORCIERE_EXPLOSION = 7;
    constexpr float DUREE_PLAN_ORBE_SORCIERE_EXPLOSION = 0.045f;

    // Audio, Mixage et Égaliseur de Sons
    const std::string DOSSIER_AUDIO = "assets/audio/";
    constexpr float VOLUME_MUSIQUE_DEFAUT = 35.0f;
    constexpr float VOLUME_SFX_GLOBAL_DEFAUT = 80.0f;
    constexpr unsigned int FREQUENCE_ECHANTILLONNAGE_AUDIO = 44100;

    // Manette PS4 (DualShock 4)
    constexpr float MANETTE_DEADZONE_STICK = 22.0f;
    constexpr float MANETTE_SEUIL_GACHETTE = 35.0f;
    constexpr unsigned int PS4_BOUTON_CARRE = 0;
    constexpr unsigned int PS4_BOUTON_CROIX = 1;
    constexpr unsigned int PS4_BOUTON_ROND = 2;
    constexpr unsigned int PS4_BOUTON_TRIANGLE = 3;
    constexpr unsigned int PS4_BOUTON_L1 = 4;
    constexpr unsigned int PS4_BOUTON_R1 = 5;
    constexpr unsigned int PS4_BOUTON_L2 = 6;
    constexpr unsigned int PS4_BOUTON_R2 = 7;
    constexpr unsigned int PS4_BOUTON_SHARE = 8;
    constexpr unsigned int PS4_BOUTON_OPTIONS = 9;

    // Interface HUD
    const std::string POLICE_WINDOWS_PRINCIPALE = "C:/Windows/Fonts/consola.ttf";
    const std::string POLICE_WINDOWS_SECOURS = "C:/Windows/Fonts/arial.ttf";
}