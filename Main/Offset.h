#pragma	once

#define	MAIN_WINDOW				0x07AFEE84
#define	MAIN_CONNECTION_STATUS	0x07B06BD0
#define	MAIN_SCREEN_STATE		0x0077EBAC
#define	MAIN_CHARACTER_STRUCT	0x074D2C58
#define	MAIN_VIEWPORT_STRUCT	0x074D2B2C
#define	MAIN_PACKET_SERIAL		0x07B06BCB
#define	MAIN_FONT_SIZE			0x07513340
#define	MAIN_RESOLUTION			0x07AFEC78
#define	MAIN_RESOLUTION_X		0x0077E350
#define	MAIN_RESOLUTION_Y		0x0077E354
#define	MAIN_PARTY_MEMBER_COUNT	0x07672E50
#define	MAIN_CURRENT_MAP		0x0077038C
#define	MAIN_HOOK_RECV			0x007565D4
#define	MAIN_HOOK_SEND			0x007565E4
#define MAIN_ACTIVE_SOCKET		0x07B02978
#define MAIN_STRUCT_SERIAL		0x074D2C5C
#define MAIN_HASH_CLASS			0x07AFEA08

#define STRUCT_DECRYPT			((void(__thiscall*)(void*,void*))0x0040B3C0)((void*)MAIN_HASH_CLASS,*(void**)MAIN_STRUCT_SERIAL);
#define STRUCT_ENCRYPT			((void(__thiscall*)(void*,void*))0x0040B460)((void*)MAIN_HASH_CLASS,*(void**)MAIN_STRUCT_SERIAL);

#define	ProtocolCore			((BOOL(*)(DWORD,BYTE*,DWORD,DWORD))0x0069C3C0)
#define	pGetPosFromAngle		((void(__cdecl*)(float*,int*,int*))0x00641E33)
#define	pCursorX				*(int*)0x07AFE950
#define	pCursorY				*(int*)0x07AFE94C
#define	pTextThis				((LPVOID(*)())0x0041FD65)
#define	pDrawText				((int(__thiscall*)(LPVOID,int,int,char*,int,int,int,int))0x00420024)
#define	pDrawBarForm			((void(__cdecl*)(float,float,float,float))0x006437A7)
#define	pDrawBigText			((void(*)(float,float,DWORD,float,float))0x006435D6)
#define	pDrawImage				((void(*)(DWORD,float,float,float,float,float,float,float,float,int,int,GLfloat))0x006438B4)
#define	pDrawMessage			((int(__cdecl*)(char*,int))0x0053E1B0)
#define	pLoadItemModel			((void(*)(int,char*,char*,int))0x0062B803)
#define	pLoadItemTexture		((void(*)(int,char*,int,int,int))0x0062B387)

#define pWindowThis				*(DWORD*)0x07AFEE60
#define CheckWindow(x)			((bool(__thiscall*)(DWORD,int))0x0045E06F)(pWindowThis,x)
#define CloseWindow(x)			((bool(__thiscall*)(DWORD,int,int))0x0045F582)(pWindowThis,x,0)
#define OpenWindow(x)			((bool(__thiscall*)(DWORD,int,int))0x0045E696)(pWindowThis,x,0)

#define pViewportAddress		*(DWORD*)(0x074D2B28)
#define pPetMixIndex			*(BYTE*)(0x007C7184)
#define pChaosMixIndex			((DWORD(__thiscall*)(DWORD))0x004EC12D)(0x88*((DWORD(__thiscall*)(DWORD*))0x004ED5D8)(&*(DWORD*)(0x007C5D20))+0x007C5D24)

#define Color3f(r,b,g)			((g<<16)+(b<<8)+r)
#define Color4f(r,b,g,o)		((o<<24)+(g<<16)+(b<<8)+r)

#define pRenderPartObjectEffect	((void(*)(DWORD,int,float*,float,int,int,int,int,int))0x0062392F)
#define pTransformPosition      ((int(__thiscall*)(DWORD,DWORD,float*,float*,bool))0x005020D9)
#define pCreateSprite	        ((int(*)(int,float*,float,float*,DWORD,float,int))0x006EE878)
#define pCreateParticle			((int(__cdecl*)(DWORD,float*,DWORD,float*,DWORD,float,DWORD))(0x006DA9C1))
#define pCreateEffect			((void(__cdecl*)(int,float*,float*,float*,int,DWORD,short,BYTE,float,BYTE,float*))0x006A7FB0)

