#include "core/commands/LoopedCommand.hpp"
#include "game/backend/Self.hpp"
#include "game/gta/Pools.hpp"
#include "types/fx/ExplosionType.hpp"
#include <game/gta/Natives.hpp>
#include "core/commands/ListCommand.hpp"
#include "core/commands/FloatCommand.hpp"
#include "game/gta/Scripts.hpp"

namespace YimMenu::Features
{
	static const std::vector<std::pair<int, const char*>> g_ExplosionTypeArray = {
	    {static_cast<int>(ExplosionType::DONTCARE), "无所谓"},
	    {static_cast<int>(ExplosionType::GRENADE), "手雷"},
	    {static_cast<int>(ExplosionType::GRENADELAUNCHER), "榴弹发射器"},
	    {static_cast<int>(ExplosionType::STICKYBOMB), "粘弹"},
	    {static_cast<int>(ExplosionType::MOLOTOV), "燃烧瓶"},
	    {static_cast<int>(ExplosionType::ROCKET), "火箭"},
	    {static_cast<int>(ExplosionType::TANKSHELL), "坦克炮弹"},
	    {static_cast<int>(ExplosionType::HI_OCTANE), "高辛烷"},
	    {static_cast<int>(ExplosionType::CAR), "汽车"},
	    {static_cast<int>(ExplosionType::PLANE), "飞机"},
	    {static_cast<int>(ExplosionType::PETROL_PUMP), "加油站"},
	    {static_cast<int>(ExplosionType::BIKE), "摩托"},
	    {static_cast<int>(ExplosionType::DIR_STEAM), "定向蒸汽"},
	    {static_cast<int>(ExplosionType::DIR_FLAME), "定向火焰"},
	    {static_cast<int>(ExplosionType::DIR_WATER_HYDRANT), "定向消防栓"},
	    {static_cast<int>(ExplosionType::DIR_GAS_CANISTER), "定向煤气罐"},
	    {static_cast<int>(ExplosionType::BOAT), "船"},
	    {static_cast<int>(ExplosionType::SHIP_DESTROY), "沉船"},
	    {static_cast<int>(ExplosionType::TRUCK), "卡车"},
	    {static_cast<int>(ExplosionType::BULLET), "子弹"},
	    {static_cast<int>(ExplosionType::SMOKEGRENADELAUNCHER), "烟雾榴弹发射器"},
	    {static_cast<int>(ExplosionType::SMOKEGRENADE), "烟雾弹"},
	    {static_cast<int>(ExplosionType::BZGAS), "BZ 毒气"},
	    {static_cast<int>(ExplosionType::FLARE), "信号弹"},
	    {static_cast<int>(ExplosionType::GAS_CANISTER), "煤气罐"},
	    {static_cast<int>(ExplosionType::EXTINGUISHER), "灭火器"},
	    {static_cast<int>(ExplosionType::PROGRAMMABLEAR), "可编程 AR"},
	    {static_cast<int>(ExplosionType::TRAIN), "火车"},
	    {static_cast<int>(ExplosionType::BARREL), "油桶"},
	    {static_cast<int>(ExplosionType::PROPANE), "丙烷"},
	    {static_cast<int>(ExplosionType::BLIMP), "飞艇"},
	    {static_cast<int>(ExplosionType::DIR_FLAME_EXPLODE), "定向火焰爆炸"},
	    {static_cast<int>(ExplosionType::TANKER), "油罐车"},
	    {static_cast<int>(ExplosionType::PLANE_ROCKET), "飞机火箭"},
	    {static_cast<int>(ExplosionType::VEHICLE_BULLET), "载具子弹"},
	    {static_cast<int>(ExplosionType::GAS_TANK), "油箱"},
	    {static_cast<int>(ExplosionType::BIRD_CRAP), "鸟粪"},
	    {static_cast<int>(ExplosionType::RAILGUN), "电磁炮"},
	    {static_cast<int>(ExplosionType::BLIMP2), "飞艇 2"},
	    {static_cast<int>(ExplosionType::FIREWORK), "烟花"},
	    {static_cast<int>(ExplosionType::SNOWBALL), "Snowball"},
	    {static_cast<int>(ExplosionType::PROXMINE), "Proximity Mine"},
	    {static_cast<int>(ExplosionType::VALKYRIE_CANNON), "Valkyrie Cannon"},
	    {static_cast<int>(ExplosionType::AIR_DEFENCE), "Air Defence"},
	    {static_cast<int>(ExplosionType::PIPEBOMB), "Pipe Bomb"},
	    {static_cast<int>(ExplosionType::VEHICLEMINE), "Vehicle Mine"},
	    {static_cast<int>(ExplosionType::EXPLOSIVEAMMO), "Explosive Ammo"},
	    {static_cast<int>(ExplosionType::APCSHELL), "APC Shell"},
	    {static_cast<int>(ExplosionType::BOMB_CLUSTER), "Cluster Bomb"},
	    {static_cast<int>(ExplosionType::BOMB_GAS), "Gas Bomb"},
	    {static_cast<int>(ExplosionType::BOMB_INCENDIARY), "Incendiary Bomb"},
	    {static_cast<int>(ExplosionType::BOMB_STANDARD), "Standard Bomb"},
	    {static_cast<int>(ExplosionType::TORPEDO), "Torpedo"},
	    {static_cast<int>(ExplosionType::TORPEDO_UNDERWATER), "Underwater Torpedo"},
	    {static_cast<int>(ExplosionType::BOMBUSHKA_CANNON), "Bombushka Cannon"},
	    {static_cast<int>(ExplosionType::BOMB_CLUSTER_SECONDARY), "Cluster Bomb (Secondary)"},
	    {static_cast<int>(ExplosionType::HUNTER_BARRAGE), "Hunter Barrage"},
	    {static_cast<int>(ExplosionType::HUNTER_CANNON), "Hunter Cannon"},
	    {static_cast<int>(ExplosionType::ROGUE_CANNON), "Rogue Cannon"},
	    {static_cast<int>(ExplosionType::MINE_UNDERWATER), "Underwater Mine"},
	    {static_cast<int>(ExplosionType::ORBITAL_CANNON), "Orbital Cannon"},
	    {static_cast<int>(ExplosionType::BOMB_STANDARD_WIDE), "Standard Bomb (Wide)"},
	    {static_cast<int>(ExplosionType::EXPLOSIVEAMMO_SHOTGUN), "Explosive Ammo (Shotgun)"},
	    {static_cast<int>(ExplosionType::OPPRESSOR2_CANNON), "Oppressor Mk II Cannon"},
	    {static_cast<int>(ExplosionType::MORTAR_KINETIC), "Kinetic Mortar"},
	    {static_cast<int>(ExplosionType::VEHICLEMINE_KINETIC), "Vehicle Mine (Kinetic)"},
	    {static_cast<int>(ExplosionType::VEHICLEMINE_EMP), "Vehicle Mine (EMP)"},
	    {static_cast<int>(ExplosionType::VEHICLEMINE_SPIKE), "Vehicle Mine (Spike)"},
	    {static_cast<int>(ExplosionType::VEHICLEMINE_SLICK), "Vehicle Mine (Slick)"},
	    {static_cast<int>(ExplosionType::VEHICLEMINE_TAR), "Vehicle Mine (Tar)"},
	    {static_cast<int>(ExplosionType::SCRIPT_DRONE), "Script Drone"},
	    {static_cast<int>(ExplosionType::RAYGUN), "Ray Gun"},
	    {static_cast<int>(ExplosionType::BURIEDMINE), "Buried Mine"},
	    {static_cast<int>(ExplosionType::SCRIPT_MISSILE), "Script Missile"},
	    {static_cast<int>(ExplosionType::RCTANK_ROCKET), "RC Tank Rocket"},
	    {static_cast<int>(ExplosionType::BOMB_WATER), "Water Bomb"},
	    {static_cast<int>(ExplosionType::BOMB_WATER_SECONDARY), "Water Bomb (Secondary)"},
	    {static_cast<int>(ExplosionType::_0xF728C4A9), "Unknown Explosion F728C4A9"},
	    {static_cast<int>(ExplosionType::_0xBAEC056F), "Unknown Explosion BAEC056F"},
	    {static_cast<int>(ExplosionType::FLASHGRENADE), "Flash Grenade"},
	    {static_cast<int>(ExplosionType::STUNGRENADE), "Stun Grenade"},
	    {static_cast<int>(ExplosionType::_0x763D3B3B), "Unknown Explosion 763D3B3B"},
	    {static_cast<int>(ExplosionType::SCRIPT_MISSILE_LARGE), "Script Missile (Large)"},
	    {static_cast<int>(ExplosionType::SUBMARINE_BIG), "Submarine (Big)"},
	    {static_cast<int>(ExplosionType::EMPLAUNCHER_EMP), "EMP Launcher"},
	};

