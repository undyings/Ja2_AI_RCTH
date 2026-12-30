#ifdef PRECOMPILEDHEADERS
#include "Tactical All.h"
#else
#include "sgp.h"
#include "overhead types.h"
#include "Sound Control.h"

#include "overhead.h"
#include "Event Pump.h"
#include "weapons.h"
#include "Animation Control.h"
#include "Handle UI.h"
#include "Isometric Utils.h"
#include "worldman.h"
#include "math.h"
#include "points.h"
#include "ai.h"
#include "los.h"
#include "renderworld.h"
#include "opplist.h"
#include "interface.h"
#include "message.h"
#include "campaign.h"
#include "items.h"
#include "text.h"
#include "Soldier Profile.h"
#include "tile animation.h"
#include "Dialogue Control.h"
#include "SkillCheck.h"
#include "explosion control.h"
#include "Quests.h"
#include "Physics.h"
#include "Random.h"
#include "Vehicles.h"
#include "bullets.h"
#include "morale.h"
#include "meanwhile.h"
#include "SkillCheck.h"
#include "gamesettings.h"
#include "SaveLoadMap.h"
#include "Debug Control.h"
#include "expat.h"
#include "XML.h"
#include "Soldier macros.h"
#include "SmokeEffects.h"
#include "lighting.h"
#include "Auto Resolve.h"
#include "Soldier Functions.h" // added by SANDRO
#include "Drugs And Alcohol.h" // HEADROCK HAM 4: Get drunk level
#include "LOS.h" // HEADROCK HAM 4: Required for new shooting mechanism. Alternately, maybe move the functions to LOS.h.
#include "Campaign Types.h"	// added by Flugente
#include "CampaignStats.h"	// added by Flugente
// sevenfm
#include "english.h"		// _keydown(SHIFT)
#include "environment.h"	// NORMAL_LIGHTLEVEL_NIGHT
#include "Render Fun.h"		// InARoom()
#include "Game Clock.h"		// NightTime()
#include "PATHAI.H"			// TRAVELCOST_BLOCKED
#include "buildings.h"		// SameBuilding
#include "LightEffects.h"	// sevenfm: for flamethrower light effect
// undying
#include "debug_util.h"
#include "Weapons.h"
#include "RealisticCTH.h"
#include "Keys.h"
#include "Strategic AI.h"
#endif

//forward declarations of common classes to eliminate includes
class OBJECTTYPE;
class SOLDIERTYPE;

// undying: Рассчитываем среднее отклонение пули от цели
float CalcDeviationToHitGun(SOLDIERTYPE* pSoldier, OBJECTTYPE* pWeapon, INT32 sGridNo, INT16 ubAimTime, UINT8 ubAimPos)
{
	// Basic defines
	UINT8		ubTargetID;
	SOLDIERTYPE* pTarget;

	//UINT32 weeklySalary1 = gMercProfiles[16].uiWeeklySalary;
	//UINT32 weeklySalary2 = gMercProfiles[29].uiWeeklySalary;
	//DebugMiscInfo(String("WeeklySalary: %d, %d", weeklySalary1, weeklySalary2));

	//CreateItem(244, 100, &gTempObject);
	//AddItemToPool(pSoldier->sGridNo, &gTempObject, VISIBLE, 0, 0, -1);

	//for (int i = 0; i < 1709; ++i)
	//{
	//	if (Item[i].usItemClass != 131072)
	//		continue;

	//	if (Item[i].nasLayoutClass == 16 || Item[i].nasLayoutClass == 32)
	//	{
	//		CreateItem(i, 100, &gTempObject);
	//		AddItemToPool(pSoldier->sGridNo, &gTempObject, VISIBLE, 0, 0, -1);
	//	}
	//}

	//const int itemIds[] = { 605, 748, 906, 908, 147, 952, 958, 964, 983, 970, 994, 954, 995, 1189, 146, 979 };
	//const int itemIds[] = { 25, 26, 35, 700, 706, 1346, 1340 };

	//for (int i = 0; i < 7; ++i)
	//{
	//	CreateItem(itemIds[i], 100, &gTempObject);
	//	AddItemToPool(pSoldier->sGridNo, &gTempObject, VISIBLE, 0, 0, -1);
	//}


	//INT8 standSight = GetSightAdjustment(pSoldier, sGridNo, pSoldier->bTargetLevel, ANIM_STAND);
	//INT8 crouchSight = GetSightAdjustment(pSoldier, sGridNo, pSoldier->bTargetLevel, ANIM_CROUCH);
	//INT8 proneSight = GetSightAdjustment(pSoldier, sGridNo, pSoldier->bTargetLevel, ANIM_PRONE);

	//ADDITIONAL_TILE_PROPERTIES_VALUES zGivenTileProperties;
	//memset(&zGivenTileProperties, 0, sizeof(zGivenTileProperties));

	//zGivenTileProperties = GetAllAdditonalTilePropertiesForGrid(sGridNo, pSoldier->bTargetLevel);

	//DebugCTHInfo(String("ActionPoints: %d", pSoldier->CalcActionPoints()));

	//UINT16 maxRepairPoints = 0;
	//UINT8 repairPoints = CalculateRepairPointsForRepairman(pSoldier, &maxRepairPoints, TRUE);
	//DebugCTHInfo(String("RepairPoints: %d / %d, %d [effDex] %d [effWis] %d [divisor] %d [modifier]", 
	//	repairPoints, maxRepairPoints, EffectiveDexterity(pSoldier, FALSE), EffectiveWisdom(pSoldier),
	//	gGameExternalOptions.ubRepairRateDivisor * gGameExternalOptions.ubAssignmentUnitsPerDay, gSkillTraitValues.bSpeedModifierRepairing
	//));

	//DebugCTHInfo(String("\nSight: %d [stand] %d [crouch] %d [prone]", standSight, crouchSight, proneSight));
	//DebugCTHInfo(String("CamoAffinity: %d [wood] %d [desert] %d [urban] %d [snow]",
	//	zGivenTileProperties.bWoodCamoAffinity, zGivenTileProperties.bDesertCamoAffinity, zGivenTileProperties.bUrbanCamoAffinity, zGivenTileProperties.bSnowCamoAffinity
	//));

	//SECTORINFO* pSector;
	//pSector = &SectorInfo[SECTOR(9, 1)];
	//DebugMiscInfo(String("OmertaLiberated: %d, %d, %d [garrison]", pSector->uiTimeLastPlayerLiberated, GetWorldTotalSeconds(), pSector->ubGarrisonID));
	//pSector = &SectorInfo[SECTOR(13, 4)];
	//DebugMiscInfo(String("DrassenLiberated: %d, %d, %d [garrison]", pSector->uiTimeLastPlayerLiberated, GetWorldTotalSeconds(), pSector->ubGarrisonID));
	//pSector->uiTimeLastPlayerLiberated = GetWorldTotalSeconds();
	//pSector = &SectorInfo[SECTOR(13, 2)];
	//pSector->uiTimeLastPlayerLiberated = GetWorldTotalSeconds();
	//pSector = &SectorInfo[SECTOR(13, 3)];
	//pSector->uiTimeLastPlayerLiberated = GetWorldTotalSeconds();
	//pSector = &SectorInfo[SECTOR(13, 4)];
	//pSector->uiTimeLastPlayerLiberated = GetWorldTotalSeconds();
	//pSector = &SectorInfo[SECTOR(14, 3)];
	//pSector->uiTimeLastPlayerLiberated = GetWorldTotalSeconds();

	//STRUCTURE* pStructure = FindStructure(sGridNo, STRUCTURE_OPENABLE);
	//STRUCTURE* pStructure = gpWorldLevelData[sGridNo].pStructureHead;
	//STRUCTURE* pStructure = FindStructure(sGridNo, STRUCTURE_ROOF);
	//DebugMiscInfo(String("FindStructure: %d : %d %d [gridNo], %d [exist]", CenterX(sGridNo), CenterY(sGridNo), sGridNo, pStructure != NULL));
	//if (pStructure)
	//{
	//	DOOR* pDoor = FindDoorInfoAtGridNo(sGridNo);

	//	UINT8 pickDifficulty = 0;
	//	if (pDoor != NULL)
	//		pickDifficulty = LockTable[pDoor->ubLockID].ubPickDifficulty;

	//	DebugMiscInfo(String("FindStructure: %d [id], %d / %d [lock], %d [open], %d [hits], %d / %d [height] %d [armour]",
	//		pStructure->usStructureID, pDoor != NULL, pickDifficulty, pStructure->fFlags & STRUCTURE_OPEN,
	//		pStructure->ubHitPoints, pStructure->ubStructureHeight, StructureHeight(pStructure), pStructure->pDBStructureRef->pDBStructure->ubArmour
	//	));
	//}

	//INT16 gunAccuracy = GetGunAccuracy(pWeapon);
	// в характеристиках задана максимальная дальность, делим её вдвое, чтобы получить эффективную дальность
	//UINT16 sEffRange = GunRange(pWeapon, pSoldier) / 2;

	// calculate actual range (in units, 10 units = 1 tile)
	FLOAT dDeltaX = (FLOAT)(CenterX(pSoldier->sGridNo) - CenterX(sGridNo));
	FLOAT dDeltaY = (FLOAT)(CenterY(pSoldier->sGridNo) - CenterY(sGridNo));
	// Клетка равна 2.5 метрам, а не 10 метров, поэтому делим на 4
	FLOAT d2DDistance = sqrt((dDeltaX * dDeltaX) + (dDeltaY * dDeltaY)) / 4;

	// Find a target in the tile
	ubTargetID = WhoIsThere2(sGridNo, pSoldier->bTargetLevel); // Target ubID
	pTarget = SimpleFindSoldier(sGridNo, pSoldier->bTargetLevel); // Target Pointer

	//DebugCTHInfo(String("Target: %d [gridNo], %d [targetLevel], %d [targetId], %d [noTarget]", sGridNo, pSoldier->bTargetLevel, ubTargetID, pTarget == NULL));

	if (gfLogCTH)
	{
		DebugCTHInfo(String("\n  %s aiming at %s by %s (%d AP), targetPos: %d, doAutofire: %d / %d, secondhand: %d",
			pSoldier->GetNameS().c_str(), Weapon[Item[pWeapon->usItem].ubClassIndex].szWeaponName, 
			pTarget ? pTarget->GetNameS().c_str() : nullptr, pTarget ? pTarget->bActionPoints : 0,
			ubAimPos, pSoldier->bDoBurst, pSoldier->bDoAutofire, pSoldier->ubAttackingHand == SECONDHANDPOS
		));
		if (pTarget)
			DebugCTHInfo(String("target: %d [id] %d [orders] %d [attitude] %d [morale] %d [underFire]", 
				pTarget->ubID, pTarget->aiData.bOrders, pTarget->aiData.bAttitude, pTarget->aiData.bAIMorale, pTarget->aiData.bUnderFire
			));
		//DebugCTHInfo(String("ncth: %d, interrupt: %d, resolution: %d", gGameOptions.fUseNCTH, gGameOptions.fImprovedInterruptSystem, iResolution));
	}
	
	UINT8 soldierHeight = pSoldier->AnimEndHeight();

	//OBJECTTYPE* pBipod = FindAttachmentByAttachmentClass(pWeapon, AC_BIPOD, 0);
	//bool isWeaponMounted = (soldierHeight == ANIM_PRONE && pBipod && Item[pBipod->usItem].bipod > 0) || pSoldier->IsWeaponMounted();
	bool isWeaponMounted = pSoldier->IsWeaponMounted();

	//float handling = GetRealHandling(pWeapon, soldierHeight);
	float scopemagfactor = GetScopemagfactor(pSoldier, pWeapon);

	UINT8 ubLightLevel = LightTrueLevel(sGridNo, pSoldier->bTargetLevel);
	UINT8 ubDarkness = max(0, 100 * (ubLightLevel - SHADE_MAX) / (SHADE_MIN - SHADE_MAX));

	INT16 visionRangeBonus = GetTotalVisionRangeBonus(pSoldier, ubLightLevel, sGridNo, pSoldier->bTargetLevel);
	//DebugCTHInfo(String("VisionRangeBonus: %d, %d [lightLevel]", visionRangeBonus, ubLightLevel));

	INT16 laserScopeBonus = 0;
	UINT16 bestLaserItemId;
	INT16 bestLaserRange = GetBestLaserRange(pWeapon, bestLaserItemId);
	if (bestLaserRange > 0 && ubDarkness > 20)
	{
		INT16 effectiveLaserRange = bestLaserRange * ubDarkness * ubDarkness / 100 / 100;
		
		if (effectiveLaserRange > d2DDistance)
		{
			laserScopeBonus = Item[bestLaserItemId].tohitbonus;
		}

		if (gfLogCTH)
		{
			DebugCTHInfo(String("laserHitBonus %d, darkness %d, laserRange %d / %d", laserScopeBonus, ubDarkness, effectiveLaserRange, bestLaserRange));
		}
	}

//	// get special bonus (enemy/militia bonus, special characters, game difficulty bonus etc.)
//	float specialBonus = CalcNewChanceToHitBaseSpecialBonus(pSoldier);
//
//	// apply bonus from traits
//// Flugente: moved trait modifiers into a member function
//	UINT8 targetprofile = NO_PROFILE;
//	if (pTarget && pTarget->ubProfile != NO_PROFILE)
//		targetprofile = pTarget->ubProfile;
//
//	INT8 traitBonus = pSoldier->GetTraitCTHModifier(pSoldier->usAttackingWeapon, ubAimTime, targetprofile);
//	INT16 backgroundBonus = 0;
//
//	// Flugente: backgrounds
//	if (pTarget && pTarget->bTeam == CREATURE_TEAM)
//	{
//		backgroundBonus += pSoldier->GetBackgroundValue(BG_PERC_CTH_CREATURE);
//	}
//
//	float sameTargetBonus = 0;
//	if (sGridNo == pSoldier->sLastTarget)
//	{
//		sameTargetBonus = gGameCTHConstants.BASE_SAME_TARGET;
//	}
//	else if (!TileIsOutOfBounds(pSoldier->sLastTarget))
//	{
//		sameTargetBonus = gGameCTHConstants.BASE_SAME_TARGET / (1.0f + (FLOAT)PythSpacesAway(sGridNo, pSoldier->sLastTarget));
//	}

	//if (gfLogCTH)
	//{
	//	DebugCTHInfo(String("aimingBonus: %.0f [special] + %d [trait] + %d [background] + %.2f [sameTarget]", specialBonus, traitBonus, backgroundBonus, sameTargetBonus));
	//}

	UINT8 burstGunCount = 1;
	//if (pSoldier->ubAttackingHand == SECONDHANDPOS && pSoldier->IsValidSecondHandBurst())
	if (pSoldier->IsValidSecondHandBurst())
		burstGunCount = 2;

	INT8 pulletNumber = 0;
	if (pSoldier->bDoBurst > 0)
		pulletNumber = (pSoldier->bDoBurst - 1) / burstGunCount;

	//if (pSoldier->ubAttackingHand == SECONDHANDPOS && pSoldier->IsValidSecondHandBurst())
	//{
	//	if (pSoldier->bDoAutofire > 0)
	//		pulletNumber -= pSoldier->bDoAutofire / 2;
	//	else
	//		// hack сначала все пули выпускает первое оружие, потом второе
	//		pulletNumber -= Weapon[pSoldier->inv[HANDPOS].usItem].ubShotsPerBurst;
	//}

	//float weaponDeviationDivisorBonus = specialBonus + traitBonus + backgroundBonus + sameTargetBonus;

	INT16 mountedStability = GetMountedStability(pWeapon, isWeaponMounted, soldierHeight);

	// лёжа на ближких дистанциях сошку нельзя использовать для стрельбы сильно вверх (в тело и голову)
	if (pTarget && mountedStability > 0 && soldierHeight == ANIM_PRONE && d2DDistance < 40)
	{
		FLOAT dTargetZ = 0.0f;
		switch (pSoldier->bAimShotLocation)
		{
		case AIM_SHOT_HEAD:
			CalculateSoldierZPos(pTarget, HEAD_TARGET_POS, &dTargetZ);
			break;
		case AIM_SHOT_TORSO:
			CalculateSoldierZPos(pTarget, TORSO_TARGET_POS, &dTargetZ);
			break;
		case AIM_SHOT_LEGS:
			CalculateSoldierZPos(pTarget, LEGS_TARGET_POS, &dTargetZ);
			break;
		default:
			// %)@#&(%?
			CalculateSoldierZPos(pTarget, TARGET_POS, &dTargetZ);
			break;
		}

		INT16 percentReadyTime = max (10, 100 - Item[pWeapon->usItem].percentreadytimeapreduction);

		if (d2DDistance * 10 * 100 / percentReadyTime < dTargetZ)
			mountedStability = 0;

		if (gfLogCTH)
		{
			DebugCTHInfo(String("mountedReset: %d, aimShotHeight: %.1f, percentreadytimeapreduction: %d", mountedStability == 0, dTargetZ, percentReadyTime));
		}
	}

	float trepidationDeviation = CalcSoldierTrepidationDeviation(pSoldier, pWeapon, d2DDistance);

	float baseWeaponDeviation = CalcBaseWeaponDeviation(pSoldier, pWeapon, pTarget, ubDarkness, d2DDistance, pulletNumber, pSoldier->bDoAutofire > 0,
		ubAimTime, soldierHeight, mountedStability, laserScopeBonus, trepidationDeviation
	);

	// у лежащего бойца высокая моделька, поэтому понижаем точность
	float targetPosPenalty = 0;
	bool targetFireReady = false;
	float noTargetPenalty = 0;
	if (pTarget)
	{
		targetFireReady = gAnimControl[pTarget->usAnimState].uiFlags & ANIM_FIREREADY;

		if (pTarget->AnimEndHeight() == ANIM_PRONE)
		{
			// моделька лежащего бойца имеет высоту 30 см, что слишком много. Добавляем штраф к точности при стрельбе по укрывающейся цели
			//if (targetFireReady)
			//	targetPosPenalty = 0.25f;
			//else
			if (!targetFireReady)
				targetPosPenalty = 0.25f;
		}
		else
		{
			// голова подвижна, поэтому понижаем точность
			//if (ubAimPos == AIM_SHOT_HEAD)
			//{
			//	if (pTarget->AnimEndHeight() == ANIM_STAND)
			//		noTargetPenalty = 0.5f;
			//	else if (pTarget->AnimEndHeight() == ANIM_CROUCH)
			//		noTargetPenalty = 0.25f;
			//}
			//else
			{
				// стоящая цель подвижна и за время выстрела может немного сместиться
				if (pTarget->AnimEndHeight() == ANIM_STAND)
					noTargetPenalty = 0.25f;

				// ноги в реальности имеют меньшую площадь, чем тело, поэтому понижаем точность
				if (ubAimPos == AIM_SHOT_LEGS)
					targetPosPenalty = 0.25f;
			}
		}
	}

	float targetConcealmentPenalty = 0;
	// штраф за плохую освещенность цели
	if (pTarget)
	{
		// при максимальном камуфляже маскировка может достигать 50-150 
		UINT16 concealment = GetConcealment(pTarget, sGridNo, pSoldier->bTargetLevel, d2DDistance / 2.5f);
		if (concealment > 0)
			targetConcealmentPenalty = concealment / 50.0f;
	}
	//if (ubDarkness > 50)
	//{
	//	targetCoalcementPenalty = (ubDarkness - 50) / 100.0f;
	//	if (d2DDistance < 50)
	//		targetCoalcementPenalty *= d2DDistance / 50.0f;
	//}

	//float weaponDeviation = baseWeaponDeviation * (1 + targetPosPenalty + targetConcealmentPenalty);

	float weaponDeviation = baseWeaponDeviation * (1 + targetPosPenalty);

	if (gfLogCTH)
	{
		DebugCTHInfo(String("weaponDeviation: %.2f = %.2f [base] * (1 + %.2f [targetAimPos], targetFireReady: %d",
			weaponDeviation, baseWeaponDeviation, targetPosPenalty, targetFireReady
		));
	}

	UINT8 missingAimingLevels = 0;
	UINT8 allowedAimingLevels = AllowedAimingLevelsNCTH(pSoldier, pWeapon, soldierHeight);
	if (ubAimTime < allowedAimingLevels)
		missingAimingLevels = allowedAimingLevels - ubAimTime;

	float otherAimPenalty = CalcOtherAimPenalty(pSoldier, pWeapon, d2DDistance, sGridNo, missingAimingLevels, ubDarkness);

	float deviationForMovingTarget = 0;
	if (pTarget)
		deviationForMovingTarget = CalcDeviationForMovingTarget(pSoldier, pSoldier->sGridNo, pTarget, ubAimTime, scopemagfactor, d2DDistance);

	float shockDeviation = CalcSoldierShockDeviation(pSoldier);

	//float woundShockDeviation = CalcSoldierWoundShockDeviation(pSoldier);

	float deviationForUnvisibleTarget = CalcDeviationForUnvisibleTarget(pSoldier, sGridNo, ubTargetID, ubAimPos);
	
	if (!pTarget && !Item[pWeapon->usItem].rocketlauncher)
		noTargetPenalty = fabs(gGameCTHConstants.BASE_TARGET_INVISIBLE) / 10;

	float realDeviation = weaponDeviation + otherAimPenalty + trepidationDeviation + shockDeviation + targetConcealmentPenalty + deviationForMovingTarget + deviationForUnvisibleTarget + noTargetPenalty;

	if (gfLogCTH)
	{
		DebugCTHInfo(String("bullet deviation: %.2f = %.2f [weapon] + %.2f [otherAim] + %.2f [trepidation] + %.2f [shock %d] + %.2f [concealment] + %.2f [movingTarget] + %.2f [unvisibleTarget] + %.2f [noTarget]",
			realDeviation, weaponDeviation, otherAimPenalty, trepidationDeviation, shockDeviation, pSoldier->InShock(),
			targetConcealmentPenalty, deviationForMovingTarget, deviationForUnvisibleTarget, noTargetPenalty
		));
	}

	//DebugCTHInfo(String("\ngauss0 %.4f gauss1 %.4f gauss2 %.4f gauss3 %.4f", 
	//	gGameCTHConstants.gaussianArea[1], gGameCTHConstants.gaussianArea[2], gGameCTHConstants.gaussianArea[3], gGameCTHConstants.gaussianArea[1500])
	//);

	//DebugCTHInfo(String("\ngaussDeviation: 0 %.4f 1 %.4f 2 %.4f 3 %.4f",
	//	gGameCTHConstants.gaussianDeviation[997], gGameCTHConstants.gaussianDeviation[998], gGameCTHConstants.gaussianDeviation[999], gGameCTHConstants.gaussianDeviation[1000])
	//);

	//bool tempLog = gfLogCTH;
	//gfLogCTH = false;
	//float checkDeviation = CalcDeviationToHitGun2(pSoldier, pWeapon, sGridNo, ubAimTime, ubAimPos);
	//if (realWeaponDeviation != checkDeviation)
	//{
	//	DebugCTHInfo(String("!!!IncorrectCalculation: %.2f != %.2f", realWeaponDeviation, checkDeviation));
	//}
	//gfLogCTH = tempLog;

	return realDeviation;
}

