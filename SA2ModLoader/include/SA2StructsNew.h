/*
* SA2 Mod Loader
* SA2 structs.
*/
#ifndef SA2MODLOADER_STRUCTS_H
#define SA2MODLOADER_STRUCTS_H

#include <stdint.h>
#include "ninja.h"
#include "SA2EnumsNew.h"

#pragma region Initial Typedefs

struct task;
struct taskwk;
struct motionwk;
struct forcewk;
struct anywk;

struct colliwk;

struct OBJ_CONDITION;

struct OBJ_EDITENTRY;
struct OBJ_EDITTABLE;
struct OBJ_ITEMENTRY;
struct OBJ_ITEMTABLE;

using EDIT_FUNC = void(__cdecl*)(task*);
using TASKFUNC = void(__cdecl*)(task*);

#pragma endregion

#pragma region Ninja

typedef struct
{
	Void* mdata;
	Int p_stride;
	Int stride;
	Void** key;
	Uint32* nbkeys;
	Float frame;
	Uint32 nbframes;
	Uint32 cnt;
	Uint32 flag;
	Void(__cdecl* func_f3)(Void* key, Uint32 nbkeys, Float frame, Float* pos);
	Void(__cdecl* func_a3)(Void* key, Uint32 nbkeys, Float frame, Angle* ang);
	Void(__cdecl* func_a1)(Void* key, Uint32 nbkeys, Float frame, Angle* ang);
	Bool(__cdecl* GetPosition)(Float* pos);
	Bool(__cdecl* GetRotation)(Angle* ang);
	Bool(__cdecl* GetScale)(Float* pos);
	Bool(__cdecl* GetQuaternion)(NJS_QUATERNION* quat);
} MOTINFO;

typedef struct
{
	Float* pos;
	Float* scl;
	Angle* ang;
	Sint32(__cdecl* drawfunc)(NJS_CNK_MODEL*);
} OBJMOTINFO;

typedef struct
{
	Void* mdata;
	Int p_stride;
	Int stride;
	Void** key;
	Uint32* nbkeys;
	Float frame;
	Uint32 nbframes;
	Uint32 cnt;
	Uint32 flag;
} SHAPEINFO;

typedef Float			MOTLINKINFO;

typedef NJS_OBJECT		NJS_CNK_OBJECT;

using CNKMODELFUNC = void(__cdecl*)(NJS_CNK_OBJECT*);

#pragma endregion

#pragma region task

#define GET_TASKWK(tp) (tp->twp)
#define GET_MOTIONWK(tp) (tp->mwp)
#define GET_FORCEWK(tp) (tp->fwp)
#define GET_ANYWK(tp) (tp->awp)

typedef struct {
	Angle x, y, z;
} Angle3;

typedef struct _OBJ_SLEEPCON {
	Angle3 ang;
	NJS_POINT3 pos;
	NJS_POINT3 scl;
} OBJ_SLEEPCON;

typedef union _UNION_STATUS {
	Float fRangeOut;
	OBJ_SLEEPCON* pObjSleepCondition;
} UNION_STATUS;

struct OBJ_CONDITION {
	Sint8 scCount;
	Sint8 scUserFlag;
	Sint16 ssCondition;
	task* pTask;
	OBJ_EDITENTRY* pObjEditEntry;
	UNION_STATUS unionStatus;
};

struct task
{
	task* next;
	task* last;
	task* ptp;
	task* ctp;
	void(__cdecl* exec)(task* tp);
	void(__cdecl* disp)(task* tp);
	void(__cdecl* dest)(task* tp);
	void(__cdecl* delyDisp)(task* tp);
	void(__cdecl* dely2Disp)(task* tp);
	void(__cdecl* dely3Disp)(task* tp);
	void(__cdecl* dely4Disp)(task* tp);
	void(__cdecl* shadDisp)(task* tp);
	OBJ_CONDITION* ocp;
	taskwk* twp;
	motionwk* mwp;
	forcewk* fwp;
	anywk* awp;
	const char* name;
	const char* id;
	Void* thp;
};

struct taskwk
{
	Sint8 mode;
	Sint8 smode;
	Sint8 id;
	Sint8 btimer;
	Sint16 flag;
	Sint16 wtimer;
	Angle3 ang;
	NJS_POINT3 pos;
	NJS_VECTOR scl;
	colliwk* cwp;
};

struct motionwk
{
	NJS_POINT3 spd;
	NJS_POINT3 acc;
	Angle3 ang_aim;
	Angle3 ang_spd;
	Float force;
	Float accel;
	Float frict;
	Void* unk;
};

struct forcewk
{
	void(__cdecl* call_back)(task*, taskwk*, forcewk*);
	Angle3 ang_spd;
	NJS_POINT3 pos_spd;
};

struct anywk
{
	union
	{
		Uint8 ub[16];
		Sint8 sb[16];
		Uint16 uw[8];
		Sint16 sw[8];
		Uint32 ul[4];
		Sint32 sl[4];
		Float f[4];
		Void* ptr[4];
	};
};

#pragma endregion

#pragma region savedata

struct GM_TIME
{
	Sint8 minutes;
	Sint8 seconds;
	Sint8 frames;
};

struct STGSAVESTRUCT1
{
	GM_TIME time;
	Sint8 gap[9];
	Sint8 field_C;
	Sint8 gapD[11];
	Sint8 field_18;
	Sint8 gap19[7];
	Sint32 end;
};

struct SAVEDATASTRUCT1
{
	Sint8 field_0;
	Sint8 field_1[11];
	Sint8 field_C;
	Sint8 field_D[11];
	Sint8 field_18;
	Sint8 gap19[147];
	Sint8 gap2[13];
	Sint8 gap3[11];
};

struct SAVEDATASTRUCT2
{
	Sint8 gap[13];
};


struct _STAGE_SAVEDATA
{
	Sint8 stgCompleted;
	Sint8 gap1[5];
	Sint16 missionRank[5];
	Sint8 gap10[8];
	STGSAVESTRUCT1 field_18[2];
	Sint8 gap60[96];
	Sint32 gap3;
};

struct CART_BEST
{
	GM_TIME time;
	Sint8 plno;
};

struct CART_DATA
{
	Sint8 win;
	CART_BEST best[3];
};