#define pGetTextLine(x)			(((char*(__thiscall*)(void*,int))0x00402260)(((void(*)())0x00750DF88),x))

#define pLoadWaveFile			((void(*)(int,char*,int,int))0x006A4C2D)
#define	pSetTextColor			((void(__thiscall*)(LPVOID,BYTE,BYTE,BYTE,BYTE))0x0041FF35)
#define	pSetBGTextColor			((void(__thiscall*)(LPVOID,BYTE,BYTE,BYTE,BYTE))0x0041FF97)
#define pSetTextFont			((void(__thiscall*)(LPVOID,HFONT))0x0041FFF9)
#define pLoadImageJPG			((bool(__cdecl*)(char*,GLuint,GLuint,GLuint,bool,bool))0x006F9D4F)
#define pLoadImageTGA			((bool(__cdecl*)(char*,GLuint,GLuint,GLuint,bool,bool))0x006FA244)
#define pPlayBuffer				((int(__cdecl*)(int,int,int))0x006A4FB5)
#define pRenderTipText			((void(*)(int,int,char*))0x0053DEB0)
#define pMouseOnZone			((int(__cdecl*)(int,int,int,int,int))0x00416686)
#define pRenderBitmapRotate		((void(*)(int,float,float,float,float,float))0x00643A89)
#define pSetPlayerStop			((void(*)(DWORD))0x00509D09)

#define pGetFontDC				((HDC(__thiscall*)(LPVOID)) 0x0041FE93)
#define pFontNormal				*(HFONT*)0x07AFEE94
#define pFontBold				*(HFONT*)0x07AFEE98
#define pFontBig				*(HFONT*)0x07AFEE9C
#define pFontFixed				*(HFONT*)0x07AFEEA0

#define	EnableLightMap			((void(*)())0x00642553)
#define	EnableAlphaBlend		((void(*)())0x00642323)
#define	EnableAlphaBlend2		((void(*)())0x00642438)
#define	EnableAlphaBlendMinus	((void(*)())0x006423AC)
#define	EnableAlphaTest			((void(*)(bool))0x00642288)
#define	DisableAlphaBlend		((void(*)())0x00642209)

#define ITEM_BASE_MODEL			649

#define GET_ITEM(x,y)			(((x)*512)+(y))
#define GET_ITEM_MODEL(x,y)		((((x)*512)+(y))+ITEM_BASE_MODEL)
#define GET_ITEM_OPT_LEVEL(x)	((x>>3)&15)
#define GET_ITEM_OPT_EXC(x)		((x)-(x&64))
#define GET_MAX_WORD_VALUE(x)	(((x)>65000)?65000:((WORD)(x)))

#define pTextureBlind			((void(__cdecl*)())0x0064388A)
#define MouseLButton			*(bool*)0x07AFE998
#define MouseRButton			*(bool*)0x07AFE980
#define MouseLButtonPush		*(bool*)0x07AFE7F8
#define MouseRButtonPush		*(bool*)0x07AFE9A4
#define MouseLButtonPop			*(bool*)0x07AFE810
#define MouseRButtonPop			*(bool*)0x07AFE964
#define MouseUpdateTime			*(int*)0x075AE8E0
#define MouseUpdateTimeMax		*(int*)0x0076EF40

#define EventChipDialogEnable	*(int*)0x07672F08
#define ErrorMessage			*(int*)0x07B02758
#define MouseOnWindow			*(bool*)0x07513354

#define GetInventoryItemCount	((int(__cdecl*)(int,int))0x00541F40)

#define Attacking				*(int*)0x0076EFAC

#define AskYesOrNo				*(int*)0x07672F1C

#define RenderBoolean           ((void(__cdecl*)(int a1, int a2, char *a3)) 0x53F870)
#define CreateGuildMark         ((void(__cdecl*)(int a1, bool a2)) 0x5FA170)