float CalcBaseWeaponDeviation(SOLDIERTYPE* pSoldier, OBJECTTYPE* pWeapon, SOLDIERTYPE* pTarget, UINT8 darknessOfTarget, float distance,
	UINT8 pulletNumber, BOOLEAN burstWithCutoff, INT16 ubAimTime, UINT8 soldierHeight, INT16 mountedStability, 
	INT16 laserScopeBonus, float burstPenalty)
{
	bool useAltWeaponHold = pSoldier && pSoldier->bScopeMode == USE_ALT_WEAPON_HOLD;

	INT16 gunAccuracy = GetGunAccuracy(pWeapon);
	// в характеристиках задана максимальная дальность, делим её вдвое, чтобы получить эффективную дальность
	UINT16 sEffRange = GunRange(pWeapon, pSoldier) / 2;
	float scopemagfactor = GetScopemagfactor(pSoldier, pWeapon);

	if (gfLogCTH)
	{
		DebugCTHInfo(String("accuracy: %d / %d, range: %.1f / %d meters",
			gunAccuracy, Weapon[Item[pWeapon->usItem].uiIndex].nAccuracy, distance, sEffRange
		));

		//DebugCTHInfo(String("secondHand: %d", pSoldier->inv[SECONDHANDPOS].exists()));
	}

	float handling = GetWeaponHandling(pWeapon, soldierHeight);
	float readyTime = GetWeaponReadyTime(pWeapon, pSoldier);

	float bulkinessPenalty = GetPenaltyForWeaponBulkiness(pWeapon, pSoldier, readyTime);
	if (bulkinessPenalty > 0)
	{
		handling += bulkinessPenalty;
		readyTime += bulkinessPenalty;
	}

	// единица точности равна 1 мм СКО на 100 метрах
	float baseDeviation = __max(0, 110 - gunAccuracy) * 0.01f;
	float weaponDeviation = baseDeviation * distance / gGameCTHConstants.NORMAL_SHOOTING_DISTANCE;

	INT32 accuracyModifier = min(100, GetAccuracyModifier(pWeapon));
	// учтен в GetGunAccuracy
	//if (accuracyModifier != 0)
	//	weaponDeviation = weaponDeviation * (100 - accuracyModifier) / 100;

	if (distance > sEffRange)
		weaponDeviation = weaponDeviation * distance / sEffRange;

	float maxScopeCoef = sqrt(scopemagfactor);
	float realScopeCoef = GetRealScopeCoef(pSoldier, pWeapon, darknessOfTarget);

	//INT16 mountedStability = 0;

	//if (isWeaponMounted)
	//{
	//	if (soldierHeight == ANIM_PRONE)
	//		mountedStability = 10;
	//	else
	//		mountedStability = 7;
	//}
	//else if (soldierHeight == ANIM_PRONE)
	//{
	//	OBJECTTYPE* pBipod = FindAttachmentByAttachmentClass(pWeapon, AC_BIPOD, 0);
	//	if (pBipod && Item[pBipod->usItem].bipod > 0)
	//		mountedStability = Item[pBipod->usItem].bipod;
	//}

	// лёжа на ближких дистанциях сошку нельзя использовать для стрельбы сильно вверх (в тело и голову)
	//if (pTarget && mountedStability > 0 && soldierHeight == ANIM_PRONE && distance < 40)
	//{
	//	FLOAT dTargetZ = 0.0f;
	//	switch (pSoldier->bAimShotLocation)
	//	{
	//	case AIM_SHOT_HEAD:
	//		CalculateSoldierZPos(pTarget, HEAD_TARGET_POS, &dTargetZ);
	//		break;
	//	case AIM_SHOT_TORSO:
	//		CalculateSoldierZPos(pTarget, TORSO_TARGET_POS, &dTargetZ);
	//		break;
	//	case AIM_SHOT_LEGS:
	//		CalculateSoldierZPos(pTarget, LEGS_TARGET_POS, &dTargetZ);
	//		break;
	//	default:
	//		// %)@#&(%?
	//		CalculateSoldierZPos(pTarget, TARGET_POS, &dTargetZ);
	//		break;
	//	}

	//	INT16 percentReadyTime = max (10, 100 - Item[pWeapon->usItem].percentreadytimeapreduction);

	//	if (distance * 10 * 100 / percentReadyTime < dTargetZ)
	//		mountedStability = 0;

	//	if (gfLogCTH)
	//	{
	//		DebugCTHInfo(String("mountedReset: %d, aimShotHeight: %.1f, percentreadytimeapreduction: %d", mountedStability == 0, dTargetZ, percentReadyTime));
	//	}
	//}

	float pistolKoef = 1;
	float handlingFactor = 0;

	// FIRING 1-HANDED WEAPONS
	//if (!(Item[pWeapon->usItem].twohanded))
	BOOLEAN weaponNoButt = WeaponNoButt(pWeapon->usItem);
	if (weaponNoButt)
	{
		if (pSoldier)
		{
			pistolKoef = AimPistolDeviationKoef(pSoldier, pWeapon, bulkinessPenalty, mountedStability > 0, useAltWeaponHold);
			weaponDeviation *= pistolKoef;
		}
	}
	else
	{
		// кучность АК-47 на полигоне при быстрой стрельбе 21-22 см (Св, Сб). Без этого домножения у Лоры было такое же рассеивание пуль,
		// хотя она стреляет в бою и это точность, а не кучность
		weaponDeviation *= 1.25f;

		// данные по СВД с оптикой показывают, что оптический прицел кардинально увеличивает точность стрельбы из неустойчивых положений
		// но это делает оптические прицелы очень эффективными и спорно в условиях стресса
		float handlingScopeCoef = 1.0f;
		if (mountedStability > 0 && !useAltWeaponHold)
		{
			handlingFactor = (Weapon[Item[pWeapon->usItem].uiIndex].ubHandling - 10) / 10.0f;
			//float mountedDivisor = (soldierHeight == ANIM_PRONE) ? 2.4f : 1.5f;
			float mountedDivisor = (soldierHeight == ANIM_PRONE) ? 1.3f : 1.15f;

			weaponDeviation *= (gGameCTHConstants.AIM_PRONE_STANCE / mountedDivisor * (1 + handlingFactor) / handlingScopeCoef);
			//weaponDeviation *= (1 + (gGameCTHConstants.AIM_PRONE_STANCE - 1) / mountedDivisor * (1 + handlingFactor) / handlingScopeCoef);

			//if (mountedStability < 10 && soldierHeight != ANIM_PRONE)
			//	weaponDeviation *= (1 + (gGameCTHConstants.AIM_PRONE_STANCE - 1) / 3 * (1 + handlingFactor) / handlingScopeCoef);
		}
		else
		{
			handlingFactor = (handling - 10) / 10.0f;

			switch (soldierHeight)
			{
			case ANIM_STAND:
				weaponDeviation *= (1 + (gGameCTHConstants.AIM_STANDING_STANCE - 1) * (1 + handlingFactor) / handlingScopeCoef);
				break;

			case ANIM_CROUCH:
				weaponDeviation *= (1 + (gGameCTHConstants.AIM_CROUCHING_STANCE - 1) * (1 + handlingFactor) / handlingScopeCoef);
				break;

			case ANIM_PRONE:
				weaponDeviation *= (1 + (gGameCTHConstants.AIM_PRONE_STANCE - 1) * (1 + handlingFactor) / handlingScopeCoef);
				break;
			}
		}
	}

	if (gfLogCTH)
	{
		DebugCTHInfo(String("baseDeviation: %.2f, baseStanceDeviation: %.2f, handling: %.1f, accuracyModifier: %d, mountedStability: %d",
			baseDeviation, weaponDeviation, handling, accuracyModifier, mountedStability
		));
	}

	float baseStance = gGameCTHConstants.BASE_PRONE_STANCE;
	// учитываем стойку стрелка только при стрельбе без упора
	if (mountedStability == 0 || useAltWeaponHold)
	{
		switch (soldierHeight)
		{
		case ANIM_STAND:
			baseStance = gGameCTHConstants.BASE_STANDING_STANCE;
			break;

		case ANIM_CROUCH:
			baseStance = gGameCTHConstants.BASE_CROUCHING_STANCE;
			break;

		case ANIM_PRONE:
			baseStance = gGameCTHConstants.BASE_PRONE_STANCE;
			break;
		}
	}

	// to do вынести в настройки CTH
	float basePart = 0.667f;
	float baseOffhand = basePart / (1 + readyTime * baseStance * maxScopeCoef / 100);
	float baseAiming = 1 - baseOffhand;

	INT16 bMarksmanship = 80;
	INT16 bExperience = 4;
	INT16 bDexterity = 80;
	INT16 bWisdom = 80;

	if (pSoldier)
	{
		bMarksmanship = EffectiveMarksmanship(pSoldier);
		bExperience = EffectiveExpLevel(pSoldier, TRUE);
		bDexterity = EffectiveDexterity(pSoldier, FALSE);
		bWisdom = EffectiveWisdom(pSoldier);
	}

	float expBonus = (100 - bMarksmanship) * (bExperience - 1) / 10.0f;
	float dexterityBonus = 0;
	if (bDexterity > 55)
		dexterityBonus = (100 - bMarksmanship/2.0f) * (bDexterity - 55) / 45.0f;
	float wisdomBonus = 0;
	if (bWisdom > 55)
		wisdomBonus = (100 - bMarksmanship/2.0f) * (bWisdom - 55) / 45.0f;

	float attributeOffhand = bMarksmanship * max(bMarksmanship / 2.0f, bMarksmanship + expBonus) * max(bMarksmanship / 4.0f, bMarksmanship / 2.0f + dexterityBonus) / 100 / 100;
	float attributeAiming = bMarksmanship * max(bMarksmanship / 2.0f, bMarksmanship + expBonus) * max(bMarksmanship / 4.0f, bMarksmanship / 2.0f + wisdomBonus) / 100 / 100;

	//UINT8 attributeOffhand = bMarksmanship * bMarksmanship * max(bMarksmanship / 2, bMarksmanship + expBonus) * max(bMarksmanship/4, bMarksmanship/2 + dexterityBonus) / 100 / 100 / 100;
	//UINT8 attributeAiming = bMarksmanship * bMarksmanship * max(bMarksmanship / 2, bMarksmanship + expBonus) * max(bMarksmanship/4, bMarksmanship/2 + wisdomBonus) / 100 / 100 / 100;

	INT32 offhandModifier = GetSoldierWeaponAndArmorsModifier(pSoldier, pWeapon, soldierHeight, ITEMMODIFIER_PERCENTBASE);
	INT32 equipmentAimingModifier = GetSoldierWeaponAndArmorsModifier(pSoldier, pWeapon, soldierHeight, ITEMMODIFIER_PERCENTCAP);

	UINT8 allowedAimingLevels = AllowedAimingLevelsNCTH(pSoldier, pWeapon, soldierHeight);
	float realAiming = baseAiming;

	INT32 sniperAimingModifier = 0;
	if (pSoldier)
		sniperAimingModifier = SniperAimingModifier(pSoldier, pWeapon, ubAimTime);

	float offhandPart = 0;
	float aimingPart = 0;
	if (useAltWeaponHold)
	{
		float useAltWeaponHoldCoef = weaponNoButt ? 0.67f : 0.5f;
		// Исключаем влияние оптического прицела на расчет базового вклада прицеливания
		float altBaseOffhand = basePart * useAltWeaponHoldCoef / (1 + readyTime * baseStance / 100) + laserScopeBonus / 100.0f;
		offhandPart = (altBaseOffhand * attributeOffhand / 100 * (100 + offhandModifier) / 100);
	}
	else
	{
		if (allowedAimingLevels > ubAimTime)
		{
			UINT32 maxAimPoints = (1 + allowedAimingLevels) * allowedAimingLevels / 2;
			UINT32 missingAimingLevels = allowedAimingLevels - ubAimTime;
			UINT32 missingAimPoints = (1 + missingAimingLevels) * missingAimingLevels / 2;

			realAiming = baseAiming * (maxAimPoints - missingAimPoints) / maxAimPoints;
		}

		//int sniperNumSkill = 0; 
		//bool isRanger = false;

		//if (pSoldier)
		//{
		//	sniperNumSkill = NUM_SKILL_TRAITS(pSoldier, SNIPER_NT);
		//	isRanger = HAS_SKILL_TRAIT(pSoldier, RANGER_NT);
		//}

		//if (scopemagfactor > 1)
		//{
		//	INT8 scopeMarksmanship = bMarksmanship * bMarksmanship / 100;

		//	if (sniperNumSkill > 1)
		//	{
		//		if (scopeMarksmanship < gGameCTHConstants.SCOPE_EFFECTIVENESS_MINIMUM_SNIPER)
		//			scopeMarksmanship = gGameCTHConstants.SCOPE_EFFECTIVENESS_MINIMUM_SNIPER;
		//	}
		//	else if (sniperNumSkill > 0)
		//	{
		//		if (scopeMarksmanship < gGameCTHConstants.SCOPE_EFFECTIVENESS_MINIMUM_MARKSMAN)
		//			scopeMarksmanship = gGameCTHConstants.SCOPE_EFFECTIVENESS_MINIMUM_MARKSMAN;
		//	}
		//	else if (isRanger)
		//	{
		//		if (scopeMarksmanship < gGameCTHConstants.SCOPE_EFFECTIVENESS_MINIMUM_RANGER)
		//			scopeMarksmanship = gGameCTHConstants.SCOPE_EFFECTIVENESS_MINIMUM_RANGER;
		//	}

		//	scopeCoef = 1 + (scopeCoef - 1) * scopeMarksmanship / 100;
		//}

		offhandPart = (baseOffhand + laserScopeBonus / 100.0f) * attributeOffhand * (100 + offhandModifier) / 100 / 100;
		aimingPart = realAiming * attributeAiming * (100 + equipmentAimingModifier) / 100 * (100 + sniperAimingModifier) / 100 * realScopeCoef / 100;
	}

	float weaponDeviationDivisor = offhandPart + aimingPart;

	float weaponDeviationDivisorBonus = 0;

	if (pSoldier)
	{
		// get special bonus (enemy/militia bonus, special characters, game difficulty bonus etc.)
		float specialBonus = CalcNewChanceToHitBaseSpecialBonus(pSoldier);

		// apply bonus from traits
	// Flugente: moved trait modifiers into a member function
		UINT8 targetprofile = NO_PROFILE;
		if (pTarget && pTarget->ubProfile != NO_PROFILE)
			targetprofile = pTarget->ubProfile;

		INT8 traitBonus = pSoldier->GetTraitCTHModifier(pSoldier->usAttackingWeapon, ubAimTime, targetprofile);
		INT16 backgroundBonus = 0;

		// Flugente: backgrounds
		if (pTarget && pTarget->bTeam == CREATURE_TEAM)
		{
			backgroundBonus += pSoldier->GetBackgroundValue(BG_PERC_CTH_CREATURE);
		}
		
		weaponDeviationDivisorBonus = (specialBonus + traitBonus + backgroundBonus) / 100.0f;

		if (gfLogCTH)
		{
			DebugCTHInfo(String("aimingBonus: %.0f [special] + %d [trait] + %d [background]", specialBonus, traitBonus, backgroundBonus));
		}

		weaponDeviationDivisor *= (1.0f + weaponDeviationDivisorBonus);
	}

	//weaponDeviationDivisor += weaponDeviationDivisorBonus / 100.0f;

	float aimWeaponDeviation = weaponDeviation;
	if (weaponDeviationDivisor > 0.01f)
		aimWeaponDeviation /= weaponDeviationDivisor;

	if (gfLogCTH)
	{
		//DebugCTHInfo(String("baseOffhand: %.2f, baseStance: %.2f, offhand: %d * %d [weapon&armors], aiming: %d * %d [equipment] * %d [sniper]",
		//	baseOffhand, baseStance, attributeOffhand, (100 + offhandModifier), attributeAiming, (100 + equipmentAimingModifier), 100 + sniperAimingModifier
		//));
		DebugCTHInfo(String("offhand: %.2f = (%.2f [base] + %.2f [laser]) * %.0f [attr] * %d [weapon&armors], baseStance: %.2f, aiming: %d / %d, altWeaponHold: %d",
			offhandPart, baseOffhand, laserScopeBonus / 100.0f, attributeOffhand, 100 + offhandModifier, baseStance, ubAimTime, allowedAimingLevels, useAltWeaponHold
		));
		DebugCTHInfo(String("aiming: %.2f = %.2f [base] * %.0f [attr] * %d [equipment] * %d [sniper] * %.2f [scope]",
			aimingPart, realAiming, attributeAiming, 100 + equipmentAimingModifier, 100 + sniperAimingModifier, realScopeCoef
		));
		DebugCTHInfo(String("aimWeaponDeviation: %.2f = %.2f / %.2f = ( (%.2f [offhand] + %.2f [aiming]) * %.2f [bonus] )",
			aimWeaponDeviation, weaponDeviation, weaponDeviationDivisor, offhandPart, aimingPart, 1.0f + weaponDeviationDivisorBonus
		));
	}

	float burstDeviation = 0.0f;
	if (pulletNumber > 0)
	{
		burstDeviation = CalcBurstDeviation(pSoldier, pWeapon, bulkinessPenalty, pistolKoef, soldierHeight, mountedStability, sEffRange, distance, pulletNumber, burstWithCutoff);
		aimWeaponDeviation += (burstDeviation * (1 + burstPenalty));
	}

	//float weaponConditionModifier = AimWeaponConditionModifier(pWeapon);
	float soldierConditionModifier = AimSoldierConditionModifier(pSoldier);
	float conditionCoef = max(0, 1 - soldierConditionModifier / 100.0f);
	float baseWeaponDeviation = aimWeaponDeviation * conditionCoef;

	//float trepidationCoef = AimSoldierTrepidationCoef(pSoldier, distance, baseStance, readyTime, scopemagfactor, weaponNoButt);
	//// hack проверяем наличие цели, чтобы волнение не влияло на отображение точности в характеристиках
	//if (pTarget && trepidationCoef > 1)
	//	weaponDeviation *= trepidationCoef;

	if (gfLogCTH)
	{
		if (pulletNumber == 0)
		{
			DebugCTHInfo(String("baseWeaponDeviation: %.2f = %.2f [aim] * (100 + %.2f [soldierConditionModifier]) / 100",
				baseWeaponDeviation, aimWeaponDeviation, -soldierConditionModifier
			));
		}
		else
		{
			DebugCTHInfo(String("baseWeaponDeviation: %.2f = (%.2f [aim] + %.2f [burst] * (1 + %.2f [burstPenalty])) * (100 + %.2f [soldierConditionModifier] / 100)",
				baseWeaponDeviation, aimWeaponDeviation, burstDeviation, burstPenalty, -soldierConditionModifier
			));
		}
	}

	return baseWeaponDeviation;
}

