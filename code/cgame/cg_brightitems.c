#include "cg_local.h"
#include "../game/bg_bright.h"

static brightPalette_t palette;
static int flagItems[PW_NUM_POWERUPS];
static qhandle_t brightShader;

static const struct {
    const char* classname;
    unsigned rgb;
} defaults[] = {
    {"item_armor_shard", 0x7DB047},
    {"item_armor_combat", 0xFFFF00},
    {"item_armor_body", 0xFF0000},
    {"item_armor_jacket", 0x00FF00},
    {"item_spawnarmor", 0xFFFFFF},
    {"item_health_small", 0x00FF00},
    {"item_health", 0xFFFF00},
    {"item_health_large", 0xFF8000},
    {"item_health_mega", 0x2699F2},
    {"ammo_pack", 0xFFFFFF},
    {"item_quad", 0x00E3F1},
    {"item_enviro", 0xFFA601},
    {"item_haste", 0xFFFF00},
    {"item_invis", 0x9999FF},
    {"item_regen", 0xFF0000},
    {"item_flight", 0xFFFF33},
    {"item_scout", 0xFFFF00},
    {"item_guard", 0xFF0000},
    {"item_doubler", 0x00E3F1},
    {"item_armorregen", 0x00FF00},
    {"holdable_teleporter", 0x00FFFF},
    {"holdable_medkit", 0xFF0000},
    {"holdable_kamikaze", 0xFF8000},
    {"holdable_portal", 0x00E3F1},
    {"holdable_invulnerability", 0xFFFF00},
    {"team_CTF_redflag", 0xFF0000},
    {"team_CTF_blueflag", 0x0022FF},
    {"team_CTF_neutralflag", 0xFFFFFF},
    {"item_redcube", 0xFF0000},
    {"item_bluecube", 0x0022FF},
    {"item_key_silver", 0xC0C0C0},
    {"item_key_gold", 0xFFD700},
    {"item_key_master", 0xFFFFFF},
};

void CG_InitBrightItems(void) {
    int i, j;

    brightShader = trap_R_RegisterShader("qzBrightWeapon");

    memset(flagItems, 0, sizeof(flagItems));
    memset(palette.items, 255, sizeof(palette.items));
    for (i = 1; i < bg_numItems; i++) {
        const gitem_t* item = &bg_itemlist[i];
        const char* name = item->classname;
        if (item->giType == IT_TEAM && item->giTag >= PW_REDFLAG && item->giTag <= PW_NEUTRALFLAG) {
            flagItems[item->giTag] = i;
        }
        // The universal ammo pack has no weapon. Palette entries override these defaults.
        if (item->giType == IT_AMMO && item->giTag > WP_NONE && item->giTag < WP_NUM_WEAPONS) {
            memcpy(palette.items[i], bg_brightWeaponColors[item->giTag], 3);
            continue;
        }
        if (!name) {
            continue;
        }
        for (j = 0; j < (int)ARRAY_LEN(defaults); j++) {
            if (!Q_stricmp(name, defaults[j].classname)) {
                unsigned rgb = defaults[j].rgb;
                palette.items[i][0] = rgb >> 16;
                palette.items[i][1] = (rgb >> 8) & 255;
                palette.items[i][2] = rgb & 255;
                break;
            }
        }
    }
    Bright_LoadPalette(&palette);
}

void CG_ApplyBrightWeapon(refEntity_t* ent, int weaponNum) {
    ent->customShader = brightShader;
    Bright_WeaponColor(ent->shaderRGBA, palette.weapons[weaponNum], cg_brightWeaponsBrightness.value);
}