struct SAVE_DATA
{
	Void* code;
	Sint32 totalTime;
	Sint8 monoSound;
	Sint8 language;
	Sint8 speech;
	Sint8 seq[3];
	Uint8 emblemNum;
	Sint8 vibration;
	Sint8 lastPlayer;
	Sint8 lastStage;
	Sint8 unk3;
	Sint8 menuTheme;
	int gap1;
	int gap2;
	Sint16 numPlayer[2];
	Sint16 numPlayerWin[2];
	int gap3;
	int emblemTime;
	int totalTime_2;
	unsigned int u32TotalRing;
	int saveCount;
	_STAGE_SAVEDATA stgData[57];
	CART_DATA miniCart[3];
	char data1[549];
	_STAGE_SAVEDATA kartData[2];
	Sint16 field_2FB0;
	Sint8 gap2FB2[10];
	SAVEDATASTRUCT2 field_2FBC[3];
	__declspec(align(16)) SAVEDATASTRUCT1 field_2FF0[3];
	Sint8 field_323C[507];
	Sint8 field_3437[76];
	Sint8 gap3483[10];
	Sint8 gap348D[6];
	Sint8 storyCompleted[3];
	Sint8 gap3496[4];
	char unkrest3[6];
};


#pragma endregion

#pragma region c_colli

typedef struct
{
	Sint8 kind;
	Uint8 form;
	Sint8 push;
	Sint8 damage;
	Uint32 attr;
	NJS_POINT3 center;
	Float a;
	Float b;
	Float c;
	Float d;
	Sint32 angx;
	Sint32 angy;
	Sint32 angz;
} CCL_INFO;

typedef struct
{
	Sint8 my_num;
	Sint8 hit_num;
	Sint16 flag;
	task* hit_tp;
} CCL_HIT_INFO;

struct colliwk
{
	Uint16 id;
	Sint16 nbHit;
	Uint16 flag;
	Uint16 nbInfo;
	Float colli_range;
	CCL_INFO* info;
	CCL_HIT_INFO hit_info[16];
	NJS_POINT3 normal;
	task* mytask;
	Sint16 my_num;
	Sint16 hit_num;
	colliwk* hit_cwp;
};

#pragma endregion

#pragma region texture

typedef struct
{
	const char* filename;
	NJS_TEXLIST* texlist;
} TEX_PVMTABLE;

typedef NJS_TEXLIST** TEX_TLSTABLE;

#pragma endregion

#pragma region set

struct OBJ_EDITENTRY
{
	Uint16 usID;
	Sint16 rotx;
	Sint16 roty;
	Sint16 rotz;
	Float xpos;
	Float ypos;
	Float zpos;
	Float xscl;
	Float yscl;
	Float zscl;
};

struct OBJ_EDITTABLE
{
	Uint32 ulCount;
	Uint32 padding[7];
	OBJ_EDITENTRY* objEditEntry;
};

struct OBJ_ITEMENTRY
{
	Uint8 ucInitMode;
	Uint8 ucLevel;
	Sint16 ssAttribute;
	Float fRange;
	Void(*fnExec)(task*);
	const char* strObjName;
};

struct OBJ_ITEMTABLE
{
	Sint16 ssCount;
	Sint16 ssAttribute;
	OBJ_ITEMENTRY* pObjItemEntry;
};

#pragma endregion

#pragma region land

typedef struct
{
	Float xCenter;
	Float yCenter;
	Float zCenter;
	Float r;
	NJS_CNK_OBJECT* pObject;
	NJS_DIRECT_HEAD* pDirectObject;
	Sint32 blockbit;
	Sint32 slAttribute;
} OBJ_LANDENTRY;

typedef struct
{
	Float fFrame;
	Float fStep;
	Float fMaxFrame;
	NJS_OBJECT* pObject;
	NJS_MOTION* pMotion;
} OBJ_MOTLANDENTRY;

typedef struct
{
	Sint16 ssCount;
	Sint16 ssDispCount;
	Sint16 ssDirectDispCount;
	Sint16 ssMotCount;
	Sint16 ssAttribute;
	Sint16 ssLoadFlag;
	Float fFarClipping;
	OBJ_LANDENTRY* pLandEntry;
	OBJ_MOTLANDENTRY* pMotLandEntry;
	char* pPvmFileName;
	NJS_TEXLIST* pTexList;
} OBJ_LANDTABLE;

#pragma endregion

#pragma region misc

typedef struct
{
	Sint8 mode;
	Sint16 vsize;
	Float inten;
	Sint32 freq;
	Sint32 phase;
	Sint32 speed;
	NJS_CNK_OBJECT* baseobj;
	NJS_CNK_OBJECT* workobj;
	NJS_CNK_OBJECT* altobj1;
	NJS_CNK_OBJECT* altobj2;
	NJS_VECTOR vec;
	Angle ang;
	NJS_POINT3 pos[11];
	NJS_VECTOR nrm[11];
} reformwk;

typedef struct
{
	NJS_TEXANIM* texanim;
	Sint32 offset;
	Sint32 nb;
	NJS_POINT3* pos;
	void(__cdecl* pDisplay)(Int n, Float scl, NJS_POINT3* pos, Uint32 attr);
} successinfo;


#pragma endregion

#pragma region camera

typedef struct
{
	NJS_POINT3 pos;
	Angle3 ang;
	NJS_VECTOR dir;
	NJS_POINT3 tgt;
	NJS_POINT3 diff;
	Float spd;
} CameraPosWork;


#pragma endregion

#pragma region ef_objlight

typedef struct
{
	NJS_VECTOR vec;
	Float dif;
	Float amb;
	Float r;
	Float g;
	Float b;
} lightData;

typedef struct
{
	NJS_VECTOR vec;
	Float r;
	Float g;
	Float b;
	Float amb_r;
	Float amb_g;
	Float amb_b;
	Uint32 flag;
	Uint32 unused[2];
} gcLightData;

#pragma endregion

#pragma region advertise

struct AdvertiseData
{
	Sint32 mode;
	Sint32 submode;
	Sint32 titleTimer;
	Sint32 unknown;
};

struct CommonMenuData
{
	Bool active;
	Bool visible;
	Bool action;
	Bool texturesLoaded;
};

