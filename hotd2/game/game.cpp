// The House of the Dead 2 (Sega NAOMI, 1998): what the NAOMI recompilation base needs to know about
// the game. Names, ROM sets and its own BIOS, the program (no NAOMI ROM header), the light guns,
// cheats, options (free play, blood color) and the native widescreen.
#include "vnba/game/vnba_game.h"
#include "types.h"
#include "cfg/option.h"
#include "hw/mem/addrspace.h"
#include "hw/maple/maple_devs.h"	// NAOMI_*_KEY
#include "hw/pvr/ta_ctx.h"	// Vertex, PolyParam
#include <algorithm>
#include <cmath>
#include <cstring>
#include <iterator>

// the renderer's 2D adjustments for a stretched 4:3 frame
extern float vnba_sprite_squeeze, vnba_sprite_keep_z;
extern bool vnba_sprite_fill_edges, vnba_sprite_keep_fullscreen;
extern void (*vnba_poly_hook)(Vertex *v, u32 count, u32 listType, PolyParam *pp);

namespace {

using namespace vnba::game;

// ---- cartridge: NAOMI "M2" ROM board, a 2 MB program EPROM (mapped twice, at 0 and 0x200000) and
// 20 mask ROMs of 8 MB from 0x800000. The sets (MAME names) differ in the program EPROM.
#define HOTD2_MASK_ROMS \
	{ "mpr-21386.ic1",   0x0800000, 0x800000, 0x88fb0562 }, \
	{ "mpr-21387.ic2",   0x1000000, 0x800000, 0x5f4dd576 }, \
	{ "mpr-21388.ic3",   0x1800000, 0x800000, 0x3e62fca4 }, \
	{ "mpr-21389.ic4",   0x2000000, 0x800000, 0x6f73a852 }, \
	{ "mpr-21390.ic5",   0x2800000, 0x800000, 0xc7950445 }, \
	{ "mpr-21391.ic6",   0x3000000, 0x800000, 0x5a812247 }, \
	{ "mpr-21392.ic7",   0x3800000, 0x800000, 0x17e9414a }, \
	{ "mpr-21393.ic8",   0x4000000, 0x800000, 0x5d2d8134 }, \
	{ "mpr-21394.ic9",   0x4800000, 0x800000, 0xeacaf26d }, \
	{ "mpr-21395.ic10",  0x5000000, 0x800000, 0x1e3686be }, \
	{ "mpr-21396.ic11",  0x5800000, 0x800000, 0x5ada00a2 }, \
	{ "mpr-21397.ic12s", 0x6000000, 0x800000, 0x9eff6247 }, \
	{ "mpr-21398.ic13s", 0x6800000, 0x800000, 0x8a80b16a }, \
	{ "mpr-21399.ic14s", 0x7000000, 0x800000, 0x7ae20daf }, \
	{ "mpr-21400.ic15s", 0x7800000, 0x800000, 0xfbb8641b }, \
	{ "mpr-21401.ic16s", 0x8000000, 0x800000, 0x3881ec23 }, \
	{ "mpr-21402.ic17s", 0x8800000, 0x800000, 0x66bff6e4 }, \
	{ "mpr-21403.ic18s", 0x9000000, 0x800000, 0x8cd2f654 }, \
	{ "mpr-21404.ic19s", 0x9800000, 0x800000, 0x6cf6e705 }, \
	{ "mpr-21405.ic20s", 0xa000000, 0x800000, 0x495e6265 }

const RomFile k_hotd2[] = {
	{ "epr-21585.ic22",  0x0000000, 0x200000, 0xb23d1a0c },
	{ "epr-21585.ic22",  0x0200000, 0x200000, 0xb23d1a0c },	// mapped again
	HOTD2_MASK_ROMS
};
const RomFile k_hotd2o[] = {
	{ "epr-21385.ic22",  0x0000000, 0x200000, 0xdedffe5f },
	{ "epr-21385.ic22",  0x0200000, 0x200000, 0xdedffe5f },
	HOTD2_MASK_ROMS
};
const RomFile k_hotd2e[] = {
	{ "epr-21805.ic22",  0x0000000, 0x200000, 0xcc404674 },
	{ "epr-21805.ic22",  0x0200000, 0x200000, 0xcc404674 },
	HOTD2_MASK_ROMS
};
const RomSet kSets[] = {
	{ "hotd2", "The House of the Dead 2 (USA)", k_hotd2, (int)std::size(k_hotd2) },
	{ "hotd2o", "The House of the Dead 2", k_hotd2o, (int)std::size(k_hotd2o) },
	{ "hotd2e", "The House of the Dead 2 (Export)", k_hotd2e, (int)std::size(k_hotd2e) },
};

// its own BIOS (hod2bios.zip, or inside a non-merged hotd2.zip), not the usual naomi.zip
const BiosFile kBios[] = {
	{ 2, "epr-21331.ic27", 0x065f8500 },	// Export
	{ 1, "epr-21330.ic27", 0x9e3bfa1b },	// USA
	{ 0, "epr-21329.ic27", 0xd99e5b9b },	// Japan
};
// the whole BIOS image is kept in the boot snapshot (2 MB compress well)
const BiosWindow kBiosWindows[] = { { 0x000000, 0x200000 } };

// light gun: trigger, reload (also the trigger, off the screen), start and the cabinet switches
const Button kButtons[] = {
	{ NAOMI_BTN0_KEY, "TRIGGER" }, { NAOMI_RELOAD_KEY, "" },
	{ NAOMI_START_KEY, "" },
	{ NAOMI_COIN_KEY, "" }, { NAOMI_TEST_KEY, "" }, { NAOMI_SERVICE_KEY, "" },
};

// player records at 0x0C3D0420 + player * 0x100 (epr-21585): +0x10 / +0x14 life (0 = not playing),
// +0x24 bullets in the gun
const Cheat kCheats[] = {
	{ "Vida infinita (jugador 1)", "Infinite life (player 1)", 0x003D0430, 5, 4, true, 2, 4 },
	{ "Vida infinita (jugador 2)", "Infinite life (player 2)", 0x003D0530, 5, 4, true, 2, 4 },
	{ "Balas infinitas (sin recargar)", "Infinite ammo (no reload)", 0x003D0444, 6, 4, false, 2, 0x100 },
};

// ---- options (Settings > Options) ----
enum { OPT_FREEPLAY, OPT_BLOOD };
const char *const kBloodEs[] = { "Como en el juego", "Roja", "Verde" };
const char *const kBloodEn[] = { "As set in the game", "Red", "Green" };
const Option kOptions[] = {
	{ "freeplay", "Juego libre", "Free play", nullptr, nullptr, 2, 1,
		"Sin monedas: Start para empezar o continuar.", "No coins: Start to begin or continue." },
	{ "blood", "Color de la sangre", "Blood color", kBloodEs, kBloodEn, 3, 0,
		"El color que usa el juego (se guarda en sus ajustes).", "The color the game uses (kept in its settings)." },
};

// the game's working copy of the cabinet coin settings (filled from the BIOS during start-up):
// byte 0 = coin/credit setting - 1 (26 = free play), byte 1 = free play flag
constexpr u32 COIN_SETTING = 0x0C3CFBE8;
// game assignments, working copy of the backup data: +7 = BLOOD COLOR (0 red, 1 green)
constexpr u32 GAME_SETTINGS = 0x0C3D1098;
// the projection of every 3D view is built from one aspect constant, 4/3 (0x3FAAAAAA) at 0x0C09A848
constexpr u32 ASPECT_ADDR = 0x0C09A848;
constexpr u32 ASPECT_4_3 = 0x3FAAAAAA;

bool wide;

// Light gun range. The game converts the raw gun position (8 bits per axis) to screen coordinates
// relative to the centre with a three point table (raw 0 / 128 / 255 -> x -300 / 0 / 300,
// y 220 / 0 / -220; function 0x0C06BEB6) and rejects anything outside -320..319 as off-screen.
// The real cabinet's guns never reach the screen edges; a mouse does, so the table is widened
// to the whole picture (the shot lands under the crosshair), and to the whole 16:9 view in
// widescreen (x up to +-427 in 4:3 units).
void gunRange()
{
	constexpr u32 TABLE = 0x0C0FB020;	// s16 x[3], y[3]
	constexpr u32 LIMITS = 0x0C06BF08;	// s16 max x, min x (literals of 0x0C06BE3A)
	const u16 t1 = addrspace::read16(TABLE + 2), t2 = addrspace::read16(TABLE + 4), t4 = addrspace::read16(TABLE + 8);
	// only this program version (epr-21585), and only values written by the game or by us
	if (t1 != 0 || t4 != 0 || (t2 != 300 && t2 != 320 && t2 != 427))
		return;
	const s16 x = wide ? 427 : 320;
	if (t2 == (u16)x && addrspace::read16(LIMITS) == (u16)(x - 1))
		return;
	addrspace::write16(TABLE, (u16)-x);
	addrspace::write16(TABLE + 4, (u16)x);
	addrspace::write16(TABLE + 6, 240);
	addrspace::write16(TABLE + 10, (u16)-240);
	addrspace::write16(LIMITS, (u16)(x - 1));
	addrspace::write16(LIMITS + 2, (u16)-x);
}

// free play is a cabinet setting: the coin setting in the EEPROM's system record (offset 9,
// setting - 1; 26 = #27 FREE PLAY), read by the game when it starts
void eepromRead(u8 *eeprom)
{
	if (option(OPT_FREEPLAY) && eeprom[9] != 26)
		eepromWrite(eeprom, 9, 26);
	else if (!option(OPT_FREEPLAY) && eeprom[9] == 26)
		eepromWrite(eeprom, 9, 0);	// back to 1 coin, 1 credit
}

void frameTick()
{
	if (option(OPT_FREEPLAY)) {
		addrspace::write8(COIN_SETTING, 26);
		addrspace::write8(COIN_SETTING + 1, 1);
	}
	if (option(OPT_BLOOD) != 0)
		addrspace::write8(GAME_SETTINGS + 7, (u8)(option(OPT_BLOOD) - 1));
	gunRange();
	if (wide && addrspace::read32(ASPECT_ADDR) == ASPECT_4_3) {
		const float a = 16.f / 9.f;
		u32 u; memcpy(&u, &a, 4);
		addrspace::write32(ASPECT_ADDR, u);
	}
}

// Widescreen: the 2D (HUD, menus, texts) is drawn as flat polygons at z = 1, not as sprites:
// squeezed back to 4:3 proportions. Full-width bands touching the top or bottom edge (the
// cutscene letterbox bars, x 72.8-567.2 through the 16:9 camera) are widened to the whole frame;
// full-screen layers (fades) are left as they are.
void wsPolyHook(Vertex *v, u32 count, u32 listType, PolyParam *pp)
{
	const float z = v[0].z;
	float minx = v[0].x, maxx = v[0].x, miny = v[0].y, maxy = v[0].y;
	for (u32 i = 1; i < count; i++) {
		if (std::fabs(v[i].z - z) > z * 1e-4f)
			return;		// not flat: 3D
		minx = std::min(minx, v[i].x); maxx = std::max(maxx, v[i].x);
		miny = std::min(miny, v[i].y); maxy = std::max(maxy, v[i].y);
	}
	if ((miny <= 1.f || maxy >= 479.f) && std::fabs((minx + maxx) * 0.5f - 320.f) < 2.f
			&& minx > 1.f && maxx - minx >= 640.f * vnba_sprite_squeeze - 8.f) {
		for (u32 i = 0; i < count; i++)
			v[i].x = 320.f + (v[i].x - 320.f) / vnba_sprite_squeeze;
		return;
	}
	if (z < 1.f)
		return;
	if (minx <= 1.f && maxx >= 639.f)
		return;		// full-screen 2D layer (fade)
	for (u32 i = 0; i < count; i++)
		v[i].x = 320.f + (v[i].x - 320.f) * vnba_sprite_squeeze;
}

// native widescreen: the game's camera 16:9 (aspect constant, patched every frame by frameTick
// since the program is loaded by the BIOS), the 4:3 frame stretched to 16:9, the 2D sprites
// (HUD, menus) squeezed back to their 4:3 proportions
void applyPatches(Widescreen mode)
{
	wide = mode != Widescreen::Off;
	if (!wide) {
		vnba_poly_hook = nullptr;
		vnba_sprite_keep_fullscreen = false;
		vnba_sprite_squeeze = 1.f;
		vnba_sprite_fill_edges = false;
		config::Widescreen.override(false);
		config::ScreenStretching.override(100);
		return;
	}
	config::Widescreen.override(false);	// the game renders the wide view itself
	config::ScreenStretching.override(133);	// 4:3 frame -> 16:9 display
	vnba_sprite_squeeze = 0.75f;
	vnba_sprite_fill_edges = true;
	vnba_sprite_keep_z = 0.f;
	vnba_sprite_keep_fullscreen = true;
	vnba_poly_hook = wsPolyHook;
}

} // namespace