// undying рассчитываем дополнительные отклонение для вторых и последующих пуль очередей
float CalcBurstDeviation(SOLDIERTYPE* pSoldier, OBJECTTYPE* pWeapon, float builknessPenalty, float pistolKoef, UINT8 soldierHeight, INT16 mountedStability,
	UINT16 sEffRange, float distance, UINT8 pulletNumber, BOOLEAN burstWithCutoff)
{
	if (pulletNumber == 0)
		return 0;

	bool useAltWeaponHold = pSoldier && pSoldier->bScopeMode == USE_ALT_WEAPON_HOLD;

	INT16 bMarksmanship = 80;
	INT16 bExperience = 4;
	INT16 bAgility = 80;
	INT16 bStrength = 80;

	if (pSoldier)
	{
		bMarksmanship = EffectiveMarksmanship(pSoldier);
		bExperience = EffectiveExpLevel(pSoldier, TRUE);
		bAgility = EffectiveAgility(pSoldier, FALSE);
		bStrength = EffectiveStrength(pSoldier, FALSE);
	}

	float marksmanExpBonus = (100.0f - bMarksmanship) * (bExperience - 1) / 18;
	float agilityExpBonus = (100.0f - bAgility) * (bExperience - 1) / 18;
	float strengthExpBonus = (100.0f - bStrength) * (bExperience - 1) / 18;

	float attr = (bMarksmanship + marksmanExpBonus) * (bAgility + agilityExpBonus) * (bStrength + strengthExpBonus) / 100 / 100;
	UINT8 autoWeaponsNumTraits = pSoldier ? NUM_SKILL_TRAITS(pSoldier, AUTO_WEAPONS_NT) : 0;
	if (autoWeaponsNumTraits > 0)
	{
		attr = attr * (100 + gSkillTraitValues.ubAWAutoFirePenaltyReduction * autoWeaponsNumTraits) / 100.0f;
	}

	float maxCounterForce = 40 * attr / 100.0f;

	//UINT8 autoWeaponsNumTraits = pSoldier ? NUM_SKILL_TRAITS(pSoldier, AUTO_WEAPONS_NT) : 0;
	//if (autoWeaponsNumTraits > 0)
	//{
	//	maxCounterForce = maxCounterForce * (100 + gSkillTraitValues.ubAWAutoFirePenaltyReduction * autoWeaponsNumTraits) / 100.0f;
	//}

	//INT16 mountedStability = 0;

	//if (!useAltWeaponHold)
	//{
	//	OBJECTTYPE* pBipod = FindAttachmentByAttachmentClass(pWeapon, AC_BIPOD, 0);
	//	if (pBipod && Item[pBipod->usItem].bipod > 0)
	//	{
	//		if (soldierHeight == ANIM_PRONE || isWeaponMounted)
	//			mountedStability = Item[pBipod->usItem].bipod;
	//	}
	//	else if (isWeaponMounted)
	//		mountedStability = 7;
	//}

	float counterForceBonus = 0;

	if (mountedStability > 0)
	{
		//if (soldierHeight == ANIM_PRONE)
		//{
		//	if (handling < 10)
		//	{
		//		float limitCounterForce = 40 + (10 - handling) * 2;
		//		counterForceBonus = (limitCounterForce - maxCounterForce) * 0.25f;
		//	}

		//	// стрельба с сошки
		//	//if (mountedStability >= 10)
		//	//{
		//	//	if (maxCounterForce < 55)
		//	//		counterForceBonus += (55 - maxCounterForce) * 0.25f;
		//	//}
		//}
		//else
		//{
		//	if (handling < 10)
		//	{
		//		float limitCounterForce = 40 + (10 - handling);
		//		counterForceBonus = (limitCounterForce - maxCounterForce) * 0.25f;
		//	}

		//	// стрельба с сошки
		//	//if (mountedStability >= 10)
		//	//{
		//	//	if (maxCounterForce < 40)
		//	//		counterForceBonus += (40 - maxCounterForce) * 0.6f;
		//	//}
		//}

		if (mountedStability > 5)
		{
			if (maxCounterForce < 55)
				counterForceBonus += (55 - maxCounterForce) * 0.05f * (mountedStability - 5);
		}

	}
	//else if (Item[pWeapon->usItem].twohanded && (soldierHeight == ANIM_PRONE || soldierHeight == ANIM_STAND))
	else if (Item[pWeapon->usItem].twohanded && soldierHeight == ANIM_STAND)
	{
		if (maxCounterForce < 40)
			counterForceBonus = (40 - maxCounterForce) * 0.15f;
	}

	float stanceCoef = 1;

	BOOLEAN weaponNoButt = WeaponNoButt(pWeapon->usItem);

	// FIRING 1-HANDED WEAPONS
	//if (!(Item[pWeapon->usItem].twohanded))
	if (weaponNoButt)
	{
		if (pSoldier)
		{
			stanceCoef = pistolKoef * 1.5f;
		}
	}
	else
	{
		if (mountedStability <= 0)
		{
			switch (soldierHeight)
			{
			case ANIM_STAND:
				stanceCoef = 4.85f;
				break;

			case ANIM_CROUCH:
				stanceCoef = 3.35f;
				break;

			case ANIM_PRONE:
				stanceCoef = 2.4;
				break;
			}
		}
	}

	float counterForce = maxCounterForce + counterForceBonus;
	counterForce /= stanceCoef;

	//float burstPenalty = burstWithCutoff ? Weapon[Item[pWeapon->usItem].ubClassIndex].ubBurstPenalty : Weapon[Item[pWeapon->usItem].ubClassIndex].AutoPenalty;
	float burstPenalty = GetBurstPenalty(pSoldier, pWeapon, soldierHeight, burstWithCutoff, FALSE);

	float altWeaponHoldCoef = 1.0f;
	if (useAltWeaponHold)
		altWeaponHoldCoef = weaponNoButt ? 1.25f : 1.5f;

	// переводим отклонение пуль очереди в дециметры
	float baseBurstDeviation = burstPenalty / 100.0f * 2 * altWeaponHoldCoef;

	if (mountedStability > 0 && soldierHeight != ANIM_PRONE)
		baseBurstDeviation *= 1.2f;

	// при использовании оружия с отдачей меньше, чем у АКМ разрыв в точности между лучшими и средними стрелками увеличивается
	float gunPowerCoef = 1.0f;
	if (attr < 60.0f && autoWeaponsNumTraits == 0)
	{
		UINT8 damage = GetDamage(pWeapon);
		if (damage > 0)
		{
			gunPowerCoef = 1.0f + (34.0f / damage - 1.0f) * (60.0f - max(30.0f, attr)) / 30.0f;
			baseBurstDeviation = baseBurstDeviation * gunPowerCoef;
		}
	}

	baseBurstDeviation = baseBurstDeviation * distance / gGameCTHConstants.NORMAL_RECOIL_DISTANCE;
	if (distance > sEffRange)
		baseBurstDeviation = baseBurstDeviation * distance / sEffRange;

	float builknessCoef = 1.0f;
	if (builknessPenalty > 0 && mountedStability <= 0)
	{
		builknessCoef = (1 + builknessPenalty / 30.0f);
		baseBurstDeviation *= builknessCoef;
	}

	//float counterForceCoef = 25 / counterForce;
	float counterForceCoef = 33 / counterForce;
	if (counterForceCoef < 1)
		counterForceCoef *= counterForceCoef;

	baseBurstDeviation *= counterForceCoef;

	INT32 itemModifier = GetSoldierWeaponAndArmorsModifier(pSoldier, pWeapon, soldierHeight, ITEMMODIFIER_COUNTERFORCEACCURACY);

	UINT16 burstModifier = 200;
	//if (pulletNumber > 0 && autoWeaponsNumTraits > 0)
	//{
	//	burstModifier -= min(100, gSkillTraitValues.ubAWShortBurstPenaltyReduction * autoWeaponsNumTraits);
	//}

	// undying в игре пока не используются трассеры
	//bool isTracer = AmmoTypes[(*pWeapon)[0]->data.gun.ubGunAmmoType].tracerEffect;
	//if (pulletNumber > 2)
	//{
	//	UINT16 addModifier = 50;
	//	if (isTracer)
	//		addModifier = addModifier * max(0, 100 - (UINT16)gGameCTHConstants.RECOIL_COUNTER_ACCURACY_TRACER_BONUS) / 100;

	//	burstModifier += addModifier;

	//	if (autoWeaponsNumTraits > 0)
	//		burstModifier -= addModifier * min(100, gSkillTraitValues.ubAWAutoFirePenaltyReduction * autoWeaponsNumTraits) / 100;
	//}
	//if (pulletNumber > 5)
	//{
	//	UINT16 addModifier = 50;
	//	if (isTracer)
	//		addModifier = addModifier * max(0, 100 - (UINT16)gGameCTHConstants.RECOIL_COUNTER_ACCURACY_TRACER_BONUS * 2) / 100;

	//	burstModifier += addModifier;

	//	if (autoWeaponsNumTraits > 0)
	//		burstModifier -= addModifier * min(100, gSkillTraitValues.ubAWAutoFirePenaltyReduction * autoWeaponsNumTraits) / 100;
	//}

	if (pulletNumber > 1)
	{
		// третья пуля в очереди даёт меньший прирост отклонения, чем последующие
		burstModifier += 75 * (pulletNumber - 1) - 25;
		//if (autoWeaponsNumTraits > 0)
		//	addModifier = addModifier * (100 - gSkillTraitValues.ubAWAutoFirePenaltyReduction * autoWeaponsNumTraits) / 100;

		//burstModifier += addModifier;
	}

	float burstDeviation = baseBurstDeviation * burstModifier * max(0, 100 - itemModifier / 2.0f) / 100.0f / 100.0f;

	if (gfLogCTH)
	{
		if (pulletNumber == 1)
		{
			DebugCTHInfo(String("  burstPenalty: %.0f, altWeaponHoldCoef: %.2f, attr: %.0f, pulletNumber: %d, autoWeaponTraits: %d",
				burstPenalty, altWeaponHoldCoef, attr, pulletNumber, autoWeaponsNumTraits
			));
			DebugCTHInfo(String("  counterForce: %.1f = (%.1f [maxCounterForce] + %.1f [counterForceBonus]) / %.2f [stanceCoef]",
				counterForce, maxCounterForce, counterForceBonus, stanceCoef
			));
		}

		DebugCTHInfo(String("  burstDeviation: %.2f = %.2f [base] * %.2f [burstModifier] * %.2f [itemModifier] * %.2f [gunPower] * %.2f [builkness]",
			burstDeviation, baseBurstDeviation, burstModifier / 100.0f, (100 - itemModifier / 2.0f) / 100.0f, gunPowerCoef, builknessCoef
		));
	}

	return burstDeviation;
}
 
 
//float CalcBurstDeviation(SOLDIERTYPE* pSoldier, OBJECTTYPE* pWeapon, float handlingFactor, float pistolKoef, UINT8 soldierHeight, bool isWeaponMounted, 
//	UINT16 sEffRange, float distance, UINT8 pulletNumber, BOOLEAN burstWithCutoff)
//{
//	if (pulletNumber == 0)
//		return 0;
//
//	// переводим отклонение пуль очереди в дециметры
//	float baseBurstDeviation = (burstWithCutoff ? Weapon[Item[pWeapon->usItem].ubClassIndex].ubBurstPenalty : Weapon[Item[pWeapon->usItem].ubClassIndex].AutoPenalty) / 20.0f;
//
//	bool useAltWeaponHold = pSoldier && pSoldier->bScopeMode == USE_ALT_WEAPON_HOLD;
//	if (useAltWeaponHold)
//		baseBurstDeviation *= 2;
//
//	float stanceCoef = 1;
//
//	// FIRING 1-HANDED WEAPONS
//	if (!(Item[pWeapon->usItem].twohanded))
//	{
//		if (pSoldier)
//		{
//			stanceCoef = pistolKoef;
//		}
//	}
//	else
//	{
//		if (isWeaponMounted)
//		{
//			if (soldierHeight != ANIM_PRONE)
//				stanceCoef = 1.35;
//		}
//		else
//		{
//			switch (soldierHeight)
//			{
//			case ANIM_STAND:
//				stanceCoef = 8;
//				break;
//
//			case ANIM_CROUCH:
//				stanceCoef = 5.5;
//				break;
//
//			case ANIM_PRONE:
//				stanceCoef = 4;
//				break;
//			}
//		}
//
//		stanceCoef = 1 + (stanceCoef - 1) * (1 + handlingFactor);
//	}
//
//	INT16 bMarksmanship = 80;
//	INT16 bExperience = 4;
//	INT16 bAgility = 80;
//	INT16 bStrength = 80;
//
//	if (pSoldier)
//	{
//		bMarksmanship = EffectiveMarksmanship(pSoldier);
//		bExperience = EffectiveExpLevel(pSoldier, TRUE);
//		bAgility = EffectiveAgility(pSoldier, FALSE);
//		bStrength = EffectiveStrength(pSoldier, FALSE);
//	}
//
//	float expBonus = (100.0f - bMarksmanship) * (bExperience - 1) / 9;
//	float agilityBonus = (100.0f - bMarksmanship) * (bAgility - 50) / 50;
//
//	float expFactor = 100.0f / max(10, bMarksmanship + expBonus);
//	float agilityFactor = 100.0f / max(10, bMarksmanship + agilityBonus);
//
//	//float needStrength = 50 + handling * 2.5f;
//	//float strengthFactor = (isWeaponMounted || bStrength >= needStrength) ? 1 : needStrength / max(10, bStrength);
//	//float stanceFactor = 1 + (stanceCoef - 1) * handling / 10; // *strengthFactor;
//
//	INT32 itemModifier = GetSoldierWeaponAndArmorsModifier(pSoldier, pWeapon, soldierHeight, ITEMMODIFIER_COUNTERFORCEACCURACY);
//
//	baseBurstDeviation *= (stanceCoef * max(0, 100 - itemModifier) / 100) * expFactor * agilityFactor;
//
//	UINT8 autoWeaponsNumTraits = pSoldier ? NUM_SKILL_TRAITS(pSoldier, AUTO_WEAPONS_NT) : 0;
//
//	UINT16 burstModifier = 100;
//	if (pulletNumber > 0 && autoWeaponsNumTraits > 0)
//	{
//		burstModifier -= min(100, gSkillTraitValues.ubAWShortBurstPenaltyReduction * autoWeaponsNumTraits);
//	}
//
//	bool isTracer = AmmoTypes[(*pWeapon)[0]->data.gun.ubGunAmmoType].tracerEffect;
//	if (pulletNumber > 2)
//	{
//		UINT16 addModifier = 50;
//		if (isTracer)
//			addModifier = addModifier * max(0, 100 - (UINT16)gGameCTHConstants.RECOIL_COUNTER_ACCURACY_TRACER_BONUS) / 100;
//
//		burstModifier += addModifier;
//		
//		if (autoWeaponsNumTraits > 0)
//			burstModifier -= addModifier * min(100, gSkillTraitValues.ubAWAutoFirePenaltyReduction * autoWeaponsNumTraits) / 100;
//	}
//	if (pulletNumber > 5)
//	{
//		UINT16 addModifier = 50;
//		if (isTracer)
//			addModifier = addModifier * max(0, 100 - (UINT16)gGameCTHConstants.RECOIL_COUNTER_ACCURACY_TRACER_BONUS * 2) / 100;
//
//		burstModifier += addModifier;
//
//		if (autoWeaponsNumTraits > 0)
//			burstModifier -= addModifier * min(100, gSkillTraitValues.ubAWAutoFirePenaltyReduction * autoWeaponsNumTraits) / 100;
//	}
//
//	baseBurstDeviation *= burstModifier / 100.0f;
//
//	float burstDeviation = 0;
//	if (baseBurstDeviation != 0)
//	{
//		burstDeviation = baseBurstDeviation * distance / gGameCTHConstants.NORMAL_RECOIL_DISTANCE;
//		if (distance > sEffRange)
//			burstDeviation = burstDeviation * distance / sEffRange;
//	}
//
//
//	if (gfLogCTH)
//	{
//		DebugCTHInfo(String("  burstDeviation: %.2f, pulletNumber: %d, weaponBurstPenalty: %d, isTracer: %d, autoWeaponTraits: %d",
//			burstDeviation, pulletNumber, Weapon[Item[pWeapon->usItem].ubClassIndex].ubBurstPenalty, isTracer, autoWeaponsNumTraits
//		));
//		DebugCTHInfo(String("  baseBurstDeviation: %.2f = %.2f [stanceFactor] * (100 - %d [item]) / 100 * %.2f [marksman-exp] * %.2f [marksman-agility] * %d [burstModifier] / 100",
//			baseBurstDeviation, stanceCoef, itemModifier, expFactor, agilityFactor, burstModifier
//		));
//		//DebugCTHInfo(String("  stanceFactor: %.2f = 1 + (%.2f [stanceCoef] - 1) * %.2f [handling] / 10",
//		//	stanceFactor, stanceCoef, handling
//		//));
//	}
//
//	return burstDeviation;
//}