struct VisualListParam
{
	Sint32* listOffset;                   // The onscreen offset. (Shift list of buttons up by this amount)
	Sint32* visualSelect;                 // The currently selected button visually.
	Sint32 current;                       // The currently selected entry.
	Sint32 nbEntry;                       // The maximum number of options that can be displayed.
};

#pragma region alphaTitle

struct alphaTitleEffectParam
{
	Sint32 effActive;
	Sint32 effSprite;
	NJS_VECTOR effPosition;
	NJS_VECTOR effSpeed;
	Float effAttr;
};

struct AlphaTitleMenuData
{
	CommonMenuData menu;
	Sint32 field_10;
	Sint32 field_14;
};

struct ALPHATITLE
{
	Float maxLogoScl;
	Float bgFade;
	Sint32 field_8;
	Sint32 logoIntroTime;
	Bool logoEnter;
	Float logoFade;
	Float logoScl;
};

#pragma endregion

#pragma region newMenu

struct NEWMENUSECTION
{
	Sint32 fade;
	Sint32 field_4;
	NJS_VECTOR btnPos[8];
};

struct NEWMENU
{
	NEWMENUSECTION mainMenu;
	NEWMENUSECTION onePlay;
	NEWMENUSECTION twoPlay;
	NEWMENUSECTION extras;
	NEWMENUSECTION options;
	NEWMENUSECTION unknown;
};

struct newMenuSubMenu
{
	Bool show;
	Sint32 active;
	Sint32 action;
	Sint32 field_C;
	Sint8 selectedButton;
	Sint8 btnLocked[7];
	Sint8 gap18[3];
	Sint8 gap[1];
};

struct NewMenuData
{
	CommonMenuData menu;
	Sint32 menuLanguage;
	newMenuSubMenu mainMenu;
	newMenuSubMenu onePlay;
	newMenuSubMenu twoPlay;
	newMenuSubMenu extras;
	newMenuSubMenu options;
	newMenuSubMenu help;
};

#pragma endregion

#pragma region screenEffect

struct ScreenEffectMenuData
{
	CommonMenuData menu;
	Sint32 gap10;
	Sint32 showText;
	Sint32 field_18;
	Sint32 field_1C;
	Bool screenTexLoaded;
};

struct SCREENEFFECT
{
	Float bgFade;
	Sint32 bgTheme;
	Float textFade;
	Float textFrame;
};

#pragma endregion

#pragma region storyMain

struct STORYMAIN_STORY
{
	Float buttonFade;
	Float sceneFade;
	NJS_POINT3 pos;
	Sint32 sceneScroll;
	Float yPos;
	Sint32 visible;
	Sint32 atBeginning;
	Sint32 atEnd;
};

struct STORYMAIN
{
	Float titleFade;
	STORYMAIN_STORY stories[3];
};

struct StoryMainStoryInfo
{
	Sint32 showMenu;
	Sint32 isSelected;
	Sint32 buttonMoving;
	Sint32 int0C;
	Sint32 int10;
	Sint32 int14;
	Sint32 sceneMove;
	Sint8 gap1C[4];
	Sint8 selectedScene;
	Sint8 gap21;
	Sint8 nbScene;
	Sint8 char23;
};

struct StoryMainMenuData
{
	CommonMenuData menu;
	Bool showTitle;
	int int14;
	Bool titleMoving;
	int int1C;
	Sint8 selStory;
	Sint8 int21;
	Sint16 int22;
	StoryMainStoryInfo stories[3];
	Sint8 gap90;
	Sint8 gap91;
	Sint16 gap92;
};

#pragma endregion

#pragma region stageMap

struct STAGEMAP
{
	Float bgFade;
	Sint32 bgPosition;
	Float missionSelectXPos;
	Float missionSelectYPos;
	Float field_10;
	Bool isStageUnlocked[33];
};

struct StageMapMenuData
{
	CommonMenuData menu;
	Sint32 bgVisible;
	Sint32 field_14;
	Sint32 bgAction;
	Sint32 field_1C;
	Sint8 bgPage;
	Sint32 uiVisible;
	Sint32 ui2Visible;
	Sint32 field_2C;
	Sint32 field_30;
	Sint32 stgInfoVisible;
	Sint32 field_38;
	Sint32 missionSelectAction;
	Sint32 field_40;
	Sint32 currentStg;
	Sint32 field_48;
	Sint32 field_4C;
	Sint32 field_50;
	Sint32 stgSelected;
	Sint32 selectedStage;
	Sint8 gap5C[8];
	Sint8 gap64;
	Sint8 field_65;
	__declspec(align(4)) Sint8 field_68;
	Sint8 gap3[3];
};

struct stageMapLevelInfo
{
	Int level;
	Int character;
	Int posy;
	Int posx;
};

#pragma endregion

#pragma region bossAttack

struct BOSSATTACK
{
	Float bgFade;
};

struct BossAttackMenuData
{
	CommonMenuData menu;
	Sint32 selectedAttack;
	Sint8 field_4[4];
};

#pragma endregion

#pragma region arasuji

struct ArasujiMenuData
{
	CommonMenuData menu;
	Sint32 field_10;
	Sint32 current;
	Sint32 field_18;
};

struct arasuji_head
{
	Int string;
	Int serif;
	Int frameJP;
	Int frameEN;
	Int frameFR;
	Int frameSP;
	Int frameGR;
	Int frameIT;
};

struct arasuji_list
{
	Int story;
	Int seq_id;
	Int bg_idx;
	arasuji_head* arasuji;
	Int nbEntry;
};

#pragma endregion

#pragma region kartRace

struct CartMenuStatLines
{
	Float spd;
	Float acl;
	Float brk;
	Float grp;
};

struct KARTRACE
{
	Void* VPUnk;
	TEXTURE_INFO* pKartTex;
	Float titleFade;
	Float kartFade;
	CartMenuStatLines stats[2];
	Float trackSelFade;
	Float trackSelTitleOpacity;
	Float carModelFade;
	Float downloadFade;
	Sint32 selectedDlc;
	Sint32 int44;
};

struct CartPlayerData
{
	Sint8 player;
	Sint8 spd;
	Sint8 acl;
	Sint8 brk;
	Sint8 grp;
	Uint8 specialActive;
	Uint8 selUnlocked;
};