enum eWindowsType
{
	WINDOWS_NONE				= 0,
	WINDOWS_FRIEND_LIST			= 1,
	WINDOWS_MOVE_LIST			= 2,
	WINDOWS_PARTY				= 3,
	WINDOWS_QUEST				= 4,
	WINDOWS_GUILD				= 5,
	WINDOWS_TRADE				= 6,
	WINDOWS_WAREHOUSE			= 7,
	WINDOWS_UNKNOWN_1			= 8,
	WINDOWS_CHAOS_MIX			= 9,
	WINDOWS_COMMAND				= 10,
	WINDOWS_PET					= 11,
	WINDOWS_STORE				= 12,
	WINDOWS_DEVIL_SQUARE		= 13,
	WINDOWS_MOVING_SERVER		= 14,
	WINDOWS_BLOOD_CASTLE		= 15,
	WINDOWS_PET_TRAINER			= 16,
	WINDOWS_SHOP				= 17,
	WINDOWS_STORE_OTHER			= 18,
	WINDOWS_GUILD_MASTER		= 19,
	WINDOWS_GUARDMAN_SIEGUE		= 20,
	WINDOWS_SENIOR_MIX			= 21,
	WINDOWS_GUARDMAN_LAND		= 22,
	WINDOWS_CATAPULT_INVADING	= 23,
	WINDOWS_CATAPULT_DEFENDING	= 24,
	WINDOWS_CASTLE_GATE_SWITCH	= 25,
	WINDOWS_CHARACTER			= 26,
	WINDOWS_INVENTORY			= 27,
	WINDOWS_REFINERY			= 28,
	WINDOWS_REFINERY_WARNING	= 29,
	WINDOWS_KANTURU_GATE		= 30,
	WINDOWS_WEREWOLF			= 31,
	WINDOWS_ILLUSION_TEMPLE1	= 32,
	WINDOWS_ILLUSION_TEMPLE2	= 34,
};

struct CHARACTER_ATTRIBUTE
{
	char Name[11];
	BYTE Class;
	BYTE Skin;
	WORD Level;
	DWORD Experience;
	DWORD NextExperince;
	WORD Strength;
	WORD Dexterity;
	WORD Vitality;
	WORD Energy;
	WORD Leadership;
	WORD Life;
	WORD Mana;
	WORD LifeMax;
	WORD ManaMax;
	WORD Shield;
	WORD ShieldMax;
	WORD AttackRatingPK;
	WORD SuccessfulBlockingPK;
	WORD AddStrength;
	WORD AddDexterity;
	WORD AddVitality;
	WORD AddEnergy;
	WORD AddLifeMax;
	WORD AddManaMax;
	WORD AddLeadership;
	WORD SkillMana;
	WORD SkillManaMax;
	BYTE Ability;
	WORD AbilityTime[3];
	short AddPoint;
	short MaxAddPoint;
	WORD MinusPoint;
	WORD MaxMinusPoint;
	WORD AttackSpeed;
	WORD AttackRating;
	WORD AttackDamageMinRight;
	WORD AttackDamageMaxRight;
	WORD AttackDamageMinLeft;
	WORD AttackDamageMaxLeft;
	WORD MagicSpeed;
	WORD MagicDamageMin;
	WORD MagicDamageMax;
	WORD CriticalDamage;
	WORD SuccessfulBlocking;
	WORD Defense;
	WORD MagicDefense;
	WORD WalkSpeed;
	WORD LevelUpPoint;
};