// undying ошибка прицеливания
float CalcOtherAimPenalty(SOLDIERTYPE* pSoldier, OBJECTTYPE* pWeapon, float d2DDistance, INT16 gridNo, UINT8 missingAimingLevels, UINT8 darknessOfTarget)
{
	// делим на 10 для перевода сантиметров в дециметры
	float otherAimPenalty = gGameCTHConstants.BASE_SAME_TARGET / 10.0f + gGameCTHConstants.BASE_SAME_TARGET * d2DDistance / 100 / 10;
	//float otherAimPenalty = gGameCTHConstants.BASE_SAME_TARGET * d2DDistance / 100 / 10;

	if (pSoldier)
	{
		float scopeEffectiveness = GetScopeEffectiveness(pSoldier);
		if (gridNo == pSoldier->sLastTarget)
		{
			otherAimPenalty = otherAimPenalty * (1 - scopeEffectiveness / 2);
		}
		else if (!TileIsOutOfBounds(pSoldier->sLastTarget))
		{
			otherAimPenalty = otherAimPenalty * (1 - scopeEffectiveness / 2 * (10 - min(10, PythSpacesAway(gridNo, pSoldier->sLastTarget))) / 10.0f);
			//otherAimPenalty = otherAimPenalty * min(10, PythSpacesAway(gridNo, pSoldier->sLastTarget)) / 10;
		}

		float realScopeCoef = GetRealScopeCoef(pSoldier, pWeapon, darknessOfTarget);

		float factor = (4 - NUM_SKILL_TRAITS(pSoldier, SNIPER_NT) + missingAimingLevels) / (3 + realScopeCoef);
		if (factor < 1.0f)
			otherAimPenalty = otherAimPenalty * factor;
	}

	return otherAimPenalty;
}

