#include "ICON/Includes.h"
#include "ICON/Tools.h"
#include "ICON/fake_dlfcn.h"
#include "ICON/Vector3.hpp"
#include "imgui/imgui.h"
#include "imgui/backends/imgui_impl_android.h"
#include "imgui/backends/imgui_impl_opengl3.h"
#include "ICON/StrEnc.h"
#include "ICON/Arabic.h"
#include "ICON/KittyMemory/MemoryPatch.h"
#include "ICON/MemoryTools.h"
#include "ICON/base64/base64.h"
#include "ICON/Iconcpp.h"
#include "ICON/ImguiPP.cpp"
#include "ICON/Menu.h"
#include "ICON/Icon.h"
#include "ICON/Includes/Toast.hpp"
#include "ICON/Includes/Logger.h"
#include "ICON/Includes/Utils.h"
#include "ICON/Includes/Macros.h"
#include "ICON/ITEMS/json.hpp"
#include "ICON/Font.h"
#include "1POLICE.h"
#include <curl/curl.h>
#include <unordered_map>
#include <imgui/ofdef.h>
#include <xhook/xhook.h>
#include "And64InlineHook/And64InlineHook.hpp"
#include "ICON/Colors.h"
#include "ICON/XorStr.h"
#include <XorStr.hpp>
#include "SDK.hpp"
#include "ICON/import.h"
#include "ICON/plthook.h"
#include "string"
#define OBFUSCATE
#define targetLibName OBFUSCATE("libUE4.so")
#define targetLibName OBFUSCATE("libanort.so")
#define targetLibName OBFUSCATE("libanogs.so")
#define targetLibName OBFUSCATE("libITOP.so")
#define targetLibName OBFUSCATE("libtgpa.so")
#define targetLibName OBFUSCATE("libgcloud.so")
#define targetLibName OBFUSCATE("libgcloudcore.so")
#define SLEEP_TIME 1000LL / 60LL

//========{{{{ Offset 4.0.0 32بت }}}}=========///
#define GEngine_Offset 0xA5ABA00
#define GNames_Offset 0x5025FD0
#define GUObject_Offset 0xA3A1B78
#define GetActorArray 0x6B455C8
#define GNativeAndroidApp_Offset 0xA1BCDA4
#define Actors_Offset 0x70
#define IM_PI   3.14159265358979323846f
#define RAD2DEG( x )  ( (float)(x) * (float)(180.f / IM_PI) )
#define DEG2RAD( x ) ( (float)(x) * (float)(IM_PI / 180.f) )
#define JUMPOUT
#define _BYTE  uint8_t
#define _WORD  uint16_t
#define _DWORD uint32_t
#define _QWORD uint64_t
#define CREATE_IMCOLOR(r, g, b, a) IM_COL32(r, g, b, a)


bool AIMBOTSTART;
bool BUULTSTARTER;
bool initImGui = false;
bool HIDEESP = true;
int SkeletonSize;

using json = nlohmann::json;
using namespace SDK;
char extra[32];
float density = -1;
static std::string mod_status = " ";
static std::string modname = " ";
static std::string credit = " ";
static std::string key = " ";
std::string expiredDate = " ";
std::string EXP = " NO KEY ";
json items_data;
ImFont* Arabic;
json itemData;
android_app *g_App = nullptr;
ASTExtraPlayerCharacter *g_LocalPlayer = nullptr;
ASTExtraPlayerController *g_LocalController = nullptr;
int screenWidth = -1, glWidth, screenHeight = -1, glHeight;

#include "MySkin/SkinMain.h"
#include "MySkin/SkinStruc.h"




uintptr_t UE4;
uintptr_t ANOGS;
uintptr_t CLOUD;
uintptr_t TDMASTER;
uintptr_t CrashSight;
uintptr_t anort;
uintptr_t g_cloud;
uintptr_t g_TDataMaster;
uintptr_t g_UE4;
uintptr_t gcloud;
uintptr_t g_Anogs;
uintptr_t anogs;
uintptr_t Anogs;
uintptr_t TRRT;
uintptr_t g_gcloud;
uintptr_t PandoraVideo;
uintptr_t Gcloud;
uintptr_t GKPxStudio;
uintptr_t tgpa;
uintptr_t cubehawk;
uintptr_t shared;
uintptr_t INTLFoundation;
uintptr_t INTLCompliance;
uintptr_t antiban;
uintptr_t GCloudVoice;
uintptr_t ijkffmpeg;
uintptr_t gcloudcore;
uintptr_t gnustl_shared;
uintptr_t igshare;
uintptr_t ITOP;
uintptr_t marsxlog;
uintptr_t swappy;
uintptr_t GvoiceNN;
uintptr_t TDataMaster;
uintptr_t TPRT;
uintptr_t g_Gcloud;
uintptr_t gcloudarch;
uintptr_t tool_checker;
uintptr_t gamemaster;

 
bool IsPlayerBot(const FString& PlayerUID) {
    std::string uidStr = PlayerUID.ToString();

    if (uidStr.empty()) {
        return true;
    }

    int MinLength = 10;
    int MaxLength = 10;

    if (uidStr.length() < MinLength || uidStr.length() > MaxLength) {
        return true;
    }

    return false;
}


int setPageProtection(uintptr_t target, int protection) {
    void *start = reinterpret_cast<void *>(target & -PAGE_SIZE);
    return mprotect(start, PAGE_SIZE, protection);
}

//======================| 𝗢𝗙𝗙𝗦𝗘𝗧𝗦 𝗔𝗥𝗥𝗔𝗬 |==========================//
static UEngine *GEngine = 0;
UWorld *GetWorld() {
    auto GEngine = *(UEngine **) (UE4 + GEngine_Offset);
    if (GEngine) {
        auto ViewPort = GEngine->GameViewport;
        if (ViewPort) {
            return ViewPort->World;
        }
    }
    return 0;
}

TNameEntryArray* GetGNames()
{
    return ((TNameEntryArray*(*)())(UE4 + GNames_Offset))();
}

FUObjectArray* GetGUObjectArray()
{
    return (FUObjectArray*)(UE4 + GUObject_Offset);
}

std::vector<AActor*> getActors()
{
    auto World = GetWorld();
    if (!World)
        return {};

    auto PersistentLevel = World->PersistentLevel;
    if (!PersistentLevel)
        return {};

    struct ActorArray
    {
        uintptr_t base;
        int32_t count;
        int32_t max;
    };


    static thread_local ActorArray Actors{};

    Actors = *(((ActorArray*(*)(uintptr_t))(UE4 + GetActorArray))
               (reinterpret_cast<uintptr_t>(PersistentLevel)));

    if (Actors.count <= 0)
        return {};

    std::vector<AActor*> actors;
    actors.reserve(Actors.count);

    
    for (int i = 0; i < Actors.count; i++)
    {
        auto Actor = *(uintptr_t*)(Actors.base + i * sizeof(uintptr_t));
        if (Actor)
            actors.push_back(reinterpret_cast<AActor*>(Actor));
    }

    return actors;
}


bool IsPtrValid(void * addr) {
	if (!addr) {
		return false;
	}
	static int fd = -1;
	if (fd == -1) {
		fd = open("/dev/random", O_WRONLY);
	}
	return write(fd, addr, 4) >= 0;
}
struct sRegion {uintptr_t start, end;};
std::vector<sRegion> trapRegions;
bool isObjectInvalid(UObject *obj) {
if (!Tools::IsPtrValid(obj)) {return true;}
if (!Tools::IsPtrValid(obj->ClassPrivate)) {return true;}
if (obj->InternalIndex <= 0) {return true;}
if (obj->NamePrivate.ComparisonIndex <= 0) {return true;}
if ((uintptr_t)(obj) % sizeof(uintptr_t) != 0x0 && (uintptr_t)(obj) % sizeof(uintptr_t) != 0x4) {return true;}
if (std::any_of(trapRegions.begin(), trapRegions.end(), [obj](sRegion region) { return ((uintptr_t) obj) >= region.start && ((uintptr_t) obj) <= region.end; }) ||
std::any_of(trapRegions.begin(), trapRegions.end(), [obj](sRegion region) { return ((uintptr_t) obj->ClassPrivate) >= region.start && ((uintptr_t) obj->ClassPrivate) <= region.end; })) {
return true;}return false;}
const char *getObjectPath(UObject *Object) {
static std::string s;
s.clear();
for (auto super = Object->ClassPrivate; super; super = (UClass *) super->SuperStruct) {
if (!s.empty())
s += ".";
s += super->GetName();}
return s.c_str();}
//======================| 𝗪𝗢𝗥𝗟𝗗 𝗘𝗦𝗣 𝗗𝗘𝗙𝗜𝗡𝗘 |==========================//

FRotator ToRotator(FVector local, FVector target) {
	FVector rotation = UKismetMathLibrary::Subtract_VectorVector(local, target);
	float hyp = sqrt(rotation.X * rotation.X + rotation.Y * rotation.Y);
	FRotator newViewAngle = {0};
	newViewAngle.Pitch = -atan(rotation.Z / hyp) * (180.f / (float)3.14159265358979323846);
	newViewAngle.Yaw = atan(rotation.Y / rotation.X) * (180.f / (float)3.14159265358979323846);
	newViewAngle.Roll = (float)0.f;
	if (rotation.X >= 0.f)
		newViewAngle.Yaw += 180.0f;
	return newViewAngle;}

FVector WorldToRadar(float Yaw, FVector Origin, FVector LocalOrigin, float PosX, float PosY, Vector3 Size, bool &outbuff) {
    bool flag = false;
    double num = (double)Yaw;
    double num2 = num * 0.017453292519943295;
    float num3 = (float)std::cos(num2);
    float num4 = (float)std::sin(num2);
    float num5 = Origin.X - LocalOrigin.X;
    float num6 = Origin.Y - LocalOrigin.Y;
    struct FVector Xector;
    Xector.X = (num6 * num3 - num5 * num4) / 150.f;
    Xector.Y = (num5 * num3 + num6 * num4) / 150.f;
    struct FVector Xector2;
    Xector2.X = Xector.X + PosX + Size.X / 2.f;
    Xector2.Y = -Xector.Y + PosY + Size.Y / 2.f;

    if (Xector2.X > PosX + Size.X) { Xector2.X = PosX + Size.X; } 
    else if (Xector2.X < PosX) { Xector2.X = PosX; }

    if (Xector2.Y > PosY + Size.Y) { Xector2.Y = PosY + Size.Y; } 
    else if (Xector2.Y < PosY) { Xector2.Y = PosY; }

    if (Xector2.Y == PosY || Xector2.X == PosX) { flag = true; }

    outbuff = flag;
    return Xector2;}
    
void VectorAnglesRadar(Vector3 & forward, FVector & angles) {
    if (forward.X == 0.f && forward.Y == 0.f) {
        angles.X = forward.Z > 0.f ? -90.f : 90.f;
        angles.Y = 0.f;
    } else {
        angles.X = RAD2DEG(atan2(-forward.Z, forward.Magnitude(forward)));
        angles.Y = RAD2DEG(atan2(forward.Y, forward.X));
    }
    angles.Z = 0.f;
}

void RotateTriangle(std::array<Vector3, 3> & points, float rotation) {
    const auto points_center = (points.at(0) + points.at(1) + points.at(2)) / 3.f;
    const auto theta = DEG2RAD(rotation);
    const auto c = cosf(theta);
    const auto s = sinf(theta);
    for (auto & point : points) {
        point = point - points_center;
        const auto temp_x = point.X;
        const auto temp_y = point.Y;
        point.X = temp_x * c - temp_y * s;
        point.Y = temp_x * s + temp_y * c;
        point = point + points_center;}}
// ========================================================================= //

FVector PredictTarget(FVector camLoc, FVector targetPos, FVector targetVel, float bulletSpeed, float gravity)
{
    FVector displacement = targetPos - camLoc;
    float distance = displacement.Size();

    if (bulletSpeed < 1.f)
        return targetPos;

    float time = distance / bulletSpeed;

    FVector predicted = targetPos + (targetVel * time);
    predicted.Z += 0.5f * gravity * time * time;

    return predicted;
}

void AimSmooth(FRotator &angles) {
    if (angles.Pitch > 180)
        angles.Pitch -= 360;
    if (angles.Pitch < -180)
        angles.Pitch += 360;

    if (angles.Pitch < -75.f)
        angles.Pitch = -75.f;
    else if (angles.Pitch > 75.f)
        angles.Pitch = 75.f;

    while (angles.Yaw < -180.0f)
        angles.Yaw += 360.0f;
    while (angles.Yaw > 180.0f)
        angles.Yaw -= 360.0f;
}

void AimSmooth(float *angles) {
    if (angles[0] > 180)
        angles[0] -= 360;
    if (angles[0] < -180)
        angles[0] += 360;

    if (angles[0] < -75.f)
        angles[0] = -75.f;
    else if (angles[0] > 75.f)
        angles[0] = 75.f;

    while (angles[1] < -180.0f)
        angles[1] += 360.0f;
    while (angles[1] > 180.0f)
        angles[1] -= 360.0f;
}

void AimSmooth(Vector3 &angles) {
    if (angles.X > 180)
        angles.X -= 360;
    if (angles.X < -180)
        angles.X += 360;

    if (angles.X < -75.f)
        angles.X = -75.f;
    else if (angles.X > 75.f)
        angles.X = 75.f;

    while (angles.Y < -180.0f)
        angles.Y += 360.0f;
    while (angles.Y > 180.0f)
        angles.Y -= 360.0f;
}
       
        
 long GetEpochTime(){
 auto duration = std::chrono::system_clock::now().time_since_epoch();
 return std::chrono::duration_cast<std::chrono::milliseconds>(duration).count();}
    
// ========================================================================= //
#define W2S(w, s) UGameplayStatics::ProjectWorldToScreen(localController, w, true, s)

bool isInsideFOV(int x, int y) {
    int radius = Config["AIM::CROSS"];
    if (radius <= 0)
        return true;

    int centerX = glWidth / 2;
    int centerY = glHeight / 2;

    int dx = x - centerX;
    int dy = y - centerY;

    return dx * dx + dy * dy <= radius * radius;
}

auto GetTargetForAimBot() {
    ASTExtraPlayerCharacter *result = 0;
    float max = std::numeric_limits<float>::infinity();

    auto Actors = getActors();
    auto localPlayer = g_LocalPlayer;
    auto localController = g_LocalController;

    if (localPlayer) {
        for (auto Actor : Actors) {
            if (isObjectInvalid(Actor))
                continue;

            if (Actor->IsA(ASTExtraPlayerCharacter::StaticClass())) {
                auto Player = (ASTExtraPlayerCharacter *) Actor;
                auto Target = (ASTExtraPlayerCharacter *) Actor;

                float dist = localPlayer->GetDistanceTo(Target) / 100.0f;
                if (dist > Config["AIM::METER"])
                    continue;

                if (Player->PlayerKey == localPlayer->PlayerKey)
                    continue;

                if (Player->TeamID == localPlayer->TeamID)
                    continue;

                if (Player->bDead)
                    continue;

                if (Config["AIM::IGNORE_KNOCKED"]) {
                    if (Player->Health == 0.0f)
                        continue;
                }

                if (Config["AIM::VIS_CHECK"]) {
                    if (!localController->LineOfSightTo(Player, {0, 0, 0}, true))
                        continue;
                }

                if (Config["AIM::IGNORE_BOT"]) {
                    std::string EntityName = Player->GetName();

                    bool IsBotOrFake =
                        (EntityName.find("PlayerPawn") != std::string::npos) ||
                        (EntityName.find("Pooled")     != std::string::npos) ||
                        (EntityName.find("Taget")      != std::string::npos);

                    if (IsBotOrFake)
                        continue;
                }

                auto Root = Player->GetBonePos("Root", {});
                auto Head = Player->GetBonePos("Head", {});
                FVector2D RootSc, HeadSc;

                if (W2S(Root, &RootSc) && W2S(Head, &HeadSc)) {
                    float height = abs(HeadSc.Y - RootSc.Y);
                    float width = height * 0.65f;

                    FVector middlePoint = {
                        HeadSc.X + (width / 2),
                        HeadSc.Y + (height / 2),
                        0
                    };

                    if ((middlePoint.X >= 0 && middlePoint.X <= glWidth) &&
                        (middlePoint.Y >= 0 && middlePoint.Y <= glHeight)) {

                        FVector2D v2Middle = FVector2D(
                            (float)(glWidth / 2),
                            (float)(glHeight / 2)
                        );

                        FVector2D v2Loc = FVector2D(
                            middlePoint.X,
                            middlePoint.Y
                        );

                        if (isInsideFOV((int)middlePoint.X, (int)middlePoint.Y)) {

                            float dist = FVector2D::Distance(v2Middle, v2Loc);

                            if (dist < max) {
                                max = dist;
                                result = Player;
                            }
                        }
                    }
                }
            }
        }
    }

    return result;
}

 
bool isInsideFOVs(int x, int y) {
    float radius = Config["BULLET::SIZE"] * 0.5f;
    if (radius <= 0.0f)
        return true;

    float centerX = glWidth * 0.5f;
    float centerY = glHeight * 0.5f;

    float dx = x - centerX;
    float dy = y - centerY;

    return dx * dx + dy * dy <= radius * radius;
}
auto GetTargetByPussy() {
    ASTExtraPlayerCharacter *result = 0;
    float max = std::numeric_limits<float>::infinity();

    auto Actors = getActors();

    auto localPlayer = g_LocalPlayer;
    auto localController = g_LocalController;

    if (localPlayer) {
        for (int i = 0; i < Actors.size(); i++) {
            auto Actor = Actors[i];
            if (isObjectInvalid(Actor))
                continue;

            if (Actor->IsA(ASTExtraPlayerCharacter::StaticClass())) {
                auto Player = (ASTExtraPlayerCharacter *)Actor;
                auto Target = (ASTExtraPlayerCharacter *)Actor;

                float dist = localPlayer->GetDistanceTo(Target) / 100.0f;
                if (dist > Config["BULLET::METER"])
                    continue;

                if (Player->PlayerKey == localPlayer->PlayerKey)
                    continue;
                if (Player->TeamID == localPlayer->TeamID)
                    continue;
                if (Player->bDead)
                    continue;

                if (Config["BULLET::IGKNOCK"]) {
                    if (Player->Health == 0.0f)
                        continue;
                }

                if (Config["BULLET::VISICHECK"]) {
                    if (!localController->LineOfSightTo(Player, {0, 0, 0}, true))
                        continue;
                }

                if (Config["BULLET::IGBOT"]) {
                    if (Player->bEnsure)
                        continue;
                }

                auto Root = Player->GetBonePos("Root", {});
                auto Head = Player->GetBonePos("Head", {});
                FVector2D RootSc, HeadSc;

                if (W2S(Root, &RootSc) && W2S(Head, &HeadSc)) {
                    float height = abs(HeadSc.Y - RootSc.Y);
                    float width = height * 0.65f;

                    FVector middlePoint = {
                        HeadSc.X + (width / 2),
                        HeadSc.Y + (height / 2),
                        0
                    };

                    if ((middlePoint.X >= 0 && middlePoint.X <= glWidth) &&
                        (middlePoint.Y >= 0 && middlePoint.Y <= glHeight)) {

                        FVector2D v2Middle(
                            (float)(glWidth / 2),
                            (float)(glHeight / 2)
                        );
                        FVector2D v2Loc(
                            middlePoint.X,
                            middlePoint.Y
                        );

                        if (isInsideFOVs((int)middlePoint.X, (int)middlePoint.Y)) {
                            float dist = FVector2D::Distance(v2Middle, v2Loc);
                            if (dist < max) {
                                max = dist;
                                result = Player;
                            }
                        }
                    }
                }
            }
        }
    }
    return result;
}
//======================| 𝗦𝗘𝗧𝗧𝗜𝗡𝗚 𝗩𝗘𝗛𝗜𝗖𝗟𝗘 𝗡𝗔𝗠𝗘𝗦 |==========================//
const char *GetVehicleName(ASTExtraVehicleBase *Vehicle) {
switch (Vehicle->VehicleShapeType) {
case ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_Motorbike:
case ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_Motorbike_SideCart:
return "Motorbike";
break;
case ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_Dacia:
case ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_HeavyDacia:
return "Dacia";
break;
case ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_MiniBus:
return "Mini Bus";
break;
case ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_PickUp:
case ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_PickUp01:
case ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_HeavyPickup:
return "Pick Up";
break;
case ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_Buggy:
case ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_HeavyBuggy:
return "Buggy";
break;
case ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_UAZ:
case ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_UAZ01:
case ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_UAZ02:
case ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_UAZ03:
case ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_HeavyUAZ:
return "UAZ";
break;
case ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_PG117:
return "PG117";
break;
case ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_Aquarail:
return "Aquarail";
break;
case ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_Mirado:
case ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_Mirado01:
return "Mirado";
break;
case ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_Rony:
return "Rony";
break;
case ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_Scooter:
return "Scooter";
break;
case ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_Horse:
return "HorseVehicle";
break;
case ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_SnowMobile:
return "Snow Mobile";
break;
case ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_StoreBus:
return "StoreBus";
break;
case ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_TukTukTuk:
return "Tuk Tuk";
break;
case ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_SnowBike:
return "Snow Bike";
break;
case ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_Surfboard:
return "Surf Board";
break;
case ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_Snowboard:
return "Snow Board";
break;
case ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_Amphibious:
return "Amphibious";
break;
case ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_LadaNiva:
return "Lada Niva";
break;
case ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_UAV:
return "UAV";
break;
case ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_MegaDrop:
return "Mega Drop";
break;
case ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_Lamborghini:
case ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_Lamborghini01:
return "Lamborghini";
break;
case ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_GoldMirado:
return "Gold Mirado";
break;
case ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_BigFoot:
return "Big Foot";
break;
case ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_HeavyUH60:
return "UH60";
break;
default:
return "Vehicle";
break;
}return "Vehicle";}
//======================| 𝗕𝗧 𝗧𝗥𝗜𝗚𝗚𝗘𝗥 𝗔𝗡𝗗 𝗧𝗔𝗥𝗚𝗘𝗥𝗦 |==========================//
void (*orig_shoot_event)(USTExtraShootWeaponComponent *thiz, FVector start, FRotator rot, void *unk1, int unk2) = 0;

void shoot_event(USTExtraShootWeaponComponent *thiz, FVector start, FRotator rot, ASTExtraShootWeapon *weapon, int unk1) {

    if (Config["SILENTAIM::ENABLE"]) {
        ASTExtraPlayerCharacter *Target = GetTargetByPussy();

        if (Target) {
            bool triggerOk = false;

            if (Config["SILENTAIM::TRIGGER"] != 0) {
                if (Config["SILENTAIM::TRIGGER"] == 1) {
                    triggerOk = g_LocalPlayer->bIsWeaponFiring;
                } else if (Config["SILENTAIM::TRIGGER"] == 2) {
                    triggerOk = g_LocalPlayer->bIsGunADS || g_LocalPlayer->bIsFPPOnVehicle;
                } else if (Config["SILENTAIM::TRIGGER"] == 3) {
                    triggerOk = g_LocalPlayer->bIsWeaponFiring && g_LocalPlayer->bIsGunADS;
                } else if (Config["SILENTAIM::TRIGGER"] == 4) {
                    triggerOk = g_LocalPlayer->bIsWeaponFiring || g_LocalPlayer->bIsGunADS;
                }
            } else triggerOk = true;

            if (triggerOk) {
                FVector targetAimPos = Target->GetBonePos("Head", {});
                if (Config["SILENTAIM::TARGET"] == 1) {
                    targetAimPos.Z -= 70.0f;
                }

                UShootWeaponEntity *ShootWeaponEntityComponent = thiz->ShootWeaponEntityComponent;
                if (ShootWeaponEntityComponent) {
                    ASTExtraVehicleBase *CurrentVehicle = Target->CurrentVehicle;

                    if (CurrentVehicle) {
                        FVector LinearVelocity = CurrentVehicle->ReplicatedMovement.LinearVelocity;
                        float dist = g_LocalPlayer->GetDistanceTo(Target) / 100.f;
                        auto timeToTravel = dist / ShootWeaponEntityComponent->BulletFireSpeed;
                        targetAimPos = UKismetMathLibrary::Add_VectorVector(
                            targetAimPos,
                            UKismetMathLibrary::Multiply_VectorFloat(LinearVelocity, timeToTravel)
                        );
                    } else {
                        FVector Velocity = Target->GetVelocity();
                        float dist = g_LocalPlayer->GetDistanceTo(Target) / 100.f;
                        auto timeToTravel = dist / ShootWeaponEntityComponent->BulletFireSpeed;
                        targetAimPos = UKismetMathLibrary::Add_VectorVector(
                            targetAimPos,
                            UKismetMathLibrary::Multiply_VectorFloat(Velocity, timeToTravel)
                        );
                    }

                    FVector fDir = UKismetMathLibrary::Subtract_VectorVector(targetAimPos, start);
                    FRotator sex = UKismetMathLibrary::Conv_VectorToRotator(fDir);
                    rot = sex;
                }
            }
        }
    }

    return orig_shoot_event(thiz, start, rot, weapon, unk1);
}

//======================| 𝗘𝗦𝗣 𝗩𝗢𝗜𝗗𝗦 |==========================//
// خط بسيط
void Line(ImDrawList *draw,FVector2D origin, FVector2D dest, ImColor color) {
    draw->AddLine({origin.X, origin.Y},{dest.X, dest.Y},color, 1.0f);
}


// صندوق 2D بزوايا
void Box4Line(ImDrawList *draw, float thicc, int x, int y, int w, int h, int color) {
    int iw = w / 4;
    int ih = h / 4;
    draw->AddRect(ImVec2(x, y),ImVec2(x + iw, y), color, thicc);
    draw->AddRect(ImVec2(x + w - iw, y),ImVec2(x + w, y), color, thicc);
    draw->AddRect(ImVec2(x, y),ImVec2(x, y + ih), color, thicc);
    draw->AddRect(ImVec2(x + w - 1, y),ImVec2(x + w - 1, y + ih), color, thicc);
    draw->AddRect(ImVec2(x, y + h),ImVec2(x + iw, y + h), color, thicc);
    draw->AddRect(ImVec2(x + w - iw, y + h),ImVec2(x + w, y + h), color, thicc);
    draw->AddRect(ImVec2(x, y + h - ih), ImVec2(x, y + h), color, thicc);
    draw->AddRect(ImVec2(x + w - 1, y + h - ih), ImVec2(x + w - 1, y + h), color, thicc);
}


typedef void (*BroadcastFunc)(ASTExtraPlayerController*, FFatalDamageParameter*);
BroadcastFunc orig_Broadcast = nullptr;

