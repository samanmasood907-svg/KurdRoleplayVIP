#include "script.h"
#include "keyboard.h"
#include <string>

int menuState = 0;
int currentIndex = 1;

bool autoOpenedOffline = false;
bool autoOpenedOnline = false;

void ShowNotify(const char* msg) {
    UI::_SET_NOTIFICATION_TEXT_ENTRY("STRING");
    UI::_ADD_TEXT_COMPONENT_STRING(const_cast<char*>(msg));
    UI::_DRAW_NOTIFICATION(false, false);
}

void DrawBox(float x, float y, float w, float h, int r, int g, int b, int a) {
    GRAPHICS::DRAW_RECT(x, y, w, h, r, g, b, a);
}

void DrawLabel(const char* text, float x, float y, float scale, int r, int g, int b) {
    UI::SET_TEXT_FONT(0);
    UI::SET_TEXT_SCALE(scale, scale);
    UI::SET_TEXT_COLOUR(r, g, b, 255);
    UI::SET_TEXT_CENTRE(true);
    UI::SET_TEXT_OUTLINE();
    UI::_SET_TEXT_ENTRY("STRING");
    UI::_ADD_TEXT_COMPONENT_STRING(const_cast<char*>(text));
    UI::_DRAW_TEXT(x, y);
}

void ChangePlayerSkin(const char* modelName) {
    Hash model = GAMEPLAY::GET_HASH_KEY(const_cast<char*>(modelName));
    if (STREAMING::IS_MODEL_IN_CDIMAGE(model) && STREAMING::IS_MODEL_VALID(model)) {
        STREAMING::REQUEST_MODEL(model);
        int timeout = 0;
        while (!STREAMING::HAS_MODEL_LOADED(model) && timeout < 100) {
            WAIT(10);
            timeout++;
        }
        if (STREAMING::HAS_MODEL_LOADED(model)) {
            PLAYER::SET_PLAYER_MODEL(PLAYER::PLAYER_ID(), model);
            PED::SET_PED_DEFAULT_COMPONENT_VARIATION(PLAYER::PLAYER_PED_ID());
            STREAMING::SET_MODEL_AS_NO_LONGER_NEEDED(model);
        }
    }
}

void SpawnRoleVehicle(const char* modelName) {
    Hash model = GAMEPLAY::GET_HASH_KEY(const_cast<char*>(modelName));
    if (STREAMING::IS_MODEL_IN_CDIMAGE(model) && STREAMING::IS_MODEL_A_VEHICLE(model)) {
        STREAMING::REQUEST_MODEL(model);
        int timeout = 0;
        while (!STREAMING::HAS_MODEL_LOADED(model) && timeout < 100) {
            WAIT(10);
            timeout++;
        }
        if (STREAMING::HAS_MODEL_LOADED(model)) {
            Ped ped = PLAYER::PLAYER_PED_ID();
            Vector3 pos = ENTITY::GET_OFFSET_FROM_ENTITY_IN_WORLD_COORDS(ped, 0.0f, 5.5f, 0.0f);
            Vehicle veh = VEHICLE::CREATE_VEHICLE(model, pos.x, pos.y, pos.z, ENTITY::GET_ENTITY_HEADING(ped), true, true);
            if (NETWORK::NETWORK_IS_SESSION_STARTED()) {
                int netId = NETWORK::VEH_TO_NET(veh);
                NETWORK::SET_NETWORK_ID_EXISTS_ON_ALL_MACHINES(netId, true);
            }
            VEHICLE::SET_VEHICLE_ON_GROUND_PROPERLY(veh);
            STREAMING::SET_MODEL_AS_NO_LONGER_NEEDED(model);
        }
    }
}

void SelectPoliceRole(int subOption) {
    if (subOption == 1) {
        ChangePlayerSkin("s_m_y_sheriff_01");
        ShowNotify("~b~Bwit ba Barewbari Police!");
    } else if (subOption == 2) {
        ChangePlayerSkin("u_m_m_fibarchitect");
        ShowNotify("~b~Bwit ba Jegri Police!");
    } else if (subOption == 3) {
        ChangePlayerSkin("s_m_y_cop_01");
        ShowNotify("~b~Bwit ba Afsari Police!");
    }

    Ped ped = PLAYER::PLAYER_PED_ID();
    Player plr = PLAYER::PLAYER_ID();
    WEAPON::REMOVE_ALL_PED_WEAPONS(ped, true);
    WEAPON::GIVE_DELAYED_WEAPON_TO_PED(ped, GAMEPLAY::GET_HASH_KEY("WEAPON_NIGHTSTICK"), 1, false);
    WEAPON::GIVE_DELAYED_WEAPON_TO_PED(ped, GAMEPLAY::GET_HASH_KEY("WEAPON_COMBATPISTOL"), 250, false);
    WEAPON::GIVE_DELAYED_WEAPON_TO_PED(ped, GAMEPLAY::GET_HASH_KEY("WEAPON_CARBINERIFLE"), 500, true);
    PED::ADD_ARMOUR_TO_PED(ped, 100);
    PLAYER::SET_POLICE_IGNORE_PLAYER(plr, true);
    SpawnRoleVehicle("police3");
}