// undying в движущуюся цель попасть сложнее
float CalcDeviationForMovingTarget(SOLDIERTYPE* pShooter, INT32 shooterGridNo, SOLDIERTYPE* pTarget, UINT8 ubAimTime, float scopemagfactor, float distance)
{
	float lateralMovement = CalcLateralMovementOfTarget(shooterGridNo, pTarget);
	if (lateralMovement == 0)
		return 0;

	float preemptionTime = pShooter->bScopeMode == USE_ALT_WEAPON_HOLD ? 4 : (8 + ubAimTime * 4);
	// упреждение в метрах, делим на 4, так как при размер клетки 2.5 метра, а не 10 метров
	float preemption = lateralMovement / 6 * preemptionTime / 80;

	// Now let's figure out how competent our shooter is.
	float iCombinedSkill = gGameCTHConstants.MOVEMENT_MRK * EffectiveMarksmanship(pShooter);
	iCombinedSkill += gGameCTHConstants.MOVEMENT_WIS * EffectiveWisdom(pShooter);
	iCombinedSkill += gGameCTHConstants.MOVEMENT_DEX * EffectiveDexterity(pShooter, FALSE);
	iCombinedSkill += gGameCTHConstants.MOVEMENT_EXP_LEVEL * (EffectiveExpLevel(pShooter, TRUE) * 10);

	FLOAT denominator = 100 * (gGameCTHConstants.MOVEMENT_MRK + gGameCTHConstants.MOVEMENT_WIS + gGameCTHConstants.MOVEMENT_DEX + gGameCTHConstants.MOVEMENT_EXP_LEVEL);
	iCombinedSkill /= denominator;

	// поле зрения для открытого прицела 30 градусов, переводим в метры
	float halfFieldOfView = distance / 4;
	if (scopemagfactor > 1)
	{
		// для 4 кратного прицела поле зрения 6 градусов
		halfFieldOfView = halfFieldOfView / 5 * 4 / scopemagfactor;
	}

	float fieldViewCoef = 1;
	if (preemption > halfFieldOfView / 2)
	{
		// если при упреждении цель на краю поля поля зрения прицела, то попасть сложнее
		if (preemption < halfFieldOfView)
		{
			fieldViewCoef = 1 + (preemption - (halfFieldOfView / 2)) / (halfFieldOfView / 2);
		}
		// если при упреждении цель за пределами поля зрения прицела, то попасть еще сложнее
		else
		{
			fieldViewCoef = 4;
		}
	}

	float compensation = (100 - gGameCTHConstants.MOVEMENT_TRACKING_DIFFICULTY) * iCombinedSkill / 100 / fieldViewCoef;
	// hack не переводим упреждение в дециметры, сокращая отклонение в 10 раз. Иначе попасть по передвинувшейся цели слишком сложно
	float deviation = preemption * (1 - compensation);

	UINT8 rangerNumTraits = NUM_SKILL_TRAITS(pShooter, RANGER_NT);
	UINT8 rangerTraitReduction = 0;
	if (rangerNumTraits > 0)
	{
		rangerTraitReduction = gSkillTraitValues.ubRATargetMovementPenaltyReduction * rangerNumTraits;
		deviation *= (100 - rangerTraitReduction) / (float)100;
	}

	if (gfLogCTH)
		DebugCTHInfo(String("lateralMovement: %.2f, preemption: %.2f, compensation: %.2f, halfFieldOfView: %.2f, fieldViewCoef: %.2f, iCombinedSkill: %.2f, rangerReduction: %d",
			lateralMovement, preemption, compensation, halfFieldOfView, fieldViewCoef, iCombinedSkill, rangerTraitReduction
		));

	return deviation;
}

// undying рассчитываем боковое перемещение цели, усложняющее прицеливание
float CalcLateralMovementOfTarget(INT32 shooterGridNo, SOLDIERTYPE* pTarget)
{
	INT16 startXPos = pTarget->sOldXPos;
	INT16 startYPos = pTarget->sOldYPos;

	INT16 currentXPos = CenterX(pTarget->sGridNo);
	INT16 currentYPos = CenterY(pTarget->sGridNo);

	INT16 shooterXPos = CenterX(shooterGridNo);
	INT16 shooterYPos = CenterY(shooterGridNo);

	if (gfLogCTH)
		DebugCTHInfo(String("shooter: %d %d start: %d %d current: %d %d", shooterXPos, shooterYPos, startXPos, startYPos, currentXPos, currentYPos));

	// защита на случай, если начальная позиция цели не проинициализирована
	if (startXPos == 0 && startYPos == 0)
		return 0;

	if (startXPos == currentXPos && startYPos == currentYPos)
		return 0;

	double a = sqrt((currentXPos - shooterXPos) * (currentXPos - shooterXPos) + (currentYPos - shooterYPos) * (currentYPos - shooterYPos));
	double b = sqrt((startXPos - shooterXPos) * (startXPos - shooterXPos) + (startYPos - shooterYPos) * (startYPos - shooterYPos));
	double c = sqrt((currentXPos - startXPos) * (currentXPos - startXPos) + (currentYPos - startYPos) * (currentYPos - startYPos));

	double p = (a + b + c) / 2;

	double area = sqrt(p * (p - a) * (p - b) * (p - c));

	float h = 0;
	if (a >= 1)
		h = 2 * area / a;

	//if (gfLogCTH)
	//	DebugCTHInfo(String("movement: %.2f a: %.2f b %.2f c %.2f area %.2f", h, a, b, c, area));

	return h;
}

// undying Определяем видимость цели и добавляем отклонение пуле, если цель заблокирована или невидима
float CalcDeviationForUnvisibleTarget(SOLDIERTYPE* pSoldier, INT32 sGridNo, UINT8 ubTargetID, UINT8 ubAimPos)
{
	INT32		iSightRange = 0;
	INT32		iRealSight = 0;
	BOOLEAN		fAssistedShot = FALSE;		// some friend can see target soldier
	BOOLEAN		fCantSeeTarget = FALSE;		// target is beyond sight range
	BOOLEAN		fSightBlocked = FALSE;		// sight is completely blocked by obstacle

	if (ubTargetID != NOBODY)	// && (pSoldier->aiData.bOppList[ubTargetID] == SEEN_CURRENTLY || gbPublicOpplist[pSoldier->bTeam][ubTargetID] == SEEN_CURRENTLY))
	{
		// shooting at soldier
		iRealSight = SoldierToSoldierLineOfSightTest(pSoldier, MercPtrs[ubTargetID], TRUE, CALC_FROM_ALL_DIRS, ubAimPos);
		//if (gfLogCTH) DebugCTHInfo(String("shooting at soldier [%d] %s, real sight %d", ubTargetID, MercPtrs[ubTargetID]->GetNameS().c_str(), iRealSight));
	}
	else
	{
		// shooting at tile
		iRealSight = SoldierTo3DLocationLineOfSightTest(pSoldier, sGridNo, pSoldier->bTargetLevel, pSoldier->bTargetCubeLevel, TRUE, CALC_FROM_ALL_DIRS);
		//if (gfLogCTH) DebugCTHInfo(String("shooting at tile, real sight %d", iRealSight));
	}

	if (ubTargetID != NOBODY)	// && (pSoldier->aiData.bOppList[ubTargetID] == SEEN_CURRENTLY || gbPublicOpplist[pSoldier->bTeam][ubTargetID] == SEEN_CURRENTLY))
	{
		// shooting at soldier
		iSightRange = SoldierToSoldierLineOfSightTest(pSoldier, MercPtrs[ubTargetID], TRUE, NO_DISTANCE_LIMIT, ubAimPos, false);
		//if (gfLogCTH) DebugCTHInfo(String("shooting at soldier, sight range %d", iSightRange));
	}

	if (iSightRange == 0)
	{
		// didn't do a bodypart-based test or can't see specific body part aimed at
		iSightRange = SoldierTo3DLocationLineOfSightTest(pSoldier, sGridNo, pSoldier->bTargetLevel, pSoldier->bTargetCubeLevel, TRUE, NO_DISTANCE_LIMIT, false);
		//if (gfLogCTH) DebugCTHInfo(String("shooting at tile or can't see bodypart, check sight to location %d", iSightRange));
	}

	// determine if sight is blocked
	if (iSightRange == 0)
	{
		fSightBlocked = TRUE;
		fCantSeeTarget = TRUE;
	}
	else if (iRealSight == 0)
	{
		fCantSeeTarget = TRUE;
	}

	if (ubTargetID != NOBODY &&
		fCantSeeTarget &&
		gbPublicOpplist[pSoldier->bTeam][ubTargetID] == SEEN_CURRENTLY)
	{
		fAssistedShot = TRUE;
		//if (gfLogCTH) DebugCTHInfo(String("assisted shot"));
	}

	//DebugCTHInfo(String("CalcDeviationForUnvisibleTarget: %d [soldier], %d [gridNo], %d [targetID], %d [aimPos], %d [sightBlocked], %d [cantSee]",
	//	pSoldier->sGridNo, sGridNo, ubTargetID, ubAimPos, fSightBlocked, fCantSeeTarget
	//));

	// INVISIBLE TARGET
	if (fSightBlocked)
	{
		return fabs(gGameCTHConstants.BASE_TARGET_INVISIBLE) / 10;
	}
	else if (fCantSeeTarget)
	{
		return fabs(gGameCTHConstants.AIM_TARGET_INVISIBLE) / 10;
	}

	return 0;
}

// коэффициент увеличения отклонения пули из-за волнения стрелка при стрельбе на небольшие дистанции
//float AimSoldierTrepidationCoef(SOLDIERTYPE* pSoldier, float distance, float baseStance, float readyTime, float scopemagfactor, BOOLEAN weaponNoButt)
//{
//	if (!pSoldier)
//		return 1;
//
//	if (distance < 2.5f)
//		distance = 2.5f;
//
//	float baseTrepidation = (baseStance + (weaponNoButt ? 0 : 1)) * 10 / distance;
//	float readyTimeCoef = 1;
//	if (readyTime > 0)
//		readyTimeCoef += baseStance * readyTime * sqrt(scopemagfactor) / (5 + distance);
//		//readyTimeCoef += baseStance * readyTime * sqrt(scopemagfactor) / (readyTime + distance);
//
//	float numerator = 10;
//	float denominator = max(1, 5 + EffectiveExpLevel(pSoldier, TRUE));
//
//	INT8 bMorale = pSoldier->aiData.bMorale;
//	if (bMorale > 60)
//	{
//		numerator -= 1;
//		if (bMorale > 80)
//			numerator -= 2;
//	}
//	else if (bMorale <= 40)
//	{
//		numerator += 10;
//		if (bMorale <= 20)
//			numerator += 20;
//	}
//
//	float trepidation = baseTrepidation * readyTimeCoef * numerator / denominator;
//
//	if (gfLogCTH)
//	{
//		DebugCTHInfo(String("trepidation: %.2f = %.2f [baseTrepidation] * %.2f [readyTimeCoef] * %.0f [numerator] / %.2f [denominator], readyTime: %.1f",
//			trepidation, baseTrepidation, readyTimeCoef, numerator, denominator, readyTime
//		));
//	}
//
//	return trepidation;
//}

// не используется
// отклонение пули в отрицательных процентах
//float AimWeaponConditionModifier(OBJECTTYPE* pWeapon)
//{
//	// WEAPON CONDITION
//	INT16 weaponStatus = (*pWeapon)[0]->data.objectStatus;
//	if (weaponStatus < 80)
//	{
//		return gGameCTHConstants.AIM_GUN_CONDITION * (80 - weaponStatus);
//	}
//
//	return 0;
//}

