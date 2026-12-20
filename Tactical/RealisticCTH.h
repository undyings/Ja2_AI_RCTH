//undying
#include "Soldier Control.h"
#include "Weapons.h"

//WEAPON MOUNTED VALUES
#define MOUNTED_NONE					0
#define MOUNTED_UNSTEADY			1
#define ANIM_STEADY						2


extern float CalcDeviationToHitGun(SOLDIERTYPE* pSoldier, OBJECTTYPE* pWeapon, INT32 sGridNo, INT16 ubAimTime, UINT8 ubAimPos);
extern float CalcBaseWeaponDeviation(SOLDIERTYPE* pSoldier, OBJECTTYPE* pWeapon, SOLDIERTYPE* pTarget, UINT8 darknessOfTarget, float distance,
	UINT8 pulletNumber, BOOLEAN burstWithCutoff, INT16 ubAimTime, UINT8 soldierHeight, INT16 mountedStability, 
	INT16 laserScopeBonus, float burstPenalty);
extern float CalcBurstDeviation(SOLDIERTYPE* pSoldier, OBJECTTYPE* pWeapon, float builknessPenalty, float pistolKoef, UINT8 soldierHeight, INT16 mountedStability, 
	UINT16 sEffRange, float distance, UINT8 pulletNumber, BOOLEAN burstWithCutoff);
extern float CalcLateralMovementOfTarget(INT32 shooterGridNo, SOLDIERTYPE* pTarget);
extern float CalcDeviationForMovingTarget(SOLDIERTYPE* pShooter, INT32 shooterGridNo, SOLDIERTYPE* pTarget, UINT8 ubAimTime, float scopemagfactor, float distance);
float CalcDeviationForUnvisibleTarget(SOLDIERTYPE* pSoldier, INT32 sGridNo, UINT8 ubTargetID, UINT8 ubAimPos);
extern float CalcSoldierTrepidationDeviation(SOLDIERTYPE* pSoldier, OBJECTTYPE* pWeapon, float distance);
extern float CalcSoldierShockDeviation(SOLDIERTYPE* pSoldier);
//float CalcSoldierWoundShockDeviation(SOLDIERTYPE* pSoldier);
//extern float AimWeaponConditionModifier(OBJECTTYPE* pWeapon);
extern float AimSoldierConditionModifier(SOLDIERTYPE* pSoldier);
//extern float AimSoldierTrepidationCoef(SOLDIERTYPE* pSoldier, float distance, float baseStance, float readyTime, float scopemagfactor, BOOLEAN weaponNoButt);
extern float AimPistolDeviationKoef(SOLDIERTYPE* pSoldier, OBJECTTYPE* pWeapon, FLOAT handling, BOOLEAN isWeaponMounted, BOOLEAN useAltWeaponHold);
extern float GetWeaponHandling(OBJECTTYPE* pWeapon, UINT8 soldierHeight);
//float GetRealHandling(OBJECTTYPE* pWeapon, UINT8 soldierHeight, float baseHandling);
extern FLOAT GetPenaltyForWeaponBulkiness(OBJECTTYPE* pWeapon, SOLDIERTYPE* pSoldier, float weaponReadyTime);
extern FLOAT GetWeaponReadyTime(OBJECTTYPE* pWeapon, SOLDIERTYPE* pSoldier);
extern UINT16 GetRealReadyTime(OBJECTTYPE* pWeapon, SOLDIERTYPE* pSoldier);
extern FLOAT GetFloatRealReadyTime(OBJECTTYPE* pWeapon, SOLDIERTYPE* pSoldier);
INT16 GetStanceRecoilModifier(OBJECTTYPE* pWeapon, UINT8 soldierHeight);
INT32 GetSoldierWeaponAndArmorsModifier(SOLDIERTYPE* pSoldier, OBJECTTYPE* pWeapon, UINT8 soldierHeight, UINT8 usType);
INT32 SniperAimingModifier(SOLDIERTYPE* pSoldier, OBJECTTYPE* pWeapon, INT16 ubAimTime);
extern float GetScopemagfactor(SOLDIERTYPE* pSoldier, OBJECTTYPE* pWeapon);
float GetScopeEffectiveness(SOLDIERTYPE* pSoldier);
float GetRealScopeCoef(SOLDIERTYPE* pSoldier, OBJECTTYPE* pWeapon, UINT8 darknessOfTarget);
float CalcOtherAimPenalty(SOLDIERTYPE* pSoldier, OBJECTTYPE* pWeapon, float d2DDistance, INT16 gridNo,
	UINT8 missingAimingLevels, UINT8 darknessOfTarget);
extern INT16 GetMountedStability(OBJECTTYPE* pWeapon, BOOLEAN isWeaponMounted, UINT8 soldierHeight);
UINT16 CalcMistfireBulletCount(SOLDIERTYPE* pSoldier, OBJECTTYPE* pWeapon, UINT8 bDoAutofire);
extern BOOLEAN WeaponNoButt(UINT16 usItem);
UINT8 GetBulletType(OBJECTTYPE* pWeapon);
INT16 GetEffectiveLaserRange(OBJECTTYPE* pWeapon, UINT8 ubLightLevel, UINT16& laserItemId);
FLOAT RCTHTotalArmourProtection(SOLDIERTYPE* pTarget, UINT8 ubHitLocation, FLOAT iImpact, UINT8 ubAmmoType, INT32 sOrigGridNo);
FLOAT RCTHArmourProtection(SOLDIERTYPE* pTarget, UINT16 ubArmourType, UINT32 randomSeed, INT16* pbStatus, FLOAT impact, UINT8 ubAmmoType, BOOLEAN* plateHit);

UINT8 GetSkillCloseRange(UINT8 numSkillTraits);
#define CLOSE_RANGE 5

//FLOAT GetBulletDrop(FLOAT beginRange, FLOAT endRange, FLOAT effectiveGunRange);
//FLOAT GetRelativeBulletDropValue(FLOAT relativeRange);