void hk_Broadcast(ASTExtraPlayerController* thiz, FFatalDamageParameter* FatalDamageParameter) {
    if (Config["KillMessage::ENABLE"] && g_LocalController && g_LocalPlayer &&
        g_LocalController->PlayerKey == FatalDamageParameter->CauserKey) {
        
        FatalDamageParameter->CauserClothAvatarID = new_Skin.XSuits;

        if (!g_LocalPlayer->CurrentVehicle) {
            auto WeaponManagerComponent = g_LocalPlayer->WeaponManagerComponent;
            if (WeaponManagerComponent) {
                auto CurrentWeapon = reinterpret_cast<ASTExtraShootWeapon*>(WeaponManagerComponent->CurrentWeaponReplicated);
                if (CurrentWeapon) {
                    int weaponID = CurrentWeapon->GetWeaponID();
                    switch (weaponID) {
                        case 101001: if (Config["Skin::AKM"] > 0) FatalDamageParameter->CauserWeaponAvatarID = new_Skin.AKM; break;
                        case 101002: if (Config["Skin::M16A4"] > 0) FatalDamageParameter->CauserWeaponAvatarID = new_Skin.M16A4; break;
                        case 101003: if (Config["Skin::Scar"] > 0) FatalDamageParameter->CauserWeaponAvatarID = new_Skin.Scar; break;
                        case 101004: if (Config["Skin::M416"] > 0) FatalDamageParameter->CauserWeaponAvatarID = new_Skin.M416_1; break;
                        case 101005: if (Config["Skin::Groza"] > 0) FatalDamageParameter->CauserWeaponAvatarID = new_Skin.Groza; break;
                        case 101006: if (Config["Skin::AUG"] > 0) FatalDamageParameter->CauserWeaponAvatarID = new_Skin.AUG; break;
                        case 101008: if (Config["Skin::M762"] > 0) FatalDamageParameter->CauserWeaponAvatarID = new_Skin.M762; break;
                        case 101102: if (Config["Skin::ACE32"] > 0) FatalDamageParameter->CauserWeaponAvatarID = new_Skin.ACE32; break;
                        case 102001: if (Config["Skin::UZI"] > 0) FatalDamageParameter->CauserWeaponAvatarID = new_Skin.UZI; break;
                        case 102002: if (Config["Skin::UMP"] > 0) FatalDamageParameter->CauserWeaponAvatarID = new_Skin.UMP; break;
                        case 102003: if (Config["Skin::Vector"] > 0) FatalDamageParameter->CauserWeaponAvatarID = new_Skin.Vector; break;
                        case 102004: if (Config["Skin::Thompson"] > 0) FatalDamageParameter->CauserWeaponAvatarID = new_Skin.Thompson; break;
                        case 102005: if (Config["Skin::Bizon"] > 0) FatalDamageParameter->CauserWeaponAvatarID = new_Skin.Bizon; break;
                        case 103001: if (Config["Skin::KAR98"] > 0) FatalDamageParameter->CauserWeaponAvatarID = new_Skin.K98; break;
                        case 103002: if (Config["Skin::M24"] > 0) FatalDamageParameter->CauserWeaponAvatarID = new_Skin.M24; break;
                        case 103003: if (Config["Skin::AWM"] > 0) FatalDamageParameter->CauserWeaponAvatarID = new_Skin.AWM; break;
                        case 105002: if (Config["Skin::DP28"] > 0) FatalDamageParameter->CauserWeaponAvatarID = new_Skin.DP28; break;
                        case 105001: if (Config["Skin::M249"] > 0) FatalDamageParameter->CauserWeaponAvatarID = new_Skin.M249; break;
                        case 108004: if (Config["Skin::PAN"] > 0) FatalDamageParameter->CauserWeaponAvatarID = new_Skin.Pan; break;
                        default: break;
                    }
                }
            }
        }
    }

    if (orig_Broadcast)
        return orig_Broadcast(thiz, FatalDamageParameter);
}

template<class T>
void GetAllActors(std::vector<T *> &Actors) {
    UGameplayStatics *gGameplayStatics = (UGameplayStatics *) UGameplayStatics::StaticClass();
    auto GWorld = GetWorld();
    if (GWorld) {
        TArray<AActor *> Actors2;
        gGameplayStatics->GetAllActorsOfClass((UObject *) GWorld, T::StaticClass(), &Actors2);
        for (int i = 0; i < Actors2.Num(); i++)
            Actors.push_back((T *) Actors2[i]);
    }
}