namespace vnba::game {

const Profile& profile()
{
	static const Profile p = {
		// names from hotd2/game.env (NAOMI_GAME_*)
		NAOMI_GAME_ID, NAOMI_GAME_TITLE, "House of the Dead 2 Recomp", { "THE HOUSE", "OF THE DEAD 2" }, 0,
		{ 0xFF5A4A, 0xC0141C }, 1, NAOMI_GAME_EXE,
		NAOMI_GAME_ROM_ZIP, kSets, (int)std::size(kSets), 0x0a800000,
		NAOMI_GAME_BIOS_ZIP, kBios, (int)std::size(kBios), 0x200000,
		// no NAOMI ROM header: entry point and program area measured once (the BIOS copies
		// epr-21585 [0, 0x126000) to 0x0C020000; vectors / handlers in 0x0C000000-0x0C01FFFF)
		0x0C020000, 0x0C020000, 0x0C150000, kBiosWindows, (int)std::size(kBiosWindows),
		kButtons, (int)std::size(kButtons), 2,
		NAOMI_GAME_REPO, NAOMI_GAME_PKG "-win64.zip", NAOMI_GAME_PKG "-linux-x64.tar.gz",
		"CONSTRUIR_JUEGO.bat", "build_game.sh",
		kCheats, (int)std::size(kCheats), true, applyPatches, nullptr, frameTick, eepromRead,
		kOptions, (int)std::size(kOptions),
	};
	return p;
}

} // namespace vnba::game