struct KartRaceMenuData
{
	CommonMenuData menu;
	Bool showTitle;
	int int14;
	Bool titleOpacDone;
	int int1C;
	Bool inDownload;
	Bool showCarStats;
	int int28;
	Bool charFadeDone;
	int int30;
	CartPlayerData players[2];
	Sint16 short42;
	Bool showTrackSel;
	int int48;
	Bool trackSelOpacDone;
	int int50;
	int selectedTrack;
	Bool showTrackSelTitle;
	int int5C;
	Bool trackSelTitleOpacDone;
	int int64;
	int selectedDlcTrack;
	int numEvents;
	Bool showDownload;
	int int74;
	Bool downloadOpacDone;
	char gap7C[4];
	char dlcChoice;
	char noDLC;
	char gap82[2];
	char showCarModel;
	Sint8 is2P;
	Sint8 carSelect;
	Sint8 dlcSelect;
	Sint8 btlMode;
	Sint8 returnMode;
	char gap8A[2];
};

#pragma endregion

#pragma region twoPVS

struct TwoPVSLevels
{
	Sint32 stage;
	Sint32 p1;
	Sint32 p2;
	Sint32 splitScreen;
};

struct TWOPVS
{
	Bool field_0;
	Float bgFade;
	Float groupFade;
	Float groupPos;
	Float menuFade;
	Float stgSelPos;
	Sint32 field_18;
	Sint32 field_1C;
	Sint32 field_24;
};

struct TwoPVSMenuData
{
	CommonMenuData menu;
	Sint8 menuLanguage;
	Sint8 plSelect[2];
	Sint8 plCostumeUnlocked[2];
	Sint8 field_15[2];
	Sint8 field_17;
	Sint32 showBg;
	Sint8 gap1C[4];
	Sint32 bgAction;
	Sint8 gap24[4];
	Sint32 showGroup;
	Sint32 gap2C;
	Sint32 groupAction;
	Sint8 gap34[4];
	Sint8 dark1p;
	Sint8 showGroupPlate;
	Sint8 showGroupText;
	Sint8 field_3B;
	Sint32 showMenu;
	Sint32 gap40;
	Sint32 menuAction;
	Sint8 gap48[4];
	Sint8 groupSel;
	Sint8 charaSel[3][2];
	Sint8 field_53;
	Sint8 plWinCount[2];
	Sint8 field_56[2];
	Sint32 showStgSel;
	Sint32 field_5C;
	Sint32 stgSelAcion;
	Sint8 gap64[4];
	Sint8 stgSelOpt;
	Sint8 greenHillUnlock;
	Sint8 stgSelGroups[10][2];
	Sint8 field_7E;
	Sint8 field_7F;
};


#pragma endregion

#pragma region battleA

struct CHARA_DISP_DATAS
{
	NJS_CNK_OBJECT* object;
	NJS_MOTION* motion;
	NJS_MOTION* selectMotion;
	NJS_MOTION* decideMotion;
	NJS_CNK_OBJECT* trans;
	NJS_CNK_OBJECT* transNode;
	NJS_CNK_OBJECT* hideObject;
	NJS_MOTION* hideMotion;
	NJS_MOTION* hideSelectMotion;
	NJS_MOTION* hideDecideMotion;
	NJS_CNK_OBJECT* costume;
	Int hosi;
	Int instTop;
	Int window;
	Float cursorSize;
};

struct CHARA_NAME_INFO
{
	Int nameJ;
	Int hideNameJ;
	Int nameE;
	Int hideNameE;
};

struct CHARA_TRANS_DATA
{
	NJS_MATRIX mtx;
	NJS_CNK_OBJECT* obj;
	Int light;
};

struct BATTLEA
{
	Float bgFade;
	Int bgPos;
	Float iconFade;
	Float motionFlame[15];
	Int motionType[15];
	Float cameraFlame;
	NJS_MOTION* currentCamera;
	Float noSelectCharaScl[15];
	Int guruguruAngle;
};

struct BattleACharaData
{
	Sint32 show;
	Sint8 gap[12];
	Sint8 field_10;
	Sint8 plCostume;
	Sint8 gap2;
	Sint8 gap3;
};

struct BattleAMenuData
{
	CommonMenuData menu;
	Sint32 bgVisible;
	Sint8 field_14[4];
	Sint32 bgAction;
	Sint8 gap1C[4];
	Sint32 field_20;
	Sint32 field_24;
	Sint32 cameraAction;
	Sint8 gap2C[4];
	Sint8 plSel[2];
	Sint8 field_32[2];
	BattleACharaData characters[15];
	Sint8 gap160[4];
	Sint32 field_164;
	Sint8 field_168[4];
	Sint32 unkAction3;
	Sint8 field_170;
	Sint8 field_171;
	Sint8 field_172;
	Sint8 field_173;
	Sint8 field_174;
	Sint8 field_175[7];
	Sint32 field_17C;
	Sint8 field_180[12];
	Int curText;
	Sint32 end;
};

#pragma endregion

#pragma region battleB

struct BattleBStage
{
	Sint32 level;
	Sint32 lvl_icon;
	Sint32 lvl_name_j;
	Sint32 lvl_name_e;
};

struct BattleBStageGroup
{
	BattleBStage levels[3];
};


struct BattleBStageSelect
{
	BattleBStageGroup groups[4];
};


struct BATTLEB
{
	Float unknown;
	Float stageSelectPos;
	Float optPos;
	Float optVisible;
	Sint32 listScroll;
	Sint32 listSelect;
};

struct BattleBMenuData
{
	CommonMenuData menu;
	Sint32 unkVisible3;
	Sint8 field_18[4];
	Sint32 unkAction1;
	Sint8 field_1C[4];
	Sint32 stgGroupSelect;
	Sint8 field_24;
	Sint8 field_25;
	Sint8 gap26[2];
	Sint32 field_28;
	Sint8 stgSelectVisible;
	Sint8 field_2D[3];
	Sint32 unkVisible1;
	Sint8 field_34[4];
	Sint32 unkAction2;
	Sint8 field_3C[4];
	Sint8 handicapOff;
	Sint8 handicapMax;
	Sint8 timeOff;
	Sint8 matchCount;
	Sint8 field_44;
	Sint8 field_45;
	Sint8 field_46;
	Sint8 field_47;
	Sint32 unkVisible2;
	Sint32 field_4C;
	Sint32 unkAction3;
	Sint32 field_58;
};