void keroo(AHUD *HUD, int ScreenWidth, int ScreenHeight) {

    updateSkin();

    auto GWorld = GetWorld();
    if (!GWorld) return;

    auto NetDriver = GWorld->NetDriver;
    if (!NetDriver) return;

    auto ServerConnection = NetDriver->ServerConnection;
    if (!ServerConnection) return;

    auto PlayerController = ServerConnection->PlayerController;
    if (!PlayerController) return;

    g_LocalController = static_cast<ASTExtraPlayerController*>(PlayerController);

    ASTExtraPlayerCharacter* localPlayer = nullptr;
    ASTExtraPlayerController* localController = nullptr;

    std::vector<ASTExtraPlayerController *> Controllers;
    GetAllActors(Controllers);
    for (auto ctrl : Controllers) {
        if (ctrl == g_LocalController) {
            localController = ctrl;
            break;
        }
    }

    if (!localController) return;

    std::vector<ASTExtraPlayerCharacter *> PlayerCharacters;
    GetAllActors(PlayerCharacters);
    for (auto playerChar : PlayerCharacters) {
        if (playerChar->PlayerKey == localController->PlayerKey) {
            localPlayer = playerChar;
            break;
        }
    }

    if (!localPlayer) return;

    g_LocalPlayer = localPlayer;

    UCanvas* Canvas = HUD->Canvas;

    if (Config["KillMessage::ENABLE"]) {
        int pController = 1000;
        auto VTable = *reinterpret_cast<void***>(g_LocalController);
        if (VTable && VTable[pController] != reinterpret_cast<void*>(hk_Broadcast)) {
            orig_Broadcast = reinterpret_cast<BroadcastFunc>(VTable[pController]);
            if (orig_Broadcast) {
                static const size_t page_size = PAGE_SIZE;
                uintptr_t start = reinterpret_cast<uintptr_t>(&VTable[pController]) & -page_size;
                uintptr_t end = (reinterpret_cast<uintptr_t>(&VTable[pController]) + sizeof(uintptr_t) + page_size - 1) & -page_size;
                mprotect(reinterpret_cast<void*>(start), end - start, PROT_READ | PROT_WRITE);
                VTable[pController] = reinterpret_cast<void*>(hk_Broadcast);
            }
        }
    }

    if (Config["KillMessage::ENABLE"]) {
        if (localPlayer && localPlayer->WeaponManagerComponent && localPlayer->WeaponManagerComponent->CurrentWeaponReplicated) {
            auto currentWeapon = localPlayer->WeaponManagerComponent->CurrentWeaponReplicated;
            int currentWeaponID = currentWeapon->GetWeaponID();
            static auto lastWeaponChangeTime = std::chrono::steady_clock::now();
            auto currentTime = std::chrono::steady_clock::now();
            auto& weaponList = currentWeapon->synData;
            auto timeDiff = std::chrono::duration_cast<std::chrono::milliseconds>(currentTime - lastWeaponChangeTime).count();

            if (timeDiff > 1000) {
                int numWeapons = weaponList.Num();
                bool changed = false;
                for (int j = 0; j < numWeapons; ++j) {
                    auto& weaponInfo = weaponList[j];
                    int weaponid = weaponInfo.DefineID.TypeSpecificID;
                    if (weaponid == 0) continue;

                    if (Config["Skin::AKM"] > 0 && currentWeaponID == 101001) {
                        for (int i = 0; i < sizeof(akmv)/sizeof(akmv[0]); ++i)
                            if (weaponid == akmv[i]) { weaponInfo.DefineID.TypeSpecificID = new_Skin.AKM; changed = true; break; }
                        for (int i = 0; i < sizeof(akmmag)/sizeof(akmmag[0]); ++i)
                            if (weaponid == akmmag[i]) { weaponInfo.DefineID.TypeSpecificID = new_Skin.AKM_Mag; changed = true; break; }
                    }
                    if (Config["Skin::KAR98"] > 0 && currentWeaponID == 103001) {
                        for (int i = 0; i < sizeof(kar)/sizeof(kar[0]); ++i)
                            if (weaponid == kar[i]) { weaponInfo.DefineID.TypeSpecificID = new_Skin.K98; changed = true; break; }
                    }
                    if (Config["Skin::M24"] > 0 && currentWeaponID == 103002) {
                        for (int i = 0; i < sizeof(m24)/sizeof(m24[0]); ++i)
                            if (weaponid == m24[i]) { weaponInfo.DefineID.TypeSpecificID = new_Skin.M24; changed = true; break; }
                    }
                    if (Config["Skin::AWM"] > 0 && currentWeaponID == 103003) {
                        for (int i = 0; i < sizeof(awm)/sizeof(awm[0]); ++i)
                            if (weaponid == awm[i]) { weaponInfo.DefineID.TypeSpecificID = new_Skin.AWM; changed = true; break; }
                    }
                    if (Config["Skin::Thompson"] > 0 && currentWeaponID == 102004) {
                        for (int i = 0; i < sizeof(tommy)/sizeof(tommy[0]); ++i)
                            if (weaponid == tommy[i]) { weaponInfo.DefineID.TypeSpecificID = new_Skin.Thompson; changed = true; break; }
                    }
                    if (Config["Skin::ACE32"] > 0 && currentWeaponID == 101102) {
                        for (int i = 0; i < sizeof(ace32)/sizeof(ace32[0]); ++i)
                            if (weaponid == ace32[i]) { weaponInfo.DefineID.TypeSpecificID = new_Skin.ACE32; changed = true; break; }
                    }
                    if (Config["Skin::Bizon"] > 0 && currentWeaponID == 102005) {
                        for (int i = 0; i < sizeof(bizon)/sizeof(bizon[0]); ++i)
                            if (weaponid == bizon[i]) { weaponInfo.DefineID.TypeSpecificID = new_Skin.Bizon; changed = true; break; }
                    }
                    if (Config["Skin::UMP"] > 0 && currentWeaponID == 102002) {
                        for (int i = 0; i < sizeof(ump)/sizeof(ump[0]); ++i)
                            if (weaponid == ump[i]) { weaponInfo.DefineID.TypeSpecificID = new_Skin.UMP; changed = true; break; }
                    }
                    if (Config["Skin::UZI"] > 0 && currentWeaponID == 102001) {
                        for (int i = 0; i < sizeof(uzi)/sizeof(uzi[0]); ++i)
                            if (weaponid == uzi[i]) { weaponInfo.DefineID.TypeSpecificID = new_Skin.UZI; changed = true; break; }
                    }
                    if (Config["Skin::M16A4"] > 0 && currentWeaponID == 101002) {
                        for (int i = 0; i < sizeof(m16)/sizeof(m16[0]); ++i)
                            if (weaponid == m16[i]) { weaponInfo.DefineID.TypeSpecificID = new_Skin.M16A4; changed = true; break; }
                        for (int i = 0; i < sizeof(m16s)/sizeof(m16s[0]); ++i)
                            if (weaponid == m16s[i]) { weaponInfo.DefineID.TypeSpecificID = new_Skin.M16A4_Stock; changed = true; break; }
                        for (int i = 0; i < sizeof(m16mag)/sizeof(m16mag[0]); ++i)
                            if (weaponid == m16mag[i]) { weaponInfo.DefineID.TypeSpecificID = new_Skin.M16A4_Mag; changed = true; break; }
                    }
                    if (Config["Skin::PAN"] > 0 && currentWeaponID == 108004) {
                        for (int i = 0; i < sizeof(pan)/sizeof(pan[0]); ++i)
                            if (weaponid == pan[i]) { weaponInfo.DefineID.TypeSpecificID = new_Skin.Pan; changed = true; break; }
                    }
                    if (Config["Skin::AUG"] > 0 && currentWeaponID == 101006) {
                        for (int i = 0; i < sizeof(aug)/sizeof(aug[0]); ++i)
                            if (weaponid == aug[i]) { weaponInfo.DefineID.TypeSpecificID = new_Skin.AUG; changed = true; break; }
                    }
                    
                    if (Config["Skin::Vector"] > 0 && currentWeaponID == 102003) {
                        for (int i = 0; i < sizeof(aug)/sizeof(aug[0]); ++i)
                            if (weaponid == aug[i]) { weaponInfo.DefineID.TypeSpecificID = new_Skin.Vector; changed = true; break; }
                    }
                    
                    if (Config["Skin::Groza"] > 0 && currentWeaponID == 101005) {
                        for (int i = 0; i < sizeof(groza)/sizeof(groza[0]); ++i)
                            if (weaponid == groza[i]) { weaponInfo.DefineID.TypeSpecificID = new_Skin.Groza; changed = true; break; }
                    }
                    if (Config["Skin::DP28"] > 0 && currentWeaponID == 105002) {
                        for (int i = 0; i < sizeof(dp)/sizeof(dp[0]); ++i)
                            if (weaponid == dp[i]) { weaponInfo.DefineID.TypeSpecificID = new_Skin.DP28; changed = true; break; }
                    }
                    if (Config["Skin::M249"] > 0 && currentWeaponID == 105001) {
                        for (int i = 0; i < sizeof(m249)/sizeof(m249[0]); ++i)
                            if (weaponid == m249[i]) { weaponInfo.DefineID.TypeSpecificID = new_Skin.M249; changed = true; break; }
                    }
                    if (Config["Skin::Scar"] > 0 && currentWeaponID == 101003) {
                        for (int i = 0; i < sizeof(scar)/sizeof(scar[0]); ++i)
                            if (weaponid == scar[i]) { weaponInfo.DefineID.TypeSpecificID = new_Skin.Scar; changed = true; break; }
                        for (int i = 0; i < sizeof(scarmag)/sizeof(scarmag[0]); ++i)
                            if (weaponid == scarmag[i]) { weaponInfo.DefineID.TypeSpecificID = new_Skin.Scar_Mag; changed = true; break; }
                    }
                    if (Config["Skin::M762"] > 0 && currentWeaponID == 101008) {
                        for (int i = 0; i < sizeof(m7)/sizeof(m7[0]); ++i)
                            if (weaponid == m7[i]) { weaponInfo.DefineID.TypeSpecificID = new_Skin.M762; changed = true; break; }
                        for (int i = 0; i < sizeof(m7mag)/sizeof(m7mag[0]); ++i)
                            if (weaponid == m7mag[i]) { weaponInfo.DefineID.TypeSpecificID = new_Skin.M762_Mag; changed = true; break; }
                    }
                    if (Config["Skin::M416"] > 0 && currentWeaponID == 101004) {
                        for (int i = 0; i < sizeof(m4v)/sizeof(m4v[0]); ++i)
                            if (weaponid == m4v[i]) { weaponInfo.DefineID.TypeSpecificID = new_Skin.M416_1; changed = true; break; }
                        for (int i = 0; i < sizeof(m4mag)/sizeof(m4mag[0]); ++i)
                            if (weaponid == m4mag[i]) { weaponInfo.DefineID.TypeSpecificID = new_Skin.M416_2; changed = true; break; }
                        for (int i = 0; i < sizeof(m4sight)/sizeof(m4sight[0]); ++i)
                            if (weaponid == m4sight[i]) { weaponInfo.DefineID.TypeSpecificID = new_Skin.M416_3; changed = true; break; }
                        for (int i = 0; i < sizeof(m4stock)/sizeof(m4stock[0]); ++i)
                            if (weaponid == m4stock[i]) { weaponInfo.DefineID.TypeSpecificID = new_Skin.M416_4; changed = true; break; }
                        for (int i = 0; i < sizeof(m4stock1)/sizeof(m4stock1[0]); ++i)
                            if (weaponid == m4stock1[i]) { weaponInfo.DefineID.TypeSpecificID = new_Skin.M416_stock; changed = true; break; }
                        for (int i = 0; i < sizeof(m4reddot)/sizeof(m4reddot[0]); ++i)
                            if (weaponid == m4reddot[i]) { weaponInfo.DefineID.TypeSpecificID = new_Skin.M416_reddot; changed = true; break; }
                        for (int i = 0; i < sizeof(m4scopeHolo)/sizeof(m4scopeHolo[0]); ++i)
                            if (weaponid == m4scopeHolo[i]) { weaponInfo.DefineID.TypeSpecificID = new_Skin.M416_holo; changed = true; break; }
                        for (int i = 0; i < sizeof(m4scope2)/sizeof(m4scope2[0]); ++i)
                            if (weaponid == m4scope2[i]) { weaponInfo.DefineID.TypeSpecificID = new_Skin.M416_x2; changed = true; break; }
                        for (int i = 0; i < sizeof(m4scope3)/sizeof(m4scope3[0]); ++i)
                            if (weaponid == m4scope3[i]) { weaponInfo.DefineID.TypeSpecificID = new_Skin.M416_x3; changed = true; break; }
                        for (int i = 0; i < sizeof(m4scope4)/sizeof(m4scope4[0]); ++i)
                            if (weaponid == m4scope4[i]) { weaponInfo.DefineID.TypeSpecificID = new_Skin.M416_x4; changed = true; break; }
                        for (int i = 0; i < sizeof(m4scope6)/sizeof(m4scope6[0]); ++i)
                            if (weaponid == m4scope6[i]) { weaponInfo.DefineID.TypeSpecificID = new_Skin.M416_x6; changed = true; break; }
                    }
                }
                if (changed) {
                    currentWeapon->OnRep_AvatarMeshChanged();
                    lastWeaponChangeTime = currentTime;
                }
            }
        }
    }

    if (localPlayer && localPlayer->AvatarComponent2) {
        auto AvatarComp = localPlayer->AvatarComponent2;
        FNetAvatarSyncData* NetAvatarComp = (FNetAvatarSyncData*)((uintptr_t)AvatarComp + 0x300);
        if (NetAvatarComp && NetAvatarComp->SlotSyncData.Num() > 0) {
            auto& Slotsybc = NetAvatarComp->SlotSyncData;
            int numSlots = Slotsybc.Num();
            for (int i = 0; i < numSlots; ++i) {
                auto& Slot = Slotsybc[i];
                if (Config["Skin::ENABLE"] && Slot.SlotID == 5) {
                    if (Slot.ItemId != new_Skin.XSuits) {
                        Slot.ItemId = new_Skin.XSuits;
                        AvatarComp->OnRep_BodySlotStateChanged();
                    }
                }
                if (Config["Skin::bag3"] && Slot.SlotID == 8) {
                    if (Slot.ItemId != bag3) {
                        Slot.ItemId = bag3;
                        AvatarComp->OnRep_BodySlotStateChanged();
                    }
                }
                
                 if (Config["Skin::bag3"] && Slot.SlotID == 11) {
                    if (Slot.ItemId != new_Skin.Parachute) {
                        Slot.ItemId = new_Skin.Parachute;
                        AvatarComp->OnRep_BodySlotStateChanged();
                    }
                }
                
                if (Config["helmett::ENABLE"] && Slot.SlotID == 9) {
                    if (Slot.ItemId != helmett3) {
                        Slot.ItemId = helmett3;
                        AvatarComp->OnRep_BodySlotStateChanged();
                    }
                }
            }
        }
    }

    if (!localPlayer || !localPlayer->CurrentVehicle || !localPlayer->CurrentVehicle->VehicleAvatar)
        return;

    auto currentVehicle = localPlayer->CurrentVehicle;
    auto vehicleAvatar = currentVehicle->VehicleAvatar;

    int defaultSkinId = vehicleAvatar->GetDefaultAvatarID();
    std::string skinIdStr = std::to_string(defaultSkinId);

    Active::SkinCarDefault = currentVehicle->GetAvatarID();
    Active::SkinCarNew = false;

    struct SkinMapEntry {
        bool enabled;
        const char* matchId;
        int skinMod;
    };

    SkinMapEntry skinMap[] = {
        { Config["Skin::Moto"],     "1901", new_Skin.Moto     },
        { Config["Skin::Dacia"],    "1903", new_Skin.Dacia    },
        { Config["Skin::Boat"],     "1911", new_Skin.Boat     },
        { Config["Skin::MiniBus"],  "1904", new_Skin.MiniBus  },
        { Config["Skin::Mirado"],   "1914", new_Skin.Mirado   },
        { Config["Skin::OMirado"],  "1915", new_Skin.OMirado  },
        { Config["Skin::Buggy"],    "1907", new_Skin.Buggy    },
        { Config["Skin::CoupeRP"],  "1961", new_Skin.CoupeRP  },
        { Config["Skin::Bigfoot"],  "1953", new_Skin.Bigfoot  },
        { Config["Skin::UAZ"],      "1908", new_Skin.UAZ      }
    };

    for (const auto& entry : skinMap) {
        if (entry.enabled && skinIdStr.find(entry.matchId) != std::string::npos) {
            Active::SkinCarMod = entry.skinMod;
            Active::SkinCarNew = true;
            break;
        }
    }

if (Active::SkinCarNew && Active::SkinCarDefault != Active::SkinCarMod) {
        if (localPlayer->CurrentVehicle && localPlayer->CurrentVehicle->VehicleAvatar)
            localPlayer->CurrentVehicle->VehicleAvatar->ChangeItemAvatar(Active::SkinCarMod, true);
    }
}
// ================================(BYPASS)=========================================== //
void DrawESP(ImDrawList *draw) {
	





	if (Config["BYPASS::LOGO"]) {

PATCH_LIB("libgcloud.so", "0xA6588", "00 20 70 47"); 	


}


if (Config["SDK::FPS"]) {
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"),0x32DA570,OBFUSCATE("78 00 A0 E3 1E FF 2F E1")).Modify();// 120 FPS
}

	if (Config["AIM::ENABLE"]) {
           draw->AddCircle(ImVec2(glWidth / 2, glHeight / 2), Config["AIM::CROSS"], IM_COL32(76, 175, 80, 255), 0, 1.5f);
}

	if (Config["SILENTAIM::ENABLE"]) {
           draw->AddCircle(ImVec2(glWidth / 2, glHeight / 2), Config["BULLET::SIZE"], IM_COL32(255, 0, 0, 255), 0, 1.5f);
}

if (Config["Antiban::ENABLE"]) {
    system(OBFUSCATE("rm -rf /data/data/com.rekoo.pubgm/shared_prefs"));
    system(OBFUSCATE("rm -rf /data/data/com.rekoo.pubgm/databases"));
    system(OBFUSCATE("rm -rf /data/data/com.rekoo.pubgm/cache"));
    system(OBFUSCATE("rm -rf /data/data/com.rekoo.pubgm/app_crashKit"));
    system(OBFUSCATE("rm -rf /data/data/com.rekoo.pubgm/app_webview"));
    system(OBFUSCATE("rm -rf /storage/emulated/0/Android/data/com.rekoo.pubgm/cache*"));
    system(OBFUSCATE("rm -rf /storage/emulated/0/Android/data/com.rekoo.pubgm/files/cacheFile.txt"));
    system(OBFUSCATE("rm -rf /storage/emulated/0/Android/data/com.rekoo.pubgm/files/login-identifier.txt"));
    system(OBFUSCATE("rm -rf /storage/emulated/0/Android/data/com.rekoo.pubgm/files/UE4Game/ShadowTrackerExtra/ShadowTrackerExtra/Saved/Avatar*"));
    system(OBFUSCATE("rm -rf /storage/emulated/0/Android/data/com.rekoo.pubgm/files/UE4Game/ShadowTrackerExtra/ShadowTrackerExtra/Saved/Collision_Detection"));
    system(OBFUSCATE("rm -rf /storage/emulated/0/Android/data/com.rekoo.pubgm/files/UE4Game/ShadowTrackerExtra/ShadowTrackerExtra/Saved/SaveGames/logininfoFile.json"));
    system(OBFUSCATE("rm -rf /storage/emulated/0/Android/data/com.rekoo.pubgm/files/UE4Game/ShadowTrackerExtra/ShadowTrackerExtra/Saved/Demos/UserReplay*"));
    system(OBFUSCATE("rm -rf /storage/emulated/0/Android/data/com.rekoo.pubgm/files/UE4Game/ShadowTrackerExtra/ShadowTrackerExtra/Saved/ImageDownload*"));
    system(OBFUSCATE("rm -rf /storage/emulated/0/Android/data/com.rekoo.pubgm/files/UE4Game/ShadowTrackerExtra/ShadowTrackerExtra/Saved/ImageDownloadMgr"));
    system(OBFUSCATE("rm -rf /storage/emulated/0/Android/data/com.rekoo.pubgm/files/UE4Game/ShadowTrackerExtra/ShadowTrackerExtra/Saved/Logs*"));
    system(OBFUSCATE("rm -rf /storage/emulated/0/Android/data/com.rekoo.pubgm/files/UE4Game/ShadowTrackerExtra/ShadowTrackerExtra/Saved/MMKV*"));
    system(OBFUSCATE("rm -rf /storage/emulated/0/Android/data/com.rekoo.pubgm/files/UE4Game/ShadowTrackerExtra/ShadowTrackerExtra/Saved/RoleInfo*"));
    system(OBFUSCATE("rm -rf /storage/emulated/0/Android/data/com.rekoo.pubgm/files/UE4Game/ShadowTrackerExtra/ShadowTrackerExtra/Saved/GameErrorNoRecords"));
    system(OBFUSCATE("rm -rf /storage/emulated/0/Android/data/com.rekoo.pubgm/files/UE4Game/ShadowTrackerExtra/ShadowTrackerExtra/Saved/StatEventReportedFlag"));
    system(OBFUSCATE("rm -rf /storage/emulated/0/tencent")); 
system(OBFUSCATE("rm -rf /touch /storage/emulated/0/tencent"));
system(OBFUSCATE("rm -rf /su -c iptables -I INPUT -s tsg.tdatamaster.com -j DROP &>/dev/null"));
system(OBFUSCATE("rm -rf /su -c iptables -I OUTPUT -s tsg.tdatamaster.com -j DROP &>/dev/null"));
system(OBFUSCATE("rm -rf /su -c iptables -I FORWARD -s tsg.tdatamaster.com -j DROP &>/dev/null"));
system(OBFUSCATE("rm -rf /su -c iptables -I INPUT -s vng.L.L. L.tencent -j DROP &>/dev/null "));             
system(OBFUSCATE("rm -rf /su -c iptables -I OUTPUT -s vng.L.L. L.tencent -j DROP &>/dev/null"));
system(OBFUSCATE("rm -rf /su -c iptables -I FORWARD -s vng.L.L. L.tencent -j DROP &>/dev/null"));
} 
		
// ========================================================================= //
if (Config["OTHER::HIDEESP"]) {
HIDEESP = false;
} else {
HIDEESP = true; }
if (HIDEESP) {
auto Actors = getActors();
int totalEnemies = 0, totalBots = 0;
ASTExtraPlayerCharacter *localPlayer = 0;
ASTExtraPlayerController *localController = 0;
// =========================================================================== //

if (Config["ESP::FPS"]) {
static float fps = 0.0f;
fps = ImGui::GetIO().Framerate;
char FPS1[32];
snprintf(FPS1, sizeof(FPS1), ICON_FA_INFO_CIRCLE" FPS : %.2f", fps);
draw->AddText({((float) density / 10.0f), 110}, IM_COL32(0,255,0,255),FPS1); }
// =========================================================================== //

// اكتور الكشف
// esp actor
for (int i = 0; i < Actors.size(); i++) {
auto Actor = Actors[i];
if (isObjectInvalid(Actor))
continue;

if (Actor->IsA(ASTExtraPlayerController::StaticClass())) {
localController = (ASTExtraPlayerController *) Actor;
break;
}
}
if (localController) {
for (int i = 0; i < Actors.size(); i++) {
auto Actor = Actors[i];
if (isObjectInvalid(Actor))
continue;

if (Actor->IsA(ASTExtraPlayerCharacter::StaticClass())) {
if (((ASTExtraPlayerCharacter *) Actor)->PlayerKey ==
localController->PlayerKey) {
localPlayer = (ASTExtraPlayerCharacter *) Actor;
break;
}
}
}


if (localPlayer) {
if (localPlayer->PartHitComponent) {
auto ConfigCollisionDistSqAngles = localPlayer->PartHitComponent->ConfigCollisionDistSqAngles;
for (int j = 0; j < ConfigCollisionDistSqAngles.Num(); j++) {
ConfigCollisionDistSqAngles[j].Angle = 90.0f;
}
localPlayer->PartHitComponent->ConfigCollisionDistSqAngles = ConfigCollisionDistSqAngles;
}
 
if (Config["AIM::ENABLE"]) {
ASTExtraPlayerCharacter* Target = GetTargetForAimBot();
if (Target) {
bool triggerOk = false;
	if (Config["AIM::TRIGGER"] != 0) {
							if (Config["AIM::TRIGGER"] == 1) {
								triggerOk = localPlayer->bIsWeaponFiring;
							} else if (Config["AIM::TRIGGER"] == 2) {
								triggerOk = localPlayer->bIsGunADS;
							} else if (Config["AIM::TRIGGER"] == 3) {
								triggerOk = localPlayer->bIsWeaponFiring && localPlayer->bIsGunADS;
							} else if (Config["AIM::TRIGGER"] == 4) {
								triggerOk = localPlayer->bIsWeaponFiring || localPlayer->bIsGunADS;
							}
} else triggerOk = true;

if (triggerOk) {
FVector targetAimPos = Target->GetBonePos("Head", {});
	if (Config["AIM::AIMPOS"] == 1) {
targetAimPos.Z -= 29.55f;
targetAimPos.Y -= 1.224f;
}

if (Config["AIM::ENABLE"]) {
    if (g_LocalPlayer->bIsGunADS && g_LocalPlayer->bIsWeaponFiring) {
        float dist = g_LocalPlayer->GetDistanceTo(Target) / 100.f;
        targetAimPos.Z -= dist * (float)Config["AIM::PERDICT"];
    }
}

auto WeaponManagerComponent = localPlayer->WeaponManagerComponent;
if (WeaponManagerComponent) {
auto propSlot = WeaponManagerComponent->GetCurrentUsingPropSlot();
if ((int)propSlot.GetValue() >= 1 && (int)propSlot.GetValue() <= 3) {
auto CurrentWeapon = (ASTExtraShootWeapon*)WeaponManagerComponent->CurrentWeaponReplicated;
if (CurrentWeapon) {
auto ShootComponent = CurrentWeapon->ShootWeaponComponent;
if (ShootComponent) {
auto EntityComponent = ShootComponent->ShootWeaponEntityComponent;
if (EntityComponent) {
float bulletSpeed = EntityComponent->BulletFireSpeed;
float gravity = -980.f;
FVector camLoc = localController->PlayerCameraManager->CameraCache.POV.Location;
FRotator currentRot = localController->PlayerCameraManager->CameraCache.POV.Rotation;
FVector targetVel;
if (auto Vehicle = Target->CurrentVehicle) {
targetVel = Vehicle->ReplicatedMovement.LinearVelocity;
} else {
targetVel = Target->GetVelocity();
}
if (g_LocalPlayer->bIsGunADS) {
if (g_LocalPlayer->bIsWeaponFiring) {
float dist = g_LocalPlayer->GetDistanceTo(Target) / 100.f; 
targetAimPos.Z -= dist * 1.0;
}}
FVector predictedPos = PredictTarget(camLoc,targetAimPos,targetVel,bulletSpeed,gravity);
FRotator targetRot = ToRotator(camLoc, predictedPos);FRotator deltaRot;
deltaRot.Pitch = targetRot.Pitch - currentRot.Pitch;
deltaRot.Yaw   = targetRot.Yaw   - currentRot.Yaw;
deltaRot.Roll  = targetRot.Roll  - currentRot.Roll;
AimSmooth(deltaRot);
if (!isnan(deltaRot.Pitch) && !isnan(deltaRot.Yaw) &&
    fabs(deltaRot.Pitch) < 1000.f && fabs(deltaRot.Yaw) < 1000.f)  {
localController->AddYawInput(
    deltaRot.Yaw / Config["AIM::SPEED_Y"]
);

localController->AddPitchInput(
    deltaRot.Pitch / Config["AIM::SPEED_X"]
);
}}}}}}}}}
		

                      FVector ViewPosY{0, 0, 0};
                        if (localPlayer) {                   
                        ViewPosY = localPlayer->GetBonePos("Head", {});
                        ViewPosY.Z += 10.f;
                         }

      if (Config["SILENTAIM::ENABLE"]) {
 auto WeaponManagerComponent = localPlayer->WeaponManagerComponent;
 if (WeaponManagerComponent) {
auto propSlot = WeaponManagerComponent->GetCurrentUsingPropSlot();
if ((int) propSlot.GetValue() >= 1 && (int) propSlot.GetValue() <= 3) {
 auto CurrentWeaponReplicated = (ASTExtraShootWeapon *) WeaponManagerComponent->CurrentWeaponReplicated;
 if (CurrentWeaponReplicated) {
 auto ShootWeaponComponent = CurrentWeaponReplicated->ShootWeaponComponent;
   if (ShootWeaponComponent) {
 int shoot_event_idx = 174;
 auto f_mprotect = [](uintptr_t addr, size_t len, int32_t prot) -> int32_t {
static_assert(PAGE_SIZE == 4096);
 constexpr size_t page_size = static_cast<size_t>(PAGE_SIZE);
 void* start = reinterpret_cast<void*>(addr & -page_size);
 uintptr_t end = (addr + len + page_size - 1) & -page_size;
 return mprotect(start, end - reinterpret_cast<uintptr_t>(start), prot);
 };
 auto VTable = (void **) ShootWeaponComponent->VTable;
 if (VTable && (VTable[shoot_event_idx] != shoot_event)) {
 orig_shoot_event = decltype(orig_shoot_event)(
 VTable[shoot_event_idx]);
 f_mprotect((uintptr_t)(&VTable[shoot_event_idx]), sizeof(uintptr_t), PROT_READ | PROT_WRITE);
 VTable[shoot_event_idx] = (void *) shoot_event;
 }
      } 
         } 
      } 
   } 
}


// =========================================================================== //
if (Config["SDK::SMALL"]) {
auto WeaponManagerComponent = localPlayer->WeaponManagerComponent;
if (WeaponManagerComponent) {
auto Slot = WeaponManagerComponent->GetCurrentUsingPropSlot();
if ((int) Slot.GetValue() >= 1 && (int) Slot.GetValue() <= 3) {
auto CurrentWeaponReplicated = (ASTExtraShootWeapon *) WeaponManagerComponent->CurrentWeaponReplicated;
if (CurrentWeaponReplicated) {
auto ShootWeaponEntityComp = CurrentWeaponReplicated->ShootWeaponEntityComp;
auto ShootWeaponEffectComp = CurrentWeaponReplicated->ShootWeaponEffectComp;
if (ShootWeaponEntityComp && ShootWeaponEffectComp) {

if (Config["SDK::SMALL"]) {
ShootWeaponEntityComp->GameDeviationFactor = 0.0f;
}

if (Config["SDK::HIT_EFFECT"]) {
    ShootWeaponEntityComp->ExtraHitPerformScale = Config["SDK::HIT"];
}

if (Config["SDK::IPADS"]) {
    localPlayer->ThirdPersonCameraComponent->SetFieldOfView(
        Config["SDK::IPADE"]
    );
}

if (Config["SDK::IPAD"]) {
    g_LocalPlayer->ThirdPersonCameraComponent->SetFieldOfView(111.0f);
}
        


                    


}}}}}

// ============================================(لكشف ألوان)============================ //
for (auto &i : Actors) {
    auto Actor = i;
    if (isObjectInvalid(Actor))
        continue;


    if (Actor->IsA(ASTExtraPlayerCharacter::StaticClass())) {
        auto Player = (ASTExtraPlayerCharacter *) Actor;


        long PlayerBoxClrCf, PlayerBoxClrCf5;
        long PlayerBoxClrCf6, PlayerBoxClrCf8,PlayerBoxClrCf9,PlayerBoxClrCf7, Alert1, Line1;
        long Bone1;int healthOutline;
        long Alert_Color = IM_COL32(0, 255, 0, 255);
        long FOV = IM_COL32(255, 0, 0, 255);				

        float Distance = localPlayer->GetDistanceTo(Player) / 100.0f;
        if (Distance > 300.0f)
            continue;

        if (Player->PlayerKey == localController->PlayerKey)
            continue;

        if (Player->TeamID == localController->TeamID)
            continue;

        if (Player->bDead)
            continue;
        if (!Player->Mesh)
            continue;
bool IsBot = IsPlayerBot(Player->PlayerUID);

if (IsBot){
      
  
            auto headPos = Player->GetBonePos("Head", {});
            headPos.Z = headPos.Z + 1.0f;
            ImVec2 headPosSC;
            totalBots++;
            PlayerBoxClrCf = IM_COL32(0, 255, 0, 255);
            PlayerBoxClrCf5 = IM_COL32(204, 204, 255, 80);
            PlayerBoxClrCf6 = IM_COL32(0, 255, 0, 155);     
            PlayerBoxClrCf8 = IM_COL32(34, 214, 97, 225);     
            PlayerBoxClrCf7 = IM_COL32(255, 255, 0, 155);   
            PlayerBoxClrCf9 = IM_COL32(255, 255, 0, 225);
            Alert1 = IM_COL32(255, 255, 0, 0);
            Line1 = IM_COL32(255, 255, 255, 255);
            Bone1 = IM_COL32(0, 255, 0, 255);
            if (Player->Health == 0.0f && !Player->bDead) {
            Alert1 = IM_COL32(255, 255, 0, 0);
            Bone1 = IM_COL32(102, 255, 255, 255);
            }
            if (!localController->LineOfSightTo(Player, {0, 0, 0}, true)) {                
                PlayerBoxClrCf5 = IM_COL32(204, 204, 255, 80);
                PlayerBoxClrCf6 = IM_COL32(0, 255, 0, 155);
                PlayerBoxClrCf8 = IM_COL32(34, 214, 97, 225);
                Bone1 = 
                IM_COL32(255, 0, 0, 255);
                if (Player->Health == 0.0f && !Player->bDead) {
          
                }
            }
            if (!localController->LineOfSightTo(localController->PlayerCameraManager, headPos, true)) {
                Alert_Color = IM_COL32(255, 0, 0, 255);    
                PlayerBoxClrCf = IM_COL32(255, 0, 0, 255);
                Alert1 = IM_COL32(255, 255, 0, 0);
                if (Player->Health == 0.0f && !Player->bDead) {
                    Alert1 = IM_COL32(255, 255, 0, 0);
                    Bone1 = IM_COL32(102, 255, 255, 255);

                }
            }
        } else {
            auto headPos = Player->GetBonePos("Head", {});
            headPos.Z = headPos.Z + 1.0f;
            ImVec2 headPosSC;
            totalEnemies++;
            PlayerBoxClrCf = IM_COL32(0, 255, 0, 255);
            PlayerBoxClrCf5 = IM_COL32(0, 191, 255, 100);
            PlayerBoxClrCf6 = IM_COL32(255, 0 ,0, 155);     
            PlayerBoxClrCf8 = IM_COL32(214, 34, 34, 225);
            PlayerBoxClrCf7 = IM_COL32(0, 255, 255, 140);  
            PlayerBoxClrCf9 = IM_COL32(34, 214, 214, 225);
            Alert1 = IM_COL32(255, 255, 0, 250);
            Line1 = IM_COL32(0, 255, 0, 255);
            Bone1 = IM_COL32(0, 255, 0, 255);

            if (Player->Health == 0.0f && !Player->bDead) {
                Alert1 = IM_COL32(255, 255, 0, 0);
                Bone1 = IM_COL32(102, 255, 255, 255);
            }
            if (!localController->LineOfSightTo(Player, {0, 0, 0}, true)) {                
                PlayerBoxClrCf5 = IM_COL32(0, 191, 255, 100);
                PlayerBoxClrCf6 = IM_COL32(255, 0 ,0, 155);
                PlayerBoxClrCf8 = IM_COL32(214, 34, 34, 225);
                Bone1 = 
                IM_COL32(255, 0, 0, 255);
                if (Player->Health == 0.0f && !Player->bDead) {
                }
            }
            if (!localController->LineOfSightTo(localController->PlayerCameraManager, headPos, true)) {
                Alert_Color = IM_COL32(255, 0, 0, 255);    
                PlayerBoxClrCf = IM_COL32(255, 0, 0, 255);
                Alert1 = IM_COL32(255, 255, 0, 0);
                Line1 = IM_COL32(255, 0, 0, 255);
                if (Player->Health == 0.0f && !Player->bDead) {
                    Alert1 = IM_COL32(255, 255, 0, 0);
                    Bone1 = IM_COL32(102, 255, 255, 255);

                }
            }
        }
  
        
// =======================================(البوت تجاهل)================================== //
                    if (Config["ESP::NoBot"]) 
                    
                      if (Player->bEnsure)
                            continue;

                    auto HeadPos = Player->GetBonePos("Head", {});
                        ImVec2 headPosSC;

                        auto RootPos = Player->GetBonePos("Root", {});
                        ImVec2 RootPosSC;

                        auto upper_r = Player->GetBonePos("upperarm_r", {});
                        ImVec2 upper_rPoSC;
                        auto lowerarm_r = Player->GetBonePos("lowerarm_r", {});
                        ImVec2 lowerarm_rPoSC;
                        auto hand_r = Player->GetBonePos("hand_r", {});
                        ImVec2 hand_rPoSC;
                        auto upper_l = Player->GetBonePos("upperarm_l", {});
                        ImVec2 upper_lPoSC;
                        auto lowerarm_l = Player->GetBonePos("lowerarm_l", {});
                        ImVec2 lowerarm_lSC;
                        auto hand_l = Player->GetBonePos("hand_l", {});
                        ImVec2 hand_lPoSC;
                        auto thigh_l = Player->GetBonePos("thigh_l", {});
                        ImVec2 thigh_lPoSC;
                        auto calf_l = Player->GetBonePos("calf_l", {});
                        ImVec2 calf_lPoSC;
                        auto foot_l = Player->GetBonePos("foot_l", {});
                        ImVec2 foot_lPoSC;
                        auto thigh_r = Player->GetBonePos("thigh_r", {});
                        ImVec2 thigh_rPoSC;
                        auto calf_r = Player->GetBonePos("calf_r", {});
                        ImVec2 calf_rPoSC;
                        auto foot_r = Player->GetBonePos("foot_r", {});
                        ImVec2 foot_rPoSC;
                        auto neck_01 = Player->GetBonePos("neck_01", {});
                        ImVec2 neck_01PoSC;
                        auto pelvis = Player->GetBonePos("pelvis", {});
                        ImVec2 pelvisPoSC;
                        int iSCOLOR;
                        iSCOLOR = IM_COL32(255, 000, 000, 255);
                        

                    bool IsVisible = localController->LineOfSightTo(Player, {0, 0, 0}, true);

                    int SCOLOR, SCOLOR2;

                    if (IsVisible)
                    {
                        SCOLOR = ImColor(0,255,0);
                        SCOLOR2 = ImColor(0,255,0);
                    }else{
                        SCOLOR = ImColor(255,0,0);
                        SCOLOR2 = ImColor(255,0,0);
                    }
                        if (W2S(HeadPos, (FVector2D *) &headPosSC) &&
                            W2S(upper_r, (FVector2D *) &upper_rPoSC) &&
                            W2S(upper_l, (FVector2D *) &upper_lPoSC) &&
                            W2S(lowerarm_r, (FVector2D *) &lowerarm_rPoSC) &&
                            W2S(hand_r, (FVector2D *) &hand_rPoSC) &&
                            W2S(lowerarm_l, (FVector2D *) &lowerarm_lSC) &&
                            W2S(hand_l, (FVector2D *) &hand_lPoSC) &&
                            W2S(thigh_l, (FVector2D *) &thigh_lPoSC) &&
                            W2S(calf_l, (FVector2D *) &calf_lPoSC) &&
                            W2S(foot_l, (FVector2D *) &foot_lPoSC) &&
                            W2S(thigh_r, (FVector2D *) &thigh_rPoSC) &&
                            W2S(calf_r, (FVector2D *) &calf_rPoSC) &&
                            W2S(foot_r, (FVector2D *) &foot_rPoSC) &&
                            W2S(neck_01, (FVector2D *) &neck_01PoSC) &&
                            W2S(pelvis, (FVector2D *) &pelvisPoSC) &&
                            W2S(RootPos, (FVector2D *) &RootPosSC)) {

                        if (Distance < 300.0f && totalEnemies > 0 || totalBots > 0) {
// =========================================(430 جوانب تحدير)================================ //
// 🔹 كود التحذير متطابق مع تصميم اللودر (360 Alert Style)
FVector2D screen(glWidth, glHeight);
FVector2D location(RootPosSC.x, headPosSC.y);

if (Config["ESP::360ALERT"]) {
    float Distance = localPlayer->GetDistanceTo(Player) / 100.0f;
    float mScale = glHeight / 1080.0f;

    float x = location.X;
    float y = location.Y;
    float screenWidth = screen.X;
    float screenHeight = screen.Y;

    char distBuf[32];
    snprintf(distBuf, sizeof(distBuf), "%0.0fm", Distance);

    // 🔸 منطق كشف خارج الشاشة ±10%
    if (x < -screenWidth / 10 || x > screenWidth + screenWidth / 10 ||
        y < -screenHeight / 10 || y > screenHeight + screenHeight / 10) {

        // 🔸 الأعلى / الأسفل
        if (y < -screenHeight / 10 || y > screenHeight + screenHeight / 10) {

            if (x > screenWidth - screenWidth / 12)
                x = screenWidth - screenWidth / 120;
            else if (x < screenWidth / 120)
                x = screenWidth / 12;

            // أسفل
            if (y > screenHeight / 2.5f) {
                ImVec2 rectMin(x - 89, screenHeight - 43);
                ImVec2 rectMax(x + 89, screenHeight + 2);
                draw->AddRect(rectMin, rectMax, IM_COL32(255, 255, 255, 255), 0, 0, 2.0f);
                draw->AddRectFilled(rectMin, rectMax, IM_COL32(255, 0, 0, 140));

                ImVec2 textSize = ImGui::CalcTextSize(distBuf);
                ImVec2 textPos(x - textSize.x / 2, screenHeight - 20 - textSize.y / 2);
                draw->AddText(
    NULL,
    (float)Config["TEST"],   // حجم الخط جاي من جافا
    textPos,
    IM_COL32(255, 255, 255, 255),
    distBuf
);
            }
            // أعلى
            else {
                ImVec2 rectMin(x - 89, 43);
                ImVec2 rectMax(x + 89, -2);
                draw->AddRect(rectMin, rectMax, IM_COL32(255, 255, 255, 255), 0, 0, 2.0f);
                draw->AddRectFilled(rectMin, rectMax, IM_COL32(255, 0, 0, 140));

                ImVec2 textSize = ImGui::CalcTextSize(distBuf);
                ImVec2 textPos(x - textSize.x / 2, 25 - textSize.y / 2);
              draw->AddText(
    NULL,
    (float)Config["TEST"],   // حجم الخط جاي من جافا
    textPos,
    IM_COL32(255, 255, 255, 255),
    distBuf
);
            }
        }

        // 🔸 اليمين / اليسار
        else if (x < -screenWidth / 10 || x > screenWidth + screenWidth / 10) {

            if (y > screenHeight - screenHeight / 12)
                y = screenHeight - screenHeight / 120;
            else if (y < screenHeight / 120)
                y = screenHeight / 12;

            // يمين
            if (x > screenWidth / 2) {
                ImVec2 rectMin(screenWidth - 77, y - 30);
                ImVec2 rectMax(screenWidth + 2, y + 30);
                draw->AddRect(rectMin, rectMax, IM_COL32(255, 255, 255, 255), 0, 0, 2.0f);
                draw->AddRectFilled(rectMin, rectMax, IM_COL32(255, 0, 0, 140));

                ImVec2 textSize = ImGui::CalcTextSize(distBuf);
                ImVec2 textPos(screenWidth - screenWidth / 80 - textSize.x / 2, y + 10 - textSize.y / 2);
                draw->AddText(
    NULL,
    (float)Config["TEST"],   // حجم الخط من الجافا
    textPos,
    IM_COL32(255, 255, 255, 255),
    distBuf);
            }
            // يسار
            else {
                ImVec2 rectMin(0 + 77, y - 30);
                ImVec2 rectMax(0 - 2, y + 30);
                draw->AddRect(rectMin, rectMax, IM_COL32(255, 255, 255, 255), 0, 0, 2.0f);
                draw->AddRectFilled(rectMin, rectMax, IM_COL32(255, 0, 0, 140));

                ImVec2 textSize = ImGui::CalcTextSize(distBuf);
                ImVec2 textPos(screenWidth / 80 - textSize.x / 2, y + 10 - textSize.y / 2);
                draw->AddText(
    NULL,
    (float)Config["TEST"],   // حجم الخط
    textPos,
    IM_COL32(255, 255, 255, 255),
    distBuf
);
            }
        }
    }
}


if (Config["ESP::RADAR"]) {
    // ✅ فحص القيم وطباعة أي مشكلة
    if (!Player) { 
        printf("[Radar] Player = nullptr\n");
    }
    if (!localPlayer) { 
        printf("[Radar] localPlayer = nullptr\n");
    }
    if (!localController) { 
        printf("[Radar] localController = nullptr\n");
    }
if (Config["RADAR::X"] == 0 || Config["RADAR::Y"] == 0) {
    printf("[Radar] RadarX/Y = 0 (القيم صفر)\n");

    Config["RADAR::X"] = 100;
    Config["RADAR::Y"] = 100;
}

    // ✅ حدد مكان وحجم الرادار
    struct Vector3 Pos;
    Pos.X = (float)Config["RADAR::X"];
    Pos.Y = (float)Config["RADAR::Y"];

    struct Vector3 Size;
    Size.X = 200.0f;
    Size.Y = 210.0f;

    float RadarCenterX = Pos.X + (Size.X / 2);
    float RadarCenterY = Pos.Y + (Size.Y / 2);

    // ✅ ألوان الدوائر
    ImColor CircleColor = ImColor(0, 0, 0, 30);
    ImColor PointColor  = ImColor(255, 255, 255, 200);

    // ✅ رسم الرادار الأساسي دائماً
    draw->AddCircleFilled(ImVec2(RadarCenterX, RadarCenterY), 100.f, CircleColor, 32);
    draw->AddCircle(ImVec2(RadarCenterX, RadarCenterY), 100.f, PointColor, 32);
    draw->AddCircle(ImVec2(RadarCenterX, RadarCenterY), 80.f, PointColor, 32);
    draw->AddCircle(ImVec2(RadarCenterX, RadarCenterY), 60.f, PointColor, 32);
    draw->AddCircle(ImVec2(RadarCenterX, RadarCenterY), 25.f, PointColor, 32);
    draw->AddCircleFilled(ImVec2(RadarCenterX, RadarCenterY), 3.f, PointColor, 32);

    // ✅ إذا كانت البيانات متوفرة، يرسم النقطة الخاصة بالعدو
    if (Player && localPlayer && localController && 
        Player->RootComponent && localPlayer->RootComponent && localController->PlayerCameraManager) {

        FVector MyPosition;
        if (auto* VehicleA = Player->CurrentVehicle; VehicleA && VehicleA->RootComponent)
            MyPosition = VehicleA->RootComponent->RelativeLocation;
        else
            MyPosition = Player->RootComponent->RelativeLocation;

        FVector EnemyPosition;
        if (auto* VehicleB = localPlayer->CurrentVehicle; VehicleB && VehicleB->RootComponent)
            EnemyPosition = VehicleB->RootComponent->RelativeLocation;
        else
            EnemyPosition = localPlayer->RootComponent->RelativeLocation;

        bool out = false;
        FVector RadarSketch = WorldToRadar(
            localController->PlayerCameraManager->CameraCache.POV.Rotation.Yaw,
            MyPosition, EnemyPosition,
            Pos.X, Pos.Y,
            Vector3(Size.X, Size.Y, 0),
            out
        );

        // ✅ فحص إذا العدو مرئي لتغيير اللون
        bool IsVisible = false;
        if (localController)
            IsVisible = localController->LineOfSightTo(Player, localController->PlayerCameraManager->CameraCache.POV.Location, false);

        ImColor EnemyColor = IsVisible ? ImColor(0, 255, 0, 255) : ImColor(255, 0, 0, 255);

        // ✅ رسم النقطة داخل الرادار باللون المناسب
        if (RadarSketch.X >= Pos.X && RadarSketch.X <= Pos.X + Size.X &&
            RadarSketch.Y >= Pos.Y && RadarSketch.Y <= Pos.Y + Size.Y) {
            draw->AddCircleFilled(ImVec2(RadarSketch.X, RadarSketch.Y), 5, EnemyColor, 32);
        } else {
            printf("[Radar] النقطة خارج حدود الرادار\n");
        }
    } else {
        printf("[Radar] أحد المكونات غير مهيأ بالكامل، تم رسم الرادار بدون النقطة\n");
    }
}
// ===========================================(360 تحدير)============================== //
                                        if (Config["ESP::ALERT"]) {
                            bool shit = false;
                            FVector MyPosition, EnemyPosition;
                            ASTExtraVehicleBase * CurrentVehiclea = Player->CurrentVehicle;
                            if (CurrentVehiclea) { 
                                MyPosition = CurrentVehiclea->RootComponent->RelativeLocation;
                            } else {
                                MyPosition = Player->RootComponent->RelativeLocation;
                            }
                            ASTExtraVehicleBase * CurrentVehicle = localPlayer->CurrentVehicle;
                            if (CurrentVehicle) {
                                EnemyPosition = CurrentVehicle->RootComponent->RelativeLocation;
                            } else { 
                                EnemyPosition = localPlayer->RootComponent->RelativeLocation;
                            }
                            FVector EntityPos = WorldToRadar(localController->PlayerCameraManager->CameraCache.POV.Rotation.Yaw, MyPosition, EnemyPosition, NULL, NULL, Vector3(glWidth, glHeight, 0), shit);  
                            FVector angle = FVector();
                            Vector3 forward = Vector3((float)(glWidth / 2) - EntityPos.X, (float)(glHeight / 2) - EntityPos.Y, 0.0f);  
                            VectorAnglesRadar(forward, angle);
                            const auto angle_yaw_rad = DEG2RAD(angle.Y + 180.f);
                            const auto new_point_x = (glWidth / 2) + (55/*alert dist from me*/) / 2 * 8 * cosf(angle_yaw_rad);  
                            const auto new_point_y = (glHeight / 2) + (55/*alert dist from me*/) / 2 * 8 * sinf(angle_yaw_rad);  
                            std::array<Vector3, 3> points { Vector3(new_point_x - ((90) / 4 + 3.5f) / 2, new_point_y - ((55) / 4 + 3.5f) / 2, 0.f), Vector3(new_point_x + ((90) / 4 + 3.5f) / 4, new_point_y, 0.f), Vector3(new_point_x - ((90) / 4 + 3.5f) / 2, new_point_y + ((55) / 4 + 3.5f) / 2, 0.f)};
                          
      
        
        std::string s;
        s += std::to_string((int)Distance);   
        auto textSize = ImGui::CalcTextSize(s.c_str(), 0, ((float) density / 20.0f));
        draw->AddText(NULL, ((float) density / 20.0f), {new_point_x - (textSize.x / 2), new_point_y + 7.f}, IM_COL32(255,255,255,255), s.c_str());                 
        RotateTriangle(points, angle.Y + 180.f);  
     draw->AddCircle(ImVec2(new_point_x, new_point_y), 13.0f, IM_COL32(255,255,255,255));    
        draw->AddCircleFilled(ImVec2(new_point_x, new_point_y), 8.0f, Alert_Color);

 }
							

// =======================================(الخط كشف)================================== //
if (Config["ESP::LINE"]) {			
    if (Player->bEnsure) {
        draw->AddLine(
            ImVec2((float)glWidth / 2, 95),  
            ImVec2(headPosSC.x, headPosSC.y - 30.0f), 
            IM_COL32(255, 255, 255, 230),
            0.01f
        );
    } else {
        draw->AddLine(
            ImVec2((float)glWidth / 2, 95),
            ImVec2(headPosSC.x, headPosSC.y - 30.0f),
            Line1,
            0.01f
        );
    }
}
// =========================================(صندوق كشف)================================ //

	if (Config["ESP::BOX"]) {
                                float boxHeight = abs(headPosSC.y - RootPosSC.y);
        float boxWidth = boxHeight * 0.65f;
        Box4Line(draw, 0.5f, headPosSC.x - (boxWidth / 2), headPosSC.y, boxWidth, boxHeight,  PlayerBoxClrCf);
        }
                            
        
         

// ===========================================(دم كشف)============================== //
    if (Config["ESP::HEALTH"]) {
    int CurHP = (int)std::max(0, std::min((int)Player->Health, (int)Player->HealthMax));
    int MaxHP = (int)Player->HealthMax;
    long HPColor32 = PlayerBoxClrCf8;

    if (Player->Health == 0.0f && !Player->bDead)
    {
        HPColor32 = PlayerBoxClrCf9;
        CurHP = Player->NearDeathBreath;
        if (Player->NearDeatchComponent)
            MaxHP = Player->NearDeatchComponent->BreathMax;
    }

    float barWidth = density / 6.0f;
    barWidth -= std::min(((barWidth / 2) / 700.0f) * Distance, barWidth / 2);

    float baseHpHeight = barWidth * 0.15f;
    float hpHeight = baseHpHeight - 4.0f;
    if (hpHeight < 1.0f) hpHeight = 1.0f;
    
    float topHeight = baseHpHeight * 1.03f;

    float flagWidth  = topHeight * 1.5f;
    float flagHeight = topHeight * 0.9f;

    float totalWidth = (barWidth + flagWidth + 4.0f) * 0.80f;

    ImVec2 vStartTop = { headPosSC.x - (totalWidth / 2), headPosSC.y - (topHeight * 3.0f) };
    ImVec2 vEndTop   = { vStartTop.x + totalWidth, vStartTop.y + topHeight };

    ImU32 topColor = IM_COL32(53, 60, 79, 255);
    draw->AddRectFilled(vStartTop, vEndTop, topColor, 0);

    float flagY = vStartTop.y + (topHeight / 2) - (flagHeight / 2);
    ImVec2 flagStart = { vStartTop.x + 2.0f, flagY };
    ImVec2 flagEnd   = { flagStart.x + flagWidth, flagY + flagHeight };

    if (Config["ESP::TeamID"]) {
        std::string s = std::to_string(Player->TeamID);

        float fontSize = flagHeight * 1.0f;
        ImVec2 textSize = ImGui::CalcTextSize(s.c_str(), nullptr, false, 0.0f);

        ImVec2 textPos = {
            flagStart.x + (flagWidth / 2.0f) - (textSize.x / 2) + 2.0f,
            flagStart.y + (flagHeight / 2.0f) - (textSize.y / 2) + 1.0f
        };

        draw->AddText(NULL, fontSize, textPos, IM_COL32(255, 255, 255, 255), s.c_str());
    }

    ImVec2 vStartHP = { vStartTop.x, vEndTop.y };
    ImVec2 vEndHP   = { vEndTop.x, vStartHP.y + hpHeight };
    float hpFilledWidth = (CurHP / (float)MaxHP) * totalWidth;
    ImVec2 vEndHPFinal = { vStartTop.x + hpFilledWidth, vStartHP.y + hpHeight };
    draw->AddRectFilled(vStartHP, vEndHPFinal, HPColor32, 0);
}
             if (Config["ESP::HEALTH1"]) {
    int CurHP = (int)std::max(0, std::min((int)Player->Health, (int)Player->HealthMax));
    int MaxHP = (int)Player->HealthMax;        
    long HPColor = PlayerBoxClrCf6;

    if (Player->Health == 0.0f && !Player->bDead) {
        HPColor = PlayerBoxClrCf7;
        CurHP = Player->NearDeathBreath;
        if (Player->NearDeatchComponent) {
            MaxHP = Player->NearDeatchComponent->BreathMax;
        }
    }

    float boxWidth = density / 6.0f;
    boxWidth -= std::min(((boxWidth / 2) / 700.0f) * Distance, boxWidth / 2);
    float boxHeight = boxWidth * 0.17f;                
    ImVec2 vStart = { headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 2.5f) };

    ImVec2 vEndFilled = { vStart.x + (CurHP * boxWidth / MaxHP), vStart.y + boxHeight };
    ImVec2 vEndRect   = { vStart.x + boxWidth, vStart.y + boxHeight };

    // ✅ تغيير الشكل فقط (بدون لمس اللون/المكان/الحجم)
    draw->AddRectFilled(vStart, vEndFilled, HPColor, 2.0f);   // 2.0f = زوايا ناعمة شوي
    draw->AddRect(vStart, vEndRect, healthOutline, 2.0f);     // إطار بنفس الزوايا
}


    if (Config["ESP::HEALTH2"]) {
    int CurHP = (int) std::max(0, std::min((int) Player->Health, (int) Player->HealthMax));
    int MaxHP = (int) Player->HealthMax;        
    long HPColor = PlayerBoxClrCf6;

    if (Player->Health == 0.0f && !Player->bDead) {
        HPColor = PlayerBoxClrCf7;
        CurHP = Player->NearDeathBreath;
        if (Player->NearDeatchComponent) {
            MaxHP = Player->NearDeatchComponent->BreathMax;
        }
    }
    float boxHeight = abs(headPosSC.y - RootPosSC.y); 
    float boxWidth = 5.0f; 

    ImVec2 vStart = { headPosSC.x + 15.0f, headPosSC.y };
    ImVec2 vEndFilled = { vStart.x + boxWidth, vStart.y + (boxHeight * (CurHP / (float)MaxHP)) };
    ImVec2 vEndRect = { vStart.x + boxWidth, vStart.y + boxHeight };

    draw->AddRectFilled(vStart, vEndFilled, HPColor);
    draw->AddRect(vStart, vEndRect, healthOutline);   
    draw->AddRect(vStart, vEndRect, healthOutline);  
}
                                      
    
// ===================================(دول أعلام كشف)==================================== //
               if (Config["ESP::science"]) {
TextureInfo textureInfo{}; float boxWidth = density / 1.6f; boxWidth -= std::min(((boxWidth / 2) / 0.001f) * Distance,boxWidth / 2); float boxHeight = boxWidth * 0.45f;
if(strstr(Player->Nation.ToString(), "AG")){ textureInfo = ag;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, ag.textureId); }else if(strstr(Player->Nation.ToString(), "AM")){textureInfo = am;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, am.textureId); }else if(strstr(Player->Nation.ToString(), "AR")){textureInfo = ar;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, ar.textureId); }else if(strstr(Player->Nation.ToString(), "AT")){textureInfo = at;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, at.textureId); }else if(strstr(Player->Nation.ToString(), "AU")){textureInfo = au;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, au.textureId); }else if(strstr(Player->Nation.ToString(), "AW")){textureInfo = aw;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, aw.textureId); }else if(strstr(Player->Nation.ToString(), "AX")){textureInfo = ax;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, ax.textureId); }else if(strstr(Player->Nation.ToString(), "AZ")){textureInfo = az;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, az.textureId); }else if(strstr(Player->Nation.ToString(), "BA")){textureInfo = ba;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, ba.textureId); }else if(strstr(Player->Nation.ToString(), "BB")){textureInfo = bb;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, bb.textureId); }else if(strstr(Player->Nation.ToString(), "BD")){textureInfo = bd;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, bd.textureId); }else if(strstr(Player->Nation.ToString(), "BE")){textureInfo = be;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, be.textureId); }else if(strstr(Player->Nation.ToString(), "BF")){textureInfo = bf;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, bf.textureId); }else if(strstr(Player->Nation.ToString(), "BG")){textureInfo = bg;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, bg.textureId); }else if(strstr(Player->Nation.ToString(), "BH")){textureInfo = bh;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, bh.textureId); }else if(strstr(Player->Nation.ToString(), "BI")){textureInfo = bi;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, bi.textureId); }else if(strstr(Player->Nation.ToString(), "BJ")){textureInfo = bj;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, bj.textureId); }else if(strstr(Player->Nation.ToString(), "BL")){textureInfo = bl;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, bl.textureId); }else if(strstr(Player->Nation.ToString(), "BM")){textureInfo = bm;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, bm.textureId); }else if(strstr(Player->Nation.ToString(), "BN")){textureInfo = bn;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, bn.textureId); }else if(strstr(Player->Nation.ToString(), "BO")){textureInfo = bo;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, bo.textureId); }else if(strstr(Player->Nation.ToString(), "BQ")){textureInfo = bq;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, bq.textureId); }else if(strstr(Player->Nation.ToString(), "BR")){textureInfo = br;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, br.textureId); }else if(strstr(Player->Nation.ToString(), "BS")){textureInfo = bs;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, bs.textureId); }else if(strstr(Player->Nation.ToString(), "BT")){textureInfo = bt;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, bt.textureId); }else if(strstr(Player->Nation.ToString(), "BV")){textureInfo = bv;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, bv.textureId); }else if(strstr(Player->Nation.ToString(), "PW")){textureInfo = bw;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, bw.textureId); }else if(strstr(Player->Nation.ToString(), "BY")){textureInfo = by;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, by.textureId); }else if(strstr(Player->Nation.ToString(), "BZ")){textureInfo = bz;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, bz.textureId); }else if(strstr(Player->Nation.ToString(), "CA")){textureInfo = ca;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, ca.textureId); }else if(strstr(Player->Nation.ToString(), "CC")){textureInfo = cc;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, cc.textureId); }else if(strstr(Player->Nation.ToString(), "CD")){textureInfo = cd;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, cd.textureId); }else if(strstr(Player->Nation.ToString(), "CF")){textureInfo = cf;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, cf.textureId); }else if(strstr(Player->Nation.ToString(), "CG")){textureInfo = cg;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, cg.textureId); }else if(strstr(Player->Nation.ToString(), "CH")){textureInfo = ch;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, ch.textureId); }else if(strstr(Player->Nation.ToString(), "CI")){textureInfo = ci;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, ci.textureId); }else if(strstr(Player->Nation.ToString(), "CK")){textureInfo = ck;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, ck.textureId); }else if(strstr(Player->Nation.ToString(), "CL")){textureInfo = cl;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, cl.textureId); }else if(strstr(Player->Nation.ToString(), "CM")){textureInfo = cm;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, cm.textureId); }else if(strstr(Player->Nation.ToString(), "CN")){textureInfo = cn;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, cn.textureId); }else if(strstr(Player->Nation.ToString(), "CO")){textureInfo = co;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, co.textureId); }else if(strstr(Player->Nation.ToString(), "cr")){textureInfo = cr;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, cr.textureId); }else if(strstr(Player->Nation.ToString(), "CS")){textureInfo = cs;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, cs.textureId); }else if(strstr(Player->Nation.ToString(), "CU")){textureInfo = cu;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, cu.textureId); }else if(strstr(Player->Nation.ToString(), "CV")){textureInfo = cv;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, cv.textureId); }else if(strstr(Player->Nation.ToString(), "CW")){textureInfo = cw;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, cw.textureId); }else if(strstr(Player->Nation.ToString(), "CX")){textureInfo = cx;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, cx.textureId); }else if(strstr(Player->Nation.ToString(), "CY")){textureInfo = cy;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, cy.textureId); }else if(strstr(Player->Nation.ToString(), "CZ")){textureInfo = cz;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, cz.textureId); }else if(strstr(Player->Nation.ToString(), "DA")){textureInfo = da;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, da.textureId); }else if(strstr(Player->Nation.ToString(), "DE")){textureInfo = de;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, de.textureId); }else if(strstr(Player->Nation.ToString(), "DJ")){textureInfo = dj;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, dj.textureId); }else if(strstr(Player->Nation.ToString(), "DK")){textureInfo = dk;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, dk.textureId); }else if(strstr(Player->Nation.ToString(), "DM")){textureInfo = dm;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, dm.textureId); }else if(strstr(Player->Nation.ToString(), "EC")){textureInfo = ec;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, ec.textureId); }else if(strstr(Player->Nation.ToString(), "EE")){textureInfo = ee;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, ee.textureId); }else if(strstr(Player->Nation.ToString(), "EH")){textureInfo = eh;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, eh.textureId); }else if(strstr(Player->Nation.ToString(), "EL")){textureInfo = el;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, el.textureId); }else if(strstr(Player->Nation.ToString(), "EN")){textureInfo = en;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, en.textureId); }else if(strstr(Player->Nation.ToString(), "ER")){textureInfo = er;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, er.textureId); }else if(strstr(Player->Nation.ToString(), "ES")){textureInfo = es;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, es.textureId); }else if(strstr(Player->Nation.ToString(), "ET")){textureInfo = et;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, et.textureId); }else if(strstr(Player->Nation.ToString(), "FI")){textureInfo = fi;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, fi.textureId); }else if(strstr(Player->Nation.ToString(), "FJ")){textureInfo = fj;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, fj.textureId); }else if(strstr(Player->Nation.ToString(), "FK")){textureInfo = fk;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, fk.textureId); }else if(strstr(Player->Nation.ToString(), "FM")){textureInfo = fm;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, fm.textureId); }else if(strstr(Player->Nation.ToString(), "FO")){textureInfo = fo;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, fo.textureId); }else if(strstr(Player->Nation.ToString(), "FR")){textureInfo = fr;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, fr.textureId); }else if(strstr(Player->Nation.ToString(), "G1")){textureInfo = g1;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, g1.textureId); }else if(strstr(Player->Nation.ToString(), "G2")){textureInfo = g2;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, g2.textureId); }else if(strstr(Player->Nation.ToString(), "GA")){textureInfo = ga;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, ga.textureId); }else if(strstr(Player->Nation.ToString(), "GB")){textureInfo = gb;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, gb.textureId); }else if(strstr(Player->Nation.ToString(), "GD")){textureInfo = gd;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, gd.textureId); }else if(strstr(Player->Nation.ToString(), "GE")){textureInfo = ge;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, ge.textureId); }else if(strstr(Player->Nation.ToString(), "GF")){textureInfo = gf;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, gf.textureId); }else if(strstr(Player->Nation.ToString(), "GG")){textureInfo = gg;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, gg.textureId); }else if(strstr(Player->Nation.ToString(), "GH")){textureInfo = gh;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, gh.textureId); }else if(strstr(Player->Nation.ToString(), "GI")){textureInfo = gi;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, gi.textureId); }else if(strstr(Player->Nation.ToString(), "GL")){textureInfo = gl;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, gl.textureId); }else if(strstr(Player->Nation.ToString(), "GM")){textureInfo = gm;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, gm.textureId); }else if(strstr(Player->Nation.ToString(), "GN")){textureInfo = gn;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, gn.textureId); }else if(strstr(Player->Nation.ToString(), "GP")){textureInfo = gp;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, gp.textureId); }else if(strstr(Player->Nation.ToString(), "GQ")){textureInfo = gq;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, gq.textureId); }else if(strstr(Player->Nation.ToString(), "GR")){textureInfo = gr;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, gr.textureId); }else if(strstr(Player->Nation.ToString(), "GS")){textureInfo = gs;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, gs.textureId); }else if(strstr(Player->Nation.ToString(), "GT")){textureInfo = gt;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, gt.textureId); }else if(strstr(Player->Nation.ToString(), "GU")){textureInfo = gu;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, gu.textureId); }else if(strstr(Player->Nation.ToString(), "GW")){textureInfo = gw;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, gw.textureId); }else if(strstr(Player->Nation.ToString(), "GY")){textureInfo = gy;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, gy.textureId); }else if(strstr(Player->Nation.ToString(), "HI")){textureInfo = hi;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, hi.textureId); }else if(strstr(Player->Nation.ToString(), "HK")){textureInfo = hk;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, hk.textureId); }else if(strstr(Player->Nation.ToString(), "HM")){textureInfo = hm;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, hm.textureId); }else if(strstr(Player->Nation.ToString(), "HN")){textureInfo = hn;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, hn.textureId); }else if(strstr(Player->Nation.ToString(), "HR")){textureInfo = hr;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, hr.textureId); }else if(strstr(Player->Nation.ToString(), "HT")){textureInfo = ht;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, ht.textureId); }else if(strstr(Player->Nation.ToString(), "HU")){textureInfo = hu;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, hu.textureId); }else if(strstr(Player->Nation.ToString(), "ID")){textureInfo = id;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, id.textureId); }else if(strstr(Player->Nation.ToString(), "IE")){textureInfo = ie;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, ie.textureId); }else if(strstr(Player->Nation.ToString(), "IL")){textureInfo = il;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, il.textureId); }else if(strstr(Player->Nation.ToString(), "IM")){textureInfo = im;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, im.textureId); }else if(strstr(Player->Nation.ToString(), "IN")){textureInfo = in;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, in.textureId); }else if(strstr(Player->Nation.ToString(), "IO")){textureInfo = io;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, io.textureId); }else if(strstr(Player->Nation.ToString(), "IR")){textureInfo = ir;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, ir.textureId); }else if(strstr(Player->Nation.ToString(), "IS")){textureInfo = is;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, is.textureId); }else if(strstr(Player->Nation.ToString(), "IT")){textureInfo = it;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, it.textureId); }else if(strstr(Player->Nation.ToString(), "JA")){textureInfo = ja;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, ja.textureId); }else if(strstr(Player->Nation.ToString(), "JE")){textureInfo = je;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, je.textureId); }else if(strstr(Player->Nation.ToString(), "JM")){textureInfo = jm;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, jm.textureId); }else if(strstr(Player->Nation.ToString(), "JO")){textureInfo = jo;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, jo.textureId); }else if(strstr(Player->Nation.ToString(), "JP")){textureInfo = jp;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, jp.textureId); }else if(strstr(Player->Nation.ToString(), "KA")){textureInfo = ka;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, ka.textureId); }else if(strstr(Player->Nation.ToString(), "KE")){textureInfo = ke;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, ke.textureId); }else if(strstr(Player->Nation.ToString(), "KG")){textureInfo = kg;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, kg.textureId); }else if(strstr(Player->Nation.ToString(), "KH")){textureInfo = kh;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, kh.textureId); }else if(strstr(Player->Nation.ToString(), "KI")){textureInfo = ki;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, ki.textureId); }else if(strstr(Player->Nation.ToString(), "KL")){textureInfo = kl;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, kl.textureId); }else if(strstr(Player->Nation.ToString(), "KM")){textureInfo = km;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, km.textureId); }else if(strstr(Player->Nation.ToString(), "KN")){textureInfo = kn;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, kn.textureId); }else if(strstr(Player->Nation.ToString(), "KO")){textureInfo = ko;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, ko.textureId); }else if(strstr(Player->Nation.ToString(), "KP")){textureInfo = kp;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, kp.textureId); }else if(strstr(Player->Nation.ToString(), "KR")){textureInfo = kr;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, kr.textureId); }else if(strstr(Player->Nation.ToString(), "KW")){textureInfo = kw;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, kw.textureId); }else if(strstr(Player->Nation.ToString(), "KY")){textureInfo = ky;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, ky.textureId); }else if(strstr(Player->Nation.ToString(), "KZ")){textureInfo = kz;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, kz.textureId); }else if(strstr(Player->Nation.ToString(), "LA")){textureInfo = la;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, la.textureId); }else if(strstr(Player->Nation.ToString(), "LB")){textureInfo = lb;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, lb.textureId); }else if(strstr(Player->Nation.ToString(), "LC")){textureInfo = lc;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, lc.textureId); }else if(strstr(Player->Nation.ToString(), "LI")){textureInfo = li;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, li.textureId); }else if(strstr(Player->Nation.ToString(), "LK")){textureInfo = lk;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, lk.textureId); }else if(strstr(Player->Nation.ToString(), "LO")){textureInfo = lo;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, lo.textureId); }else if(strstr(Player->Nation.ToString(), "LR")){textureInfo = lr;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, lr.textureId); }else if(strstr(Player->Nation.ToString(), "LS")){textureInfo = ls;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, ls.textureId); }else if(strstr(Player->Nation.ToString(), "LT")){textureInfo = lt;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, lt.textureId); }else if(strstr(Player->Nation.ToString(), "LU")){textureInfo = lu;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, lu.textureId); }else if(strstr(Player->Nation.ToString(), "LV")){textureInfo = lv;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, lv.textureId); }else if(strstr(Player->Nation.ToString(), "LY")){textureInfo = ly;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, ly.textureId); }else if(strstr(Player->Nation.ToString(), "MA")){textureInfo = ma;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, ma.textureId); }else if(strstr(Player->Nation.ToString(), "MC")){textureInfo = mc;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, mc.textureId); }else if(strstr(Player->Nation.ToString(), "MD")){textureInfo = md;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, md.textureId); }else if(strstr(Player->Nation.ToString(), "ME")){textureInfo = me;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, me.textureId); }else if(strstr(Player->Nation.ToString(), "MF")){textureInfo = mf;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, mf.textureId); }else if(strstr(Player->Nation.ToString(), "MG")){textureInfo = mg;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, mg.textureId); }else if(strstr(Player->Nation.ToString(), "MH")){textureInfo = mh;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, mh.textureId); }else if(strstr(Player->Nation.ToString(), "MK")){textureInfo = mk;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, mk.textureId); }else if(strstr(Player->Nation.ToString(), "ML")){textureInfo = ml;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, ml.textureId); }else if(strstr(Player->Nation.ToString(), "MM")){textureInfo = mm;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, mm.textureId); }else if(strstr(Player->Nation.ToString(), "MN")){textureInfo = mn;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, mn.textureId); }else if(strstr(Player->Nation.ToString(), "MO")){textureInfo = mo;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, mo.textureId); }else if(strstr(Player->Nation.ToString(), "MP")){textureInfo = mp;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, mp.textureId); }else if(strstr(Player->Nation.ToString(), "MQ")){textureInfo = mq;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, mq.textureId); }else if(strstr(Player->Nation.ToString(), "MR")){textureInfo = mr;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, mr.textureId); }else if(strstr(Player->Nation.ToString(), "MS")){textureInfo = ms;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, ms.textureId); }else if(strstr(Player->Nation.ToString(), "MT")){textureInfo = mt;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, mt.textureId); }else if(strstr(Player->Nation.ToString(), "MU")){textureInfo = mu;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, mu.textureId); }else if(strstr(Player->Nation.ToString(), "MV")){textureInfo = mv;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, mv.textureId); }else if(strstr(Player->Nation.ToString(), "MW")){textureInfo = mw;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, mw.textureId); }else if(strstr(Player->Nation.ToString(), "MY")){textureInfo = my;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, my.textureId); }else if(strstr(Player->Nation.ToString(), "MZ")){textureInfo = mz;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, mz.textureId); }else if(strstr(Player->Nation.ToString(), "NA")){textureInfo = na;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, na.textureId); }else if(strstr(Player->Nation.ToString(), "NC")){textureInfo = nc;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, nc.textureId); }else if(strstr(Player->Nation.ToString(), "NE")){textureInfo = ne;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, ne.textureId); }else if(strstr(Player->Nation.ToString(), "NF")){textureInfo = nf;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, nf.textureId); }else if(strstr(Player->Nation.ToString(), "NG")){textureInfo = ng;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, ng.textureId); }else if(strstr(Player->Nation.ToString(), "NI")){textureInfo = ni;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, ni.textureId); }else if(strstr(Player->Nation.ToString(), "NL")){textureInfo = nl;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, nl.textureId); }else if(strstr(Player->Nation.ToString(), "NP")){textureInfo = np;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, np.textureId); }else if(strstr(Player->Nation.ToString(), "NR")){textureInfo = nr;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, nr.textureId); }else if(strstr(Player->Nation.ToString(), "NU")){textureInfo = nu;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, nu.textureId); }else if(strstr(Player->Nation.ToString(), "NZ")){textureInfo = nz;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, nz.textureId); }else if(strstr(Player->Nation.ToString(), "OM")){textureInfo = om;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, om.textureId); }else if(strstr(Player->Nation.ToString(), "PA")){textureInfo = pa;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, pa.textureId); }else if(strstr(Player->Nation.ToString(), "PE")){textureInfo = pe;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, pe.textureId); }else if(strstr(Player->Nation.ToString(), "PF")){textureInfo = pf;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, pf.textureId); }else if(strstr(Player->Nation.ToString(), "PG")){textureInfo = pg;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, pg.textureId); }else if(strstr(Player->Nation.ToString(), "PH")){textureInfo = ph;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, ph.textureId); }else if(strstr(Player->Nation.ToString(), "PK")){textureInfo = pk;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, pk.textureId); }else if(strstr(Player->Nation.ToString(), "PL")){textureInfo = pl;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, pl.textureId); }else if(strstr(Player->Nation.ToString(), "PM")){textureInfo = pm;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, pm.textureId); }else if(strstr(Player->Nation.ToString(), "PN")){textureInfo = pn;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, pn.textureId); }else if(strstr(Player->Nation.ToString(), "PR")){textureInfo = pr;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, pr.textureId); }else if(strstr(Player->Nation.ToString(), "PS")){textureInfo = ps;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, ps.textureId); }else if(strstr(Player->Nation.ToString(), "PT")){textureInfo = pt;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, pt.textureId); }else if(strstr(Player->Nation.ToString(), "PW")){textureInfo = pw;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, pw.textureId); }else if(strstr(Player->Nation.ToString(), "PY")){textureInfo = py;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, py.textureId); }else if(strstr(Player->Nation.ToString(), "qa")){textureInfo = qa;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, qa.textureId); }else if(strstr(Player->Nation.ToString(), "RE")){textureInfo = re;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, re.textureId); }else if(strstr(Player->Nation.ToString(), "RO")){textureInfo = ro;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, ro.textureId); }else if(strstr(Player->Nation.ToString(), "RS")){textureInfo = rs;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, rs.textureId); }else if(strstr(Player->Nation.ToString(), "RU")){textureInfo = ru;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, ru.textureId); }else if(strstr(Player->Nation.ToString(), "RW")){textureInfo = rw;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, rw.textureId); }else if(strstr(Player->Nation.ToString(), "SB")){textureInfo = sb;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, sb.textureId); }else if(strstr(Player->Nation.ToString(), "SC")){textureInfo = sc;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, sc.textureId); }else if(strstr(Player->Nation.ToString(), "SD")){textureInfo = sd;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, sd.textureId); }else if(strstr(Player->Nation.ToString(), "SE")){textureInfo = se;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, se.textureId); }else if(strstr(Player->Nation.ToString(), "SG")){textureInfo = sg;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, sg.textureId); }else if(strstr(Player->Nation.ToString(), "SH")){textureInfo = sh;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, sh.textureId); }else if(strstr(Player->Nation.ToString(), "SI")){textureInfo = si;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, si.textureId); }else if(strstr(Player->Nation.ToString(), "SJ")){textureInfo = sj;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, sj.textureId); }else if(strstr(Player->Nation.ToString(), "SK")){textureInfo = sk;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, sk.textureId); }else if(strstr(Player->Nation.ToString(), "SL")){textureInfo = sl;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, sl.textureId); }else if(strstr(Player->Nation.ToString(), "SM")){textureInfo = sm;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, sm.textureId); }else if(strstr(Player->Nation.ToString(), "SN")){textureInfo = sn;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, sn.textureId); }else if(strstr(Player->Nation.ToString(), "SO")){textureInfo = so;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, so.textureId); }else if(strstr(Player->Nation.ToString(), "SQ")){textureInfo = sq;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, sq.textureId); }else if(strstr(Player->Nation.ToString(), "SR")){textureInfo = sr;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, sr.textureId); }else if(strstr(Player->Nation.ToString(), "SS")){textureInfo = ss;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, ss.textureId); }else if(strstr(Player->Nation.ToString(), "ST")){textureInfo = st;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, st.textureId); }else if(strstr(Player->Nation.ToString(), "SU")){textureInfo = su;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, su.textureId); }else if(strstr(Player->Nation.ToString(), "SV")){textureInfo = sv;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, sv.textureId); }else if(strstr(Player->Nation.ToString(), "SX")){textureInfo = sx;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, sx.textureId); }else if(strstr(Player->Nation.ToString(), "SY")){textureInfo = sy;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, sy.textureId); }else if(strstr(Player->Nation.ToString(), "SZ")){textureInfo = sz;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, sz.textureId); }else if(strstr(Player->Nation.ToString(), "TC")){textureInfo = tc;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, tc.textureId); }else if(strstr(Player->Nation.ToString(), "TD")){textureInfo = td;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, td.textureId); }else if(strstr(Player->Nation.ToString(), "TF")){textureInfo = tf;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, tf.textureId); }else if(strstr(Player->Nation.ToString(), "TG")){textureInfo = tg;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, tg.textureId); }else if(strstr(Player->Nation.ToString(), "TH")){textureInfo = th;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, th.textureId); }else if(strstr(Player->Nation.ToString(), "TJ")){textureInfo = tj;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, tj.textureId); }else if(strstr(Player->Nation.ToString(), "TK")){textureInfo = tk;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, tk.textureId); }else if(strstr(Player->Nation.ToString(), "TL")){textureInfo = tl;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, tl.textureId); }else if(strstr(Player->Nation.ToString(), "TM")){textureInfo = tm;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, tm.textureId); }else if(strstr(Player->Nation.ToString(), "TN")){textureInfo = tn;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, tn.textureId); }else if(strstr(Player->Nation.ToString(), "TO")){textureInfo = to;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, to.textureId); }else if(strstr(Player->Nation.ToString(), "TR")){textureInfo = tr;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, tr.textureId); }else if(strstr(Player->Nation.ToString(), "TT")){textureInfo = tt;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, tt.textureId); }else if(strstr(Player->Nation.ToString(), "TV")){textureInfo = tv;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, tv.textureId); }else if(strstr(Player->Nation.ToString(), "TW")){textureInfo = tw;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, tw.textureId); }else if(strstr(Player->Nation.ToString(), "TZ")){textureInfo = tz;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, tz.textureId); }else if(strstr(Player->Nation.ToString(), "UA")){textureInfo = ua;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, ua.textureId); }else if(strstr(Player->Nation.ToString(), "UG")){textureInfo = ug;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, ug.textureId); }else if(strstr(Player->Nation.ToString(), "UK")){textureInfo = uk;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, uk.textureId); }else if(strstr(Player->Nation.ToString(), "UN")){textureInfo = un;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, un.textureId); }else if(strstr(Player->Nation.ToString(), "UY")){textureInfo = uy;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, uy.textureId); }else if(strstr(Player->Nation.ToString(), "UZ")){textureInfo = uz;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, uz.textureId); }else if(strstr(Player->Nation.ToString(), "VA")){textureInfo = va;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, va.textureId); }else if(strstr(Player->Nation.ToString(), "VC")){textureInfo = vc;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, vc.textureId); }else if(strstr(Player->Nation.ToString(), "VE")){textureInfo = ve;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, ve.textureId); }else if(strstr(Player->Nation.ToString(), "VG")){textureInfo = vg;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, vg.textureId); }else if(strstr(Player->Nation.ToString(), "VI")){textureInfo = vi;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, vi.textureId); }else if(strstr(Player->Nation.ToString(), "VN")){textureInfo = vn;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, vn.textureId); }else if(strstr(Player->Nation.ToString(), "VU")){textureInfo = vu;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, vu.textureId); }else if(strstr(Player->Nation.ToString(), "WF")){textureInfo = wf;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, wf.textureId); }else if(strstr(Player->Nation.ToString(), "XK")){textureInfo = xk;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, xk.textureId); }else if(strstr(Player->Nation.ToString(), "YT")){textureInfo = yt;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, yt.textureId); }else if(strstr(Player->Nation.ToString(), "ZA")){textureInfo = za;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, za.textureId); }else if(strstr(Player->Nation.ToString(), "ZH")){textureInfo = zh;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, zh.textureId); }else if(strstr(Player->Nation.ToString(), "ZM")){textureInfo = zm;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, zm.textureId); }else if(strstr(Player->Nation.ToString(), "ZW")){textureInfo = zw;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, zw.textureId); }else  if(strstr(Player->Nation.ToString(), "AF")){textureInfo = af;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, af.textureId); }else if(strstr(Player->Nation.ToString(), "AL")){textureInfo = al;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, al.textureId); }else if(strstr(Player->Nation.ToString(), "DZ")){textureInfo = dz;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, dz.textureId); }else if(strstr(Player->Nation.ToString(), "AS")){textureInfo = as;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, as.textureId); }else if(strstr(Player->Nation.ToString(), "AD")){textureInfo = ad;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, ad.textureId); }else if(strstr(Player->Nation.ToString(), "AO")){textureInfo = ao;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, ao.textureId); }else if(strstr(Player->Nation.ToString(), "AI")){textureInfo = al;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, al.textureId); }else if(strstr(Player->Nation.ToString(), "AQ")){textureInfo = aq;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, aq.textureId); }else if(strstr(Player->Nation.ToString(), "SA")){textureInfo = sa;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, sa.textureId); }else if(strstr(Player->Nation.ToString(), "EG")){textureInfo = eg;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, eg.textureId); }else if(strstr(Player->Nation.ToString(), "IQ")){textureInfo = iq;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, iq.textureId); }else if(strstr(Player->Nation.ToString(), "YE")){textureInfo = ye;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, ye.textureId); }else if(strstr(Player->Nation.ToString(), "AE")){textureInfo = ae;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, ae.textureId); }else if(strstr(Player->Nation.ToString(), "US")){textureInfo = us;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, us.textureId); }else if(strstr(Player->Nation.ToString(), "UM")){textureInfo = um;
DrawImage(headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 0.9f), 25, 20, um.textureId); }
}