void SelectGangRole(int subOption) {
    if (subOption == 1) {
        ChangePlayerSkin("a_m_m_business_01");
        ShowNotify("~r~Bwit ba Saroki Gang!");
    } else if (subOption == 2) {
        ChangePlayerSkin("a_m_y_business_02");
        ShowNotify("~r~Bwit ba Jegri Saroki Gang!");
    } else if (subOption == 3) {
        ChangePlayerSkin("s_m_m_highsec_01");
        ShowNotify("~r~Bwit ba Bodyguard!");
    }

    Ped ped = PLAYER::PLAYER_PED_ID();
    Player plr = PLAYER::PLAYER_ID();
    WEAPON::REMOVE_ALL_PED_WEAPONS(ped, true);
    WEAPON::GIVE_DELAYED_WEAPON_TO_PED(ped, GAMEPLAY::GET_HASH_KEY("WEAPON_KNIFE"), 1, false);
    WEAPON::GIVE_DELAYED_WEAPON_TO_PED(ped, GAMEPLAY::GET_HASH_KEY("WEAPON_MICROSMG"), 350, false);
    WEAPON::GIVE_DELAYED_WEAPON_TO_PED(ped, GAMEPLAY::GET_HASH_KEY("WEAPON_ASSAULTRIFLE"), 500, true);
    PED::ADD_ARMOUR_TO_PED(ped, 100);
    PLAYER::SET_POLICE_IGNORE_PLAYER(plr, false);
    SpawnRoleVehicle("schafter2");
}

void SelectCivilRole() {
    ChangePlayerSkin("a_m_y_business_03");
    Ped ped = PLAYER::PLAYER_PED_ID();
    Player plr = PLAYER::PLAYER_ID();
    WEAPON::REMOVE_ALL_PED_WEAPONS(ped, true);
    PED::SET_PED_ARMOUR(ped, 0);
    PLAYER::SET_POLICE_IGNORE_PLAYER(plr, false);
    ShowNotify("~g~Bwit ba Hawlati (Civil)!");
}

void DrawKurdishMenu() {
    DrawBox(0.50f, 0.18f, 0.42f, 0.06f, 225, 25, 25, 235);
    DrawBox(0.50f, 0.24f, 0.42f, 0.06f, 255, 255, 255, 235);
    DrawBox(0.50f, 0.30f, 0.42f, 0.06f, 30, 165, 45, 235);
    DrawBox(0.50f, 0.355f, 0.42f, 0.035f, 15, 15, 15, 220);

    if (menuState == 1) {
        DrawLabel("KAM BASH HALDABZHERIT?", 0.50f, 0.163f, 0.42f, 255, 255, 255);
        DrawLabel(currentIndex == 1 ? "> 1. POLICE" : "1. POLICE", 0.50f, 0.205f, 0.38f, 255, 215, 0);
        DrawLabel(currentIndex == 2 ? "> 2. GANG" : "2. GANG", 0.50f, 0.245f, 0.38f, 255, 215, 0);
        DrawLabel(currentIndex == 3 ? "> 3. CIVIL (Hawlati)" : "3. CIVIL (Hawlati)", 0.50f, 0.285f, 0.38f, 255, 255, 255);
    } 
    else if (menuState == 2) {
        DrawLabel("JLI POLICE HALBZHERA", 0.50f, 0.163f, 0.42f, 255, 255, 255);
        DrawLabel(currentIndex == 1 ? "> Barewbari Police (Chief)" : "Barewbari Police (Chief)", 0.50f, 0.205f, 0.36f, 255, 215, 0);
        DrawLabel(currentIndex == 2 ? "> Jegri Police (Deputy)" : "Jegri Police (Deputy)", 0.50f, 0.245f, 0.36f, 255, 215, 0);
        DrawLabel(currentIndex == 3 ? "> Afsari Police (Officer)" : "Afsari Police (Officer)", 0.50f, 0.285f, 0.36f, 255, 255, 255);
    } 
    else if (menuState == 3) {
        DrawLabel("JLI GANG HALBZHERA", 0.50f, 0.163f, 0.42f, 255, 255, 255);
        DrawLabel(currentIndex == 1 ? "> Saroki Gang (Boss)" : "Saroki Gang (Boss)", 0.50f, 0.205f, 0.36f, 255, 215, 0);
        DrawLabel(currentIndex == 2 ? "> Jegri Sarok (Underboss)" : "Jegri Sarok (Underboss)", 0.50f, 0.245f, 0.36f, 255, 215, 0);
        DrawLabel(currentIndex == 3 ? "> Bodyguard" : "Bodyguard", 0.50f, 0.285f, 0.36f, 255, 255, 255);
    }

    DrawLabel("[Up/Down] Jula | [A] Dagrtin | [X] Garanawa", 0.50f, 0.342f, 0.30f, 255, 255, 255);
}