enum eMapNumber
{
	MAP_LORENCIA = 0,
	MAP_DUNGEON = 1,
	MAP_DEVIAS = 2,
	MAP_NORIA = 3,
	MAP_LOST_TOWER = 4,
	MAP_RESERVED1 = 5,
	MAP_ARENA = 6,
	MAP_ATLANS = 7,
	MAP_TARKAN = 8,
	MAP_DEVIL_SQUARE1 = 9,
	MAP_ICARUS = 10,
	MAP_BLOOD_CASTLE1 = 11,
	MAP_BLOOD_CASTLE2 = 12,
	MAP_BLOOD_CASTLE3 = 13,
	MAP_BLOOD_CASTLE4 = 14,
	MAP_BLOOD_CASTLE5 = 15,
	MAP_BLOOD_CASTLE6 = 16,
	MAP_BLOOD_CASTLE7 = 17,
	MAP_CHAOS_CASTLE1 = 18,
	MAP_CHAOS_CASTLE2 = 19,
	MAP_CHAOS_CASTLE3 = 20,
	MAP_CHAOS_CASTLE4 = 21,
	MAP_CHAOS_CASTLE5 = 22,
	MAP_CHAOS_CASTLE6 = 23,
	MAP_KALIMA1 = 24,
	MAP_KALIMA2 = 25,
	MAP_KALIMA3 = 26,
	MAP_KALIMA4 = 27,
	MAP_KALIMA5 = 28,
	MAP_KALIMA6 = 29,
	MAP_CASTLE_SIEGE = 30,
	MAP_LAND_OF_TRIALS = 31,
	MAP_DEVIL_SQUARE2 = 32,
	MAP_AIDA = 33,
	MAP_CRYWOLF = 34,
	MAP_RESERVED2 = 35,
	MAP_KALIMA7 = 36,
	MAP_KANTURU1 = 37,
	MAP_KANTURU2 = 38,
	MAP_KANTURU3 = 39,
	MAP_SILENT = 40,
	MAP_BARRACKS = 41,
	MAP_REFUGE = 42,
	MAP_ILLUSION_TEMPLE1 = 45,
	MAP_ILLUSION_TEMPLE2 = 46,
	MAP_ILLUSION_TEMPLE3 = 47,
	MAP_ILLUSION_TEMPLE4 = 48,
	MAP_ILLUSION_TEMPLE5 = 49,
	MAP_ILLUSION_TEMPLE6 = 50,
	MAP_ELBELAND = 51,
	MAP_BLOOD_CASTLE8 = 52,
	MAP_CHAOS_CASTLE7 = 53,
	MAP_SWAMP_OF_CALMNESS = 56,
	MAP_RAKLION1 = 57,
	MAP_RAKLION2 = 58,
	MAP_SANTA_TOWN = 62,
	MAP_VULCANUS = 63,
	MAP_DUEL_ARENA = 64,
};


#define RenderBitmap					((void(__cdecl*)(int ImageId,  float cordX, float cordY, float Width, float Height, float a7, float a8, float a9, float a10, char a11, char a12, float a13))  0x006438B4)
#define IsRelease						*(bool*)0x07AFE7F8
#define pSetCursorFocus					*(DWORD*)0x7B02758
#define PlayBuffer						((signed int (__cdecl*)(int a1, int a2, int a3)) 0x006A4FB5)

#define pPreviewStructSize				1148//1156
#define pCheckPetStatus					((int(*)(DWORD a1)) 0x49E893)//41550E
#define pCreateObjectPetGuardianType	((int(__cdecl*)(int MauntCode, int Arg2, int Arg3, int Arg4, int Arg5))0x4E5857)//45E007
#define CC_MAP_RANGE(x)					(((x)<MAP_CHAOS_CASTLE1)?0:((x)>MAP_CHAOS_CASTLE6)?(((x)==MAP_CHAOS_CASTLE7)?1:0):1)
#define pActionSend						((int(__cdecl*)(int ViewPortId,int ActionId)) 0x4FF0EA)  
#define pPetMovement					((bool(__cdecl*)(int pObjModel,float Velocity))0x4E58EC) 
#define	pGetObjectId					((int(__cdecl*)(int a1)) 0x5346AE)  
#define pPlayWavSound					((int(__cdecl*)(int SoundID,int Arg2,int Arg3))0x6A4FB5)
#define pPetRenderObjectPreview			((void(__cdecl*)(int a1, unsigned int a2, int a3, int ItemSlot, int ItemIndex, int a6))0x5BCE70) //OK 
#define pPetRefreshViewPort				((void(__cdecl*)(int a1))0x679750) 
#define pMakePreviewCharSet				((void(__cdecl*)(int Key, BYTE* Equipment, DWORD pCharacter, DWORD pHelper)) 0x52CB8F)//53F8BF

#define Naked(Function)                void __declspec(naked) Function()


#define RLoadImagesTGA		    ((char(__cdecl*)(int a1, int a2, int a3, int a4, int a5, int a6)) 0x006FA244)
#define RLoadImagesJPG		    ((char(__cdecl*)(int a1, int a2, int a3, int a4, int a5, int a6)) 0x006F9D4F)

#define pLoadImageJPG			((bool(__cdecl*)(char*,GLuint,GLuint,GLuint,bool,bool))0x006F9D4F)
#define pLoadImageTGA			((bool(__cdecl*)(char*,GLuint,GLuint,GLuint,bool,bool))0x006FA244)

#define pLoadImage				((void(*)(char * Folder, int ImageID, int BlendType, int a4, int a5, int a6)) 0x006F9D4F)
#define pDrawInterface			((void(__cdecl*)()) 0x0059F330)
#define pLoadImageTga			((void(*)(char* Folder, int ImageID, int BlendType, int a4, int a5, int a6)) 0x006FA244)