// ==================================(سلاح كشف)====================================== //
 						
if (Config["ESP::WEAPON"]) {
                                TextureInfo textureInfo{}; float boxWidth = density / 1.6f; boxWidth -= std::min(((boxWidth / 2) / 0.001f) * Distance,boxWidth / 2); float boxHeight = boxWidth * 0.45f;
auto rrrr = Player->GetBonePos("Head", {});
                auto WeaponManagerComponent = Player->WeaponManagerComponent;                              
                if (WeaponManagerComponent) {
                auto CurrentWeaponReplicated = (ASTExtraShootWeapon *)WeaponManagerComponent->CurrentWeaponReplicated;
                if (CurrentWeaponReplicated) {
                auto WeaponId = (int)CurrentWeaponReplicated->GetWeaponID();
                auto wppp = CurrentWeaponReplicated->GetWeaponID();
                if (WeaponId) {
                auto Weapon_Name = CurrentWeaponReplicated->GetWeaponName().ToString();
                TextureInfo textureInfo{};
switch (wppp) {
	case 101004:
if(Weapon_Name = "M416"){DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f),50, 30, hand.M416.textureId); } else if(Weapon_Name = "M416"){DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f),50, 30, hand.FIST.textureId); }
break;
case 101001:
if(Weapon_Name = "AKM"){DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f), 50, 30, hand.AKM.textureId); }else if(Weapon_Name = "AKM"){ DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f),50, 30, hand.FIST.textureId);}
break;
case 107001:
if(Weapon_Name = "CrossBow"){DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f), 50, 30, hand.CROSSBOW.textureId); }else if(Weapon_Name = "CrossBow"){ DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f),50, 30, hand.FIST.textureId);}
break;
case 101002:
if(Weapon_Name = "M16A4"){DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f), 50, 30, hand.M16A4.textureId); }else if(Weapon_Name = "M16A4"){ DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f),50, 30, hand.FIST.textureId);}
break;
case 101003:
if(Weapon_Name = "SCAR-L"){DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f), 50, 30, hand.SCARL.textureId); }else if(Weapon_Name = "SCAR-L"){ DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f),50, 30, hand.FIST.textureId);}
break;
case 101005:
if(Weapon_Name = "Groza"){DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f), 50, 30, hand.GROZA.textureId); }else if(Weapon_Name = "Groza"){ DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f),50, 30, hand.FIST.textureId);}
break;
case 101006:
if(Weapon_Name = "AUG A3"){DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f), 50, 30, hand.AUG.textureId); }else if(Weapon_Name = "AUG A3"){ DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f),50, 30, hand.FIST.textureId);}
break;
case 101007:
if(Weapon_Name = "QBZ"){DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f), 50, 30, hand.QBZ.textureId); }else if(Weapon_Name = "QBZ"){ DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f),50, 30, hand.FIST.textureId);}
break;
case 101008:
if(Weapon_Name = "M762"){DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f), 50, 30, hand.M762.textureId); }else if(Weapon_Name = "M762"){ DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f),50, 30, hand.FIST.textureId);}
break;
case 101009:
if(Weapon_Name = "Mk47 Mutant"){DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f), 50, 30, hand.MK47.textureId); }else if(Weapon_Name = "Mk47 Mutant"){ DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f),50, 30, hand.FIST.textureId);}
break;
case 101010:
if(Weapon_Name = "G36C"){DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f), 50, 30, hand.G36C.textureId); }else if(Weapon_Name = "G36C"){ DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f),50, 30, hand.FIST.textureId);}
break;
case 101100:
if(Weapon_Name = "FAMAS"){DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f), 50, 30, hand.SCARL.textureId); }else if(Weapon_Name = "SCAR-L"){ DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f),50, 30, hand.FIST.textureId);}
break;
case 105001:
if(Weapon_Name = "M249"){DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f), 50, 30, hand.M249.textureId); }else if(Weapon_Name = "M249"){ DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f),50, 30, hand.FIST.textureId);}
break;
case 105002:
if(Weapon_Name = "DP-28"){DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f), 50, 30, hand.DP28.textureId); }else if(Weapon_Name = "DP-28"){ DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f),50, 30, hand.FIST.textureId);}
break;
case 102001:
if(Weapon_Name = "UZI"){DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f), 50, 30, hand.UZI.textureId); }else if(Weapon_Name = "UZI"){ DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f),50, 30, hand.FIST.textureId);}
break;
case 102002:
if(Weapon_Name = "UMP45"){DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f), 50, 30, hand.UMP45.textureId); }else if(Weapon_Name = "UMP45"){ DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f),50, 30, hand.FIST.textureId);}
break;
case 102003:
if(Weapon_Name = "Vector"){DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f), 50, 30, hand.VECTOR.textureId); }else if(Weapon_Name = "Vector"){ DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f),50, 30, hand.FIST.textureId);}
break;
case 102004:
if(Weapon_Name = "Tompson SMG"){DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f), 50, 30, hand.TOMMY.textureId); }else if(Weapon_Name = "Tompson SMG"){ DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f),50, 30, hand.FIST.textureId);}
break;
case 102005:
if(Weapon_Name = "PP-19 Bizon"){DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f), 50, 30, hand.PP19.textureId); }else if(Weapon_Name = "PP-19 Bizon"){ DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f),50, 30, hand.FIST.textureId);}
break;
case 102007:
if(Weapon_Name = "Skorpion"){DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f), 50, 30, hand.SCORPION.textureId); }else if(Weapon_Name = "Skorpion"){ DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f),50, 30, hand.FIST.textureId);}
break;
case 103001:
if(Weapon_Name = "Kar98K"){DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f), 50, 30, hand.KAR98K.textureId); }else if(Weapon_Name = "Kar98K"){ DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f),50, 30, hand.FIST.textureId);}
break;
case 103002:
if(Weapon_Name = "M24"){DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f), 50, 30, hand.M24.textureId); }else if(Weapon_Name = "M24"){ DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f),50, 30, hand.FIST.textureId);}
break;
case 103003:
if(Weapon_Name = "AWM"){DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f), 50, 30, hand.AWM.textureId); }else if(Weapon_Name = "AWM"){ DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f),50, 30, hand.FIST.textureId);}
break;
case 103004:
if(Weapon_Name = "SKS"){DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f), 50, 30, hand.SKS.textureId); }else if(Weapon_Name = "SKS"){ DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f),50, 30, hand.FIST.textureId);}
break;
case 103005:
if(Weapon_Name = "VSS"){DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f), 50, 30, hand.VSS.textureId); }else if(Weapon_Name = "VSS"){ DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f),50, 30, hand.FIST.textureId);}
break;
case 103006:
if(Weapon_Name = "Mini14"){DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f), 50, 30, hand.MINI14.textureId); }else if(Weapon_Name = "Mini14"){ DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f),50, 30, hand.FIST.textureId);}
break;
case 103007:
if(Weapon_Name = "Mk14"){DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f), 50, 30, hand.MK14.textureId); }else if(Weapon_Name = "Mk14"){ DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f),50, 30, hand.FIST.textureId);}
break;
case 103008:
if(Weapon_Name = "Win94"){DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f), 50, 30, hand.WIN94.textureId); }else if(Weapon_Name = "Win94"){ DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f),50, 30, hand.FIST.textureId);}
break;
case 103009:
if(Weapon_Name = "SLR"){DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f), 50, 30, hand.SLR.textureId); }else if(Weapon_Name = "SLR"){ DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f),50, 30, hand.FIST.textureId);}
break;
case 103010:
if(Weapon_Name = "QBU"){DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f), 50, 30, hand.SLR.textureId); }else if(Weapon_Name = "SLR"){ DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f),50, 30, hand.FIST.textureId);}
break;
case 1030011:
if(Weapon_Name = "Mosin Nagant Sniper Rifle"){DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f), 50, 30, hand.KAR98K.textureId); }else if(Weapon_Name = "Mosin Nagant Sniper Rifle"){ DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f),50, 30, hand.FIST.textureId);}
break;
case 1030100:
if(Weapon_Name = "Mk12"){DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f), 50, 30, hand.MK12.textureId); }else if(Weapon_Name = "Mk12"){ DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f),50, 30, hand.FIST.textureId);}
break;
case 104001:
if(Weapon_Name = "S686"){DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f), 50, 30, hand.S686.textureId); }else if(Weapon_Name = "S686"){ DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f),50, 30, hand.FIST.textureId);}
break;
case 104002:
if(Weapon_Name = "S1897"){DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f), 50, 30, hand.S1897.textureId); }else if(Weapon_Name = "S1897"){ DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f),50, 30, hand.FIST.textureId);}
break;
case 104003:
if(Weapon_Name = "S12K"){DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f), 50, 30, hand.S12K.textureId); }else if(Weapon_Name = "S12K"){ DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f),50, 30, hand.FIST.textureId);}
break;
case 104004:
if(Weapon_Name = "DP12"){DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f), 50, 30, hand.DBS.textureId); }else if(Weapon_Name = "DP12"){ DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f),50, 30, hand.FIST.textureId);}
break;
case 104101:
if(Weapon_Name = "M1014 Shotgun"){DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f), 50, 30, hand.S12K.textureId); }else if(Weapon_Name = "M1014 Shotgun"){ DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f),50, 30, hand.FIST.textureId);}
break;
case 106006:
if(Weapon_Name = "Sawed-off"){DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f), 50, 30, hand.Sawed_off.textureId); }else if(Weapon_Name = "Sawed-off"){ DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f),50, 30, hand.FIST.textureId);}
break;
case 106001:
if(Weapon_Name = "P92"){DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f), 50, 30, hand.P92.textureId); }else if(Weapon_Name = "P92"){ DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f),50, 30, hand.FIST.textureId);}
break;
case 106002:
if(Weapon_Name = "P1911"){DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f), 50, 30, hand.P1911.textureId); }else if(Weapon_Name = "P1911"){ DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f),50, 30, hand.FIST.textureId);}
break;
case 106003:
if(Weapon_Name = "R1895"){DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f), 50, 30, hand.R1895.textureId); }else if(Weapon_Name = "R1895"){ DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f),50, 30, hand.FIST.textureId);}
break;
case 106004:
if(Weapon_Name = "P18C"){DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f), 50, 30, hand.P18C.textureId); }else if(Weapon_Name = "P18C"){ DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f),50, 30, hand.FIST.textureId);}
break;
case 106005:
if(Weapon_Name = "R45"){DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f), 50, 30, hand.R45.textureId); }else if(Weapon_Name = "R45"){ DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f),50, 30, hand.FIST.textureId);}
break;
case 106007:
case 106008:
case 106009:
case 1060010:             
if(Weapon_Name = "Desert Eagle"){DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f), 50, 30, hand.Desert_Eagle.textureId); }else if(Weapon_Name = "Desert Eagle"){ DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f),50, 30, hand.FIST.textureId);}
break;
case 108001:
case 108002:
case 108003:          
if(Weapon_Name = "Machete"){DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f), 50, 30, hand.Machete.textureId); }else if(Weapon_Name = "Machete"){ DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f),50, 30, hand.FIST.textureId);}
break;
case 108004:
if(Weapon_Name = "Pan"){DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f), 50, 30, hand.PAN.textureId); }else if(Weapon_Name = "Pan"){ DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f),50, 30, hand.FIST.textureId);}
break;
case 602001:
if(Weapon_Name = "Stun"){DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f), 50, 30, hand.Smoke_Grenade.textureId); }else if(Weapon_Name = "Stun"){ DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f),50, 30, hand.FIST.textureId);}
break;
case 602002:
if(Weapon_Name = "Smoke"){DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f), 50, 30, hand.Smoke_Grenade.textureId); }else if(Weapon_Name = "Smoke"){ DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f),50, 30, hand.FIST.textureId);}
break;
case 602003:
if(Weapon_Name = "Molotov"){DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f), 50, 30, hand.Frag_Grenade.textureId); }else if(Weapon_Name = "Molotov"){ DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f),50, 30, hand.FIST.textureId);}
break;
case 602004:
if(Weapon_Name = "Grenade"){DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f), 50, 30, hand.Frag_Grenade.textureId); }else if(Weapon_Name = "Grenade"){ DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f),50, 30, hand.FIST.textureId);}
break;
}}} else {textureInfo = hand.FIST;  DrawImage(headPosSC.x - -32 -(boxWidth / 2), headPosSC.y - (boxHeight * 1.0f),70, 25, hand.FIST.textureId);
}}}
		
						  
						  				  

                
           