bool IsOpenButtonPressed() {
    return IsKeyJustUp(VK_F4) || IsKeyJustUp(0x52) || CONTROLS::IS_CONTROL_JUST_PRESSED(2, 244) || CONTROLS::IS_CONTROL_JUST_PRESSED(2, 45);
}

bool IsUpPressed() {
    return IsKeyJustUp(VK_UP) || CONTROLS::IS_CONTROL_JUST_PRESSED(2, 188) || CONTROLS::IS_CONTROL_JUST_PRESSED(2, 27);
}

bool IsDownPressed() {
    return IsKeyJustUp(VK_DOWN) || CONTROLS::IS_CONTROL_JUST_PRESSED(2, 187) || CONTROLS::IS_CONTROL_JUST_PRESSED(2, 19);
}

bool IsAcceptPressed() {
    return IsKeyJustUp(VK_RETURN) || CONTROLS::IS_CONTROL_JUST_PRESSED(2, 201) || CONTROLS::IS_CONTROL_JUST_PRESSED(2, 18);
}

bool IsBackPressed() {
    return IsKeyJustUp(VK_BACK) || CONTROLS::IS_CONTROL_JUST_PRESSED(2, 202) || CONTROLS::IS_CONTROL_JUST_PRESSED(2, 22);
}

void ScriptMain() {
    while (true) {
        Ped myPed = PLAYER::PLAYER_PED_ID();
        Player myPlayer = PLAYER::PLAYER_ID();

        if (ENTITY::DOES_ENTITY_EXIST(myPed) && PLAYER::IS_PLAYER_CONTROL_ON(myPlayer) && !CAM::IS_SCREEN_FADED_OUT() && !UI::IS_PAUSE_MENU_ACTIVE()) {
            bool isOnline = NETWORK::NETWORK_IS_SESSION_STARTED();

            if (!isOnline && !autoOpenedOffline) {
                WAIT(1000);
                menuState = 1;
                currentIndex = 1;
                autoOpenedOffline = true;
            } 
            else if (isOnline && !autoOpenedOnline) {
                WAIT(1500);
                menuState = 1;
                currentIndex = 1;
                autoOpenedOnline = true;
            }
        }

        if (IsOpenButtonPressed()) {
            if (menuState == 0) {
                menuState = 1;
                currentIndex = 1;
            } else {
                menuState = 0;
            }
        }

        if (menuState > 0) {
            CONTROLS::DISABLE_CONTROL_ACTION(0, 21, true);
            CONTROLS::DISABLE_CONTROL_ACTION(0, 22, true);
            CONTROLS::DISABLE_CONTROL_ACTION(0, 24, true);
            CONTROLS::DISABLE_CONTROL_ACTION(0, 45, true);

            DrawKurdishMenu();

            if (IsDownPressed()) {
                currentIndex++;
                if (currentIndex > 3) currentIndex = 1;
            }

            if (IsUpPressed()) {
                currentIndex--;
                if (currentIndex < 1) currentIndex = 3;
            }

            if (IsAcceptPressed()) {
                if (menuState == 1) {
                    if (currentIndex == 1) {
                        menuState = 2;
                        currentIndex = 1;
                    } else if (currentIndex == 2) {
                        menuState = 3;
                        currentIndex = 1;
                    } else if (currentIndex == 3) {
                        SelectCivilRole();
                        menuState = 0;
                    }
                } 
                else if (menuState == 2) {
                    SelectPoliceRole(currentIndex);
                    menuState = 0;
                } 
                else if (menuState == 3) {
                    SelectGangRole(currentIndex);
                    menuState = 0;
                }
            }

            if (IsBackPressed()) {
                if (menuState == 2 || menuState == 3) {
                    menuState = 1;
                    currentIndex = 1;
                } else {
                    menuState = 0;
                }
            }
        }

        WAIT(0);
    }
}