#pragma endregion

#pragma region soundTest

struct SOUNDTEST_CATEGORY
{
	Float cataFade;
	Sint32 field_4;
	Sint32 field_8;
	VisualListParam cParam;
};

struct SOUNDTEST
{
	Float bgFade;
	NJS_VECTOR gdPosi;
	Angle3 gdAngle;
	SOUNDTEST_CATEGORY catInfos[7];
};

struct SoundTestCategoryData
{
	Bool visible;
	Sint32 field_4;
	Bool action;
	Sint32 field_C;
	Sint8 field_10;
	Sint8 gap11[2];
	Sint8 field_13;
};

struct SoundTestMenuData
{
	CommonMenuData menu;
	Bool bgVisible;
	Sint32 fullBg;
	Bool bgAction;
	Sint32 field_1C;
	Bool discVisible;
	Sint32 discPlay;
	Bool discAction;
	Sint32 field_2C;
	SoundTestCategoryData categories[7];
	Bool unkVisible;
};

#pragma endregion

#pragma endregion

#pragma region event

struct EVENT_SUBTITLE_MSG
{
	Sint32 id;
	const char* text;
};

struct EVENT_SCRIPT
{
	Sint32 evNum;
	EVENT_SUBTITLE_MSG* subtitle;
	Sint32 nbMsg;
};

#pragma endregion

#pragma region ef_message

struct MSGC
{
	Sint8 kind;
	Uint8 field_1;
	Sint16 x;
	Sint16 y;
	Uint8 field_6;
	Uint8 field_7;
	Float width;
	Float height;
	Float shd_offs;
	Uint16 field_14;
	Uint16 field_16;
	Uint16 XScale_q;
	Uint16 YScale_q;
	Uint16 field_1C;
	Uint16 field_1E;
	Sint16 field_20;
	Sint16 field_22;
	Sint16 field_24;
	Sint16 bgX;
	Sint16 bgY;
	Sint16 bgHeight;
	Uint8 field_2C;
	Uint8 field_2D;
	Uint8 field_2E;
	Uint8 field_2F;
	NJS_COLOR color;
	NJS_COLOR fc;
	NJS_COLOR bc;
	Uint32* field_3C;
	Uint32 texaddr;
	NJS_TEXLIST texlist;
	NJS_TEXNAME texture;
};

#pragma endregion

#pragma region game

typedef struct
{
	Sint16 lvl;
	Sangle angy[3];
	NJS_POINT3 pos[3];
} GM_START_POSANG;

typedef struct
{
	Sint16 lvl;
	Sint16 ang[2];
	Sint16 field_6;
	NJS_VECTOR pos[2];
} GM_END_POSANG;

struct SEQ_SECTION
{
	Sint8 type;
	Sint8 player_num;
	Sint16 stage_num;
	Sint16 event_num[4];
};

struct SEQ_DATA
{
	Sint8 equipment[29];
	Uint8 nextsec;
	Uint8 sec;
	Uint8 seqno;
	Sint8 seqActive;
	Sint8 mevActive;
	Uint8 someboolean;
	Uint8 flgReloadSave;
	Sint32 gap2;
	Sint8 flgJingle[8];
	Sint8 unk1[8];
	Sint8 flgGreenHill;
	Sint32 data1[8];
	Sint32 data5[1];
	Sint8 data2[2];
	Sint8 emblemAll;
	Sint8 data3[5];
	Sint32 data4[102];
};

#pragma endregion

#pragma region score

struct GM_MINSEC
{
	char Minutes;
	char Seconds;
};

struct STG_RANK_SCORE
{
	Sint16 lvl;
	Sint16 d;
	Sint16 c;
	Sint16 b;
	Sint16 a;
};

struct STG_RANK_TIME
{
	Uint8 lvl;
	GM_MINSEC d;
	GM_MINSEC c;
	GM_MINSEC b;
	GM_MINSEC a;
};

struct winnerwk
{
	Sint8 mode;
	Sint8 player;
	Sint8 rank;
	Sint8 gap03;
	Sint32 int04;
	Sint8 gap08[4];
	Sint32 int0C;
	Sint8 gap010[4];
};


#pragma endregion

#pragma region file_ctl

struct fcModFunc
{
	Void(*fcModProlog)();
	Void(*fcModEpilog)();
	Void(*fcModManager)(task*);
};

typedef struct
{
	char fcModName[8];
	Sint32 fcModType;
	fcModFunc fcModInfo;
} fcModuleInfo;

struct fcModules
{
	char* fcModName;
	Void(*fcModProlog)();
	Void(*fcModEpilog)();
};

#pragma endregion

#pragma region minievent

typedef struct
{
	NJS_CNK_OBJECT* object;
	NJS_MOTION* motion;
	NJS_MOTION* shape;
} MINI_EVENT_PARTS;

typedef struct
{
	NJS_MOTION* bodymotion;
	MINI_EVENT_PARTS parts[4];
} MINI_EVENT_ASSET;

#pragma endregion

#pragma region sound

typedef struct
{
	Sint8 bank;
	Sint8 list;
	Sint8 pri;
	Sint8 attr;
	Sint16 timer;
	Sint16 range;
} SE_TBL;

typedef struct
{
	int entry_num;
	SE_TBL* se_tbl;
} SE_ENTRY;

struct _SEENTRY
{
	Sint8 mbank;
	Sint8 index;
	Sint8 pri;
	Sint8 angle;
	Sint8 volcur;
	Sint8 vol;
	Sint8 volmax;
	Sint8 bflag;
	Uint16 mode;
	Sint16 pitch;
	Sint16 timer;
	Uint16 sctimer;
	Void* idp;
	Uint32 tone;
	NJS_VECTOR* pPos;
	NJS_VECTOR pos;
	Float distmax;
	Float distcur;
};

struct SEWORK
{
	Sint8 fxflag;
	Sint8 fxlev_stop;
	Sint8 fxlev_game;
	Sint8 next_snd;
	Sint8 next_seq;
	Sint8 unk1[3];
	Sint32 unkBankVal;
	Sint8 unk2[4];
	_SEENTRY sebuf[43];
	Sint8 unk3[32];
	SE_ENTRY* bank[8];
};


#pragma endregion

#pragma region pathctrl