// ========================================(الهيكل كشف)=================================== //

                   
                     if (Config["ESP::SKELETON"]) {
    float boxWidth = 7.0f - Distance * 0.03f;

    float baseSize = 4.0f;
    float scaledSize = baseSize * (1.0f / Distance) * 100.0f;

    if (Distance >= 20.0f) {
        scaledSize = std::clamp(11.0f / Distance, 1.0f, 6.0f);
    } else {
        scaledSize = std::clamp(scaledSize, 2.5f, 6.0f);
    }
    
    draw->AddCircle({headPosSC.x, headPosSC.y}, boxWidth, Bone1, 0, SkeletonSize);
    draw->AddLine({upper_rPoSC.x, upper_rPoSC.y}, neck_01PoSC, Bone1, SkeletonSize);
    draw->AddLine({upper_lPoSC.x, upper_lPoSC.y}, neck_01PoSC, Bone1, SkeletonSize);
    draw->AddLine({upper_rPoSC.x, upper_rPoSC.y}, lowerarm_rPoSC, Bone1, SkeletonSize);
    draw->AddLine({lowerarm_rPoSC.x, lowerarm_rPoSC.y}, hand_rPoSC, Bone1, SkeletonSize);
    draw->AddLine({upper_lPoSC.x, upper_lPoSC.y}, lowerarm_lSC, Bone1, SkeletonSize);
    draw->AddLine({lowerarm_lSC.x, lowerarm_lSC.y}, hand_lPoSC, Bone1, SkeletonSize);
    draw->AddLine({thigh_rPoSC.x, thigh_rPoSC.y}, thigh_lPoSC, Bone1, SkeletonSize);
    draw->AddLine({thigh_lPoSC.x, thigh_lPoSC.y}, calf_lPoSC, Bone1, SkeletonSize);
    draw->AddLine({calf_lPoSC.x, calf_lPoSC.y}, foot_lPoSC, Bone1, SkeletonSize);
    draw->AddLine({thigh_rPoSC.x, thigh_rPoSC.y}, calf_rPoSC, Bone1, SkeletonSize);
    draw->AddLine({calf_rPoSC.x, calf_rPoSC.y}, foot_rPoSC, Bone1, SkeletonSize);
    draw->AddLine({neck_01PoSC.x, neck_01PoSC.y}, pelvisPoSC, Bone1, SkeletonSize);
    draw->AddLine({neck_01PoSC.x, neck_01PoSC.y}, headPosSC, Bone1, SkeletonSize);
    draw->AddCircleFilled({headPosSC.x, headPosSC.y}, scaledSize, Bone1);
    draw->AddCircleFilled({hand_rPoSC.x, hand_rPoSC.y}, scaledSize, Bone1);
    draw->AddCircleFilled({hand_lPoSC.x, hand_lPoSC.y}, scaledSize, Bone1);
    draw->AddCircleFilled({foot_rPoSC.x, foot_rPoSC.y}, scaledSize, Bone1);
    draw->AddCircleFilled({foot_lPoSC.x, foot_lPoSC.y}, scaledSize, Bone1);

}
// ========================================(الإسم كشف)=================================== //
   if (Config["ESP::NAME"]) {
    float boxWidth = density / 6.0f;
    boxWidth -= std::min(((boxWidth / 2) / 700.0f) * Distance, boxWidth / 2);
    float boxHeight = boxWidth * 0.15f;

    ImVec2 vStart = {headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 2.7f) - 4.0f};
    float centerX = vStart.x + boxWidth / 2;
    float centerY = vStart.y + boxHeight / 2;

    float fontSize = ((float)density / 40.0f);

    std::string s;
    s += ICON_FA_REDDIT_ALIEN;
    s += " ";

    std::string EntityName = Player->GetName();

    if (EntityName.find("Pawn") != std::string::npos ||
        EntityName.find("Taget") != std::string::npos ||
        EntityName.find("Target") != std::string::npos)
    {
        s += "BOT";
    }
    else if (EntityName.find("Pooled") != std::string::npos)
    {
        s += "FAKE";
    }
    else if (EntityName.find("Mode") != std::string::npos)
    {
        s += "PLAY";
    }
    else
    {
        s += "PLAY";
    }

    float textWidth = fontSize * s.length() * 0.5f;
    ImVec2 textPos = ImVec2(centerX - textWidth / 2 + 5.0f, centerY - fontSize / 2);

    draw->AddText(nullptr, fontSize, ImVec2(textPos.x + 1, textPos.y + 1), IM_COL32(0, 0, 0, 255), s.c_str());
    draw->AddText(nullptr, fontSize, ImVec2(textPos.x - 1, textPos.y - 1), IM_COL32(0, 0, 0, 255), s.c_str());
    draw->AddText(nullptr, fontSize, ImVec2(textPos.x + 1, textPos.y - 1), IM_COL32(0, 0, 0, 255), s.c_str());
    draw->AddText(nullptr, fontSize, ImVec2(textPos.x - 1, textPos.y + 1), IM_COL32(0, 0, 0, 255), s.c_str());

    draw->AddText(nullptr, fontSize, textPos, IM_COL32(255, 255, 255, 255), s.c_str());
}


    if (Config["ESP::HEALTH5"]) {
    float boxWidth = density / 6.0f;
    boxWidth -= std::min(((boxWidth / 2) / 700.0f) * Distance, boxWidth / 2);
    float boxHeight = boxWidth * 0.15f;

    ImVec2 vStart = {headPosSC.x - (boxWidth / 2), headPosSC.y - (boxHeight * 2.7f)};
    float centerX = vStart.x + boxWidth / 2;
    float centerY = vStart.y + boxHeight / 2;

    float fontSize = ((float)density / 40.0f);

    std::string s;
    s += ICON_FA_REDDIT_ALIEN; 
    s += " ";
    s += Player->bEnsure ? "BOT" : "PLAY"; 

    float textWidth = fontSize * s.length() * 0.5f;
    ImVec2 textPos = ImVec2(centerX - textWidth / 2, centerY - fontSize / 2);

    draw->AddText(nullptr, fontSize, ImVec2(textPos.x + 1, textPos.y + 1), IM_COL32(0, 0, 0, 255), s.c_str());
    draw->AddText(nullptr, fontSize, ImVec2(textPos.x - 1, textPos.y - 1), IM_COL32(0, 0, 0, 255), s.c_str());
    draw->AddText(nullptr, fontSize, ImVec2(textPos.x + 1, textPos.y - 1), IM_COL32(0, 0, 0, 255), s.c_str());
    draw->AddText(nullptr, fontSize, ImVec2(textPos.x - 1, textPos.y + 1), IM_COL32(0, 0, 0, 255), s.c_str());

    draw->AddText(nullptr, fontSize, textPos, IM_COL32(255, 255, 255, 255), s.c_str());
}