// отклонение пули в отрицательных процентах
float AimSoldierConditionModifier(SOLDIERTYPE* pSoldier)
{
	if (!pSoldier)
		return 0;

	FLOAT fAimModifier = 0;

	// MORALE
	INT8 bMorale = pSoldier->aiData.bMorale;
	if (bMorale > 60)
	{
		fAimModifier += gGameCTHConstants.AIM_HIGH_MORALE * (bMorale - 60) / 8;
	}
	else if (bMorale <= 40)
	{
		fAimModifier += gGameCTHConstants.AIM_LOW_MORALE * (50 - bMorale);

		if (bMorale <= 20)
			fAimModifier += gGameCTHConstants.AIM_LOW_MORALE * (50 - bMorale) * 2;
	}

	// Flugente: drugs can temporarily cause a merc to go psycho
	if (pSoldier->ubProfile != NO_PROFILE && (gMercProfiles[pSoldier->ubProfile].bDisability == PSYCHO || MercUnderTheInfluence(pSoldier, DRUG_TYPE_PSYCHO)))
	{
		fAimModifier += gGameCTHConstants.AIM_PSYCHO;
	}

	// INJURY
	if (pSoldier->stats.bLife < pSoldier->stats.bLifeMax)
	{
		// Bleeding damage is used as a percentage off the Max Life, giving a penalty of up to BASE_INJURY.
		fAimModifier += (pSoldier->bBleeding * gGameCTHConstants.AIM_INJURY) / pSoldier->stats.bLifeMax;

		// Bandage damage is used similarly, but is only 1/3 as bad.
		INT8 bBandaged = pSoldier->stats.bLifeMax - pSoldier->stats.bLife - pSoldier->bBleeding;
		fAimModifier += ((bBandaged * gGameCTHConstants.AIM_INJURY) / pSoldier->stats.bLifeMax) / 3;
	}

	// FATIGUE
	fAimModifier += (gGameCTHConstants.AIM_FATIGUE * (100 - pSoldier->bBreath)) / 100;

	// DRUNKNESS
	INT8 iDrunkness = GetDrunkLevel(pSoldier);
	if (iDrunkness > 0)
	{
		if (pSoldier->HasBackgroundFlag(BACKGROUND_RUSSIAN_VODKA))
		{
			if (iDrunkness != HUNGOVER)
				fAimModifier += gGameCTHConstants.AIM_DRUNK[iDrunkness - 1];
			else
				fAimModifier += gGameCTHConstants.AIM_DRUNK[iDrunkness - 1];
		}
		else
		{
			fAimModifier += gGameCTHConstants.AIM_DRUNK[iDrunkness - 1];
		}
	}

	// GASSED
	if (pSoldier->IsGassed())
	{
		fAimModifier += gGameCTHConstants.AIM_GASSED;
	}

	// BEING BANDAGED
	if (pSoldier->ubServiceCount > 0)
	{
		fAimModifier += gGameCTHConstants.AIM_BEING_BANDAGED;
	}

	// SHOCK (SHOOTER)
	UINT8 shockPercent = pSoldier->ShockLevelPercent();
	if (shockPercent > 0)
	{
		fAimModifier += (gGameCTHConstants.AIM_SHOCK * shockPercent / 100);
	}

	return fAimModifier;
}

// мандраж даёт дополнительное отклонение на ближних дистанциях
float CalcSoldierTrepidationDeviation(SOLDIERTYPE* pSoldier, OBJECTTYPE* pWeapon, float distance)
{
	if (!pSoldier || !pWeapon)
		return 0;

	UINT8 soldierHeight = pSoldier->AnimEndHeight();
	BOOLEAN weaponNoButt = WeaponNoButt(pWeapon->usItem);
	float scopemagfactor = GetScopemagfactor(pSoldier, pWeapon);
	bool useAltWeaponHold = pSoldier->bScopeMode == USE_ALT_WEAPON_HOLD;

	float readyTime = GetWeaponReadyTime(pWeapon, pSoldier);

	float bulkinessPenalty = GetPenaltyForWeaponBulkiness(pWeapon, pSoldier, readyTime);
	if (bulkinessPenalty > 0)
	{
		readyTime += bulkinessPenalty;
	}

	INT16 bipodBonus = 0;
	if (soldierHeight == ANIM_PRONE)
	{
		OBJECTTYPE* pBipod = FindAttachmentByAttachmentClass(pWeapon, AC_BIPOD, 0);
		if (pBipod && Item[pBipod->usItem].bipod > 0)
			bipodBonus = Item[pBipod->usItem].bipod;
	}

	float baseStance = 1;
	switch (soldierHeight)
	{
	case ANIM_STAND:
		baseStance = gGameCTHConstants.BASE_STANDING_STANCE;
		break;

	case ANIM_CROUCH:
		baseStance = gGameCTHConstants.BASE_CROUCHING_STANCE;
		break;

	case ANIM_PRONE:
		baseStance = gGameCTHConstants.BASE_PRONE_STANCE;
		break;
	}

	float readyTimeCoef = baseStance + 1 + (useAltWeaponHold ? 0 : sqrt(scopemagfactor)) + bipodBonus / 5.0f;
	float baseTrepidation = (35 + (weaponNoButt ? 15 : 15) + readyTime * readyTimeCoef) / (10 + distance * 1.6f);

	float numerator = 10;
	float denominator = max(1, 5 + EffectiveExpLevel(pSoldier, TRUE));

	INT8 bMorale = pSoldier->aiData.bMorale;
	if (bMorale > 60)
	{
		numerator -= 1;
		if (bMorale > 80)
			numerator -= 1; // 2;
	}
	else if (bMorale <= 40)
	{
		numerator += 5;
		if (bMorale <= 20)
			numerator += 10;
	}

	float soldierConditionModifier = AimSoldierConditionModifier(pSoldier);
	float trepidation = (baseTrepidation * numerator / denominator * (100 - soldierConditionModifier) / 100 - 1.5f) * 0.5f;

	if (gfLogCTH)
	{
		DebugCTHInfo(String("trepidation: %.2f = (%.2f [baseTrepidation] * %.0f [numerator] / %.0f [denominator] * %.2f [condition] - 1.5) * 0.5f, %d + %.1f [readyTimeCoef] * %.1f [readyTime]",
			trepidation, baseTrepidation, numerator, denominator, (100 - soldierConditionModifier) / 100, 35 + (weaponNoButt ? 0 : 1) * 15, readyTimeCoef, readyTime
		));
	}
	if (trepidation < 0)
		trepidation = 0;

	return trepidation;
}

// undying шок даёт дополнительное отклонение
float CalcSoldierShockDeviation(SOLDIERTYPE* pSoldier)
{
	UINT8 shockPercent = pSoldier->ShockLevelPercent();

	INT8 expLevel = EffectiveExpLevel(pSoldier, TRUE);

	// переводим в дециметры
	float maxShockDeviation = abs(gGameCTHConstants.BASE_SHOCK) / 10;
	if (pSoldier->InShock())
		maxShockDeviation *= 2;
	return maxShockDeviation * shockPercent / 100 * 10 / (10 + expLevel);
}

//float CalcSoldierWoundShockDeviation(SOLDIERTYPE* pSoldier)
//{
//	UINT8 shockWound = pSoldier->aiData.bWoundShock;
//
//	INT8 expLevel = EffectiveExpLevel(pSoldier, TRUE);
//
//	return shockWound / (10.0f + expLevel);
//}

INT32 SniperAimingModifier(SOLDIERTYPE* pSoldier, OBJECTTYPE* pWeapon, INT16 ubAimTime)
{
	if (ubAimTime == 0)
		return 0;

	if (pSoldier->bDoBurst == 0 || pSoldier->bDoAutofire == 0)
		return 0;

	UINT8 weaponType = Weapon[Item[pWeapon->usItem].ubClassIndex].ubWeaponType;

	UINT16 sniperModifier = 0;
	// undying Этот перк убран, как противоречащий перку ускоряющему прицеливание
	if ((pSoldier->bDoBurst == 0 && pSoldier->bDoAutofire == 0) && (weaponType == GUN_PISTOL || weaponType == GUN_M_PISTOL))
	{
		UINT8 numSkill = NUM_SKILL_TRAITS(pSoldier, GUNSLINGER_NT);

		if (numSkill > 0)
			sniperModifier += ubAimTime * numSkill * gSkillTraitValues.ubGSAimingBonusPerClick;
	}

	if (weaponType == GUN_RIFLE || weaponType == GUN_SN_RIFLE)
	{
		UINT8 numSkill = NUM_SKILL_TRAITS(pSoldier, SNIPER_NT);

		if (numSkill > 0 && ubAimTime > gSkillTraitValues.ubSNAimingBonusFromNumClicks)
			sniperModifier += (ubAimTime - gSkillTraitValues.ubSNAimingBonusFromNumClicks) * numSkill * gSkillTraitValues.ubSNAimingBonusPerClick;
	}

	return sniperModifier;
}

// undying: Рассчитываем коэффициент к отклонению при стрельбе из пистолета одной или двумя руками
float AimPistolDeviationKoef(SOLDIERTYPE* pSoldier, OBJECTTYPE* pWeapon, FLOAT bulkinessPenalty, BOOLEAN isWeaponMounted, BOOLEAN useAltWeaponHold)
{
	bool twoGuns = false;
	float aimKoef = 1.0f;
	if (!Item[pWeapon->usItem].twohanded && pSoldier->inv[SECONDHANDPOS].exists() != false)
	{
		twoGuns = pSoldier->IsValidSecondHandShot();
		if (twoGuns)
		{
			// Penalty for shooting two pistols.
			aimKoef = gGameCTHConstants.AIM_TWO_GUNS; // 2.0
		}
		else
		{
			// Penalty for shooting a pistol with just one hand
			aimKoef = gGameCTHConstants.AIM_ONE_HANDED; // 1.5
		}
	}
	//else
	//{
	//	// выстрел навскидку выполняется одной рукой
	//	if (useAltWeaponHold)
	//	{
	//		aimKoef = gGameCTHConstants.AIM_ONE_HANDED;
	//	}
	//}

	if (aimKoef > 1)
	{
		if (gGameOptions.fNewTraitSystem && HAS_SKILL_TRAIT(pSoldier, AMBIDEXTROUS_NT))
		{
			aimKoef = 1 + (aimKoef - 1) * (100 - gSkillTraitValues.ubAMPenaltyDoubleReduction) / 100;
		}
	}

	float baseKoef = 1.25f;
	if (!isWeaponMounted || useAltWeaponHold)
	{
		baseKoef = gGameCTHConstants.BASE_ONE_HANDED; // 1.5

		// undying ковбой и так имеет бонус к точности пистолетов
		//if (Weapon[pWeapon->usItem].ubWeaponType == GUN_PISTOL || Weapon[pWeapon->usItem].ubWeaponType == GUN_M_PISTOL)
		//{
		//	UINT8 gunslingerNumTraits = NUM_SKILL_TRAITS(pSoldier, GUNSLINGER_NT);

		//	if (gunslingerNumTraits > 0 && gGameCTHConstants.BASE_ONE_HANDED > 1)
		//		baseKoef = 1 + (gGameCTHConstants.BASE_ONE_HANDED - 1) * (100 - 25 * gunslingerNumTraits) / 100;
		//}
	}

	// домножаем на коэффициент, так как точность одноручного оружия отражает стрельбу стоя без упора, а у двуручного лежа с упора
	float oneHandCoef = Weapon[pWeapon->usItem].ubWeaponType == GUN_SHOTGUN ? 2.67f : 2.0f;
	float pistolKoef = oneHandCoef * aimKoef * baseKoef * (1 + bulkinessPenalty / 2);

	if (gfLogCTH)
	{
		DebugCTHInfo(String("pistolKoef: %.2f = %.2f * %.2f [aim] * %.2f [base] * (1 + %.2f [bulkiness] / 2)",
			pistolKoef, oneHandCoef, aimKoef, baseKoef, bulkinessPenalty
		));
	}

	return __max(1, pistolKoef);
}

FLOAT GetPenaltyForWeaponBulkiness(OBJECTTYPE* pWeapon, SOLDIERTYPE* pSoldier, float weaponReadyTime)
{
	if (!pSoldier)
		return 0;

	INT8 bStrength = EffectiveStrength(pSoldier, false);

	UINT8 bodybuildingNumTraits = NUM_SKILL_TRAITS(pSoldier, BODYBUILDING_NT);
	if (bodybuildingNumTraits > 0)
	{
		bStrength += gSkillTraitValues.ubBBWeaponBulkinessBonus * bodybuildingNumTraits;
	}

	//if (!(Item[pWeapon->usItem].twohanded))
	if (WeaponNoButt(pWeapon->usItem))
	{
		float permissibleBulkiness = bStrength / 25.0f;

		//if (Item[pWeapon->usItem].twohanded || (pSoldier->inv[SECONDHANDPOS].exists() == false && pSoldier->bScopeMode != USE_ALT_WEAPON_HOLD))
		//	weaponReadyTime /= 1.5f;

		if (Item[pWeapon->usItem].twohanded)
			weaponReadyTime /= 2.0f;
		else if (pSoldier->inv[SECONDHANDPOS].exists() == false && pSoldier->bScopeMode != USE_ALT_WEAPON_HOLD)
			weaponReadyTime /= 1.5f;

		if (permissibleBulkiness >= weaponReadyTime)
			return 0;

		return weaponReadyTime - permissibleBulkiness;
	}
	else
	{
		float permissibleReadyTime = bStrength * 0.25f;

		if (permissibleReadyTime >= weaponReadyTime)
			return 0;

		return weaponReadyTime - permissibleReadyTime;
	}

}

//float GetRealHandling(OBJECTTYPE* pWeapon, UINT8 soldierHeight)
//{
//	UINT8 soldierStance = GetStanceModifierRef(soldierHeight);
//
//	UINT8 baseHandling = Weapon[Item[pWeapon->usItem].uiIndex].ubHandling;
//
//	float handling = baseHandling;
//
//	INT32 handlingModifier = GetItemModifier(pWeapon, soldierStance, ITEMMODIFIER_PERCENTHANDLING);
//
//	for (attachmentList::iterator iter = (*pWeapon)[0]->attachments.begin(); iter != (*pWeapon)[0]->attachments.end(); ++iter)
//	{
//		float attachHandling = Item[iter->usItem].ubWeight / 5.0f;
//		UINT32 attachmentClass = Item[iter->usItem].attachmentclass;
//
//		// hack если навеска не прицел и не передняя рукоятка, то удваиваем, так как другие навески далеки от центра тяжести
//		if (!IsAttachmentClass(iter->usItem, AC_LASER) && !IsAttachmentClass(iter->usItem, AC_SIGHT) && !IsAttachmentClass(iter->usItem, AC_SCOPE)
//			&& !IsAttachmentClass(iter->usItem, AC_FOREGRIP))
//		{
//			attachHandling *= 2;
//		}
//
//		//if (gfLogCTH)
//		//	DebugCTHInfo(String("baseHandling: %.2f, attachHandling: %.2f, handlingModifier: %d, attachModifier: %d", handling, attachHandling, handlingModifier, GetItemModifier((&(*iter)), soldierStance, ITEMMODIFIER_PERCENTHANDLING)));
//
//		handling += attachHandling;
//		handlingModifier += GetItemModifier((&(*iter)), soldierStance, ITEMMODIFIER_PERCENTHANDLING);
//	}
//
//	handling *= max(0, 100 + handlingModifier) / 100.0f;
//
//	if (gfLogCTH)
//	{
//		DebugCTHInfo(String("handling: %.2f, baseHandling: %.2f, handlingModifier: %d , soldierStance: %d", handling, baseHandling, handlingModifier, soldierStance));
//	}
//
//	return handling;
//}