typedef struct
{
	Sint16 slangx;
	Sint16 slangy;
	Float length;
	NJS_VECTOR pos;
} PATH_TABLE;

typedef struct
{
	Uint16 pathtype;
	Uint16 points;
	Float totallen;
	PATH_TABLE* tblhead;
	Void (__cdecl* pathtask)(task* tp);
} PATH_TAG;

typedef PATH_TAG** PATH_LIST;

#pragma endregion

#pragma region player

typedef struct
{
	void* img_ptr;
	Uint32 wrap_t;
	Uint32 wrap_s;
	Uint32 minfilt;
	Uint32 magfilt;
	Uint32 fmt;
	Uint32 tlut_name;
	Uint32 m8;
} TEXTURE_INFO;

typedef struct
{
	TEXTURE_INFO texture;
	Void* texp;
	Float mat[12];
} PL_STENCIL;

typedef struct
{
	Sint32 mode;
	Sint32 timer;
	Angle3 ang;
	NJS_POINT3 pos;
	NJS_VECTOR vec;
	task* obj;
} lookwk;

typedef struct
{
	Sint16 actnum;
	Sint16 objnum;
	Sint16 mtnmode;
	Sint16 next;
	Float frame;
	Float racio;
} PL_ACTION;

typedef struct
{
	Sint16 mtnmode;
	Sint16 reqaction;
	Sint16 action;
	Sint16 lastaction;
	Sint16 nextaction;
	Uint16 acttimer;
	Uint32 flag;
	Float nframe;
	Float last_nframe;
	Float start_frame;
	Float* spdp;
	Float* rspdp;
	PL_ACTION* plactptr;
	NJS_MOTION* mtnwkptr;
} mtnwk;

typedef struct
{
	Sint32 jump2_timer;
	Float pos_error;
	Float lim_h_spd;
	Float lim_v_spd;
	Float max_x_spd;
	Float max_psh_spd;
	Float jmp_y_spd;
	Float nocon_speed;
	Float slide_speed;
	Float jog_speed;
	Float run_speed;
	Float rush_speed;
	Float crash_speed;
	Float dash_speed;
	Float jmp_addit;
	Float run_accel;
	Float air_accel;
	Float slow_down;
	Float run_break;
	Float air_break;
	Float air_resist_air;
	Float air_resist;
	Float air_resist_y;
	Float air_resist_z;
	Float grd_frict;
	Float grd_frict_z;
	Float lim_frict;
	Float rat_bound;
	Float rad;
	Float height;
	Float weight;
	Float eyes_height;
	Float center_height;
} PL_PARAMETER;

typedef struct
{
	Float radius;
	NJS_POINT3 campos;
	NJS_POINT3 spd;
	NJS_POINT3 tnorm;
	Uint16 find_count;
	Uint16 selected_nmb;
	Float yt;
	Float yb;
	Sint32 angx;
	Sint32 angz;
	NJS_POINT3 normal;
	NJS_POINT3 normal2;
	NJS_POINT3 onpoly;
	NJS_POINT3 pshbk;
	NJS_POINT3 anaspdh;
	NJS_POINT3 anaspdv;
} csts;

typedef struct
{
	Float x;
	Float y;
	Float z;
	Float r;
	Float d;
	Float h;
	Sint32 angy_dif;
	Sint32 angy_aim;
} PL_LANDPOSI;

typedef struct
{
	Angle angx;
	Angle angz;
	Uint32 Attr_top;
	Uint32 Attr_bottom;
	Float y_top;
	Float y_bottom;
	Uint32 _Attr_top;
	Uint32 _Attr_bottom;
	Float scl;
} shadowwk;


typedef struct {
	Sint8 playerno;
	Sint8 characterno;
	Sint8 suitno;
	Sint8 appearanceno;
	Sint8 selectable_mode[8];
	Sint8 selectable_mode_num;
	Sint8 select_mode;
	Sint8 selected_mode;

	char field_D;

	Sint16 item;
	Sint16 jumptimer;
	Sint16 nocontimer;
	Sint16 breathtimer;
	Sint16 waittimer;
	Sint16 confusetimer;
	Sint16 flag;

	Sint16 island_num;

	Sint16 path_point;

	char gap1C[2];

	Uint32 equipment;
	Sint32 input_val;

	Angle slant_run;

	Float hpos;
	Float dotp;
	Float accel;
	Float force;
	Float frict;
	Float framespeed;
	Float hp;

	NJS_VECTOR eff;
	NJS_VECTOR acc;
	NJS_VECTOR spd;
	NJS_VECTOR wall_normal;
	NJS_VECTOR floor_normal;

	Uint32 attr;
	Uint32 last_attr;

	csts* cstsp;
	task* htp;
	task* nhtp;
	task* etp;
	task* ttp;
	task* sctp;
	task* unki_3;
	Sint32 unki_4;

	NJS_CNK_OBJECT* lclop;
	PL_LANDPOSI* island_list;
	PATH_TAG* pathtag;
	MINI_EVENT_ASSET* minieventAssets;
	PL_PARAMETER p;
	lookwk look;
	mtnwk mm;
	shadowwk shadow;
	shadowwk front_shadow;

	NJS_POINT3 righthand_pos;
	NJS_POINT3 lefthand_pos;
	NJS_POINT3 rightfoot_pos;
	NJS_POINT3 leftfoot_pos;
	NJS_POINT3 user0_pos;
	NJS_POINT3 user1_pos;
	NJS_POINT3 root_pos;
	NJS_POINT3 tails_pos;
	NJS_POINT3 bazooka_pos;
	NJS_POINT3 powergun_pos;
	NJS_POINT3 extrashield_pos;
	NJS_VECTOR righthand_inv;
	NJS_VECTOR lefthand_inv;
	NJS_VECTOR righthand_vec;
	NJS_VECTOR lefthand_vec;
	NJS_VECTOR rightfoot_vec;
	NJS_VECTOR leftfoot_vec;
	NJS_VECTOR user0_vec;
	NJS_VECTOR user1_vec;
	NJS_VECTOR root_vec;
	NJS_VECTOR tails_vec;
	NJS_VECTOR bazooka_vec;
	NJS_VECTOR powergun_vec;
	NJS_VECTOR extrashield_vec;
	PL_STENCIL stencil;
} playerwk;

#pragma endregion

#pragma region mdlmtnld