// ========================================(المسافة كشف)================================= //
                                  if (Config["ESP::DISTANCE"]) {
								std::string s;
								s += std::to_string((int)Distance);
								s += "M";
								auto textSize = ImGui::CalcTextSize(s.c_str(), 0, ((float) density / 30.0f));
								draw->AddText(NULL, ((float) density / 31.0f), {RootPosSC.x - (textSize.x / 2), RootPosSC.y}, IM_COL32(255, 255, 255, 255), s.c_str());
								
							}
}
}
}

// =====================================قنابل================================== //
	if (Config["ESP::Grenade"]) {
    if (Actor->IsA(ASTExtraGrenadeBase::StaticClass()))
    {
        auto Grenade = static_cast<ASTExtraGrenadeBase*>(Actor);
        if (!Grenade || !Grenade->RootComponent) continue;

        float Distance = Grenade->GetDistanceTo(localPlayer) / 100.f;
        if (Distance > 100.0f || Distance < 1.0f) continue;

        FVector grenadeWorldPos = Grenade->K2_GetActorLocation();
        FVector2D grenadeScreenPos;

        static std::unordered_map<ASTExtraGrenadeBase*, std::deque<FVector>> GrenadePaths;
        auto& path = GrenadePaths[Grenade];
        path.push_back(grenadeWorldPos);
        if (path.size() > 20) path.pop_front();

        static int tickCounter = 0;
        tickCounter++;
        if (tickCounter >= 60) {
            tickCounter = 0;
            for (auto it = GrenadePaths.begin(); it != GrenadePaths.end(); ) {
                if (!it->first) it = GrenadePaths.erase(it);
                else ++it;
            }
        }

        auto DrawLine = [](ImDrawList* Canvas, const FVector2D& PosFrom, const FVector2D& PosTo, float Thickness, ImU32 Color) {
            Canvas->AddLine(ImVec2(PosFrom.X, PosFrom.Y), ImVec2(PosTo.X, PosTo.Y), Color, Thickness);
        };

        auto DrawGrenadePath = [&](ImDrawList* Canvas, const std::deque<FVector>& PathPoints, ImU32 Color) {
            for (size_t i = 1; i < PathPoints.size(); ++i)
            {
                FVector2D screenStart, screenEnd;
                if (W2S(PathPoints[i - 1], &screenStart) && W2S(PathPoints[i], &screenEnd))
                    DrawLine(Canvas, screenStart, screenEnd, 2.0f, Color);
            }
        };
        DrawGrenadePath(draw, path, IM_COL32(255, 0, 0, 200));

        auto DrawGroundCircle3D = [&](ImDrawList* draw, FVector center, float radius, ImU32 color, int segments = 32)
        {
            for (int i = 0; i <= segments; ++i)
            {
                float angle1 = 2.0f * M_PI * i / segments;
                float angle2 = 2.0f * M_PI * (i + 1) / segments;

                FVector point1 = center + FVector(radius * cosf(angle1), radius * sinf(angle1), 0);
                FVector point2 = center + FVector(radius * cosf(angle2), radius * sinf(angle2), 0);

                FVector2D screen1, screen2;
                if (W2S(point1, &screen1) && W2S(point2, &screen2))
                    draw->AddLine(ImVec2(screen1.X, screen1.Y), ImVec2(screen2.X, screen2.Y), color, 2.0f);
            }
        };

        constexpr float CircleRadii[] = {1000.f, 700.f, 400.f, 250.f, 100.f};
        constexpr ImU32 Colors[] = {
            IM_COL32(255, 255, 255, 180),
            IM_COL32(255, 200, 0, 180),
            IM_COL32(255, 0, 84, 180),
            IM_COL32(255, 0, 0, 180),
            IM_COL32(255, 200, 0, 180)
        };
        for (int i = 0; i < 5; ++i)
            DrawGroundCircle3D(draw, grenadeWorldPos, CircleRadii[i], Colors[i]);

        if (W2S(grenadeWorldPos, &grenadeScreenPos))
        {
            auto resa = getObjectPath(Grenade);
            std::string label;
            unsigned int textureId = GrenadeWarn.textureId; // افتراضي

            // أيقونة القنبلة على الخريطة (كما في الكود الأصلي)
            if (strstr(resa, "Shoulei")) {
                DrawImage(grenadeScreenPos.X - 18.5f, grenadeScreenPos.Y - 18.5f, 37, 37, WarnGrenade.textureId);
                label = "GRENADE";
                textureId = GrenadeWarn.textureId;
            } else if (strstr(resa, "Burn")) {
                DrawImage(grenadeScreenPos.X - 18.5f, grenadeScreenPos.Y - 18.5f, 37, 37, WarnMolly.textureId);
                label = "MOLOTOV";
                textureId = MollyWarn.textureId;
            } else if (strstr(resa, "Stun")) {
                DrawImage(grenadeScreenPos.X - 18.5f, grenadeScreenPos.Y - 18.5f, 37, 37, WarnSton.textureId);
                label = "STUN";
                textureId = StunWarn.textureId;
            } else if (strstr(resa, "Smoke")) {
                DrawImage(grenadeScreenPos.X - 18.5f, grenadeScreenPos.Y - 18.5f, 37, 37, WarnSmoke.textureId);
                label = "SMOKE";
                textureId = SmokeWarn.textureId;
            } else {
                DrawImage(grenadeScreenPos.X - 18.5f, grenadeScreenPos.Y - 18.5f, 37, 37, WarnGrenade.textureId);
                label = "GRENADE";
                textureId = GrenadeWarn.textureId;
            }

            // المسافة المرتبطة بالقنبلة
            char distanceStr[64];
            snprintf(distanceStr, sizeof(distanceStr), " - [%dM]", static_cast<int>(Distance));
            label += distanceStr;

            float fontSize = static_cast<float>(density) / 34.0f;
            draw->AddText(nullptr, fontSize, ImVec2(grenadeScreenPos.X - 45, grenadeScreenPos.Y + 40),
                          IM_COL32(255, 165, 0, 255), label.c_str());

            // **الجزء الجديد: صورة تحذير مستقلة لكل قنبلة مع النص في منتصفها**
            float imgWidth = 400.0f;
            float imgHeight = 40.0f;
            float imgX = glWidth / 2.27f - 90; // مكان الصورة كما في كودك
            float imgY = 100;

            DrawImage(imgX, imgY, imgWidth, imgHeight, textureId);

            // النص في منتصف صورة التحذير: اسم القنبلة + المسافة
            char text[64];
            snprintf(text, sizeof(text), "%s [%dM]", label.c_str(), static_cast<int>(Distance));
            draw->AddText(nullptr, fontSize,
                          ImVec2(imgX + imgWidth / 2 - 30, imgY + imgHeight / 2 - 6),
                          IM_COL32(255, 255, 255, 255), text);
        }
    }
}








if (Config["LOOT::FLAREGUN1"]) {
    if (i && i->IsA(APickUpWrapperActor::StaticClass())) {
        auto PickUp = (APickUpWrapperActor*)i;
        if (!PickUp || !PickUp->RootComponent) continue;

        FVector origin, extends;
        PickUp->GetActorBounds(true, &origin, &extends);

        float Distance = PickUp->GetDistanceTo(localPlayer) / 100.f;
        FVector2D pos;

        if (W2S(PickUp->K2_GetActorLocation(), &pos)) {
            std::string s;
            std::string itemClass = PickUp->GetName();


            float offset = (float)density / 5.0f;
            float fontSize = (float)density / 20.0f;
            
if (itemClass.find("BP_Rifle_M416_Wrapper_C") != std::string::npos && Config["ESP::M416"]) {
    s += " M416"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA2.textureId); 
}

if (itemClass.find("BP_Rifle_AKM_Wrapper_C") != std::string::npos && Config["ESP::AKM"]) {
    s += " AKM"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA2.textureId); 
}

else if (itemClass.find("BP_Rifle_M16A4_Wrapper_C") != std::string::npos && Config["ESP::M16A4"]) { 
    s += " M16A4"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA3.textureId); 
}

else if (itemClass.find("BP_Rifle_SCAR_Wrapper_C") != std::string::npos && Config["ESP::SCAR"]) { 
    s += " SCAR"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA4.textureId); 
}

else if (itemClass.find("BP_Rifle_AUG_Wrapper_C") != std::string::npos && Config["ESP::AUG"]) { 
    s += " AUG"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA5.textureId); 
}

else if (itemClass.find("BP_Rifle_M762_Wrapper_C") != std::string::npos && Config["ESP::M762"]) { 
    s += " M762"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA6.textureId); 
}

else if (itemClass.find("BP_Other_DP28_Wrapper_C") != std::string::npos && Config["ESP::DP28"]) { 
    s += " DP28"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA7.textureId); 
}

else if (itemClass.find("BP_Other_M249_Wrapper_C") != std::string::npos && Config["ESP::M249"]) { 
    s += " M249"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA8.textureId); 
}

else if (itemClass.find("BP_Rifle_Mk47_Wrapper_C") != std::string::npos && Config["ESP::Mk47"]) { 
    s += " Mk47"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA9.textureId); 
}

else if (itemClass.find("BP_Rifle_HoneyBadger_Wrapper_C") != std::string::npos && Config["ESP::Honey"]) { 
    s += " Honey"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA65.textureId); 
}

if (itemClass.find("BP_Rifle_ACE32_Wrapper_C") != std::string::npos && Config["ESP::ACE32"]) { 
    s += " ACE32"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA78.textureId); 
}

else if (itemClass.find("BP_Rifle_Groza_Wrapper_C") != std::string::npos && Config["ESP::Groza"]) { 
    s += " Groza"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA79.textureId); 
}

else if (itemClass.find("BP_Rifle_AN94_Wrapper_C") != std::string::npos && Config["ESP::AN94"]) { 
    s += " AN94"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA2.textureId); 
}

else if (itemClass.find("BP_Other_MG3_Wrapper_C") != std::string::npos && Config["ESP::MG3"]) { 
    s += " MG3"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA80.textureId); 
}

if (itemClass.find("BP_Sniper_AWM_Wrapper_C") != std::string::npos && Config["ESP::AWM"]) { 
    s += " AWM"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA10.textureId); 
}

else if (itemClass.find("BP_QT_Sniper_Pickup_C") != std::string::npos && Config["ESP::QT"]) { 
    s += " QT"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA10.textureId); 
}

else if (itemClass.find("BP_Sniper_M24_Wrapper_C") != std::string::npos && Config["ESP::M24"]) { 
    s += " M24"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA11.textureId); 
}

else if (itemClass.find("BP_ZDD_Sniper_Pickup_C") != std::string::npos && Config["ESP::ZDD"]) { 
    s += " ZDD"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA11.textureId); 
}

else if (itemClass.find("BP_Sniper_Kar98k_Wrapper_C") != std::string::npos && Config["ESP::KAR98K"]) { 
    s += " KAR98K"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA12.textureId); 
}
else if (itemClass.find("BP_Sniper_DSR_Wrapper_C") != std::string::npos && Config["ESP::DSR"]) { 
    s += " Sniper_DSR"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA58.textureId); 
}

else if (itemClass.find("BP_Sniper_MK12_Wrapper_C") != std::string::npos && Config["ESP::MK12"]) { 
    s += " MK12"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA75.textureId); 
}

else if (itemClass.find("BP_Sniper_AMR_Wrapper_C") != std::string::npos && Config["ESP::AMR"]) { 
    s += " AMR"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA74.textureId); 
}

else if (itemClass.find("BP_Sniper_SKS_Wrapper_C") != std::string::npos && Config["ESP::SKS"]) { 
    s += " SKS"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA76.textureId); 
}

else if (itemClass.find("BP_Sniper_SLR_Wrapper_C") != std::string::npos && Config["ESP::SLR"]) { 
    s += " SLR"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA77.textureId); 
}
            
// === SMGs ===
if (itemClass.find("BP_MachineGun_Vector_Wrapper_C") != std::string::npos && Config["ESP::Vector"]) { 
    s += " Vector"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA13.textureId); 
}

else if (itemClass.find("BP_MachineGun_P90_Set_Wrapper_C") != std::string::npos && Config["ESP::P90"]) { 
    s += " P90"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA14.textureId); 
}

else if (itemClass.find("BP_MachineGun_UMP9_Wrapper_C") != std::string::npos && Config["ESP::UMP9"]) { 
    s += " UMP9"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA15.textureId); 
}

else if (itemClass.find("BP_MachineGun_Uzi_Wrapper_C_1") != std::string::npos && Config["ESP::Uzi"]) { 
    s += " Uzi"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA61.textureId); 
}

else if (itemClass.find("BP_MachineGun_TommyGun_Wrapper_C") != std::string::npos && Config["ESP::Tommy"]) { 
    s += " Tommy"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA16.textureId); 
}

else if (itemClass.find("BP_Other_MP7_Wrapper_C") != std::string::npos && Config["ESP::MP7"]) { 
    s += " MP7"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA66.textureId); 
}

else if (itemClass.find("BP_MachineGun_PP19_Wrapper_C") != std::string::npos && Config["ESP::PP19"]) { 
    s += " PP19"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA69.textureId); 
}

if (itemClass.find("BP_ShotGun_S686_Wrapper_C") != std::string::npos && Config["ESP::S686"]) { 
    s += " S686"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA17.textureId); 
}

else if (itemClass.find("BP_ShotGun_S1897_Wrapper_C") != std::string::npos && Config["ESP::S1897"]) { 
    s += " S1897"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA18.textureId); 
}

else if (itemClass.find("ShotGun_S12K_Wrapper_C") != std::string::npos && Config["ESP::S12K"]) { 
    s += " S12K"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA19.textureId); 
}

else if (itemClass.find("BP_ShotGun_DP12_Wrapper_C") != std::string::npos && Config["ESP::DP12"]) { 
    s += " DP12"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA20.textureId); 
}
else if (itemClass.find("BP_Pistol_P92_Wrapper_C") != std::string::npos && Config["ESP::P92"]) { 
    s += " P92"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA21.textureId); 
}

else if (itemClass.find("BP_Pistol_DesertEagle_Wrapper_C") != std::string::npos && Config["ESP::Deagle"]) { 
    s += " Deagle"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA22.textureId); 
}


// === Ammo ===
if (itemClass.find("BP_Ammo_556mm_Pickup_C") != std::string::npos && Config["ESP::556"]) { 
    s += " 5.56"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA23.textureId); 
}

else if (itemClass.find("BP_Ammo_762mm_Pickup_C") != std::string::npos && Config["ESP::762"]) { 
    s += " 7.62"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA24.textureId); 
}

else if (itemClass.find("BP_Ammo_9mm_Pickup_C") != std::string::npos && Config["ESP::9mm"]) { 
    s += " 9mm"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA25.textureId); 
}

else if (itemClass.find("BP_Ammo_57mm_Pickup_C") != std::string::npos && Config["ESP::57mm"]) { 
    s += " 5.7mm"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA26.textureId); 
}

else if (itemClass.find("BP_Ammo_45ACP_Pickup_C") != std::string::npos && Config["ESP::45ACP"]) { 
    s += " .45"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA27.textureId); 
}

else if (itemClass.find("BP_Ammo_50BMG_Pickup_C") != std::string::npos && Config["ESP::50BMG"]) { 
    s += " Calibre50"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA54.textureId); 
}

else if (itemClass.find("BP_Ammo_12Guage_Pickup_C") != std::string::npos && Config["ESP::12Guage"]) { 
    s += " Calibre12"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA55.textureId); 
}

else if (itemClass.find("BP_Ammo_Carreau_Pickup_C") != std::string::npos && Config["ESP::Carreau"]) { 
    s += " Carreau"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA55.textureId); 
}
                               

// === Scopes ===
if (itemClass.find("BP_MZJ_QX_Pickup_C") != std::string::npos && Config["ESP::Scope1x"]) { 
    s += " RedDot";  
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA64.textureId); 
}

else if (itemClass.find("BP_MZJ_HD_Pickup_C") != std::string::npos && Config["ESP::Scope1x"]) { 
    s += " Holo";  
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA28.textureId); 
}

else if (itemClass.find("BP_MZJ_2X_Pickup_C") != std::string::npos && Config["ESP::Scope2x"]) { 
    s += " 2X";  
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA29.textureId); 
}

else if (itemClass.find("BP_MZJ_3X_Pickup_C") != std::string::npos && Config["ESP::Scope3x"]) { 
    s += " 3X";  
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA30.textureId); 
}

else if (itemClass.find("BP_MZJ_4X_Pickup_C") != std::string::npos && Config["ESP::Scope4x"]) { 
    s += " 4X";  
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA31.textureId); 
}

else if (itemClass.find("BP_MZJ_6X_Pickup_C") != std::string::npos && Config["ESP::Scope6x"]) { 
    s += " 6X";  
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA32.textureId); 
}

else if (itemClass.find("BP_MZJ_8X_Pickup_C") != std::string::npos && Config["ESP::Scope8x"]) { 
    s += " 8X";  
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA33.textureId); 
}

if (itemClass.find("Bandage_Pickup_C") != std::string::npos && Config["ESP::Bandage"]) { 
    s += " Bandage"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA34.textureId); 
}

else if (itemClass.find("Firstaid_Pickup_C") != std::string::npos && Config["ESP::FirstAid"]) { 
    s += " FirstAid"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA35.textureId); 
}

else if (itemClass.find("FirstAidbox_Pickup_C") != std::string::npos && Config["ESP::Medkit"]) { 
    s += " Medkit"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA36.textureId); 
}

else if (itemClass.find("Drink_Pickup_C") != std::string::npos && Config["ESP::Drink"]) { 
    s += " Drink"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA37.textureId); 
}

else if (itemClass.find("Pills_Pickup_C") != std::string::npos && Config["ESP::Painkiller"]) { 
    s += " Painkiller"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA38.textureId); 
}

else if (itemClass.find("Injector_Pickup_C") != std::string::npos && Config["ESP::Adrenaline"]) { 
    s += " Adrenaline"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA39.textureId); 
}

else if (itemClass.find("Burger_Pickup_C") != std::string::npos && Config["ESP::Burger"]) { 
    s += " Burger"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA39.textureId); 
}
if (itemClass.find("PickUp_BP_Armor_Lv1_C") != std::string::npos && Config["LOOT::VEST1"]) { 
    s += " Vest Lv1"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA40.textureId); 
}
else if (itemClass.find("PickUp_BP_Armor_Lv2_C") != std::string::npos && Config["LOOT::VEST2"]) { 
    s += " Vest Lv2"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA41.textureId); 
}
else if (itemClass.find("PickUp_BP_Armor_Lv3_C") != std::string::npos && Config["LOOT::VEST3"]) { 
    s += " Vest Lv3"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA42.textureId); 
}
else if (itemClass.find("PickUp_BP_Helmet_Lv1_C") != std::string::npos && Config["LOOT::HELMET1"]) { 
    s += " Helmet Lv1"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA43.textureId); 
}
else if (itemClass.find("PickUp_BP_Helmet_Lv2_C") != std::string::npos && Config["LOOT::HELMET2"]) { 
    s += " Helmet Lv2"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA44.textureId); 
}
else if (itemClass.find("PickUp_BP_Helmet_Lv3_C") != std::string::npos && Config["LOOT::HELMET3"]) { 
    s += " Helmet Lv3"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA45.textureId); 
}

// === Grenades ===
else if (itemClass.find("BP_Grenade_Shoulei_Weapon_Wrapper") != std::string::npos && Config["LOOT::FRAG"]) { 
    s += " Frag"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA46.textureId); 
}
else if (itemClass.find("BP_Grenade_Smoke_Weapon_Wrapper_C") != std::string::npos && Config["LOOT::SMOKE"]) { 
    s += " Smoke"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA47.textureId); 
}
else if (itemClass.find("BP_Grenade_Burn_Weapon_Wrapper_C") != std::string::npos && Config["LOOT::MOLOTOV"]) { 
    s += " Molotov"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA48.textureId); 
}
else if (itemClass.find("BP_Grenade_Stun_Weapon_Wrapper_C") != std::string::npos && Config["LOOT::FLASH"]) { 
    s += " Flash"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA49.textureId); 
}

// === Backpacks ===
else if (itemClass.find("PickUp_BP_Bag_Lv1_C") != std::string::npos && Config["LOOT::BAG1"]) { 
    s += " Bag Lv1"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA50.textureId); 
}
else if (itemClass.find("PickUp_BP_Bag_Lv2_C") != std::string::npos && Config["LOOT::BAG2"]) { 
    s += " Bag Lv2"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA51.textureId); 
}
else if (itemClass.find("PickUp_BP_Bag_Lv3_C") != std::string::npos && Config["LOOT::BAG3"]) { 
    s += " Bag Lv3"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA52.textureId); 
}

// === Flare Gun ===
else if (itemClass.find("BP_Pistol_Flaregun_Wrapper_C") != std::string::npos && Config["LOOT::FLARE"]) { 
    s += " Flare"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA53.textureId); 
}

// === Tokens ===
else if ((itemClass.find("GoldenTokenWrapper_C") != std::string::npos || 
          itemClass.find("BP_390PlanTFToken_Wrapper_C") != std::string::npos) 
          && Config["LOOT::TOKEN"]) { 
    s += " Token"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA59.textureId); 
}