float GetWeaponHandling(OBJECTTYPE* pWeapon, UINT8 soldierHeight)
{
	UINT8 baseHandling = Weapon[Item[pWeapon->usItem].uiIndex].ubHandling;

	UINT8 soldierStance = GetStanceModifierRef(soldierHeight);

	float handling = baseHandling;

	INT32 handlingModifier = 100 + GetItemModifier(pWeapon, soldierStance, ITEMMODIFIER_PERCENTHANDLING);

	for (attachmentList::iterator iter = (*pWeapon)[0]->attachments.begin(); iter != (*pWeapon)[0]->attachments.end(); ++iter)
	{
		if (iter->exists())
		{
			UINT32 attachmentClass = Item[iter->usItem].attachmentclass;

			// Сошки, подствольники и штык-ножи ухудшают управляемость оружия
			if (IsAttachmentClass(iter->usItem, AC_BIPOD))
			{
				if (IsAttachmentClass(iter->usItem, AC_FOREGRIP))
					handling += Item[iter->usItem].ubWeight * 1.5f / 5.0f;
				else
					handling += Item[iter->usItem].ubWeight * 2 / 5.0f;
			}
			else if (IsAttachmentClass(iter->usItem, AC_UNDERBARREL))
			{
				handling += Item[iter->usItem].ubWeight / 5.0f;
			}
			else if (IsAttachmentClass(iter->usItem, AC_MUZZLE))
			{
				if (Item[iter->usItem].usItemClass & IC_BLADE)
					handling += Item[iter->usItem].ubWeight / 5.0f;
			}

			INT32 percentHandling = GetItemModifier((&(*iter)), soldierStance, ITEMMODIFIER_PERCENTHANDLING);
			if (percentHandling != 0)
				handlingModifier = handlingModifier * (100 + percentHandling) / 100;
		}
	}

	handling *=  max(0, handlingModifier) / 100.0f;

	INT16 ammoHandlingModifier = Item[(*pWeapon)[0]->data.gun.usGunAmmoItem].percenthandlingmodifier[soldierStance];
	if (ammoHandlingModifier != 0)
		handling *= max(0, 100 + ammoHandlingModifier) / 100.0f;

	if (gfLogCTH)
	{
		DebugCTHInfo(String("handling: %.2f, baseHandling: %d, handlingModifier: %d, ammoModifier: %d, soldierStance: %d",
			handling, baseHandling, handlingModifier, ammoHandlingModifier, soldierStance
		));
	}

	return handling;
}

UINT16 GetRealReadyTime(OBJECTTYPE* pWeapon, SOLDIERTYPE* pSoldier)
{
	// hack вычитаем, чтобы 0.5 округлялись вниз
	return (UINT16)round(GetFloatRealReadyTime(pWeapon, pSoldier) - 0.01f);
}

FLOAT GetFloatRealReadyTime(OBJECTTYPE* pWeapon, SOLDIERTYPE* pSoldier)
{
	float readyTime = GetWeaponReadyTime(pWeapon, pSoldier);
	if (pSoldier)
	{
		//float handling = GetWeaponHandling(pWeapon, pSoldier->AnimEndHeight());

		float bulkinessPenalty = GetPenaltyForWeaponBulkiness(pWeapon, pSoldier, readyTime);
		readyTime += bulkinessPenalty;
	}

	return readyTime;
}

FLOAT GetWeaponReadyTime(OBJECTTYPE* pWeapon, SOLDIERTYPE* pSoldier)
{
	float readyTime; // = Weapon[Item[pWeapon->usItem].uiIndex].ubReadyTime;

	UINT16 weight = pWeapon->GetWeightOfObjectInStack(0);
	//if (WeaponNoButt(pWeapon->usItem))
	if (!(Item[pWeapon->usItem].twohanded))
	{
		//readyTime = Weapon[Item[pWeapon->usItem].uiIndex].ubReadyTime / 2.0f;
		readyTime = 3 * sqrt(weight / 12.0f);
	}
	else
	{
		readyTime = (WeaponNoButt(pWeapon->usItem) ? 9 : 12) * sqrt(weight / 36.0f);
	}

	INT16 percentReadyTime = 100 - Item[pWeapon->usItem].percentreadytimeapreduction;

	for (attachmentList::iterator iter = (*pWeapon)[0]->attachments.begin(); iter != (*pWeapon)[0]->attachments.end(); ++iter)
	{
		if (iter->exists())
		{
			UINT32 attachmentClass = Item[iter->usItem].attachmentclass;

			if (Item[iter->usItem].percentreadytimeapreduction != 0)
				percentReadyTime = percentReadyTime * (100 - BonusReduce(Item[iter->usItem].percentreadytimeapreduction, (*iter)[0]->data.objectStatus)) / 100;
				//percentReadyTime = percentReadyTime * (100 - Item[iter->usItem].percentreadytimeapreduction) / 100;

			float readyTimeCoef = 0;
			// навеска на ствол или под ствол влияет сильнее, так как такая навеска далека от центра тяжести
			if (IsAttachmentClass(iter->usItem, AC_MUZZLE))
			{
				readyTimeCoef = 2;
			}
			else if (IsAttachmentClass(iter->usItem, AC_UNDERBARREL))
			{
				readyTimeCoef = 1;
			}
			else if (IsAttachmentClass(iter->usItem, AC_BIPOD))
			{
				// разложенная сошка добавляет намного больше громоздкости, чем другой обвес
				readyTimeCoef = 5;
				// гриппод намного легче, чем сошка, не нужно дополнительно уменьшать его громоздкость
				//if (IsAttachmentClass(iter->usItem, AC_FOREGRIP))
				//	readyTimeCoef = 3;
				//else
				//	readyTimeCoef = 4;
			}

			readyTime += Item[iter->usItem].ubWeight * readyTimeCoef / 10.0f;
		}
	}

	readyTime = readyTime * max(0, percentReadyTime) / 100;

	if (readyTime > 20)
		readyTime = 20 + pow(readyTime - 20, 0.8f);

	if (pSoldier)
	{
		if ((Weapon[pWeapon->usItem].ubWeaponType == GUN_PISTOL || Weapon[pWeapon->usItem].ubWeaponType == GUN_M_PISTOL) && HAS_SKILL_TRAIT(pSoldier, GUNSLINGER_NT) && (gGameOptions.fNewTraitSystem))
		{
			readyTime = readyTime * (100 - gSkillTraitValues.ubGSPercentReadyPistolsReduction * NUM_SKILL_TRAITS(pSoldier, GUNSLINGER_NT)) / 100;
		}
		else if (Weapon[Item[pWeapon->usItem].uiIndex].ubWeaponType == GUN_LMG && HAS_SKILL_TRAIT(pSoldier, AUTO_WEAPONS_NT) && (gGameOptions.fNewTraitSystem))
		{
			readyTime = readyTime * (100 - gSkillTraitValues.ubAWPercentReadyLMGReduction * NUM_SKILL_TRAITS(pSoldier, AUTO_WEAPONS_NT)) / 100;
		}
		else if (Weapon[Item[pWeapon->usItem].uiIndex].ubWeaponType == GUN_SHOTGUN && HAS_SKILL_TRAIT(pSoldier, RANGER_NT) && (gGameOptions.fNewTraitSystem))
		{
			readyTime = readyTime * (100 - gSkillTraitValues.ubRAFiringSpeedBonusShotguns * NUM_SKILL_TRAITS(pSoldier, RANGER_NT)) / 100;
		}
	}

	//if (gfLogCTH)
	//	DebugCTHInfo(String("ReadyTime: %.1f, %d", readyTime, percentReadyTime));

	//if (pSoldier)
	//{
	//	if ((Weapon[pWeapon->usItem].ubWeaponType == GUN_PISTOL || Weapon[pWeapon->usItem].ubWeaponType == GUN_M_PISTOL) && HAS_SKILL_TRAIT(pSoldier, GUNSLINGER_NT) && (gGameOptions.fNewTraitSystem))
	//	{
	//		percentReadyTime = percentReadyTime * (100 - gSkillTraitValues.ubGSPercentReadyPistolsReduction * NUM_SKILL_TRAITS(pSoldier, GUNSLINGER_NT)) / 100;
	//	}
	//	else if (Weapon[Item[pWeapon->usItem].uiIndex].ubWeaponType == GUN_LMG && HAS_SKILL_TRAIT(pSoldier, AUTO_WEAPONS_NT) && (gGameOptions.fNewTraitSystem))
	//	{
	//		percentReadyTime = percentReadyTime * (100 - gSkillTraitValues.ubAWPercentReadyLMGReduction * NUM_SKILL_TRAITS(pSoldier, AUTO_WEAPONS_NT)) / 100;
	//	}
	//	else if (Weapon[Item[pWeapon->usItem].uiIndex].ubWeaponType == GUN_SHOTGUN && HAS_SKILL_TRAIT(pSoldier, RANGER_NT) && (gGameOptions.fNewTraitSystem))
	//	{
	//		percentReadyTime = percentReadyTime * (100 - gSkillTraitValues.ubRAFiringSpeedBonusShotguns * NUM_SKILL_TRAITS(pSoldier, RANGER_NT)) / 100;
	//	}
	//}

	//readyTime = readyTime * max(0, percentReadyTime) / 100;

	//if (gfLogCTH)
	//	DebugCTHInfo(String("ReadyTime2: %.1f, %d", readyTime, percentReadyTime));

	return readyTime;
}

INT16 GetStanceRecoilModifier(OBJECTTYPE* pWeapon, UINT8 soldierHeight)
{
	UINT8 ubRef = GetStanceModifierRef(soldierHeight);

	INT16 stanceRecoilModifier = (100 + GetPercentRecoilModifier(pWeapon));

	INT16 iModifier = GetItemModifier(pWeapon, ubRef, ITEMMODIFIER_COUNTERFORCEMAX);
	if (iModifier != 0)
		stanceRecoilModifier = stanceRecoilModifier * (100 - iModifier) / 100;

	for (attachmentList::iterator iter = (*pWeapon)[0]->attachments.begin(); iter != (*pWeapon)[0]->attachments.end(); ++iter)
	{
		if (iter->exists())
		{
			iModifier = GetItemModifier((&(*iter)), ubRef, ITEMMODIFIER_COUNTERFORCEMAX);
			if (iModifier != 0)
				stanceRecoilModifier = stanceRecoilModifier * (100 - iModifier) / 100;
		}
	}

	return max(-100, stanceRecoilModifier - 100);
}

INT32 GetSoldierWeaponAndArmorsModifier(SOLDIERTYPE* pSoldier, OBJECTTYPE* pWeapon, UINT8 soldierHeight, UINT8 usType)
{
	INT32 modifier = 0;
	modifier += GetObjectModifier(pSoldier, pWeapon, soldierHeight, usType);

	if (pSoldier)
	{
		modifier += GetObjectModifier(pSoldier, &(pSoldier->inv[HELMETPOS]), soldierHeight, usType);
		modifier += GetObjectModifier(pSoldier, &(pSoldier->inv[VESTPOS]), soldierHeight, usType);
		modifier += GetObjectModifier(pSoldier, &(pSoldier->inv[LEGPOS]), soldierHeight, usType);
	}

	return max(-100, modifier);
}

INT16 GetMountedStability(OBJECTTYPE* pWeapon, BOOLEAN isWeaponMounted, UINT8 soldierHeight)
{
	if (soldierHeight == ANIM_PRONE)
	{
		OBJECTTYPE* pBipod = FindAttachmentByAttachmentClass(pWeapon, AC_BIPOD, 0);
		if (pBipod && Item[pBipod->usItem].bipod > 0)
			return BonusReduce(Item[pBipod->usItem].bipod, (*pBipod)[0]->data.objectStatus);
	}

	if (isWeaponMounted)
		return 5;

	return 0;
}

float GetScopemagfactor(SOLDIERTYPE* pSoldier, OBJECTTYPE* pWeapon)
{
	std::map<INT8, OBJECTTYPE*> ObjList;
	GetScopeLists(pSoldier, pWeapon, ObjList);

	INT8 scopeMode = pSoldier ? pSoldier->bScopeMode : USE_BEST_SCOPE;
	return ObjList[scopeMode] != NULL ? max(1.0f, Item[ObjList[scopeMode]->usItem].scopemagfactor) : 1;
}

float GetScopeEffectiveness(SOLDIERTYPE* pSoldier)
{
	int sniperNumSkill = 0;
	int rangerNumSkill = 0;
	INT8 bMarksmanship = 80;

	if (pSoldier)
	{
		sniperNumSkill = NUM_SKILL_TRAITS(pSoldier, SNIPER_NT);
		rangerNumSkill = NUM_SKILL_TRAITS(pSoldier, RANGER_NT);
		bMarksmanship = EffectiveMarksmanship(pSoldier);
	}

	INT8 scopeMarksmanship = bMarksmanship * bMarksmanship / 100;

	if (sniperNumSkill > 1)
	{
		if (scopeMarksmanship < gGameCTHConstants.SCOPE_EFFECTIVENESS_MINIMUM_SNIPER)
			scopeMarksmanship = gGameCTHConstants.SCOPE_EFFECTIVENESS_MINIMUM_SNIPER;
	}
	else if (sniperNumSkill > 0 || rangerNumSkill > 1)
	{
		if (scopeMarksmanship < gGameCTHConstants.SCOPE_EFFECTIVENESS_MINIMUM_MARKSMAN)
			scopeMarksmanship = gGameCTHConstants.SCOPE_EFFECTIVENESS_MINIMUM_MARKSMAN;
	}
	else if (rangerNumSkill > 0)
	{
		if (scopeMarksmanship < gGameCTHConstants.SCOPE_EFFECTIVENESS_MINIMUM_RANGER)
			scopeMarksmanship = gGameCTHConstants.SCOPE_EFFECTIVENESS_MINIMUM_RANGER;
	}

	return scopeMarksmanship / 100.0f;
}