typedef struct
{
	Sint32 m_this;
	NJS_CNK_OBJECT* ptr;
} MML_MODELTABLE;

typedef struct
{
	Sint16 m_this;
	Sint16 node;
	NJS_MOTION* ptr;
} MML_MOTIONTABLE;

#pragma endregion

#pragma region figure

#define GET_SONICWK(tp)		(tp->awp)
#define GET_KNUCKLESWK(tp)	(tp->awp)
#define GET_WALKERWK(tp)	(tp->awp)
#define GET_SUPERWK(tp)		(tp->awp)
#define GET_MILESWK(tp)		(tp->awp)
#define GET_EGGMANWK(tp)	(tp->awp)

typedef struct
{
	playerwk pw;
	Sint8 field35C;
	Sint8 next_sstmd;
	Sint8 field35E;
	Sint8 trickRank;
	int16_t ballTimer;
	Sint16 int362;
	Sint16 int364;
	int16_t homingTimer;
	Sint16 spinTimer;
	Uint16 field_36A;
	Uint16 field_36C;
	Uint16 field_36E;
	Sint32 flameRingEff;
	Sint32 rubberUnitEff;
	NJS_VECTOR Position_;
	NJS_VECTOR targetNextPos;
	reformwk* rwk;
	NJS_TEXLIST* ptlo;
	MML_MODELTABLE* mdl;
	MML_MOTIONTABLE* mtn;
} sonicwk;

typedef struct
{
	playerwk pw;
	Sint8 walltimer;
	Sint8 colunknown;
	Sint8 field_35E[70];
	Sint16 timer;
	Sint16 jumpTimer;
	Sint16 someAng1;
	Sint16 someAng2;
	Sint16 someAng3;
	Sint16 chaos0_texid;
	Sint32 someAnimationIndex;
	Float someFloat;
	Float wing_frame;
	Angle someHeadAng;
	NJS_VECTOR somePos;
	NJS_VECTOR rootPos;
	NJS_VECTOR setPos;
	reformwk* rw_head;
	reformwk* rw_body;
	reformwk* rw_back;
	NJS_TEXLIST* ptlo;
	NJS_TEXLIST* eff_ptlo;
	MML_MODELTABLE* mdl;
	MML_MOTIONTABLE* mtn;
	NJS_MOTION_LINK pShapeLink;
	NJS_MOTION_LINK pMotionLink;
} knuckleswk;

typedef struct
{
	playerwk pw;
	Sint8 field_35C;
	Sint8 field_35D;
	Sint8 field_35E;
	Sint8 field_35F;
	Sint8 field_360;
	Sint8 field_361;
	Sint16 field_362;
	Sint16 field_364;
	Sint16 field_366;
	Sint16 field_368;
	Sint16 field_36A;
	Sint16 field_36C;
	Sint16 field_36E;
	Sint8 field_370[4];
	Float field_374;
	Float field_378;
	Float field_37C;
	task* field_380;
	Sint8 field_384[12];
	NJS_VECTOR vec390;
	Int field_39C;
	NJS_VECTOR vec3A0[6];
	NJS_VECTOR vec3E8;
	NJS_VECTOR field_3F4;
	NJS_VECTOR field_400;
	NJS_VECTOR field_40C;
	NJS_VECTOR field_418;
	Int aimBlaster;
	Int field_428;
	Int lazerTimer;
	Int cannonRecoil;
	Int alsomayberotation;
	Float field_438;
	Float field_43C;
	Float field_440;
	NJS_TEXLIST* effptlo;
	NJS_TEXLIST* ptlo;
	MML_MODELTABLE* mdl;
	MML_MOTIONTABLE* mtn;
} walkerwk;

typedef struct
{
	playerwk pw;
	Sint8 field_35C;
	Sint8 field_35D;
	Sint16 field_35E;
	NJS_VECTOR position;
	reformwk* rwp;
	NJS_TEXLIST* ptlo;
	MML_MODELTABLE* mdl;
	MML_MOTIONTABLE* mtn;
} superwk;

typedef struct
{
	playerwk pw;
	char field_38A[2];
	Uint8 field_35E;
	Sint8 field_35F;
	Sint16 ballTimer;
	Sint8 field_362[6];
	Angle field_368;
	Angle TailsAngX;
	Angle TailsAngZ;
	Angle3 SomeAng;
	NJS_POINT3 field_380;
	NJS_POINT3 field_38C;
	NJS_POINT3 field_398;
	Angle field_3A4;
	reformwk* rwp_rtail;
	reformwk* rwp_ltail;
	NJS_TEXLIST* ptlo;
	MML_MODELTABLE* mdl;
	MML_MOTIONTABLE* mtn;
	shadowwk shadow_tails;
} mileswk;

typedef struct
{
	playerwk pw;
	int16_t ballTimer;
	int16_t unk1;
	NJS_TEXLIST* ptlo;
	MML_MODELTABLE* mdl;
	MML_MOTIONTABLE* mtn;
} eggmanwk;


typedef struct
{
	Sint8 mode;
	Sint8 pnum;
	Sint16 curTex;
	NJS_VECTOR pos;
	NJS_CNK_OBJECT* object;
	NJS_TEXNAME texlist;
	Float scl;
} soneffwk;

typedef struct
{
	Sint8 mode;
	Sint8 pnum;
	Sint16 texid;
	NJS_VECTOR pos_add;
	NJS_VECTOR pos;
	Float scale;
} knueffwk;

typedef struct
{
	Sint8 int00;
	Sint8 timer;
	Sint16 life;
	NJS_VECTOR pos;
	NJS_VECTOR pos_add;
	Float scale;
	Float alpha;
	Float red;
	Float green;
	Float blue;
} psnotewk;

typedef struct
{
	Sint8 plOrigin;
	Sint8 plTarget;
	Sint16 life;
	Float alpha;
	Sint32 gap;
	Angle angle;
	Sint32 gap2;
	Float size;
	NJS_POINT3 pos;
} ef_windcutterwk;

typedef struct
{
	Sint32 flag;
	NJS_OBJECT* object;
} PL_KILLCOLLI;

#pragma endregion

#pragma region player

typedef struct
{
	Sint8 characterno;
	Sint8 levelno;
	Uint16 serifa;
	Uint16 serifb;
} VOICE_WAIT_STG;