else if (itemClass.find("BP_WB_Vertical_Pickup_C") != std::string::npos && Config["LOOT::VERTICAL"]) { 
    s += " Vertical"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA60.textureId); 
}
else if (itemClass.find("BP_QK_Mid_Compensator_Pickup_C") != std::string::npos && Config["LOOT::COMPENSATOR"]) { 
    s += " Compensator"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA62.textureId); 
}
else if (itemClass.find("BP_WB_Angled_Pickup_C") != std::string::npos && Config["LOOT::ANGLED"]) { 
    s += " Angled"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA63.textureId); 
}
else if (itemClass.find("BP_WEP_Machete_Pickup_C") != std::string::npos && Config["LOOT::MACHETE"]) { 
    s += " Machete"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA67.textureId); 
}
else if (itemClass.find("BP_WEP_Pan_Pickup_C") != std::string::npos && Config["LOOT::PAN"]) { 
    s += " Pan"; 
    DrawImage(pos.X - 20, pos.Y - offset, 50, 50, FLA68.textureId); 
}

                    
                    }
                }
            }

   

 
                                      if (Config["ESP::WARNING"]) {
if (i->IsA(ASTExtraGameStateBase::StaticClass())) {
auto InGame = (ASTExtraGameStateBase *) i;
if ((int)InGame->AliveTeamNum == 1) {
DrawImage(glWidth /2.0f - 90,100,200,200,winner.textureId);
}}}
// =========================================================================== //

                                
                                	if (Config["ESP::AirDrop"]) {
                        if (i->IsA(AAirDropBoxActor::StaticClass())) {
                        auto DropBox = (AAirDropBoxActor  *) i;
                        auto RootComponent = DropBox->RootComponent;
                        if (!RootComponent)
                        continue;
                        float Distance = DropBox->GetDistanceTo(localPlayer) / 100.f;
                        FVector2D DropBoxPos;
                        if (W2S(DropBox->K2_GetActorLocation(), &DropBoxPos)) {
                        std::string s = "AirDrop";
                        s += " - ";
                        s += std::to_string((int) Distance);
                        s += "M";
                        if (Distance <= 1000.f) {
                        draw->AddText(NULL, ((float) density / 48.0f), {DropBoxPos.X - 30, DropBoxPos.Y + 48}, IM_COL32(0,255,0,255), s.c_str());                               
                        DrawImage(DropBoxPos.X, DropBoxPos.Y, 55, 55, AirDrop.textureId);
                        }}}}
                        
			    if (Config["ESP::PLANE"]) {
                          if (i->IsA(AAirDropPlane::StaticClass())) {
                          auto AirDropPlane = (AAirDropPlane *) i;
                          auto RootComponent = AirDropPlane->RootComponent;
                          if (!RootComponent)
                          continue;
                          float Distance = AirDropPlane->GetDistanceTo(localPlayer) / 100.f;
                          FVector2D AirDropPlanePos;
                          if (W2S(AirDropPlane->K2_GetActorLocation(), &AirDropPlanePos)) {
                          std::string s = "PLANE";
                          s += " [";
                          s += std::to_string((int) Distance);
                          s += "M]";
                          if (Distance <= 1000.f) {
                          draw->AddText(NULL, ((float) density / 25.0f), {AirDropPlanePos.X - 20, AirDropPlanePos.Y + 48}, IM_COL32(0, 255, 0, 255), s.c_str());                            
                          DrawImage(AirDropPlanePos.X, AirDropPlanePos.Y, 45, 45, AirPlane.textureId);                             
                          }}}}
   
                                                 
	if (Config["ESP::VEHICLE"]) {
    if (i->IsA(ASTExtraVehicleBase::StaticClass())) {
        auto Vehicle = (ASTExtraVehicleBase*) i;
        if (!Vehicle->Mesh) continue;

        float Distance = Vehicle->GetDistanceTo(localPlayer) / 100.f;
        if (Distance > 400.0f) continue;

        FVector2D vehiclePos;
        if (!W2S(Vehicle->K2_GetActorLocation(), &vehiclePos)) continue;

        // -------------------- الدم (HP) --------------------
        int CurHP = (int) std::max(0, std::min((int)Vehicle->VehicleCommon->HP, (int)Vehicle->VehicleCommon->HPMax));
        int MaxHP = (int)Vehicle->VehicleCommon->HPMax;
        long curHP_Color = IM_COL32(0, 255, 255, 155); // سماوي ثابت

        auto mWidthScale = std::min(0.10f * Distance, 40.f);
        auto mWidth = 70.f - mWidthScale;
        auto mHeight = 6.15f;
        ImVec2 vStart = { vehiclePos.X - (mWidth / 2), vehiclePos.Y + 16.1f };
        ImVec2 vEndFilled = { vStart.x + (CurHP * mWidth / MaxHP), vStart.y + mHeight };
        ImVec2 vEndRect = { vStart.x + mWidth, vStart.y + mHeight };

        draw->AddRectFilled(vStart, vEndFilled, curHP_Color, 0.2f, 0);
        draw->AddRect(vStart, vEndRect, IM_COL32(0, 0, 0, 255), 0.2f, 0);

        // -------------------- الوقود (Fuel) --------------------
        int CurFuel = (int) std::max(0, std::min((int)Vehicle->VehicleCommon->Fuel, (int)Vehicle->VehicleCommon->FuelMax));
        int MaxFuel = (int)Vehicle->VehicleCommon->FuelMax;
        long fuel_Color = IM_COL32(255, 0, 0, 155); // أحمر ثابت

        mHeight = 4.30f;
        vStart = { vehiclePos.X - (mWidth / 2), vehiclePos.Y + 23.f };
        vEndFilled = { vStart.x + (CurFuel * mWidth / MaxFuel), vStart.y + mHeight };
        vEndRect = { vStart.x + mWidth, vStart.y + mHeight };

        draw->AddRectFilled(vStart, vEndFilled, fuel_Color);
        draw->AddRect(vStart, vEndRect, IM_COL32(0, 0, 0, 255), 0.2f, 0);
    }
}
                             

                          
	if (Config["ESP::VEHICLE"]) {
    if (i->IsA(ASTExtraVehicleBase::StaticClass())) {
        auto Vehicle = (ASTExtraVehicleBase*)i;
        auto resa = getObjectPath(Vehicle);

        if (!Vehicle->Mesh)
            continue;

        float Distance = Vehicle->GetDistanceTo(localPlayer) / 100.f;
        if (Distance > 2.0f && Distance <= 500.0f) {

            FVector2D CarPos;
            if (W2S(Vehicle->K2_GetActorLocation(), &CarPos)) {

                std::string s;

                if (strstr(resa, "VH_BRDM_C")) {
                    DrawImage((int)(CarPos.X - 20), (int)(CarPos.Y - 45), 40, 40, BRDM.textureId);
                    s = "BRDM [";
                } else if (strstr(resa, "VH_StoreBus_C")) {
                    DrawImage((int)(CarPos.X - 20), (int)(CarPos.Y - 45), 50, 50, STORS.textureId);
                    s = "StoreBus [";
                } else if (strstr(resa, "VH_Scooter_C")) {
                    DrawImage((int)(CarPos.X - 20), (int)(CarPos.Y - 45), 40, 40, SCOOTER.textureId);
                    s = "Scooter [";
                } else if (strstr(resa, "HorseVehicle")) {
                    DrawImage((int)(CarPos.X - 20), (int)(CarPos.Y - 45), 50, 50, HORSE.textureId);
                    s = "Horse [";
                } else if (strstr(resa, "VH_Motorcycle")) {
                    DrawImage((int)(CarPos.X - 20), (int)(CarPos.Y - 45), 40, 40, MOTOCYCLE.textureId);
                    s = "Bike [";
                } else if (strstr(resa, "VH_MotorcycleCart")) {
                    DrawImage((int)(CarPos.X - 20), (int)(CarPos.Y - 45), 40, 40, MOTOCYCLE_CART.textureId);
                    s = "Motor Cart [";
                } else if (strstr(resa, "VH_Snowmobile_C")) {
                    DrawImage((int)(CarPos.X - 20), (int)(CarPos.Y - 45), 40, 40, SNOW_MOBILE.textureId);
                    s = "Snow Bike [";
                } else if (strstr(resa, "VH_Tuk")) {
                    DrawImage((int)(CarPos.X - 20), (int)(CarPos.Y - 45), 40, 40, TUKTUK.textureId);
                    s = "Tuk Tuk [";
                } else if (strstr(resa, "Buggy")) {
                    DrawImage((int)(CarPos.X - 20), (int)(CarPos.Y - 45), 40, 40, BUGGY.textureId);
                    s = "Buggy [";
                } else if (strstr(resa, "Dacia")) {
                    DrawImage((int)(CarPos.X - 20), (int)(CarPos.Y - 45), 40, 40, DACIA.textureId);
                    s = "Dacia [";
                } else if (strstr(resa, "UAZ")) {
                    DrawImage((int)(CarPos.X - 20), (int)(CarPos.Y - 45), 40, 40, UAZ.textureId);
                    s = "UAZ [";
                } else if (strstr(resa, "PickUp_07_C")) {
                    DrawImage((int)(CarPos.X - 20), (int)(CarPos.Y - 45), 40, 40, PICKUP.textureId);
                    s = "Pick-Up [";
                } else if (strstr(resa, "Rony")) {
                    DrawImage((int)(CarPos.X - 20), (int)(CarPos.Y - 45), 40, 40, RONY.textureId);
                    s = "Rony [";
                } else if (strstr(resa, "Mirado")) {
                    DrawImage((int)(CarPos.X - 20), (int)(CarPos.Y - 45), 40, 40, MIRADO.textureId);
                    s = "Mirado [";
                } else if (strstr(resa, "MiniBus")) {
                    DrawImage((int)(CarPos.X - 20), (int)(CarPos.Y - 45), 40, 40, MINI_BUS.textureId);
                    s = "MiniBus [";
                } else if (strstr(resa, "PG117")) {
                    DrawImage((int)(CarPos.X - 20), (int)(CarPos.Y - 45), 40, 40, BIG_BOAT.textureId);
                    s = "PG117 [";
                } else if (strstr(resa, "AquaRail")) {
                    DrawImage((int)(CarPos.X - 20), (int)(CarPos.Y - 45), 40, 40, AQUARAIL.textureId);
                    s = "AquaRail [";
                } else if (strstr(resa, "Snowbike")) {
                    DrawImage((int)(CarPos.X - 20), (int)(CarPos.Y - 45), 40, 40, SNOWBIKE.textureId);
                    s = "Snowbike [";
                } else if (strstr(resa, "CoupeRB")) {
                    DrawImage((int)(CarPos.X - 20), (int)(CarPos.Y - 45), 40, 40, BUGGY.textureId);
                    s = "CoupeRB [";
                } else if (strstr(resa, "Motorglider")) {
                    DrawImage((int)(CarPos.X - 20), (int)(CarPos.Y - 45), 40, 40, AirPlane.textureId);
                    s = "Glider [";
                } else if (strstr(resa, "Monster")) {
                    DrawImage((int)(CarPos.X - 20), (int)(CarPos.Y - 45), 40, 40, LADA_NIVA.textureId);
                    s = "Animal [";
                } else if (strstr(resa, "UTV")) {
                    DrawImage((int)(CarPos.X - 20), (int)(CarPos.Y - 45), 40, 40, UTV.textureId);
                    s = "UTV [";
                } else if (strstr(resa, "Bigfoot")) {
                    DrawImage((int)(CarPos.X - 20), (int)(CarPos.Y - 45), 40, 40, PICKUP.textureId);
                    s = "Monster [";
                } else if (strstr(resa, "VH_ATV")) {
                    DrawImage((int)(CarPos.X - 20), (int)(CarPos.Y - 45), 40, 40, UTV.textureId);
                    s = "ATV [";
                }

                if (!s.empty()) {
                    s += std::to_string((int)Distance);
                    s += "m]";
                    draw->AddText(NULL, 15.0f,
                        ImVec2((int)(CarPos.X - 40), (int)(CarPos.Y - 3)),
                        IM_COL32(255, 255, 255, 255), s.c_str());
                }

            }
        }
    }
}
               

               
	if (Config["ESP::DEADBOX"])  {
                          if (i->IsA(APickUpListWrapperActor::StaticClass())) {
                              auto Pick = (APickUpListWrapperActor  *) i;
                          if (!Pick->RootComponent)
                              continue;                        
                              auto PickUpDataList2 = *(TArray<FPickUpItemData> *)((uintptr_t) Pick + 0x828);                
                              float Distance = Pick->GetDistanceTo(localPlayer) / 100.f;
                              FVector2D PickUpListsPos;
                              if (Distance <= 350.f) {
                              Vector3 origin, extends;            
       
                          if (W2S(Pick->K2_GetActorLocation(), &PickUpListsPos)) {
                                std::string s = "LOOT BOX";
                                s += " - [";
                                s += std::to_string((int) Distance);
                                s += "M]";
                                draw->AddText(NULL, ((float) density / 46.0f), {PickUpListsPos.X - 40, PickUpListsPos.Y + 48}, ImColor(255,255,255,255), s.c_str());
                               DrawImage(PickUpListsPos.X, PickUpListsPos.Y, 50, 50, LootBox.textureId);}}}}}}}
                               


// ========================================================================= //

        
             
if (Config["SDK::Ccc"]) {
char extraa[50];    
char extraaa[50];                                                                 
g_LocalController = localController;
g_LocalPlayer = localPlayer;
if (totalBots > 0){
DrawImage(glWidth  / 2- 4.6f, 45, 68, 30, Bot_on.textureId);
ImVec2 center = ImGui::GetMainViewport()->GetCenter();
sprintf(extraa, " %d", totalBots);
ImGui::GetForegroundDrawList()->AddText(NULL ,23,{glWidth /2+24.6f,49.1f}, ImColor(255,255,255), extraa);
}else{
DrawImage(glWidth  / 2- 4.6f, 45, 68, 30, Bot_off.textureId);
ImVec2 center = ImGui::GetMainViewport()->GetCenter();
sprintf(extraa, " %d", totalBots);
ImGui::GetForegroundDrawList()->AddText(NULL ,23,{glWidth /2+24.6f,49.1f}, ImColor(255,255,255), extraa);
}
//=================
if (totalEnemies > 0){
DrawImage(glWidth /2- 70, 45, 68, 30, Enemy_on.textureId);
ImVec2 center = ImGui::GetMainViewport()->GetCenter();
sprintf(extraaa, "%d", totalEnemies);
ImGui::GetForegroundDrawList()->AddText(NULL ,23,{glWidth /2+-26.9f,49.1f}, ImColor(255,255,255), extraaa);
}else{
DrawImage(glWidth /2- 70, 45, 68, 30, Enemy_off.textureId);
ImVec2 center = ImGui::GetMainViewport()->GetCenter();
sprintf(extraaa, "%d", totalEnemies);
ImGui::GetForegroundDrawList()->AddText(NULL ,23,{glWidth /2+-26.9f,49.1f}, ImColor(255,255,255), extraaa);

}}

if (Config["SDK::Cc"]) {
char extraa[50];    
char extraaa[50];                                                                 
g_LocalController = localController;
g_LocalPlayer = localPlayer;
if (totalBots > 0){
DrawImage(glWidth  / 2- 0.0f, 45, 73, 37, Boty_on.textureId);
ImVec2 center = ImGui::GetMainViewport()->GetCenter();
sprintf(extraa, " %d", totalBots);
ImGui::GetForegroundDrawList()->AddText(NULL ,29,{glWidth /2+27.6f,49.1f}, ImColor(255,255,255), extraa);
}else{
DrawImage(glWidth  / 2- 0.0f, 45, 73, 37, Boty_off.textureId);
ImVec2 center = ImGui::GetMainViewport()->GetCenter();
sprintf(extraa, " %d", totalBots);
ImGui::GetForegroundDrawList()->AddText(NULL ,29,{glWidth /2+27.6f,49.1f}, ImColor(255,255,255), extraa);
}
//=================
if (totalEnemies > 0){
DrawImage(glWidth /2- 74, 45, 73, 37, Enemyh_on.textureId);
ImVec2 center = ImGui::GetMainViewport()->GetCenter();
sprintf(extraaa, "%d", totalEnemies);
ImGui::GetForegroundDrawList()->AddText(NULL ,29,{glWidth /2+-33.9f,49.1f}, ImColor(255,255,255), extraaa);
}else{
DrawImage(glWidth /2- 74, 45, 73, 37, Enemyh_off.textureId);
ImVec2 center = ImGui::GetMainViewport()->GetCenter();
sprintf(extraaa, "%d", totalEnemies);
ImGui::GetForegroundDrawList()->AddText(NULL ,29,{glWidth /2+-33.9f,49.1f}, ImColor(255,255,255), extraaa);
   }}}}

uintptr_t GetBaseAddress(const char * name) {
	uintptr_t base = 0;
	char line[512];
	FILE * f = fopen("/proc/self/maps", "r");
	if (!f) {
		return 0;
	}
	while (fgets(line, sizeof line, f)) {
		uintptr_t tmpBase;
		char tmpName[256];
		if (sscanf(line, "%" PRIXPTR "-%*" PRIXPTR " %*s %*s %*s %*s %s", & tmpBase, tmpName) > 0) {
			if (!strcmp(basename(tmpName), name)) {
				base = tmpBase;
				break;
			}
		}
	}
	fclose(f);
	return base;
}


// ========================================================================= //
#define IM_CLAMP(V, MN, MX) ((V) < (MN) ? (MN) : (V) > (MX) ? (MX) : (V))
EGLBoolean (*orig_eglSwapBuffers)(EGLDisplay dpy, EGLSurface surface);

EGLBoolean _eglSwapBuffers(EGLDisplay dpy, EGLSurface surface) {
    eglQuerySurface(dpy, surface, EGL_WIDTH, &glWidth);
    eglQuerySurface(dpy, surface, EGL_HEIGHT, &glHeight);
    if (glWidth <= 0 || glHeight <= 0)
        return orig_eglSwapBuffers(dpy, surface);

    if (!g_App)
        return orig_eglSwapBuffers(dpy, surface);

    screenWidth = ANativeWindow_getWidth(g_App->window);
    screenHeight = ANativeWindow_getHeight(g_App->window);
    density = AConfiguration_getDensity(g_App->config);
    
	if (!initImGui) {
	    InitTexture();
		ImGui::CreateContext();
		ImGuiStyle * style = & ImGui::GetStyle();
		ImGui::StyleColorsLight(style);
		style->WindowRounding = 4.0f;
		style->FramePadding = ImVec2(4, 5);
		style->FrameRounding = 5.0f;
		style->ScaleAllSizes(std::max(2.5f, density / 400.0f));
		ImGui_ImplAndroid_Init();
		ImGui_ImplOpenGL3_Init("#version 300 es");
		ImGuiIO & io = ImGui::GetIO();
		io.ConfigWindowsMoveFromTitleBarOnly = true;
		io.IniFilename = NULL;
		static const ImWchar icons_ranges[] = {0xf000, 0xf3ff, 0};
		ImFontConfig icons_config;
		icons_config.MergeMode = true;
		icons_config.PixelSnapH = true;
		icons_config.OversampleH = 2.5;
		icons_config.OversampleV = 2.5;

static const ImWchar ranges[] =
{
0x0020, 0x00FF,
0x2010, 0x205E,
0x0600, 0x06FF,
0xFE00, 0xFEFF,   
0,
};

ImGui::GetIO().Fonts->AddFontFromMemoryCompressedTTF(Tahomabd_data, Tahomabd_size, 21.0f, NULL, &ranges[0]); 
io.Fonts->AddFontFromMemoryCompressedTTF(font_awesome_data, font_awesome_size, 20.0f, &icons_config, icons_ranges);

        ImFontConfig CustomFont;
        CustomFont.FontDataOwnedByAtlas = false;
		ImFontConfig cfg;
		cfg.SizePixels = ((float)density / 20.0f);
		io.Fonts->AddFontDefault( & cfg);
		io.Fonts->AddFontFromMemoryTTF(const_cast<std::uint8_t*>(Custom), sizeof(Custom), 25.f, &CustomFont);
	
		initImGui = true;
	}
	ImGuiIO & io = ImGui::GetIO();
	ImGui_ImplOpenGL3_NewFrame();
	ImGui_ImplAndroid_NewFrame(glWidth, glHeight);
	ImGui::NewFrame();
	DrawESP(ImGui::GetBackgroundDrawList());
	ImGui::SetNextWindowSize(ImVec2((float)glWidth * 0.0f, (float)glHeight * 0.0f), ImGuiCond_Once);

// ===============================WAYT KING================================== // 




// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~WAYT King~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ //

ImGui::End();
ImGui::Render();
ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    return orig_eglSwapBuffers(dpy,surface);
}