	static ListCommand _SelectedExplosion{
	    "selectedexplosion", "爆炸类型", "选择爆炸类型",
	    g_ExplosionTypeArray,
	    static_cast<int>(ExplosionType::BULLET)};

	static FloatCommand _ExplosionDamageScale{
	    "explosiondamage", "爆炸伤害倍率", "设置爆炸伤害倍率",
	    0.0f,
	    1000.0f,
	    1.0f};

	static FloatCommand _CameraShake{
	    "explosioncamerashake", "爆炸镜头晃动", "控制爆炸时镜头晃动的程度",
	    0.0f,
	    10.0f,
	    0.1f};

	class ExplosiveAmmo : public LoopedCommand
	{
		using LoopedCommand::LoopedCommand;

		void OnTick() override
		{
			TriggerExplosion();
		}

		void TriggerExplosion()
		{
			Hash weapon = WEAPON::GET_SELECTED_PED_WEAPON(Self::GetPed().GetHandle());

			// Ensure ped is using a non-melee/non-explosive weapon AND that their not using melee of any kind before applying
			if (WEAPON::IS_PED_ARMED(Self::GetPed().GetHandle(), 4) && !PED::IS_PED_PERFORMING_MELEE_ACTION(Self::GetPed().GetHandle()))
			{
				Vector3 impactCoords;
				if (WEAPON::GET_PED_LAST_WEAPON_IMPACT_COORD(Self::GetPed().GetHandle(), &impactCoords))
				{
					auto explosionType = static_cast<ExplosionType>(_SelectedExplosion.GetState());
					float damageScale = _ExplosionDamageScale.GetState();
					float shake = _CameraShake.GetState();

					Scripts::RunWithSpoofedThreadName("am_mp_orbital_cannon"_J, [=] {
						FIRE::ADD_OWNED_EXPLOSION(
						    Self::GetPed().GetHandle(),
						    impactCoords.x,
						    impactCoords.y,
						    impactCoords.z,
						    static_cast<int>(explosionType),
						    damageScale,
						    true,  // isAudible
						    false, // isInvisible
						    shake);
					});
				}
			}
		}
	};

	static ExplosiveAmmo _ExplosiveAmmo{"ExplosiveAmmo", "爆炸子弹", "你射出的每颗子弹都会爆炸。"};
}