typedef struct
{
	Sint16 characterno;
	Uint16 serifa;
	Uint16 serifb;
} VOICE_WAIT;

#pragma endregion

#pragma region playersub

typedef struct
{
	NJS_CNK_OBJECT* head;
	NJS_CNK_OBJECT* right_eye;
	NJS_CNK_OBJECT* left_eye;
} head_tracking;

typedef struct
{
	Sint32 tone;
	Sint32 pno;
	Sint32 mode;
} loopseformodewk;

#pragma endregion

#pragma region ginja

struct GJS_OBJECT;
struct GJS_MODEL;

struct GJS_MESHSET;
struct GJS_MATERIAL;
struct GJS_ARRAY;
struct GJS_VLIST;

struct GJS_OBJECT
{
	Uint32 evalflags;
	GJS_MODEL* model;
	Float pos[3];
	Sint32 ang[3];
	Float scl[3];
	GJS_OBJECT* child;
	GJS_OBJECT* sibling;
	Float re_quat;
};

struct GJS_MODEL
{
	GJS_ARRAY* arrays;
	GJS_VLIST* vlist;
	GJS_MESHSET* opaque;
	GJS_MESHSET* trans;
	Uint16 nbOpaque;
	Uint16 nbTrans;
	NJS_POINT3 center;
	Float r;
};

struct GJS_MESHSET
{
	GJS_MATERIAL* mats;
	Uint32 nbMat;
	void* pDisplayList;
	Uint32 szDisplayList;
};

struct GJS_MATERIAL
{
	Uint8 id;
	Uint8 pad8;
	Uint16 pad16;
	Uint32 setting;
};

struct GJS_ARRAY
{
	Uint8 id;
	Uint8 stride;
	Uint16 count;
	Uint32 attrflags;
	Void* base_ptr;
	Uint32 size;
};

struct GJS_VLIST
{
	Sint16 type;
	Uint16 size;
	Uint16 offset;
	Uint16 num;
	Sint16* vertices;
	Uint32* weight;
};

using GNJMODELFUNC = void(__cdecl*)(GJS_OBJECT*);

#pragma endregion

#pragma region comobj

struct spriteblurinfo
{
	Int flag;
	Float scl_start;
	Float scl_end;
	Uint32 clr_start;
	Uint32 clr_end;
	NJS_TEXLIST* pTexlist;
	Int texnum;
};

struct blarespritewk
{
	NJS_VECTOR* pPos;
	Sint32 nbPos;
	Sint32 field_08;
	Sint32 field_0C;
	Sint32 field_10;
};

struct blaresprite
{
	blarespritewk* blare[2];
};

#pragma endregion

#pragma region cart

struct CART_CAR_PARAM
{
	Sint32 is_player;
	CART_CAR_ENUM character;
	Sint32 player_num;
	NJS_VECTOR start_pos;
	Angle3 start_ang;
};

typedef struct
{
	taskwk twk;
	Sint32 mode;
	NJS_CNK_OBJECT* pObject;
	NJS_CNK_OBJECT* pFarObject;
	NJS_TEXLIST* pTexlist;
	Bool hasLights;
	CART_CAR_PARAM info;
	Angle angSlide;
	Int p2character;
	Int playerSide;
	Bool onGround;
	Int value2;
	NJS_POINT3 velocity;
	NJS_VECTOR field_88;
	Int field_88;
	NJS_VECTOR vec2;
	Int driftCooldown;
	Int intAC;
	NJS_VECTOR vec6;
	Int intB8;
	Int intBC;
	Int place;
	Int intC4;
	Int intC8;
	Int intCC;
	Int intD0;
	Sint32 driveDistance;
	Int boostCountdown;
	Int boostTimer;
	char gapDE[11];
	task* pLimoTask;
	Angle3 ang3;
	Angle3 ang2;
	Bool isInvincible;
	Uint32 someflag;
	Bool accelerating;
	Bool braking;
	NJS_VECTOR vec1;
	NJS_VECTOR vec3;
	Int value8;
	Float float4;
	NJS_VECTOR vec5;
	char gap144[76];
	NJS_VECTOR vec8;
	char gap19C[184];
	int int254;
	int int258;
	int int25C;
	int int260;
	Float cpuSpeed;
	NJS_VECTOR vec268;
	Angle cpuDirection;
	NJS_VECTOR vec4;
	int int284;
	Int invincTimer;
	Int fallTime;
	Int collisionCooldown;
	int int28E;
	Int leadTime;
	Sint32 velocitypossibly[2];
	PL_STENCIL stencil;
} cartwk;

#define GET_CARTWK(tp) (cartwk*)(tp->mwp)

typedef struct
{
	Sint32 engineSe;
	Sint32 breakSe;
	Sint32 goalAdx;
	Sint32 first5;
	Sint32 sixth5;
	NJS_CNK_OBJECT* kageObject;
} CART_EXTRA_PARAM;

typedef struct
{
	NJS_POINT3 pos;
	GJS_OBJECT* forDisplay;
	NJS_OBJECT* forCollision;
	Angle ang;
	NJS_DIRECT_HEAD* forDirectDisplay;
	Sint32 ixKanban[4];
	Sint32 kanbanType;
} CART_TRACKPIECE;

typedef struct
{
	Float accel;
	Float brake;
	Float decel;
	Float spd_cap;
	Float weight;
	Float unk1;
	Float drift_handling;
	Float drift_spd_threshold;
	Float unk2;
	Float top_speed;
} CART_PARAMETER;

#pragma endregion

#pragma region BossCommon

typedef struct
{
	Uint32 texID;
	Sint16 width;
	Sint16 height;
	Sint16 delay;
	Sint16 texWidth;
	Sint16 texHeight;
	Sint16 field_E;
} bosstitle_letter;

typedef struct
{
	bosstitle_letter* letter;
	Sint16 nbLetter;
	Sint16 letterSpc;
	Sint16 letterDly;
	Sint16 Null1;
	bosstitle_letter* sub;
	Sint16 nbSub;
	Sint16 DisplayMode;
	Sint16 DisplayTime;
	Sint16 Null2;
	NJS_TEXLIST* texlist;
	Float x;
	Float y;
	Float size;
	Uint32 titleColor;
} bosstitle;

#pragma endregion

#endif // !SA2MODLOADER_STRUCTS_H