void *(*oProcessEvent)(UObject *pObj, UFunction *pFunc, void *pArgs);
void *hkProcessEvent(UObject *pObj, UFunction *pFunc, void *pArgs) {
  if (pFunc) {
        if (pFunc->GetFullName() == "Function Engine.HUD.ReceiveDrawHUD") {
            AHUD *pHUD = (AHUD *)pObj;
            if (pHUD) {
                auto Params = (AHUD_ReceiveDrawHUD_Params *)pArgs;
                if (Params) {
                
                    keroo(pHUD, Params->SizeX, Params->SizeY);
                }
            }
         }
    }
if (Config["DeadBox::ENABLE"]) {
    if (std::string(pObj->GetName().c_str()).find("DeadBoxAvatarComponent") != std::string::npos) {
        UDeadBoxAvatarComponent *DeadBoxPointer = (UDeadBoxAvatarComponent *)pObj;
        if (std::string(pFunc->GetFullName().c_str()).find("GetLuaFilePath") != std::string::npos) {
            uint32_t Key = DeadBoxPointer->IsSelf();
            auto GWorld = GetWorld();
            if (GWorld) {
                if (GWorld->NetDriver->ServerConnection)
                    if (GWorld->NetDriver->ServerConnection->PlayerController) {
                        ASTExtraPlayerController *localController = (ASTExtraPlayerController *)GWorld->NetDriver->ServerConnection->PlayerController;
                        ASTExtraPlayerCharacter *localPlayer = (ASTExtraPlayerCharacter *)localController->AcknowledgedPawn;
                        if (localPlayer->WeaponManagerComponent->CurrentWeaponReplicated) {

                            if (strstr(localPlayer->WeaponManagerComponent->CurrentWeaponReplicated->GetWeaponName().ToString(), "M416")) {
                                if (Config["Skin::M416"] == 1)
                                    DeadBoxPointer->ChangeItemAvatar(new_Skin.M416_1, true); //Glacier - M416
                            }

                            if (strstr(localPlayer->WeaponManagerComponent->CurrentWeaponReplicated->GetWeaponName().ToString(), "AKM")) {
                                if (Config["Skin::AKM"] == 1)
                                    DeadBoxPointer->ChangeItemAvatar(new_Skin.AKM, true); //Sculpture - AKM
                            }

                            if (strstr(localPlayer->WeaponManagerComponent->CurrentWeaponReplicated->GetWeaponName().ToString(), "SCAR")) {
                                if (Config["Skin::Scar"] == 1)
                                    DeadBoxPointer->ChangeItemAvatar(new_Skin.Scar, true); //Sculpture - SCAR
                            }

                            if (strstr(localPlayer->WeaponManagerComponent->CurrentWeaponReplicated->GetWeaponName().ToString(), "M762")) {
                                if (Config["Skin::M762"] == 1)
                                    DeadBoxPointer->ChangeItemAvatar(new_Skin.M762, true); //Sculpture - M762
                            }

                            if (strstr(localPlayer->WeaponManagerComponent->CurrentWeaponReplicated->GetWeaponName().ToString(), "GROZA")) {
                                if (Config["Skin::Groza"] == 1)
                                    DeadBoxPointer->ChangeItemAvatar(new_Skin.Groza, true); //Sculpture - GROZA
                            }

                            if (strstr(localPlayer->WeaponManagerComponent->CurrentWeaponReplicated->GetWeaponName().ToString(), "UZI")) {
                                if (Config["Skin::UZI"] == 1)
                                    DeadBoxPointer->ChangeItemAvatar(new_Skin.UZI, true); //Sculpture - UZI
                            }

                            if (strstr(localPlayer->WeaponManagerComponent->CurrentWeaponReplicated->GetWeaponName().ToString(), "M16A4")) {
                                if (Config["Skin::M16A4"] == 1)
                                    DeadBoxPointer->ChangeItemAvatar(new_Skin.M16A4, true); //Sculpture - M16
                            }

                            if (strstr(localPlayer->WeaponManagerComponent->CurrentWeaponReplicated->GetWeaponName().ToString(), "UMP45")) {
                                if (Config["Skin::UMP"] == 1)
                                    DeadBoxPointer->ChangeItemAvatar(new_Skin.UMP, true); //Sculpture - UMP
                            }

                            if (strstr(localPlayer->WeaponManagerComponent->CurrentWeaponReplicated->GetWeaponName().ToString(), "ACE32")) {
                                if (Config["Skin::ACE32"] == 1)
                                    DeadBoxPointer->ChangeItemAvatar(new_Skin.ACE32, true); //Sculpture - ACE32
                            }

                            if (strstr(localPlayer->WeaponManagerComponent->CurrentWeaponReplicated->GetWeaponName().ToString(), "AWM")) {
                                if (Config["Skin::AWM"] == 1)
                                    DeadBoxPointer->ChangeItemAvatar(new_Skin.AWM, true); //Sculpture - AWM
                            }

                            if (strstr(localPlayer->WeaponManagerComponent->CurrentWeaponReplicated->GetWeaponName().ToString(), "M24")) {
                                if (Config["Skin::M24"] == 1)
                                    DeadBoxPointer->ChangeItemAvatar(new_Skin.M24, true); //Sculpture - M24
                            }

                            if (strstr(localPlayer->WeaponManagerComponent->CurrentWeaponReplicated->GetWeaponName().ToString(), "M249")) {
                                if (Config["Skin::M249"] == 1)
                                    DeadBoxPointer->ChangeItemAvatar(new_Skin.M249, true); //Sculpture - M249
                            }

                            if (strstr(localPlayer->WeaponManagerComponent->CurrentWeaponReplicated->GetWeaponName().ToString(), "DP28")) {
                                if (Config["Skin::DP28"] == 1)
                                    DeadBoxPointer->ChangeItemAvatar(new_Skin.DP28, true); //Sculpture - DP28
                            }

                            if (strstr(localPlayer->WeaponManagerComponent->CurrentWeaponReplicated->GetWeaponName().ToString(), "AUG")) {
                                if (Config["Skin::AUG"] == 1)
                                    DeadBoxPointer->ChangeItemAvatar(new_Skin.AUG, true); //Sculpture - AUG
                            }

                            if (strstr(localPlayer->WeaponManagerComponent->CurrentWeaponReplicated->GetWeaponName().ToString(), "KAR")) {
                                if (Config["Skin::KAR98"] == 1)
                                    DeadBoxPointer->ChangeItemAvatar(new_Skin.K98, true); //Sculpture - KAR98
                            }

                        }
                    }
            }
        }
    }
}
return oProcessEvent(pObj, pFunc, pArgs);
}


            
#define SLEEP_TIME 1000LL / 60LL
[[noreturn]] void *maps_thread(void *) {
while (true) {


    if (Config["SDK::UNLOCK"]) {
auto objs = UObject::GetGlobalObjects();
for (int i = 0; i < objs.Num(); i++){
auto Object = objs.GetByIndex(i);
if (isObjectInvalid(Object))
continue;
if(Object->IsA(USTExtraGameInstance::StaticClass())) {
auto playerChar = (USTExtraGameInstance *) Object;
playerChar->UserDetailSetting.PUBGDeviceFPSDef = 144;
playerChar->UserDetailSetting.PUBGDeviceFPSLow = 144;        
playerChar->UserDetailSetting.PUBGDeviceFPSMid = 144;
playerChar->UserDetailSetting.PUBGDeviceFPSHigh = 144;
playerChar->UserDetailSetting.PUBGDeviceFPSHDR = 144;
playerChar->UserDetailSetting.PUBGDeviceFPSUltralHigh = 144;
}}} sleep(1); }


if (Config["BYPASS::god"]) {
auto objs = UObject::GetGlobalObjects(); for (int i = 0; i < objs.Num(); i++) {
auto Object = objs.GetByIndex(i); if (isObjectInvalid(Object)) continue;
if (Object->IsA(USceneComponent::StaticClass())) {
auto SDK_SceneComponent = (USceneComponent *) Object;
SDK_SceneComponent->AntiCheatRandValue0 = 0;
SDK_SceneComponent->AntiCheatRandValue1 = 0;
SDK_SceneComponent->AntiCheatRandValue2 = 0;
SDK_SceneComponent->AntiCheatRandValue3 = 0;
SDK_SceneComponent->AntiCheatRandValue4 = 0;
SDK_SceneComponent->AntiCheatRandValue5 = 0;
SDK_SceneComponent->AntiCheatRandValue6 = 0;
SDK_SceneComponent->bUseAttachParentBound = 0;
SDK_SceneComponent->bBoundsChangeTriggersStreamingDataRebuild = 0;
SDK_SceneComponent->bAbsoluteTranslation = 0;
SDK_SceneComponent->bShouldUpdateOverLaps = 0;
SDK_SceneComponent->bAbsoluteLocation = 0; }}}
if (Config["BYPASS::god"]) {
auto Actors = getActors(); 
for (int i = 0; i < Actors.size(); i++) {
auto Actor = Actors[i]; 
if (isObjectInvalid(Actor)) continue;
if (Actor->IsA(ASTExtraPlayerController::StaticClass())) {
auto SDK_ASTExtraPlayerController = (ASTExtraPlayerController *) Actor;
SDK_ASTExtraPlayerController->AntiCheatManagerComp = 0;
SDK_ASTExtraPlayerController->SpectatorComponent = 0;
SDK_ASTExtraPlayerController->bShouldReportAntiCheat = 0;
SDK_ASTExtraPlayerController->bShouldReportAntiCheat = false;
SDK_ASTExtraPlayerController->EnableAsyncLoading = false;
SDK_ASTExtraPlayerController->ShouldShowPawnDetailInfoOnHUD = false;
SDK_ASTExtraPlayerController->bIsAutoAimEnabled = false;
SDK_ASTExtraPlayerController->bIsNeedCheckPullPercentage = false;
SDK_ASTExtraPlayerController->bSyncMLAIStateInfo = false;
SDK_ASTExtraPlayerController->bEnableDeathPlayback = false;
SDK_ASTExtraPlayerController->bIsSendingObserveReq = false;
SDK_ASTExtraPlayerController->bShowWhoObservingMe = false;
SDK_ASTExtraPlayerController->bUseAntiDataReportFilter = false;
SDK_ASTExtraPlayerController->bUseAntiDataReportFilterNew = false;
SDK_ASTExtraPlayerController->bUseAntiDataReportFilterCheck = false;
SDK_ASTExtraPlayerController->LastReportAntiDataTime = false;
SDK_ASTExtraPlayerController->bDisableTouchMoveInput = false;
SDK_ASTExtraPlayerController->bWeaponFunctionIsChanging = false;
SDK_ASTExtraPlayerController->bDstWeather = false;
SDK_ASTExtraPlayerController->bDstWeatherFog = false;
SDK_ASTExtraPlayerController->IsCharacterDie = false;
SDK_ASTExtraPlayerController->MoveDistanceThreshold = 0.0f;
SDK_ASTExtraPlayerController->SpeedRecordTime = 0.0f;
SDK_ASTExtraPlayerController->SpeedRecordAccTime = 0.0f;
SDK_ASTExtraPlayerController->bEnableOBBulletTrackEffect = false;
SDK_ASTExtraPlayerController->bEnableOBBulletTrackEffectSetting = false;
SDK_ASTExtraPlayerController->bAddMovementTickInSpect = false;
SDK_ASTExtraPlayerController->bEnableDSErrorLogReport = false;

SDK_ASTExtraPlayerController->bSyncMLAIStateInfo = false;
SDK_ASTExtraPlayerController->bNeedUpdateAITeamMateState = false;
SDK_ASTExtraPlayerController->bRepBackpackToObserver = false;
SDK_ASTExtraPlayerController->bIsSendingObserveReq = false;
SDK_ASTExtraPlayerController->bShowWhoObservingMe = false;
SDK_ASTExtraPlayerController->bShowClubLogoInOB = false;
SDK_ASTExtraPlayerController->bIsCheckLevelStreamingReturnBeforeFighting = false;
SDK_ASTExtraPlayerController->bIsLevelLoadedSetGravity = false;
}}}

if (Config["BYPASS::god"]) {
auto objs = UObject::GetGlobalObjects(); for (int i = 0; i < objs.Num(); i++) {
auto Object = objs.GetByIndex(i); if (isObjectInvalid(Object)) continue;
if (Object->IsA(UGameFrontendHUD::StaticClass())) {
auto SDK_UGameFrontendHUD = (UGameFrontendHUD *) Object;
SDK_UGameFrontendHUD->EnableTickLog = 0;
SDK_UGameFrontendHUD->bUseDolphinUpdateFirst = 0;
SDK_UGameFrontendHUD->bEnableUseDolphinUpdate = 0;
SDK_UGameFrontendHUD->bEnableUseCDNUpdate = 0;
SDK_UGameFrontendHUD->bUseDolphinUpdateAfterCDNFailed = 0;
SDK_UGameFrontendHUD->bUseCDNUpdateAfterDolphinFailed = 0;
SDK_UGameFrontendHUD->bEnableEditorPufferDownload = 0;
SDK_UGameFrontendHUD->bIsWaitingUpdateStateData = 0;
SDK_UGameFrontendHUD->IsUsingDolphinUpdate = 0;
SDK_UGameFrontendHUD->IsUsingCDNUpdate = 0;
SDK_UGameFrontendHUD->ODPaksEnable = 0;
SDK_UGameFrontendHUD->bUseDynamicCreateLuaManager = 0;
SDK_UGameFrontendHUD->bPatchReInitSequence = 0;
SDK_UGameFrontendHUD->bCallLuaTick = 0; 
SDK_UGameFrontendHUD->bAutoLoginEnable = 0;
SDK_UGameFrontendHUD->UIElemLayoutJsonConfigSwitch = 0; 
SDK_UGameFrontendHUD->NationAllSwitch = 0;
SDK_UGameFrontendHUD->NationRankSwitch = 0;
SDK_UGameFrontendHUD->NationBattleSwitch = 0;
SDK_UGameFrontendHUD->bFlushAsyncLoadingBeforeGC = 0;
SDK_UGameFrontendHUD->PingFirstReportIntervalSecond = 0;
SDK_UGameFrontendHUD->PingReportIntervalSecond = 0;
SDK_UGameFrontendHUD->LossSyncIntervalSecond = 0;
SDK_UGameFrontendHUD->PlayerStatusReportIntervalSecond = 0;
SDK_UGameFrontendHUD->LossArraySyncIntervalSecond = 0;
SDK_UGameFrontendHUD->PingReportInterval = 0.0f;
SDK_UGameFrontendHUD->bUnLoadNoGcPackage = 0;
SDK_UGameFrontendHUD->bEnableJMLog = 0; 
SDK_UGameFrontendHUD->SelfieSwitch = 0;
SDK_UGameFrontendHUD->ReportBugSwitch = 0; 
SDK_UGameFrontendHUD->IsNativeHUDTickLock = 0;
SDK_UGameFrontendHUD->bShouldShowAdaptTipInLobby = 0; 
SDK_UGameFrontendHUD->bCheckWorldNameForLoadConfig = 0; 
SDK_UGameFrontendHUD->bEnableH5Cache = 0; 
SDK_UGameFrontendHUD->IsShutDown = 0;
}}} if (Config["BYPASS::god"]) {
auto objs = UObject::GetGlobalObjects(); for (int i = 0; i < objs.Num(); i++) {
auto Object = objs.GetByIndex(i); if (isObjectInvalid(Object)) continue;
if (Object->IsA(UGDolphinUpdater::StaticClass())) {
auto SDK_UGDolphinUpdater = (UGDolphinUpdater *) Object;
SDK_UGDolphinUpdater->AllowIOSBGDownload = 0;
SDK_UGDolphinUpdater->AllowIOSBGDownloadPush = 0; 
SDK_UGDolphinUpdater->DisableJPKRBGDownloadNightPush = 0; 
SDK_UGDolphinUpdater->EnableRandomBackupURL = 0;
SDK_UGDolphinUpdater->EnablePufferUpdate = 0; 
SDK_UGDolphinUpdater->OpenDebugLog = 0;
}}} if (Config["BYPASS::god"]) {
auto objs = UObject::GetGlobalObjects(); for (int i = 0; i < objs.Num(); i++) {
auto Object = objs.GetByIndex(i); if (isObjectInvalid(Object)) continue;
if (Object->IsA(UBulletHitInfoUploadComponent::StaticClass())) {
auto SDK_UBulletHitInfoUploadComponent = (UBulletHitInfoUploadComponent *) Object;
SDK_UBulletHitInfoUploadComponent->bEnableTssSdkAntiData = 0;
SDK_UBulletHitInfoUploadComponent->bEnableTssSdkAntiDataFilter = 0;
SDK_UBulletHitInfoUploadComponent->bEnableTssSdkAntiDataFilterNew = 0;
SDK_UBulletHitInfoUploadComponent->bDisableDsTick = 0;
SDK_UBulletHitInfoUploadComponent->bDisableDsAntiDataReport = 0;
SDK_UBulletHitInfoUploadComponent->bEnableAddSPCShootData = 0;
SDK_UBulletHitInfoUploadComponent->NeedSendSimpleCharacterHitData = 0;
}}} if (Config["BYPASS::god"]) {
auto objs = UObject::GetGlobalObjects(); for (int i = 0; i < objs.Num(); i++) {
auto Object = objs.GetByIndex(i); if (isObjectInvalid(Object)) continue;
if (Object->IsA(ASTExtraBaseCharacter::StaticClass())) {
auto SDK_ASTExtraBaseCharacter = (ASTExtraBaseCharacter *) Object;
SDK_ASTExtraBaseCharacter->IsPveShootVerify = 0;
SDK_ASTExtraBaseCharacter->bIsDelayingMove = 0;
SDK_ASTExtraBaseCharacter->bDebugNewWeaponSystem = 0;
SDK_ASTExtraBaseCharacter->bDebugPVEShoot = 0;
SDK_ASTExtraBaseCharacter->bRecordKillData = 0;
SDK_ASTExtraBaseCharacter->bEnableRagdollAfterDead = 1;
SDK_ASTExtraBaseCharacter->EnableSprintSync = 0;
SDK_ASTExtraBaseCharacter->IsPveShootVerify = 0;
SDK_ASTExtraBaseCharacter->IsOpenCommonShootVerify = 0;
SDK_ASTExtraBaseCharacter->bDetectingPaintDecalTarget = 0;
SDK_ASTExtraBaseCharacter->bDetectingPaintDecalTarget = 0;
SDK_ASTExtraBaseCharacter->bValidPaintDecalTarget = 0;
SDK_ASTExtraBaseCharacter->IsEnableReportRoute = 0;
SDK_ASTExtraBaseCharacter->IsEnableReportPlayerKillFlow = 0;
SDK_ASTExtraBaseCharacter->IsEnableReportGameSetting = 0;
SDK_ASTExtraBaseCharacter->IsEnableReportMrpcsFlow = 0;
SDK_ASTExtraBaseCharacter->IsEnableReportMrpcsInPartCircleFlow = 0;
}}} if (Config["BYPASS::god"]) {
auto Actors = getActors(); for (int i = 0; i < Actors.size(); i++) {
auto Actor = Actors[i]; if (isObjectInvalid(Actor)) continue;
if (Actor->IsA(ASTExtraPlayerController::StaticClass())) {
auto SDK_ASTExtraPlayerCharacter = (ASTExtraPlayerController *) Actor;
SDK_ASTExtraPlayerCharacter->bShouldReportAntiCheat = 0;
SDK_ASTExtraPlayerCharacter->bUseAntiDataReportFilter = 0;
SDK_ASTExtraPlayerCharacter->bUseAntiDataReportFilterNew = 0;
SDK_ASTExtraPlayerCharacter->bUseAntiDataReportFilterCheck = 0;
SDK_ASTExtraPlayerCharacter->LastReportAntiDataTime = 0;
SDK_ASTExtraPlayerCharacter->bEnableDSErrorLogReport = 0;
SDK_ASTExtraPlayerCharacter->bEnableDSErrorLogReport = 0;
}}} if (Config["BYPASS::god"]) {
auto objs = UObject::GetGlobalObjects(); for (int i = 0; i < objs.Num(); i++) {
auto Object = objs.GetByIndex(i); if (isObjectInvalid(Object)) continue;
if (Object->IsA(UTssManager::StaticClass())) {
auto SDK_UTssManager = (UTssManager *) Object;
SDK_UTssManager->TssCDNHostInfo = FString(L"testing");
SDK_UTssManager->TssCDNHostInfo = FString(L"testing");
SDK_UTssManager->TssBuildInIpInfo = FString(L"testing");
SDK_UTssManager->TssLocal = int(L"testing"); 
}}} if (Config["BYPASS::god"]) {
auto objs = UObject::GetGlobalObjects(); for (int i = 0; i < objs.Num(); i++) {
auto Object = objs.GetByIndex(i); if (isObjectInvalid(Object)) continue;
if (Object->IsA(ASTExtraBaseCharacter::StaticClass())) {
auto SDK_ASTExtraBaseCharacter = (ASTExtraBaseCharacter *) Object;
SDK_ASTExtraBaseCharacter->bIsDelayingMove = 0;
SDK_ASTExtraBaseCharacter->bDebugNewWeaponSystem = 0;
SDK_ASTExtraBaseCharacter->bDebugPVEShoot = 0;
SDK_ASTExtraBaseCharacter->bRecordKillData = 0;
SDK_ASTExtraBaseCharacter->bEnableRagdollAfterDead = 0;
SDK_ASTExtraBaseCharacter->EnableSprintSync = 0;
SDK_ASTExtraBaseCharacter->IsPveShootVerify = 0;
SDK_ASTExtraBaseCharacter->IsOpenCommonShootVerify = 0;
SDK_ASTExtraBaseCharacter->bDetectingPaintDecalTarget = 0;
SDK_ASTExtraBaseCharacter->bDetectingPaintDecalTarget = 0;
SDK_ASTExtraBaseCharacter->bValidPaintDecalTarget = 0;
SDK_ASTExtraBaseCharacter->IsEnableReportRoute = 0;
SDK_ASTExtraBaseCharacter->IsEnableReportPlayerKillFlow = 0;
SDK_ASTExtraBaseCharacter->IsEnableReportGameSetting = 0;
SDK_ASTExtraBaseCharacter->IsEnableReportMrpcsFlow = 0;
SDK_ASTExtraBaseCharacter->IsEnableReportMrpcsInPartCircleFlow = 0;
}}} if (Config["BYPASS::god"]) {
auto objs = UObject::GetGlobalObjects(); for (int i = 0; i < objs.Num(); i++) {
auto Object = objs.GetByIndex(i); if (isObjectInvalid(Object)) continue;
if (Object->IsA(ASTExtraPlayerController::StaticClass())) {
auto SDK_ASTExtraPlayerCharacter = (ASTExtraPlayerController *) Object;
SDK_ASTExtraPlayerCharacter->bShouldReportAntiCheat = 0;
SDK_ASTExtraPlayerCharacter->bUseAntiDataReportFilter = 0;
SDK_ASTExtraPlayerCharacter->bUseAntiDataReportFilterNew = 0;
SDK_ASTExtraPlayerCharacter->bUseAntiDataReportFilterCheck = 0;
SDK_ASTExtraPlayerCharacter->LastReportAntiDataTime = 0;
SDK_ASTExtraPlayerCharacter->bEnableDSErrorLogReport = 0;
}}} if (Config["BYPASS::god"]) {
auto objs = UObject::GetGlobalObjects(); for (int i = 0; i < objs.Num(); i++) {
auto Object = objs.GetByIndex(i); if (isObjectInvalid(Object)) continue;
if (Object->IsA(ASTExtraFireBalloon::StaticClass())) {
auto playerChar = (ASTExtraFireBalloon *) Object;
playerChar->bIsInObservationArea = 0;
}}} if (Config["BYPASS::god"]) {
auto objs = UObject::GetGlobalObjects(); for (int i = 0; i < objs.Num(); i++) {
auto Object = objs.GetByIndex(i); if (isObjectInvalid(Object)) continue;
if (Object->IsA(UWeaponAntiCheatComp::StaticClass())) {
auto playerChar = (UWeaponAntiCheatComp *) Object;
playerChar->ShootRateCheckInterval = 0;
playerChar->ShootRateCheckTag = 0;
playerChar->ShootRateCheckMulCoff = 0;
playerChar->ShootHitTargetIntervalMulCoff = 0;
playerChar->ShootTimeInfoCheckClearInterval = 0;
playerChar->ShootTimeInfoCheckLifeTime = 0;
playerChar->ShootTimeGunPosBigCircle = 0;
playerChar->ShootTimeGunPosMaxRightDif = 0;
playerChar->ShootTimeGunPosMaxRightDifInVehicle = 0;
playerChar->ShootTimeMuzzleDistThres = 0;
playerChar->ShootTimeMuzzleZThres = 0;
playerChar->bVerifyTimeLineSync = 0;
playerChar->TimeLineCheckDnBorder = 0;
playerChar->TimeLineCheckUpBorder = 0;
playerChar->ShootTimeConnectionDeltaThres = 0;
playerChar->bVerifyStartFireTime = 0;
playerChar->MaxShootPassTimeDeltaBetweenSysAndLevel = 0;
playerChar->TolerateFlyTime = 0;
playerChar->TolerateFlyDis = 0;
playerChar->DeCon6SpanTime = 0;
}}} if (Config["BYPASS::god"]) {
auto objs = UObject::GetGlobalObjects(); for (int i = 0; i < objs.Num(); i++) {
auto Object = objs.GetByIndex(i); if (isObjectInvalid(Object)) continue;
if (Object->IsA(UShootWeaponEntity::StaticClass())) {
auto playerChar = (UShootWeaponEntity *) Object;
playerChar->bRecordHitDetail = 0;
}}} if (Config["BYPASS::god"]) {
auto objs = UObject::GetGlobalObjects(); for (int i = 0; i < objs.Num(); i++) {
auto Object = objs.GetByIndex(i); if (isObjectInvalid(Object)) continue;
if (Object->IsA(ASTExtraVehicleBase::StaticClass())) {
auto playerChar = (ASTExtraVehicleBase *) Object;
}}} if (Config["BYPASS::god"]) {
auto objs = UObject::GetGlobalObjects(); for (int i = 0; i < objs.Num(); i++) {
auto Object = objs.GetByIndex(i); if (isObjectInvalid(Object)) continue;
if (Object->IsA(ASTExtraBaseCharacter::StaticClass())) {
auto playerChar = (ASTExtraBaseCharacter *) Object;
playerChar->bRecordKillData = 0;
}}} if (Config["BYPASS::god"]) {
auto objs = UObject::GetGlobalObjects(); for (int i = 0; i < objs.Num(); i++) {
auto Object = objs.GetByIndex(i); if (isObjectInvalid(Object)) continue;
if (Object->IsA(ASTExtraPlayerCharacter::StaticClass())) {
auto playerChar = (ASTExtraPlayerCharacter *) Object;
playerChar->bEnableSecurity = 0;
}}} if (Config["BYPASS::god"]) {
auto objs = UObject::GetGlobalObjects(); for (int i = 0; i < objs.Num(); i++) {
auto Object = objs.GetByIndex(i); if (isObjectInvalid(Object)) continue;
if (Object->IsA(UBulletHitInfoUploadComponent::StaticClass())) {
auto SDK_BulletHitInfoUploadComponent = (UBulletHitInfoUploadComponent *) Object;
SDK_BulletHitInfoUploadComponent->bEnableTssSdkAntiData = 0;
SDK_BulletHitInfoUploadComponent->bDisableDsAntiDataReport = 0;
SDK_BulletHitInfoUploadComponent->bEnableAddSPCShootData = 0;
SDK_BulletHitInfoUploadComponent->bEnableTssSdkAntiDataFilterNew = 0;
SDK_BulletHitInfoUploadComponent->bEnableTssSdkAntiDataFilter = 0;
}}}
          


 if (Config["BYPASS::god"]) {
auto objs = UObject::GetGlobalObjects(); for (int i = 0; i < objs.Num(); i++) {
auto Object = objs.GetByIndex(i); if (isObjectInvalid(Object)) continue;
if (Object->IsA(USTExtraShootWeaponComponent::StaticClass())) {
auto SDK_STExtraShootWeaponComponent = (USTExtraShootWeaponComponent *) Object;      
SDK_STExtraShootWeaponComponent->LastCalcShootTime = 0.0f;
SDK_STExtraShootWeaponComponent->UseCameraRotReverBlockDistance = 0.0f;
SDK_STExtraShootWeaponComponent->bShootIDNotMatchReportKillflow = false;
SDK_STExtraShootWeaponComponent->bJumpInitClipIDAndShootID = false;
SDK_STExtraShootWeaponComponent->bUseMuzzleRotWhenHandFolder = false;
SDK_STExtraShootWeaponComponent->bChangeShootStartWhenReversedDir = false;
SDK_STExtraShootWeaponComponent->bSkipVerifyShootIDValidity = false;
SDK_STExtraShootWeaponComponent->bSkipVerifyStartFire = false;
SDK_STExtraShootWeaponComponent->bMainShootComponent = false;
SDK_STExtraShootWeaponComponent->OwnerShootWeapon = nullptr;
SDK_STExtraShootWeaponComponent->ShootWeaponBulletsTrackComponent = nullptr;
SDK_STExtraShootWeaponComponent->ShootWeaponEntityComponent = nullptr;
SDK_STExtraShootWeaponComponent->CacheAIActingComp = nullptr;
}}}


 //===================================كود سكنات========================//
std::vector<sRegion> tmp;
char line[512];
FILE *f = fopen("/proc/self/maps", "r");
if (f) {
while (fgets(line, sizeof line, f)) {
uintptr_t start, end;
char tmpProt[16];
if (sscanf(line, "%" PRIXPTR "-%" PRIXPTR " %16s %*s %*s %*s %*s", &start, &end, tmpProt) > 0) {
if (tmpProt[0] != 'r') {
tmp.push_back({start, end});
}}}fclose(f); }
trapRegions = tmp;
auto t1 = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count();
auto td = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count() - t1;
std::this_thread::sleep_for(std::chrono::milliseconds(std::max(std::min(0LL, SLEEP_TIME - td), SLEEP_TIME))); }


void *Sushant_Thread(void *) {
    LOGI(("PUBGM STARS LIBRARY READY...."));
    do {    
   sleep(1);
    } while (!isLibraryLoaded(targetLibName));
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x3de9680, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // RPC_ServerSetDeformedRotation
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x3de9680, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // RPC_ServerSetDeformedRotation
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x3de9680, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // RPC_ServerSetDeformedRotation
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x3de8a84, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // RPC_Server_SetMicphoneTLogToServer
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x3de89c8, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // RPC_Server_SendLog
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x3de880c, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // RPC_Server_ReportPeerVisualFieldActorList
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x3de75d0, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // RPC_Server_ConfirmMisKill
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x3de717c, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // RPC_RemoteCustomEvent
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x3de609c, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // RPC_DrawDebug_Sphere
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x3de5f10, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // RPC_DrawDebug_Line
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x3de5d80, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // RPC_DrawDebug_Box
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x3de5c38, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // RPC_DrawDebug_Box
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x3de4cb8, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // RPC_Client_OnDamageNotifyRecord
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x3de4cb8, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // RPC_Client_OnDamageNotifyRecord
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x3e529a0, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // ServerKickSelf
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x462236c, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // ServerExitGame
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x3d12ddc, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // RPC_Server_SynShootMissData
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x3d128fc, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // RPC_Server_ShootVertifyFailAlarm
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x3d123e0, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // RPC_Server_FetchShootMissData
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x3d122d8, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // RPC_Server_FetchBoundBox
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x3d11580, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // RPC_Client_ShootVertifyFailAlarm
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x3d112fc, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // RPC_Client_ReportPlayerKillFlow
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x3d11160, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // RPC_Client_OnNearDeathRecordingNotify_New
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x3d10fe0, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // RPC_Client_OnDeathStopRecordingNotify_New
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x3d10da4, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // RPC_Client_OnDamageNotifyRecord
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x3d10da4, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // RPC_Client_OnDamageNotifyRecord
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x3d10c1c, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // RPC_Client_NoticeSimulateMoveErrorRange
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x3d10754, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // RPC_Client_DrawDebugSphere
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x3d10514, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // RPC_Client_DrawDebugLine
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x6c8, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // OnDisconnectToClientOnServer
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x528e9fc, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // OnDisconnectToClientOnServer
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x4627e30, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // RPC_ServerAddGeneralCount
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x4627ba8, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // ReportTaskExtInfo
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x4627aec, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // ReportTaskData
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x4627a30, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // ReportSpecialCollection
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x46279b8, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // ReportSecretAreaID
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x4627790, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // ReportLandLocType
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x46276cc, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // ReportLandAreaList
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x46276cc, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // ReportLandArea
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x4627654, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // ReportLandArea
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x4627598, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // ReportLabelCheck
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x4627520, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // RecordUseHelicoper
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x3943c44, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // RPC_Server_NotifyServerCancelLock
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x3c63e68, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // RemoveAllLockTargetOnServer
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x3a6ccc0, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // OnDisconnectToClientOnServer
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x3a19a54, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // RPC_Server_SyncWeaponExceptionType
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x3a199d4, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // RPC_Server_MarkWeaponDestroy
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x3a196ec, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // OnDisconnectToClientOnServer
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x39ca830, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // EditorTriggerCoronaLabVerify
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x3a2bef4, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // RPC_Server_ReportUInt8ArrayUnreliable
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x3a1456c, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // RPC_Server_ReportIntArrayUnreliable
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x3a2bbf4, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // RPC_Server_ReportFloatArrayUnreliable
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x3a2b9ec, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // ReportUInt8ArrayData
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x3a2b8e4, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // ReportIntArrayData
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x3a2b7dc, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // ReportFloatArrayData
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x45eec20, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // RPC_Server_SyncClientPkgLossArrayInfo
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x3b3dfa8, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // RPC_Server_NotifyServerCurLockCharacterList
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x3b3def8, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // RPC_Server_NotifyChangeLaserTracePosition
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x39e3d10, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // RPC_Client_ExitTaskArea
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x3b592f0, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // RPC_Client_EnterTaskArea
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x3b592c8, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // RefreshPlayerDailyTaskStoreInfo
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x3b59140, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // RecordRewardInfo
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x3c7e744, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // RPC_Server_AdjustRelative
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x3c7fa24, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // RPC_Server_UpdateLocationOffset
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x3ceb20c, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // RPC_ServerSetDeformedRotation
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x3ceb20c, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // RPC_ServerSetDeformedRotation
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x3ceb20c, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // RPC_ServerSetDeformedRotation
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x3ceb184, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // ReqServerChangeWaitingKickState
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x3ceb168, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // ReqServerBoostJump
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x3eb4ff8, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // ServerTriggerCurSkillEvent
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x3eb4ef8, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // RPC_Server_SkillBlackBoardKey_Unreliable
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x3eb4ef8, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // RPC_Server_SkillBlackBoardKey
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x3eb4d28, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // RPC_Server_SkillBlackBoardKey
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x3eb49ac, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // RPC_Client_SkillBlackBoardKey_Unreliable
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x3eb49ac, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // RPC_Client_SkillBlackBoardKey
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x3eb4830, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // RPC_Client_SkillBlackBoardKey
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x3eb46e0, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // ReplaceSkillJumpAnimList
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x483eb38, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // RPC_ServerCapbo
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x483ea7c, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // RPC_ServerAddInvalidFilesInPakLite
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x483e934, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // RPC_ClientCoronaLab
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x483e2a0, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // OnRecoilCurveCheckFaile
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x483d67c, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // DispatchIntegrityCheckItem
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x483d130, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // ClientSwiftHawkWithParams
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x483d130, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // ClientSwiftHawk
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x483d06c, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // ClientSwiftHawk
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x483cc5c, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // C2SSendAlert
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x4d15140, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // RPC_Server_Dash
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x4d8b3a0, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // RPC_ServerSetDeformedRotation
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x4d8b3a0, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // RPC_ServerSetDeformedRotation
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x4d8b3a0, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // RPC_ServerSetDeformedRotation
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x4e6015c, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // RPC_DrawDebug_Sphere
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x4e5ff88, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // RPC_DrawDebug_Line
MemoryPatch::createWithHex(OBFUSCATE("libUE4.so"), 0x4e5fda8, OBFUSCATE("00 00 A0 E3 1E FF 2F E1")).Modify(); // RPC_DrawDebug_Box
return NULL;
} 
    





void EGL() {
    void *egl = dlopen_ex("libEGL.so",0B100); while (!egl) {egl = dlopen_ex("libEGL.so",0B100); sleep(0x1);}
    void *input = dlopen_ex("libinput.so",0B100); while (!input) {input = dlopen_ex("libinput.so",0B100); sleep(0x1);}
    GlossHook((void*)dlsym_ex(egl,"eglSwapBuffers"), (void*)_eglSwapBuffers, (void**)&orig_eglSwapBuffers);
    GlossHook((void*)(UE4 + 0x5290834), (void*)hkProcessEvent, (void**)&oProcessEvent);
    }
    void *main_thread(void *){
    UE4 = Tools::GetBaseAddress("libUE4.so");
    while (!UE4) { UE4 = Tools::GetBaseAddress("libUE4.so"); sleep(1); }

    ITOP = Tools::GetBaseAddress("libITOP.so");
    while (!ITOP) { ITOP = Tools::GetBaseAddress("libITOP.so"); sleep(1); }

    tgpa = Tools::GetBaseAddress("libtgpa.so");
    while (!tgpa) { tgpa = Tools::GetBaseAddress("libtgpa.so"); sleep(1); }
    anogs = Tools::GetBaseAddress("libanogs.so");
    while (!anogs) { anogs = Tools::GetBaseAddress("libanogs.so"); sleep(1); }

    gcloudcore = Tools::GetBaseAddress("libgcloudcore.so");
    while (!gcloudcore) { gcloudcore = Tools::GetBaseAddress("libgcloudcore.so"); sleep(1); }

    TDataMaster = Tools::GetBaseAddress("libTDataMaster.so");
    while (!TDataMaster) { TDataMaster = Tools::GetBaseAddress("libTDataMaster.so"); sleep(1); }

    gcloud = Tools::GetBaseAddress("libgcloud.so");
    while (!gcloud) { gcloud = Tools::GetBaseAddress("libgcloud.so"); sleep(1); }

    anort = Tools::GetBaseAddress("libanort.so");
    while (!anort) { anort = Tools::GetBaseAddress("libanort.so"); sleep(1); }

    while (!g_App){
        g_App = *(android_app **) (UE4 + GNativeAndroidApp_Offset);
        sleep(1);
    }

    FName::GNames = GetGNames();
    while (!FName::GNames){
        FName::GNames = GetGNames();
        sleep(1);
    }
    


    UObject::GUObjectArray = (FUObjectArray *) (UE4 + GUObject_Offset);
    EGL();
    pthread_t t;
    pthread_create(&t, 0, maps_thread, 0);
    pthread_t monitor;
    pthread_create(&t, 0, Sushant_Thread, 0);
   
   
    return 0;
}

__attribute__((constructor)) void _init()
{
    pthread_t t;
    pthread_create(&t, 0, main_thread, 0);
}