#define pBackgroundTextColor	((void(__thiscall*)(LPVOID This, int r, int g, int b, int h)) 0x0041FF97)
#define WarehouseX				(double)*(DWORD*)0x7672E30
#define WarehouseY				(double)*(DWORD*)0x7672E34
#define	World					*(int*)0x0077038C
#define	pDrawText2				((int(__thiscall*)(LPVOID,int,int,const char*,int,int,int*,int))0x00420024)
#define pIsWorkZone				((int(__cdecl*)(int PosX, int PosY, int Width, int Height, int arg5))0x00416686)//47CAB4
#define IsRelease				*(bool*)0x07AFE7F8
#define ChatSend				((int(__cdecl*)(LPCSTR Text)) 0x004EF800)
#define	pCheckMouseOver			((int(__cdecl*)(int a1, int a2, int a3, int a4, int a5)) 0x416686)
#define pDrawLegend				((char(*)(int PosX, int PosY, LPCSTR lpText)) 0x0053DEB0)
#define pDrawTextOut			((int(__thiscall*)(LPVOID This, int PosX, int PosY, LPCTSTR Text, int size, int nTabPositions, LPINT lpnTabStopPositions, LPSIZE nTabOrigin)) 0x00420024)


#define pglViewport2			((void(*)(int,int,int,int))0x006425DF)//
#define pgluPerspective2		((void(*)(float,float,float,float))0x00641BE5)
#define pGetOpenGLMatrix		((void(*)(LPVOID))0x00641B7A)
#define pCameraMatrix			(LPVOID*)0x07AFE814
#define pEnableDepthTest		((void(*)())0x006420D1)
#define pEnableDepthMask		((void(*)())0x00642115)
#define pRenderItem3D			((void(*)(float,float,float,float,int,int,int,int,int))0x005E8790)
#define pBeginBitmap			((void(*)())0x00643691)
#define pUpdateMousePosition	((void(*)())0x006428B5)

#define InputBox_SetText		((void(__thiscall*)(int thisa, const char* pszText)) 0x42153C)//4887F0
#define InputBox_GetText		((void(__thiscall*)(int thisa, LPSTR lpString, int nMaxCount)) 0x0042150F)
#define RequestLogin			((int(__thiscall*)(int This)) 0x0040A631)
#define CUIRenderText_SetFont	((int(__thiscall*)(int This, int a2)) 0x0041FFF9)
#define pWinWidth				*(GLsizei*)0x077E350 //MAIN_RESOLUTION_X
#define pWinHeight				*(GLsizei*)0x077E354//MAIN_RESOLUTION_Y
#define PressKey				((char(__cdecl*)(int vKey)) 0x0053D8E0)//
#define LoginWinCreate			((void(__thiscall*)(BYTE* This)) 0x00409ECD)

#define g_fScreenRate_x			*(float *)0x0078F5C8
#define g_fScreenRate_y			*(float *)0x0078F5CC
#define pRenderBitmap		    ((void(__cdecl*)(int Texture, float x, float y, float Width, float Height, float u, float v, float uWidth, float vHeight, bool Scale, bool StartScale, float Alpha)) 0x006438B4)
#define ItemIndexClick			*(DWORD *)0x7641D90

#define pTextThis2				((DWORD(*)()) 0x0041FD65)
#define pSetBackgroundTextColor ((void(__thiscall*)(DWORD This, int r, int g, int b, int h)) 0x0041FF97)

#define MIN_WIN_WIDTH			640
#define MIN_WIN_HEIGHT			480

#define MAIN_RESOLUTION_WIDTH	*(GLsizei*)0x0077E350
#define MAIN_RESOLUTION_HEIGHT	*(GLsizei*)0x0077E354


#define pGameWindow				*(HWND*)0x007AFEE84
#define pChatWindow				*(BYTE*)0x76EFC9

#define MAX_WIN_WIDTH			640
#define MAX_WIN_HEIGHT			480

#define pSetBlend				((void(__cdecl*)(BYTE))0x00642288)
#define	pGLSwitchBlend			((void(__cdecl*)())0x00642323)
#define	pGLSwitch				((void(__cdecl*)())0x00642209)
#define	pDrawBarForm2			((void(__cdecl*)(float,float,float,float,float,int))0x006437A7)


#define plGetPosFromAngle2        ((void(__cdecl*)(VAngle * Angle, int * PosX, int * PosY)) 0x641E33)