float GetRealScopeCoef(SOLDIERTYPE* pSoldier, OBJECTTYPE* pWeapon, UINT8 darknessOfTarget)
{
	std::map<INT8, OBJECTTYPE*> ObjList;
	GetScopeLists(pSoldier, pWeapon, ObjList);

	INT8 scopeMode = pSoldier ? pSoldier->bScopeMode : USE_BEST_SCOPE;
	if (ObjList[scopeMode] == NULL)
		return 1;

	float scopemagfactor = Item[ObjList[scopeMode]->usItem].scopemagfactor;

	if (scopemagfactor <= 1.0f)
		return 1.0f;

	float scopeCoef = sqrt(scopemagfactor);

	scopeCoef = 1 + BonusReduceMoreFloat(scopeCoef - 1, (*ObjList[scopeMode])[0]->data.objectStatus);

	float scopeEffectiveness = GetScopeEffectiveness(pSoldier);

	scopeCoef = 1 + (scopeCoef - 1) * scopeEffectiveness;

	//int sniperNumSkill = 0;
	//bool isRanger = false;
	//INT8 bMarksmanship = 80;

	//if (pSoldier)
	//{
	//	sniperNumSkill = NUM_SKILL_TRAITS(pSoldier, SNIPER_NT);
	//	isRanger = HAS_SKILL_TRAIT(pSoldier, RANGER_NT);
	//	bMarksmanship = EffectiveMarksmanship(pSoldier);
	//}

	//if (scopeCoef > 1.0f)
	//{
	//	INT8 scopeMarksmanship = bMarksmanship * bMarksmanship / 100;

	//	if (sniperNumSkill > 1)
	//	{
	//		if (scopeMarksmanship < gGameCTHConstants.SCOPE_EFFECTIVENESS_MINIMUM_SNIPER)
	//			scopeMarksmanship = gGameCTHConstants.SCOPE_EFFECTIVENESS_MINIMUM_SNIPER;
	//	}
	//	else if (sniperNumSkill > 0)
	//	{
	//		if (scopeMarksmanship < gGameCTHConstants.SCOPE_EFFECTIVENESS_MINIMUM_MARKSMAN)
	//			scopeMarksmanship = gGameCTHConstants.SCOPE_EFFECTIVENESS_MINIMUM_MARKSMAN;
	//	}
	//	else if (isRanger)
	//	{
	//		if (scopeMarksmanship < gGameCTHConstants.SCOPE_EFFECTIVENESS_MINIMUM_RANGER)
	//			scopeMarksmanship = gGameCTHConstants.SCOPE_EFFECTIVENESS_MINIMUM_RANGER;
	//	}

	//	scopeCoef = 1 + (scopeCoef - 1) * scopeMarksmanship / 100;
	//}

	if (darknessOfTarget <= 50)
		return scopeCoef;

	// ночные прицелы дают полный бонус к прицеливанию в темноте
	if (Item[ObjList[scopeMode]->usItem].nightvisionrangebonus > 0)
		return scopeCoef;

	return 1.0f + (scopeCoef - 1.0f) * (100 - darknessOfTarget) / 50;
}

UINT16 CalcMistfireBulletCount(SOLDIERTYPE* pSoldier, OBJECTTYPE* pWeapon, UINT8 bDoAutofire)
{
	INT8 bExperience = EffectiveExpLevel(pSoldier, TRUE);
	INT8 bAgility = EffectiveAgility(pSoldier, FALSE);
	INT8 bMarksmanship =  EffectiveMarksmanship(pSoldier);

	float multiplierModifier = bAgility * bMarksmanship / 100.0f * (1 + bExperience / 10.0f);
	UINT8 autoWeaponsNumTraits = NUM_SKILL_TRAITS(pSoldier, AUTO_WEAPONS_NT);
	if (autoWeaponsNumTraits > 0)
		multiplierModifier += gSkillTraitValues.ubAWUnwantedBulletsReduction * 10 * autoWeaponsNumTraits;

	float divisorModifier = 100 - AimSoldierConditionModifier(pSoldier);
	if (bDoAutofire > 2)
		divisorModifier += 20 * (bDoAutofire - 2);

	// hack в качестве эталонного значения используем скорострельность AK-74
	multiplierModifier *= max(1, Weapon[14].bAutofireShotsPerFiveAP);

	divisorModifier *= max(1, Weapon[Item[pWeapon->usItem].uiIndex].bAutofireShotsPerFiveAP);

	float mistfire = max(0.01f, multiplierModifier / max (1, divisorModifier));

	float randomValue = abs(CalcRandomDeviation(1, PreRandom(2000)));

	//DebugCTHInfo(String("\nMistfireBulletCount: %d = %.2f [randomValue] / %.2f [mistfire] = %.2f [multiplier] / %.2f [divisor]",
	//	0, randomValue, mistfire, multiplierModifier, divisorModifier
	//));

	if (randomValue < mistfire)
		return 0;

	UINT16 mistfireBulletCount = (UINT16)(randomValue / mistfire);

	DebugCTHInfo(String("\nMistfireBulletCount: %d = %.2f [randomValue] / %.2f [mistfire] = %.2f [multiplier] / %.2f [divisor]",
		mistfireBulletCount, randomValue, mistfire, multiplierModifier, divisorModifier
	));

	return mistfireBulletCount;
}

extern BOOLEAN WeaponNoButt(UINT16 usItem)
{
	if (!(Item[usItem].twohanded))
		return true;

	return Weapon[Item[usItem].ubClassIndex].NoButt;
}

// обычная пуля или дозвуковая
UINT8 GetBulletType(OBJECTTYPE* pWeapon)
{
	if (!pWeapon)
		return 0;

	if (Item[(*pWeapon)[0]->data.gun.usGunAmmoItem].percentnoisereduction > 0)
		return 1;

	return 0;
}

INT16 GetEffectiveLaserRange(OBJECTTYPE* pWeapon, UINT8 ubLightLevel, UINT16& laserItemId)
{
	laserItemId = 0;
	if (!pWeapon)
	{
		return 0;
	}

	UINT8 ubDarkness = 100 * (ubLightLevel - SHADE_MAX) / (SHADE_MIN - SHADE_MAX); // percentage

	INT16 bestLaserRange = GetBestLaserRange(pWeapon, laserItemId);
	if (bestLaserRange > 0 && ubDarkness > 20)
	{
		return bestLaserRange * ubDarkness * ubDarkness / 100 / 100;
	}

	return 0;
}

FLOAT RCTHTotalArmourProtection(SOLDIERTYPE* pTarget, UINT8 ubHitLocation, FLOAT iImpact, UINT8 ubAmmoType, INT32 sOrigGridNo)
{
	UINT32 randomSeed = PreRandom(100) + 1;
	if (pTarget->IsVehicle())
	{
		INT16 bDummyStatus = 100;
		BOOLEAN dummyPlateHit = true;

		return RCTHArmourProtection(pTarget, (UINT8)pVehicleList[pTarget->bVehicleID].sArmourType, randomSeed, &bDummyStatus, iImpact, ubAmmoType, &dummyPlateHit);
	}

	INT32 iSlot;
	switch (ubHitLocation)
	{
	case AIM_SHOT_GLAND:
		// creature hit in the glands!!! no armour there!
		return(0);
	case AIM_SHOT_HEAD:
		iSlot = HELMETPOS;
		break;
	case AIM_SHOT_LEGS:
		iSlot = LEGPOS;
		break;
	case AIM_SHOT_TORSO:
	default:
		iSlot = VESTPOS;
		break;
	}

	OBJECTTYPE* pArmour = &(pTarget->inv[iSlot]);

	if (!pArmour)
		return 0;

	FLOAT totalProtection = 0;

	BOOLEAN usePlate = iSlot == VESTPOS && pTarget->AnimEndHeight() != ANIM_PRONE;
	BOOLEAN	fPlateHit = FALSE;
	if (usePlate)
	{
		for (attachmentList::iterator iter = (*pArmour)[0]->attachments.begin(); iter != (*pArmour)[0]->attachments.end(); ++iter)
		{
			if (iter->exists() && Item[iter->usItem].usItemClass == IC_ARMOUR && (*iter)[0]->data.objectStatus > 0)
			{
				totalProtection += RCTHArmourProtection(pTarget, Item[iter->usItem].ubClassIndex, randomSeed, &((*iter)[0]->data.objectStatus), iImpact, ubAmmoType, &fPlateHit);

				if ((*iter)[0]->data.objectStatus < USABLE)
				{
					// destroy plates!
					pArmour->RemoveAttachment(&(*iter));
					DirtyMercPanelInterface(pTarget, DIRTYLEVEL2);

					if (pTarget->bTeam == gbPlayerNum || pTarget->bVisible == TRUE)
					{
						// report plates destroyed!
						ScreenMsg(FONT_MCOLOR_LTYELLOW, MSG_INTERFACE, gzLateLocalizedString[61], pTarget->name);
					}
				}

				break;
			}
		}
	}

	// if the plate didn't stop the bullet...
	if (iImpact > totalProtection)
	{
		totalProtection += RCTHArmourProtection(pTarget, Item[pArmour->usItem].ubClassIndex, randomSeed, &((*pArmour)[0]->data.objectStatus), iImpact - totalProtection, ubAmmoType, &fPlateHit);
		if ((*pArmour)[0]->data.objectStatus < USABLE)
		{
			//Madd: put any attachments that someone might have added to the armour in the merc's inventory
			for (attachmentList::iterator iter = (*pArmour)[0]->attachments.begin(); iter != (*pArmour)[0]->attachments.end(); ++iter)
			{
				if (iter->exists() && !AutoPlaceObject(pTarget, &(*iter), FALSE))
				{
					// put it on the ground
					AddItemToPool(pTarget->sGridNo, &(*iter), 1, pTarget->pathing.bLevel, 0, -1);
				}
			}

			DeleteObj(pArmour);//takes care of attachments, no need to remove() or erase()
			DirtyMercPanelInterface(pTarget, DIRTYLEVEL2);
		}
	}

	// sevenfm: sound for plate hit
	if (fPlateHit)
	{
		if (FileExists("Sounds\\plate_hit.ogg"))
			PlayWeaponSound("Sounds\\plate_hit.ogg", SoundVolume(MIDVOLUME, pTarget->sGridNo), SoundDir(pTarget->sGridNo));
	}
	else
	{
		if (FileExists("Sounds\\armour_hit.ogg"))
			PlayWeaponSound("Sounds\\armour_hit.ogg", SoundVolume(MIDVOLUME, pTarget->sGridNo), SoundDir(pTarget->sGridNo));
	}

	if (gGameCTHConstants.ACTION_LOGGING)
	{
		DebugCTHInfo(String("totalProtection: %.1f, randomSeed: %d, plateHit: %d", totalProtection, randomSeed, fPlateHit));
	}

	return totalProtection;

}

FLOAT RCTHArmourProtection(SOLDIERTYPE* pTarget, UINT16 ubArmourType, UINT32 randomSeed, INT16* pbStatus, FLOAT impact, UINT8 ubAmmoType, BOOLEAN* plateHit)
{
	FLOAT iProtection = Armour[ubArmourType].ubProtection;
	INT32 iCoverage = Armour[ubArmourType].ubCoverage;

	BOOLEAN	fFlame = FALSE;
	if (AmmoTypes[ubAmmoType].ammoflag & AMMOFLAG_FLAME)
		fFlame = TRUE;

	if (fFlame)
	{
		// no protection from flame for creatures
		if (CREATURE_OR_BLOODCAT(pTarget))
			return 0;

		// no plate protection from flame
		if (Armour[ubArmourType].ubArmourClass == ARMOURCLASS_PLATE)
			return 0;

		// scale armour with coverage
		if (!pTarget->IsVehicle() && !pTarget->IsRobot())
		{
			iProtection = iProtection * iCoverage / 100;
		}
	}
	// sevenfm: for flame ammo, disable missing armour due to coverage code
	else if (!pTarget->IsRobot())
	{
		if (randomSeed > iCoverage)
			return 0;

		// check for the bullet hitting a weak spot in the armour
		if (randomSeed > iCoverage * (*pbStatus) / 100)
			iProtection /= 2;
	}

	// adjust protection of armour due to different ammo types
	iProtection = (iProtection * AmmoTypes[ubAmmoType].armourImpactReductionMultiplier / max(1, AmmoTypes[ubAmmoType].armourImpactReductionDivisor));

	// reduce armour condition
	if (AmmoTypes[ubAmmoType].acidic)
	{
		// creature spit damages armour a lot! an extra 3x for a total of 4x normal
		*pbStatus -= (INT16)(3 * (impact * Armour[ubArmourType].ubDegradePercent) / 100);

		// reduce amount of protection from armour
		iProtection /= 2;
	}
	else if (AmmoTypes[ubAmmoType].ignoreArmour)
	{
		// knives and darts damage armour but are not stopped by kevlar
		if (Armour[ubArmourType].ubArmourClass == ARMOURCLASS_VEST || Armour[ubArmourType].ubArmourClass == ARMOURCLASS_LEGGINGS)
		{
			iProtection = 0;
		}
	}

	if (!pTarget->IsRobot())
	{
		*pbStatus -= (INT16)((impact * Armour[ubArmourType].ubDegradePercent) / 100);
	}

	// return armour protection
	// sevenfm: no plate protection from flame ammo
	if (Armour[ubArmourType].ubArmourClass == ARMOURCLASS_PLATE && !fFlame)
	{
		*plateHit = TRUE;
	}

	return(iProtection);
}

UINT8 GetSkillCloseRange(UINT8 numSkillTraits)
{
	return CLOSE_RANGE + (CLOSE_RANGE + 2) * numSkillTraits / 2;
}



// возвращаем падение пули за пройденный отрезок дистанции в дециметрах
//FLOAT GetBulletDrop(FLOAT beginRange, FLOAT endRange, FLOAT effectiveGunRange)
//{
//	if (endRange < beginRange || beginRange < 0.0f || endRange < 0.0f)
//		return 0.0f;
//
//	FLOAT relativeBeginRange = beginRange / effectiveGunRange;
//	FLOAT relativeEndRange = endRange / effectiveGunRange;
//
//	if (relativeEndRange > 4.00f)
//	{
//		relativeBeginRange = max(0.0f, 4.00f + relativeBeginRange - relativeEndRange);
//		relativeEndRange = 4.00f;
//	}
//
//	FLOAT beginDropValue = GetRelativeBulletDropValue(relativeBeginRange);
//	FLOAT endDroupValue = GetRelativeBulletDropValue(relativeEndRange);
//
//	// на максимальной эффективной дальности падение пули составляет 7 сантиметров
//	return 0.7f * (endDroupValue - beginDropValue);
//}
//
//// величина падения пули относительно падения на максимальной эффективной дальности
//FLOAT GetRelativeBulletDropValue(FLOAT relativeRange)
//{
//	INT16 index = (INT16)(relativeRange * 100);
//
//	if (index > 399)
//		index = 399;
//
//	FLOAT approximation = (relativeRange * 100 - index) * (gGameCTHConstants.relativeBulletDrop[index + 1] - gGameCTHConstants.relativeBulletDrop[index]) / 100.0f;
//	return gGameCTHConstants.relativeBulletDrop[index] + approximation;
//}