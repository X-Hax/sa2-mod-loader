/*
* SA2 Mod Loader
* SA2 functions. Some functions of interest that have been inlined out of the game have been replicated here.
*/
#pragma once
#ifndef SA2MODLOADER_FUNCTIONS_H
#define SA2MODLOADER_FUNCTIONS_H

#include <stdint.h>
#include "ninja.h"
#include "MemAccess.h"
#include "SA2StructsNew.h"
#include "SA2VariablesNew.h"

#define TaskFunc(NAME, ADDRESS)				FunctionPointer(void,NAME,(task* tp),ADDRESS)
#define ChunkCallbackFunc(NAME, ADDRESS)	FunctionPointer(Void, NAME, (NJS_CNK_OBJECT* object), ADDRESS);
#define GinjaCallbackFunc(NAME, ADDRESS)	FunctionPointer(Void, NAME, (GJS_OBJECT* object), ADDRESS);

/* Write text to the console window.
@param str	: Text to output
*/
FunctionPointer(Sint32, PrintDebugString, (const char* fmt, ...), 0x00426740);

#pragma region GX Functions

static Void GX_LoadPosMtxImm(NJS_MATRIX* mt, Uint32 pnidx)
{
	Int fptr = 0x0041FDE0;

	__asm
	{
		push[pnidx]
		mov ecx, mt
		call fptr
		add esp, 4
	}
}

static Void guVecMultiply(NJS_MATRIX* mt, NJS_VECTOR* src, NJS_VECTOR* dst, Int sr)
{
	Int fptr = 0x00426CC0;

	__asm
	{
		push[sr]
		mov edx, dst
		mov ecx, src
		mov eax, mt
		call fptr
		add esp, 4
	}
}

FunctionPointer(Void, GX_SetViewport, (float xOrig, float yOrig, float wd, float ht, float nearZ, float farZ), 0x00420210);

FunctionPointer(Void, GX_SetScissor, (Float xOrigin, Float yOrigin, Float wd, Float ht), 0x00420390);


VoidFunc(SaveViewport, 0x00458EA0);
VoidFunc(LoadViewport, 0x00458EE0);

static Void ApplyViewport(Int viewport)
{
	Int fptr = 0x00458C30;

	__asm
	{
		mov eax, viewport

		call fptr
	}
}

#pragma endregion

#pragma region SOC Functions

FastcallFunctionPointer(Void*, GetImageFromSOCPak, (const char* filename), 0x0041D490);

// todo: find uninlined function for freeing SOC image data

static Void SetShaders(Int id)
{
	Int fptr = 0x41B1F0;

	__asm
	{
		mov eax, id
		call fptr
	}
}

#pragma endregion

#pragma region Ninja Functions

#pragma region njMatrix

FunctionPointer(Void, njInitMatrix, (NJS_MATRIX* pBuf, Uint32 nSize), 0x0077EB10);

/* Push a matrix onto a matrix stack
@param m	:	matrix pointer (NULL will use the current matrix)
*/
ThiscallFunctionPointer(Bool, njPushMatrix, (NJS_MATRIX* m), 0x0077FE10);

/* Pop a matrix from a matrix stack
@param n	:	matrix number
*/
static Void njPopMatrix(Uint32 n)
{
	Int fptr = 0x0077FD60;

	__asm
	{
		mov eax, [n]
		call fptr
	}
}

FunctionPointer(Bool, njPushMatrixEx, (), 0x429710);
FunctionPointer(Bool, njPopMatrixEx, (), 0x429000);

/* Copy matrix data into 'm'. This can be used to set up attachment models like upgrades.
@param m	:	matrix pointer
*/
static Void njGetMatrix(NJS_MATRIX* m)
{
	Int fptr = 0x0042F770;

	__asm
	{
		mov eax, [m]
		call fptr
	}
}

/* Copy matrix information into another
@param md	:	matrix destination (NULL will use the current matrix)
@param ms	:	matrix source to set to
*/
static Void njSetMatrix(NJS_MATRIX* md, NJS_MATRIX* ms)
{
	Int fptr = 0x00459010;

	__asm
	{
		mov ecx, [ms]
		mov eax, [md]
		call fptr
	}
}

/* Translate a matrix in 3D space
@param m	:	matrix pointer (NULL will use the current matrix)
@param x	:	x position
@param y	:	y position
@param z	:	z position
*/
static Void njTranslate(NJS_MATRIX* m, Float x, Float y, Float z)
{
	Int fptr = 0x0077FD90;

	__asm
	{
		push[z]
		push[y]
		push[x]
		mov eax, [m]
		call fptr
		add esp, 12
	}
}

/* Translate a matrix in 3D space using a vector
@param m	:	matrix pointer (NULL will use the current matrix)
@param v	:	vector pointer
*/
static Void njTranslateV(NJS_MATRIX* m, NJS_VECTOR* v)
{
	Int fptr = 0x007806A0;

	__asm
	{
		mov eax, [v]
		mov ecx, [m]
		call fptr
	}
}

/* Translate the current matrix in 3D space using a vector
@param v	:	vector pointer
*/
static Void njTranslateEx(NJS_VECTOR* v)
{
	Int fptr = 0x00428A30;

	__asm
	{
		mov eax, [v]
		call fptr
	}
}

static Void njRotateX(NJS_MATRIX* m, Angle ang)
{
	Int fptr = 0x0042ADB0;

	__asm
	{
		mov eax, [ang]
		mov ecx, [m]
		call fptr
	}
}
static Void njRotateY(NJS_MATRIX* m, Angle ang)
{
	Int fptr = 0x0042ADD0;

	__asm
	{
		mov eax, [ang]
		mov ecx, [m]
		call fptr
	}
}
static Void njRotateZ(NJS_MATRIX* m, Angle ang)
{
	Int fptr = 0x0042ADF0;

	__asm
	{
		mov eax, [ang]
		mov ecx, [m]
		call fptr
	}
}

static Void njRotate(NJS_MATRIX* m, NJS_VECTOR* v, Angle ang)
{
	Int fptr = 0x007803D0;

	__asm
	{
		push[ang]
		push[v]
		mov ecx, [m]
		call fptr
		add esp, 8
	}
}

static Void njRotateXYZ(NJS_MATRIX* m, Angle angx, Angle angy, Angle angz)
{
	Int fptr = 0x00429020;

	__asm
	{
		mov eax, [angz]
		mov edi, [angy]
		push[angx]
		mov esi, [m]
		call fptr
		add esp, 4
	}
}
static Void njRotateZXY(NJS_MATRIX* m, Angle angx, Angle angy, Angle angz)
{
	if (!m)
		m = _nj_current_matrix_ptr_;

	njRotateY(m, angy);
	njRotateX(m, angx);
	njRotateZ(m, angz);
}

static Void njRotateEx(Angle* ang, Sint32 lv)
{
	Int fptr = 0x004277B0;

	__asm
	{
		push[lv]
		mov eax, [ang]
		call fptr
		add esp, 4
	}
}

/* Scale a matrix
@param m	:	matrix pointer (NULL will use the current matrix)
@param x	:	x scale
@param y	:	y scale
@param z	:	z scale
*/
static Void njScale(NJS_MATRIX* m, Float sx, Float sy, Float sz)
{
	Int fptr = 0x007802B0;

	__asm
	{
		push[sz]
		push[sy]
		push[sx]
		mov eax, [m]
		call fptr
		add esp, 12
	}
}

/* Scale a matrix using a vector
@param m	:	matrix pointer (NULL will use the current matrix)
@param v	:	vector pointer
*/
static Void njScaleV(NJS_MATRIX* m, NJS_VECTOR* v)
{
	njScale(m, v->x, v->y, v->z);
}

/* Scale the current matrix using a vector
@param v	:	vector pointer
*/
static Void njScaleEx(NJS_VECTOR* v)
{
	Int fptr = 0x00429740;

	__asm
	{
		mov eax, [v]
		call fptr
	}
}

/* Transform a vector by a matrix
@param m	:	matrix pointer (NULL will use the current matrix)
@param vs	:	vector source
@param vd	:	vector destination
*/
static Void njCalcVector(NJS_MATRIX* m, NJS_VECTOR* vs, NJS_VECTOR* vd)
{
	Int fptr = 0x0042F980;

	__asm
	{
		mov eax, [vd]
		mov edx, [vs]
		mov ecx, [m]
		call fptr
	}
}

/* Transform a list of vectors by a matrix
@param m	:	matrix pointer (NULL will use the current matrix)
@param vs	:	vector list source
@param vd	:	vector list destination
@param num	:	vector count
*/
static Void njCalcVectors(NJS_MATRIX* m, NJS_VECTOR* vs, NJS_VECTOR* vd, Int num)
{
	if (m)
	{
		for (int i = 0; i < num; ++i)
			guVecMultiply(m, &vs[i], &vd[i], 1);
	}
	else
	{
		for (int i = 0; i < num; ++i)
			guVecMultiply(_nj_current_matrix_ptr_, &vs[i], &vd[i], 1);
	}
}

/* Transform a point by a matrix
@param m	:	matrix pointer (NULL will use the current matrix)
@param ps	:	point source
@param pd	:	point destination
*/
static Void njCalcPoint(NJS_MATRIX* m, NJS_POINT3* ps, NJS_POINT3* pd)
{
	Int fptr = 0x0042D770;

	__asm
	{
		mov ecx, [pd]
		mov edx, [ps]
		mov eax, [m]
		call fptr
	}
}

/* Transform a list of points by a matrix
@param m	:	matrix pointer (NULL will use the current matrix)
@param ps	:	point list source
@param pd	:	point list destination
@param num	:	point count
*/
static Void njCalcPoints(NJS_MATRIX* m, NJS_POINT3* ps, NJS_POINT3* pd, Int num)
{
	if (m)
	{
		for (int i = 0; i < num; ++i)
			guVecMultiply(m, &ps[i], &pd[i], 0);
	}
	else
	{
		for (int i = 0; i < num; ++i)
			guVecMultiply(_nj_current_matrix_ptr_, &ps[i], &pd[i], 0);
	}
}

static Void njAddVector(NJS_VECTOR* vd, NJS_VECTOR* vs)
{
	vd->x += vs->x;
	vd->y += vs->y;
	vd->z += vs->z;
}
static Void njSubVector(NJS_VECTOR* vd, NJS_VECTOR* vs)
{
	vd->x -= vs->x;
	vd->y -= vs->y;
	vd->z -= vs->z;
}

#pragma endregion

#pragma region njMotion
//***** low level functions *****//

static Void njSetCurMotionInfoSlot(Int Slot)
{
	_nj_motinfo_ptr_ = &_nj_motion_info_[Slot];
}

static Void njSetCurShapeInfoSlot(Int Slot)
{
	_nj_shapeinfo_ptr_ = &_nj_shape_info_[Slot];
}


static Void njStartMotionEx(const NJS_MOTION* motion, Float frame)
{
	Int fptr = 0x0042C240;

	__asm
	{
		push[frame]
		mov ecx, [motion]
		call fptr
	}
}

static Void njStartMotionObjEx(const NJS_MOTION* motion, Float frame)
{
	Int fptr = 0x007819A0;

	__asm
	{
		push[frame]
		mov ecx, [motion]
		call fptr
	}
}

static Void njStartMotionObj(const NJS_MOTION* motion, Float frame)
{
	njSetCurMotionInfoSlot(0);
	njStartMotionObjEx(motion, frame);
}

static Void njStartMotionLink(const NJS_MOTION_LINK* motion_link, Float rate)
{
	njSetCurMotionInfoSlot(1);
	njStartMotionObjEx(motion_link->motion[1], motion_link->frame[1]);
	njSetCurMotionInfoSlot(0);
	njStartMotionObjEx(motion_link->motion[0], motion_link->frame[0]);

	_nj_motionlink_info_ = rate;
}

static Void njStartShape(const NJS_MOTION* shape, Float frame)
{
	Int fptr = 0x0077EAC0;

	__asm
	{
		push[frame]
		mov ecx, [shape]
		call fptr
	}
}


FunctionPointer(Void, njPushPopMotion, (NJS_CNK_OBJECT* object), 0x00782420);
FunctionPointer(Void, njPushPopMotionLink, (NJS_CNK_OBJECT* object), 0x00782380);

FunctionPointer(Void, njPushPopShape, (NJS_CNK_OBJECT* object, Bool byteswap), 0x00784890);
FunctionPointer(Void, njPushPopShapeLink, (NJS_CNK_OBJECT* object, Bool byteswap), 0x00784E70);

FunctionPointer(Void, gjPushPopMotion, (GJS_OBJECT* object), 0x00780920);
FunctionPointer(Void, gjPushPopMotionLink, (GJS_OBJECT* object), 0x007A4A20);


//***** callback *****//

static Void njSetMotionCallBack(Void(*func)(NJS_CNK_OBJECT* obj))
{
	Int fptr = 0x00780710;

	__asm
	{
		mov eax, [func]
		call fptr
	}
}

static Void gjSetMotionCallBack(Void(*func)(GJS_OBJECT* obj))
{
	_gj_motion_callback_ = func;
}


//***** draw motion *****//

static Void njDrawMotion(NJS_CNK_OBJECT* object, const NJS_MOTION* motion, Float frame)
{
	Int fptr = 0x00780870;

	__asm
	{
		push[frame]
		mov ecx, [motion]
		push[object]
		call fptr
	}
}

static Void gjDrawMotion(const GJS_OBJECT* object, const NJS_MOTION* motion, Float frame)
{
	Int fptr = 0x007808B0;

	__asm
	{
		push[frame]
		mov ecx, [motion]
		push[object]
		call fptr
	}
}

static Void njDrawMotionLink(const NJS_CNK_OBJECT* object, const NJS_MOTION_LINK* motion_link, Float rate, Sint32(__cdecl* pDrawFunc)(NJS_CNK_MODEL* model))
{
	Int fptr = 0x00782320;

	__asm
	{
		push[pDrawFunc]
		push[rate]
		mov esi, [motion_link]
		push[object]
		call fptr
	}
}

static Void gjDrawMotionLink(const GJS_OBJECT* object, const NJS_MOTION_LINK* motion_link, Float rate)
{
	Int fptr = 0x007A4990;

	__asm
	{
		push[rate]
		mov eax, [motion_link]
		push[object]
		call fptr
	}
}

static Void njDrawShapeMotion(const NJS_CNK_OBJECT* object, const NJS_MOTION* motion, const NJS_MOTION* shape, Float frame, Sint32(*pDrawFunc)(NJS_CNK_MODEL* cnkmodel), Bool byteswap)
{
	Int fptr = 0x00784815;

	__asm
	{
		push[byteswap]
		push[pDrawFunc]
		push[frame]
		mov esi, [shape]
		mov ecx, [motion]
		mov edi, [object]
		call fptr
	}
}


//***** camera motion *****//

static Void njCameraMotion(const NJS_CAMERA* camera, const NJS_MOTION* motion, Float frame)
{
	Int fptr = 0x007817F0;

	__asm
	{
		push[frame]
		push[motion]
		mov eax, [camera]
		call fptr
	}
}

static Void njGetCameraMotion(const NJS_CAMERA* camera, const NJS_MOTION* motion, NJS_CMOTION_DATA* data, Float frame)
{
	Int fptr = 0x007816B0;

	__asm
	{
		push[frame]
		push[motion]
		mov eax, [data]
		mov edi, [camera]
		call fptr
	}
}

static Void njCameraAction(const NJS_CACTION* caction, Float frame)
{
	njCameraMotion(caction->camera, caction->motion, frame);
}

static Void njGetCameraAction(const NJS_CACTION* caction, NJS_CMOTION_DATA* data, Float frame)
{
	njGetCameraMotion(caction->camera, caction->motion, data, frame);
}

#pragma endregion

#pragma region njTexture

/* Set the current texture list.
@param texlist	: texture list
*/
FastcallFunctionPointer(Sint32, njSetTexture, (NJS_TEXLIST* texlist), 0x0042ED20);

/* Set the current texture number.
@param n		: texture index
*/
FastcallFunctionPointer(Sint32, njSetTextureNum, (Uint32 n), 0x0042ED30);

/* Unload the textures loaded in a texture list.
@param texlist	: texture list
*/
FunctionPointer(Sint32, njReleaseTexture, (NJS_TEXLIST* texlist), 0x0077F9F0);

/* Load textures to a texture list.
@param texlist	: texture list
*/
FunctionPointer(Sint32, njLoadTexture, (NJS_TEXLIST* texlist), 0x0042FD10);

#pragma endregion

#pragma region njChunk

/* Draw a Chunk object to the screen.
@param object	: chunk object
*/
FunctionPointer(Void, njCnkDrawObject, (NJS_CNK_OBJECT* object), 0x0042E730);

/* Draw a Chunk model to the screen.
@param model	: chunk model
*/
FunctionPointer(Void, njCnkDrawModel, (NJS_CNK_MODEL* model), 0x0042E660);

#pragma endregion

#pragma region njEffect

static Void njEnableFog()
{
	_nj_fog_enable_ = TRUE;
}

static Void njDisableFog()
{
	_nj_fog_enable_ = FALSE;
}

VoidFunc(gjSetFog, 0x42A870); //Toggles fog on/off based on FogEnabled bool value

#pragma endregion

#pragma region njDraw

static Void njDrawTexture3DExStart(Int trans)
{
	GX_LoadPosMtxImm(_nj_current_matrix_ptr_, 0);
	SetShaders(1);
	if (trans)
	{
		static const void* const fp1 = (void*)0x004293B0;
		static const void* const fp2 = (void*)0x004292E0;

		__asm
		{
			call fp1
			call fp2
		}
	}
	else
	{
		static const void* const fp1 = (void*)0x00429170;

		__asm
		{
			call fp1
		}
	}
}

static Void njDrawTexture3DExSetData(NJS_TEXTURE_VTX* p, Int count)
{
	Int fptr = 0x00781370;

	__asm
	{
		mov ecx, [count]
		mov eax, [p]
		call fptr
	}
}

static Void njDrawTexture3DEx(NJS_TEXTURE_VTX* polygon, Int count, Int trans)
{
	njDrawTexture3DExStart(trans);
	njDrawTexture3DExSetData(polygon, count);
}

static Void njDrawTextureEx(NJS_TEXTURE_VTX* polygon, Int trans)
{
	Int fptr = 0x0077F6B0;

	__asm
	{
		push[trans]
		mov eax, [polygon]

		call fptr

		add esp, 4
	}
}

static Void njDrawSprite2D(NJS_SPRITE* _sp, Int n, Float pri, Uint32 attr)
{
	Int fptr = 0x0077D0B0;

	__asm
	{
		push[attr]
		push[pri]
		mov eax, [n]
		push[_sp]
		call fptr
		add esp, 4
	}
}

static Void njDrawSprite2DAlphaSorting(NJS_SPRITE* _sp, Int n, Float pri, Uint32 attr)
{
	Int fptr = 0x0066EF40;

	__asm
	{
		push[attr]
		push[pri]
		mov eax, [n]
		mov ebx, [_sp]
		call fptr
		add esp, 8
	}
}

static Void njDrawSprite3D(NJS_SPRITE* _sp, Int n, Uint32 attr)
{
	Int fptr = 0x0077D690;

	__asm
	{
		push[attr]
		mov eax, [n]
		push[_sp]
		call fptr
		add esp, 8
	}
}

#pragma endregion

#pragma region gjDraw

/* Draw a Gamecube Ninja object to the screen.
@param object	: ginja object
*/
FunctionPointer(Void, gjDrawObject, (GJS_OBJECT* object), 0x0042B530);

/* Draw a Gamecube Ninja model to the screen.
@param model	: ginja model
*/
static Void gjDrawModel(GJS_MODEL* model)
{
	Int fptr = 0x0042B5A0;

	__asm
	{
		mov ebx, [model]
		call fptr
	}
}

#pragma endregion

#pragma region njMath

FastcallFunctionPointer(Float, njSin, (Angle angle), 0x42AAB0);
FastcallFunctionPointer(Float, njCos, (Angle angle), 0x42AC30);
#pragma endregion

#pragma region njSystem

/* Set color blending parameters
@param target		:	color channel (NJD_SOURCE_COLOR or NJD_DESTINATION_COLOR)
@param mode			:	blending mode (NJD_COLOR_BLENDING)
*/
static Void njColorBlendingMode(Int target, Int mode)
{
	Int fptr = 0x00426420;

	_asm
	{
		push[mode]
		mov eax, [target]
		call fptr
		add esp, 4
	}
}

static Void njSetScreen(NJS_SCREEN* s)
{
	Int fptr = 0x0077E980;

	__asm
	{
		mov eax, [s]

		call fptr
	}
}

#pragma endregion

#pragma region Shinobi

#pragma region sg_maloc

static Void* _syMalloc(Uint32 nbbytes, const char* dbg_file, int dbg_line)
{
	Int fptr = 0x0077DF20;

	Void* result;
	__asm
	{
		mov eax, [dbg_line]
		mov ecx, [dbg_file]
		mov edx, [nbbytes]

		call fptr

		mov result, edx
	}
	return result;
}

static Void* _syCalloc(Uint32 nbbytes, Uint32 nbobj, const char* dbg_file, int dbg_line)
{
	Int fptr = 0x0077DF40;

	Void* result;
	__asm
	{
		mov eax, [dbg_line]
		mov ecx, [dbg_file]
		mov edx, [nbobj]
		push[nbbytes]

		call fptr

		add esp, 4
		mov result, eax
	}
	return result;
}

FunctionPointer(Void, SOCRealloc, (Void* ap, Uint32 nbbytes), 0x0077DFE0);

static Void _syRealloc(Void* ap, Uint32 nbbytes)
{
	SOCRealloc(ap, nbbytes);
}

static Void _syFree(Void* ap, const char* dbg_file, int dbg_line)
{
	Int fptr = 0x0077DF80;

	__asm
	{
		mov ecx, [dbg_line]
		mov edx, [dbg_file]
		mov eax, [ap]

		call fptr
	}
}

/*	Allocates data to memory.
@param nbbytes		:	number of bytes to allocate
*/
#define syMalloc(nbbytes)           _syMalloc((nbbytes), __FILE__, __LINE__)

/*	Allocates an array of data to memory.
@param nbbytes		:	number of bytes per object
@param nbobj		:	number of objects
*/
#define syCalloc(nbbytes, nbobj)    _syCalloc((nbbytes), (nbobj), __FILE__, __LINE__)

#define syRealloc(ap, nbbytes)		_syRealloc((ap), (nbbytes))

/*	Deallocates data from memory.
@param ap			:	pointer to data
*/
#define syFree(ap)                  _syFree((ap), __FILE__, __LINE__)

#pragma endregion

#pragma endregion

#pragma endregion

#pragma region Game Functions

VoidFunc(GetInputData, 0x00441BA0);
VoidFunc(GetInputData_B, 0x00441D50);

#pragma region c_colli

static Void CCL_Init(task* tp, CCL_INFO* info, Sint32 nbInfo, Uint32 id)
{
	Int fptr = 0x0047E520;

	__asm
	{
		push id
		push[nbInfo]
		push[info]
		mov eax, [tp]
		call fptr
		add esp, 12
	}
}

static Void CCL_Enable(task* tp, Sint32 info_num)
{
	Int fptr = 0x00486CD0;

	__asm
	{
		mov ecx, [info_num]
		mov eax, [tp]
		call fptr
	}
}

static Void CCL_Disable(task* tp, Sint32 info_num)
{
	Int fptr = 0x00486D00;

	__asm
	{
		mov ecx, [info_num]
		mov eax, [tp]
		call fptr
	}
}

static Void CCL_InitShare(task* tp, CCL_INFO* info, Sint32 nbInfo, Uint8 id)
{
	Int fptr = 0x0047E620;

	__asm
	{
		mov bl, id
		push[nbInfo]
		push[info]
		mov edi, [tp]
		call fptr
		add esp, 8
	}
}

static Void CCL_Entry(task* tp)
{
	Int fptr = 0x0047E750;

	__asm
	{
		mov esi, [tp]
		call fptr
	}
}

static Void CCL_ClearInfo(task* tp)
{
	Int fptr = 0x0047E6C0;

	__asm
	{
		mov eax, [tp]
		call fptr
	}
}


static Int CCL_GetNextSearchNum(task* tp, CCL_HIT_INFO* (*func_addr) (task* tp))
{
	Int fptr = 0x00486060;

	Int result;
	__asm
	{
		mov ecx, [func_addr]
		mov eax, [tp]

		call fptr

		mov result, eax
	}
	return result;
}

static Bool CCL_CheckColliRange(task* tp1, task* tp2)
{
	Int fptr = 0x00486240;

	Bool result;
	__asm
	{
		mov edx, [tp2]
		mov eax, [tp1]

		call fptr

		mov result, eax
	}
	return result;
}

static Void CCL_CalcRange(task* tp)
{
	Int fptr = 0x00486240;

	__asm
	{
		mov eax, [tp]

		call fptr
	}
}

static Void ConvertPositionGlobalToLocal(NJS_POINT3* center1, NJS_POINT3* center2, Angle angy, NJS_POINT3* v)
{
	Int fptr = 0x00481290;

	__asm
	{
		push[v]
		mov edi, [angy]
		mov eax, [center2]
		mov ecx, [center1]

		call fptr
	}
}

static Void ConvertPositionGlobalToLocal(NJS_POINT3* center1, NJS_POINT3* center2, Angle angy)
{
	Int fptr = 0x00481330;

	__asm
	{
		push[angy]
		push[center2]
		mov edi, [center1]

		call fptr
	}
}

static Void RegisterCollisionEntry(Uint32 attr, task* tp, NJS_OBJECT* object)
{
	Int fptr = 0x0047D6B0;

	__asm
	{
		mov esi, [object]
		mov edx, [tp]
		mov eax, [attr]

		call fptr
	}
}

static Void WithdrawCollisionEntry(task* tp, NJS_OBJECT* object)
{
	Int fptr = 0x0047D760;

	__asm
	{
		mov ebx, [object]
		mov edi, [tp]

		call fptr
	}
}

FunctionPointer(CCL_HIT_INFO*, CCL_IsHitKindEx, (task* tp, Uint8 kind), 0x00486760);

static task* CCL_IsHitPlayer(task* tp)
{
	Int fptr = 0x00486500;

	task* result;
	__asm
	{
		mov eax, [tp]

		call fptr

		mov result, eax
	}
	return result;
}
FunctionPointer(CCL_HIT_INFO*, CCL_IsHitPlayerEx, (task* tp), 0x00486520);

static task* CCL_IsHitBullet(task* tp)
{
	Int fptr = 0x00486590;

	task* result;
	__asm
	{
		mov eax, [tp]

		call fptr

		mov result, eax
	}
	return result;
}
FunctionPointer(CCL_HIT_INFO*, CCL_IsHitBulletEx, (task* tp), 0x004865B0);

static task* CCL_IsHitEnemy(task* tp)
{
	Int fptr = 0x00486620;

	task* result;
	__asm
	{
		mov eax, [tp]

		call fptr

		mov result, eax
	}
	return result;
}
FunctionPointer(CCL_HIT_INFO*, CCL_IsHitEnemyEx, (task* tp), 0x00486640);

static task* CCL_IsHitObject(task* tp)
{
	Int fptr = 0x004866C0;

	task* result;
	__asm
	{
		mov eax, [tp]

		call fptr

		mov result, eax
	}
	return result;
}
FunctionPointer(CCL_HIT_INFO*, CCL_IsHitObjectEx, (task* tp), 0x004866E0);

FastcallFunctionPointer(Void, CCL_CheckHoming, (taskwk* twp1, taskwk* twp2, Float dist2), 0x0047E960);

VoidFunc(CCL_Analyze, 0x00486190);

#pragma endregion

static Void SetCurrentLevel(Sint16 stageNumber)
{
	Int fptr = 0x0043D8A0;
	__asm
	{
		mov ax, stageNumber
		call fptr
	}
}

static Void SetSeqCtrl(Int seqNum, Int secNum)
{
	Int fptr = 0x0067E710;

	__asm
	{
		mov eax, [secNum]
		mov ecx, [seqNum]
		call fptr
	}
}

static Void InitSeqSection(SEQ_SECTION* seq)
{
	Int fptr = 0x004589D0;

	__asm
	{
		mov edx, [seq]
		call fptr
	}
}

VoidFunc(InitStageModule, 0x00454520);

#pragma region advertise

static Void advShare_DrawSprite(Int n, NJS_POINT3* pos, Float scl)
{
	Int fptr = 0x00674CD0;

	__asm
	{
		push[scl]
		push[n]
		mov edi, [pos]
		call fptr
		add esp, 8
	}
}

static Void stageMap_DrawSprite(Int n, Float scl, NJS_POINT3* pos, Uint32 attr)
{
	Int fptr = 0x00675C90;

	__asm
	{
		mov ecx, [attr]
		push[scl]
		push[n]
		mov eax, [pos]
		call fptr
		add esp, 8
	}
}

static Void stageMap_DrawSpriteScl(Int n, NJS_POINT3* scl, NJS_POINT3* pos, Uint32 attr)
{
	Int fptr = 0x00675CF0;

	__asm
	{
		push[attr]
		mov ecx, [scl]
		push[n]
		mov eax, [pos]
		call fptr
		add esp, 8
	}
}

FunctionPointer(Void, storyMain_DrawSprite, (Int n, Float scl, NJS_POINT3* pos, Uint32 attr), 0x0067B930);
VoidFunc(storyMain_Hide, 0x00670A30);

VoidFunc(BackupMenuData, 0x00673AE0);
VoidFunc(RestoreMenuData, 0x00673840);

FunctionPointer(Void, CreateEfMsgWind0, (Int mode, const char* text, Int timer, Int language, task* tp, Int textType), 0x006B7580);
FunctionPointer(task*, DrawSubtitles, (Int mode, const char* text, Int duration, Int language), 0x006B6E20);

static Void AdvaPlaySerif(Int voice)
{
	Int fptr = 0x00798500;

	__asm
	{
		mov eax, [voice]

		call fptr
	}
}

VoidFunc(SetAdvertiseMenuTasks, 0x00666600);

VoidFunc(SetAlphaTitleTask, 0x00670140);
VoidFunc(SetMainMenuTask, 0x0067E230);
VoidFunc(SetStageMapTask, 0x006779A0);
VoidFunc(SetScreenEffectTask, 0x00668400);
VoidFunc(SetStoryMainTask, 0x0067C9F0);
VoidFunc(SetTwoPVSTask, 0x0067A280);
VoidFunc(SetNewMenuTask, 0x00669910);
VoidFunc(SetArasujiTask, 0x00678A30);
VoidFunc(SetFadeManagerTask, 0x00681530);
VoidFunc(SetOptionsTask, 0x0066D560);
VoidFunc(SetTvSettingTask, 0x0068A520);
VoidFunc(SetSoundTestTask, 0x0067B5F0);
VoidFunc(SetAdvShareDataTask, 0x006752C0);
VoidFunc(SetFileSelectTask, 0x006841C0);
VoidFunc(SetKartRaceTask, 0x0068C3A0);
VoidFunc(SetDownloadTask, 0x00681CB0);
VoidFunc(SetBossAttackTask, 0x00681A90);
VoidFunc(SetTutorialTask, 0x0067D8C0);
VoidFunc(SetEmblemResultTask, 0x00686430);
VoidFunc(SetBattleATask, 0x00680E20);
VoidFunc(SetBattleBTask, 0x006889F0);
VoidFunc(SetTGSTitleTask, 0x00675AF0);

FunctionPointer(Int, ExecMenuControl, (), 0x00666270);

FunctionPointer(Int, AlphaTitleMenuControl, (), 0x00671BA0);
FunctionPointer(Int, NewMenuMenuControl, (), 0x00664EC0);
FunctionPointer(Int, StoryMainMenuControl, (), 0x00670A90);
FunctionPointer(Int, StageMapMenuControl, (), 0x00672760);
FunctionPointer(Int, TwoPVSMenuControl, (), 0x00671120);
FunctionPointer(Int, ArasujiMenuControl, (), 0x0067E460);
FunctionPointer(Int, OptionsMenuControl, (), 0x0066D970);
FunctionPointer(Int, TvSettingMenuControl, (), 0x0068CED0);
FunctionPointer(Int, SoundTestMenuControl, (), 0x00674550);
FunctionPointer(Int, FileSelectMenuControl, (), 0x00688C60);
FunctionPointer(Int, KartRaceMenuControl, (), 0x00672C60);
FunctionPointer(Int, DownloadMenuControl, (), 0x0068C760);
FunctionPointer(Int, BossAttackMenuControl, (), 0x00674A70);
FunctionPointer(Int, TutorialMenuControl, (), 0x00673E70);
FunctionPointer(Int, EmblemResultMenuControl, (), 0x00671FC0);
FunctionPointer(Int, BattleMenuControl, (), 0x0066A1A0);
FunctionPointer(Int, TGSTitleMenuControl, (), 0x00678EB0);

static Int stageMapCheckDirection(Int direction)
{
	Int fptr = 0x00677BF0;

	Int result;
	__asm
	{
		mov eax, direction

		call fptr

		mov result, eax
	}
	return result;
}


VoidFunc(InitNewMenu, 0x00664B60);

static Void GoBackToNewMenu(Int mode)
{
	Int fptr = 0x00664DC0;

	__asm
	{
		mov eax, mode

		call fptr
	}
}

static Void sub_66F160(Void* imgptr, float a1, float a2, float a3, float a4, float a5, float a6, float a7, float a8, float a9, int color)
{
	Int fptr = 0x0066F160;

	__asm
	{
		push[color]
		push[a9]
		push[a8]
		push[a7]
		push[a6]
		push[a5]
		push[a4]
		push[a3]
		push[a2]
		push[a1]
		mov edx, [imgptr]

		call fptr

		add esp, 40
	}
}


#pragma endregion

#pragma region stagename

FunctionPointer(Bool, CreateStageName, (), 0x004728B0);
TaskFunc(StageNameDisplayExecutor, 0x004724C0);
TaskFunc(StageNameDisplayDestructor, 0x00472420);

TaskFunc(StageNameDisplayKazari0Executor, 0x00471DC0);
TaskFunc(StageNameDisplayKazari1Executor, 0x00471F60);
TaskFunc(StageNameDisplayMizuhikiExecutor, 0x00471320);
TaskFunc(StageNameDisplayTatemoji0Executor, 0x00471A60);
TaskFunc(StageNameDisplayTatemoji1Executor, 0x00471690);
TaskFunc(StageNameDisplayMissionExecutor, 0x00472190);

VoidFunc(SetMissionMessageDisplayerTask, 0x00496BF0);

#pragma endregion

#pragma region task

/* Create a task.
@param im		: Workers to include (Ex: IM_TASKWK | IM_MOTIONWK)
@param level	: Task level (Ex: LEV_0)
@param exec		: Task exec function
@param name		: Task name
*/
static task* _CreateElementalTask(Uint8 im, Sint32 level, void (*exec)(task*), const char* name)
{
	Int fptr = 0x0046F610;

	task* result;
	__asm
	{
		movzx eax, [im]
		push eax
		mov edi, [exec]
		mov eax, [name]
		mov ecx, [level]
		call fptr
		add esp, 4
		mov result, eax
	}
	return result;
}

/* Create a task.
@param im		: Workers to include (Ex: IM_TASKWK | IM_MOTIONWK)
@param level	: Task level (Ex: LEV_0)
@param exec		: Task exec function
*/
#define CreateElementalTask(im, level, exec)	_CreateElementalTask(im, level, exec, #exec)

/* Create a task.
@param im		: Workers to include (Ex: IM_TASKWK | IM_MOTIONWK)
@param exec		: Task exec function
@param ptp		: Parent task pointer
*/
FunctionPointer(task*, CreateChildTask, (Uint16 im, void (*exec)(task*), task* ptp), 0x00470C00);

FunctionPointer(Void, ExecTask, (Sint32 level), 0x0046F8C0);

TaskFunc(DestroyTask, 0x0046F720);

#pragma endregion

#pragma region texture

static Void texLoadPvmTable(TEX_PVMTABLE* pack)
{
	Int fptr = 0x0044C2D0;

	__asm
	{
		mov eax, [pack]
		call fptr
	}
}

/* Load textures from a PVM/PAK file
@param fname	: archive filename
@param texlist	: texlist
*/
FastcallFunctionPointer(Void, texLoadTexturePvmFile, (const char* fname, NJS_TEXLIST* texlist), 0x0044C350);
static Void texLoadPvmList(TEX_PVMTABLE* pvmTbl, TEX_TLSTABLE* tlsTbl)
{
	Int fptr = 0x0044C7B0;

	__asm
	{
		push[tlsTbl]
		mov eax, [pvmTbl]
		call fptr
		add esp, 4
	}
}
static Void texFreePvmList(TEX_PVMTABLE* pvmTbl, TEX_TLSTABLE* tlsTbl)
{
	Int fptr = 0x0044C810;

	__asm
	{
		mov eax, [tlsTbl]
		mov ecx, [pvmTbl]
		call fptr
	}
}
FastcallFunctionPointer(NJS_TEXLIST*, texLoadTexturePvmFileMalloc, (const char* fname), 0x0044C510);

VoidFunc(LoadWaterSplashTextures, 0x006EDE40);

#pragma endregion

#pragma region ef_message

static Void sub_6B5A60(MSGC* msg, Uint32 color, Float x1, Float y1, Float x2, Float y2)
{
	Int fptr = 0x006B5A60;

	__asm
	{
		push[y2]
		push[x2]
		push[y1]
		push[x1]
		mov edx, [color]
		mov eax, [msg]

		call fptr

		add esp, 16
	}
}

FunctionPointer(MSGC*, GetEffMSGC, (const char* string, Int language, Sint16 sizX, Sint16 sizY), 0x006B7F40);

TaskFunc(keepMessage, 0x00666C80);
TaskFunc(keepMessageFree, 0x00666C10);

#pragma endregion

#pragma region misc

/* Enable Control3D flags in rendering.
@param flag	: flags to enable (Ex: NJD_CONTROL_3D_TRANS_MODIFIER | NJD_CONTROL_3D_SHADOW)
*/
static Void OnControl3D(Uint32 flag)
{
	Int fptr = 0x00446D20;

	__asm
	{
		mov eax, [flag]
		call fptr
	}
}

/* Disable Control3D flags in rendering.
@param flag	: flags to disable (Ex: NJD_CONTROL_3D_TRANS_MODIFIER | NJD_CONTROL_3D_SHADOW)
*/
static Void OffControl3D(Uint32 flag)
{
	Int fptr = 0x00446D30;

	__asm
	{
		mov eax, [flag]
		call fptr
	}
}

VoidFunc(SaveControl3D, 0x446D00);
VoidFunc(LoadControl3D, 0x446D10);


static Void OnConstantAttr(Uint32 flg_and, Uint32 flg_or)
{
	Int fptr = 0x00446CF0;

	__asm
	{
		mov ecx, [flg_or]
		mov eax, [flg_and]
		call fptr
	}
}

static Void OffConstantAttr(Uint32 flg_and, Uint32 flg_or)
{
	_nj_constant_attr_and_ &= ~flg_and;
	_nj_constant_attr_or_ &= ~flg_or;
}

VoidFunc(SaveConstantAttr, 0x446CB0);
VoidFunc(LoadConstantAttr, 0x446CD0);

VoidFunc(ResetMaterial, 0x433D40);
FunctionPointer(Void, SetConstantMaterial, (Float a, Float r, Float g, Float b), 0x0044B2E0);
FunctionPointer(Void, SetConstantAlpha, (Float alpha), 0x00433D00);

/* Create Reform data for an object (Used for Sonic's quills, Rouge's chest, etc)
@param object	: base object
*/
FunctionPointer(reformwk*, CreateReform, (NJS_CNK_OBJECT* object), 0x00447580);

/* Unload Reform data
@param rwp	: reform data
*/
static Void FreeReform(reformwk* rwp)
{
	Int fptr = 0x00447910;

	__asm
	{
		mov esi, [rwp]
		call fptr
	}
}

/* Execute Reform data
@param rwp	: reform data
*/
static Void ReformExec(reformwk* rwp)
{
	Int fptr = 0x004479E0;

	__asm
	{
		mov eax, [rwp]
		call fptr
	}
}


static Bool TweenFloat(Float* pointer, Float target, Float rate)
{
	void* const jmpaddr = (void*)0x00799120;

	Bool result;
	__asm
	{
		push[rate]
		push[target]
		mov ecx, [pointer]
		call jmpaddr
		add esp, 8
		mov result, eax
	}
	return result;
}

FunctionPointer(Float, AdjustFloat, (Float f0, Float f1, Float df), 0x00447520);

static Angle AdjustAngle(Angle a0, Angle a1, Angle da)
{
	Int fptr = 0x00446960;

	Angle result;
	__asm
	{
		mov ecx, da
		mov edx, a1
		mov eax, a0

		call fptr
	}
	return result;
}

static Void DrawSuccess(successinfo* success)
{
	Int fptr = 0x0067EB00;

	__asm
	{
		mov esi, success

		call fptr
	}
}

static Void AdjustButtonScrollList(OptionListParam* param)
{
	Int fptr = 0x0067E760;

	__asm
	{
		mov eax, param

		call fptr
	}
}


static Void advShare_DrawTime(NJS_POINT3* pos, GM_TIME* time, Float scl)
{
	Int fptr = 0x00674F70;

	__asm
	{
		push[scl]
		mov esi, time
		mov eax, pos

		call fptr

		add esp, 4
	}
}


#pragma endregion

#pragma region event

VoidFunc(InitEvent, 0x005FB980);
VoidFunc(FreeEvent, 0x005FBDA0);
VoidFunc(ExecEvent, 0x005FB270);

FunctionPointer(Bool, evExecTimeCard, (), 0x005FF3C0);

#pragma endregion

#pragma region minievent

FunctionPointer(Void, miniEventLoadFiles, (Sint32 id), 0x00457070);
VoidFunc(miniEventSetUp, 0x00457210);

FunctionPointer(Int, meLoadScriptData, (EVENT_SCRIPT* script, Sint32 id), 0x00457070);

static Void miniEventLoadMsg(Sint32 evID)
{
	Int fptr = 0x004574C0;

	__asm
	{
		mov ebx, [evID]
		call fptr
	}
}

#pragma endregion

#pragma region savedata

static Int WriteSaveFile(const char* path, Void* buffer, size_t count)
{
	Int fptr = 0x00426760;

	Int result;
	__asm
	{
		push[count]
		mov edx, [buffer]
		mov ecx, [path]
		call fptr
		add esp, 4
		mov result, eax
	}
	return result;
}

static Int ReadSaveFile(const char* path, Void* buffer, size_t _size)
{
	Int fptr = 0x00426860;

	Int result;
	__asm
	{
		push[_size]
		mov edx, [buffer]
		mov ecx, [path]
		call fptr
		add esp, 4
		mov result, eax
	}
	return result;
}

#pragma endregion

#pragma region player

VoidFunc(SetPlayer, 0x0043D630);

static Void PInitialize(Sint32 num, task* tp)
{
	Int fptr = 0x004599C0;

	__asm
	{
		mov eax, [tp]
		mov ecx, [num]
		call fptr
	}
}

ThiscallFunctionPointer(Void, SetInputP, (Uint8 pno, Sint8 mode, Sint32 action), 0x0046BFF0);
static Void PSetupInput(taskwk* twp, motionwk* mwp, playerwk* pwp)
{
	Int fptr = 0x00459F30;

	__asm
	{
		push[pwp]
		mov eax, [mwp]
		mov ebx, [twp]
		call fptr
		add esp, 4
	}
}

static Void SetupPlayerPosition(Uint8 pno)
{
	Int fptr = 0x00459ED0;

	__asm
	{
		mov al, [pno]
		call fptr
	}
}

static Bool SetPlayerPosition(Int player, NJS_POINT3* pos, Sint8 frame)
{
	Int fptr = 0x0046DC70;

	Bool result;
	__asm
	{
		movzx eax, [frame]
		push eax

		mov ecx, [pos]

		mov eax, [player]

		call fptr

		mov result, eax

		add esp, 4
	}
	return result;
}

static Bool GetPlayerStageStartPosition(Sint32 pnum, NJS_POINT3* pPos, Angle3* pAng)
{
	Int fptr = 0x0043D8E0;

	Bool result;
	__asm
	{
		push[pAng]
		mov edi, [pPos]
		mov ecx, [pnum]

		call fptr

		add esp, 4

		mov result, eax
	}
	return result;
}

FunctionPointer(Void, PGetRotation, (taskwk* twp, motionwk* mwp, playerwk* pwp), 0x0045FA70);
FunctionPointer(Void, PGetRotationYAlongThePath, (taskwk* twp, motionwk* mwp, playerwk* pwp), 0x004616E0);
FunctionPointer(Void, PGetAcceleration, (taskwk* twp, motionwk* mwp, playerwk* pwp), 0x0045B610);
FunctionPointer(Void, PGetAccelerationTube, (taskwk* twp, motionwk* mwp, playerwk* pwp), 0x0045C640);
static Void PGetAccelerationStair(playerwk* pwp, taskwk* twp, motionwk* mwp)
{
	Int fptr = 0x0045D300;

	__asm
	{
		mov esi, [mwp]
		mov edi, [pwp]
		mov eax, [twp]
		call fptr
	}
}
static Void PGetSpeed(taskwk* twp, motionwk* mwp, playerwk* pwp)
{
	Int fptr = 0x00460860;

	__asm
	{
		push[mwp]
		mov ebx, [pwp]
		mov eax, [twp]
		call fptr
		add esp, 4
	}
}
static Void PGetFriction(taskwk* twp, motionwk* mwp, playerwk* pwp)
{
	Int fptr = 0x0045F4D0;

	__asm
	{
		push[mwp]
		mov eax, [pwp]
		mov ecx, [twp]
		call fptr
		add esp, 4
	}
}
static Void PGetInertia(taskwk* twp, motionwk* mwp, playerwk* pwp)
{
	Int fptr = 0x0045F840;

	__asm
	{
		mov eax, [mwp]
		mov ebx, [pwp]
		mov ecx, [twp]
		call fptr
	}
}
static Void PGetGravity(taskwk* twp, motionwk* mwp, playerwk* pwp)
{
	Int fptr = 0x0045F9E0;

	__asm
	{
		mov eax, [mwp]
		mov ebx, [pwp]
		mov ecx, [twp]
		call fptr
	}
}
static Void PGetAccelerationAir(taskwk* twp, motionwk* mwp, playerwk* pwp)
{
	Int fptr = 0x0045D770;

	__asm
	{
		push[mwp]
		mov eax, [pwp]
		mov ecx, [twp]
		call fptr
		add esp, 4
	}
}
static Void PGetAngleXZFromNormal(Float x, Float y, Float z, Angle* angx, Angle* angz)
{
	Int fptr = 0x00459260;

	__asm
	{
		mov esi, [angz]
		mov edi, [angx]
		push[z]
		push[y]
		push[x]
		call fptr
	}
}

static Void PSetPosition(taskwk* twp, motionwk* mwp, playerwk* pwp)
{
	Int fptr = 0x004616E0;

	__asm
	{
		push[pwp]
		push[mwp]
		mov eax, [twp]
		call fptr
		add esp, 8
	}
}

static Void PSetMotion(mtnwk* mp)
{
	Int fptr = 0x004692A0;

	__asm
	{
		mov esi, [mp]
		call fptr
	}
}

static Void SetVelocityP(Uint8 pno, Float x, Float y, Float z)
{
	Int fptr = 0x0046C020;

	__asm
	{
		push[z]
		push[y]
		push[x]
		mov cl, pno
		call fptr
		add esp, 12
	}
}

FunctionPointer(Bool, PPresetAccelerationAir, (taskwk* twp, motionwk* mwp, playerwk* pwp), 0x0046E630);

static Void PResetPosition(taskwk* twp, motionwk* mwp, playerwk* pwp)
{
	Int fptr = 0x00469050;

	__asm
	{
		push[mwp]
		mov ebx, [pwp]
		mov eax, [twp]
		call fptr
		add esp, 4
	}
}
static Void PResetAngle(taskwk* twp, motionwk* mwp, playerwk* pwp)
{
	Int fptr = 0x00460260;

	__asm
	{
		mov ebx, [pwp]
		mov edi, [mwp]
		mov eax, [twp]
		call fptr
	}
}

FunctionPointer(Void, PSSGCollision, (taskwk* twp, motionwk* mwp, playerwk* pwp), 0x00461F10);

static Void PConvertVector_P2G(taskwk* twp, NJS_VECTOR* vp)
{
	Int fptr = 0x00468E70;

	__asm
	{
		mov esi, [vp]
		mov edi, [twp]
		call fptr
	}
}
static Void PConvertVector_G2P(taskwk* twp, NJS_VECTOR* vp)
{
	Int fptr = 0x00468DF0;

	__asm
	{
		mov esi, [vp]
		mov edi, [twp]
		call fptr
	}
}

static Void PConvertVector_G2N(NJS_VECTOR* np, NJS_VECTOR* vp, Angle angy)
{
	Int fptr = 0x00468EF0;

	__asm
	{
		push[vp]
		mov ecx, [angy]
		mov eax, [np]
		call fptr
		add esp, 4
	}
}
static Void PConvertVector_N2G(NJS_VECTOR* np, NJS_VECTOR* vp, Angle angy)
{
	Int fptr = 0x00468FA0;

	__asm
	{
		push[angy]
		push[vp]
		mov eax, [np]
		call fptr
		add esp, 8
	}
}

static Void LoadKillPlaneList(PL_KILLCOLLI* pKill)
{
	Int fptr = 0x0046B090;

	__asm
	{
		mov ebx, [pKill]
		call fptr
	}
}

static Void PAddScore(Sint32 score)
{
	Int fptr = 0x0046B090;

	__asm
	{
		mov eax, [score]
		call fptr
	}
}
static Void PAddRing(Sint8 pnum, Sint16 rings)
{
	Int fptr = 0x0044CE10;

	__asm
	{
		mov dx, rings
		mov al, pnum
		call fptr
	}
}
static Void PAddHealth(Sint8 pnum, Float health)
{
	Int fptr = 0x0046F4C0;

	__asm
	{
		push[health]
		mov al, pnum
		call fptr
	}
}
static Void PAddLive(Sint8 pnum, Sint16 num)
{
	Int fptr = 0x44CB10;

	__asm
	{
		mov bx, num
		mov al, pnum
		call fptr
	}
}

static Int CheckCollisionP(NJS_POINT3* pos, Float d)
{
	Int fptr = 0x0046C730;

	Int result;

	__asm
	{
		push d
		mov eax, [pos]

		call fptr

		add esp, 4
	}

	return result;
}

/* Play an idle quote


*/
static Void PWaitingVoice(playerwk* pwp, Int pnum)
{
	Int fptr = 0x00477BB0;

	__asm
	{
		push pnum
		mov eax, [pwp]

		call fptr
	}
}

#pragma endregion

#pragma region adx

/* Play an ADX file
@param song	: adx filename
*/
static Void BGM_SetFile(const char* song)
{
	Int fptr = 0x00442CF0;

	__asm
	{
		mov edi, [song]
		call fptr
	}
}

/* Play an ADX file, if a mini-event is active it'll play something else
@param song	: adx filename
*/
static Void StgPlaySong(const char* song)
{
	Int fptr = 0x00443530;

	__asm
	{
		mov eax, [song]
		call fptr
	}
}

/* Restart the current ADX audio */
VoidFunc(BGM_Replay, 0x00442D90);

/* Stop the current ADX audio */
VoidFunc(BGM_Stop, 0x00442F50);

/* Play an ADX file
@param song	: adx filename
*/
static Void BGM_Play(const char* song)
{
	Int fptr = 0x00442E10;

	__asm
	{
		mov eax, [song]
		call fptr
	}
}

/* Fade out the ADX audio */
VoidFunc(BGM_FadeOut, 0x00443090);

/* Set the ADX volume
@param vol		: volume
*/
static Void BGM_Volume(Sint32 vol)
{
	Int fptr = 0x00443030;

	__asm
	{
		mov eax, [vol]
		call fptr
	}
}

/* Play an ADX file once
@param song		: adx filename
*/
static Void Jingle_Play(const char* song)
{
	Int fptr = 0x00443480;

	__asm
	{
		mov ebx, [song]
		call fptr
	}
}

/* Stop the current jingle */
VoidFunc(Jingle_Stop, 0x004432D0);

/* Play an ADX file
@param song		: adx filename
*/
static Void ADXPlay(const char* song)
{
	Int fptr = 0x00442EF0;

	__asm
	{
		mov edi, [song]
		call fptr
	}
}

/* Play a sound entry from "event_adx.afs"
@param pri		: serif priority
@param num		: entry index
*/
static Sint32 Serif_PlayPri(Sint32 pri, Sint32 num)
{
	Int fptr = 0x00443130;
	Sint32 result;

	__asm
	{
		push[num]
		mov edx, [pri]
		call fptr
		add esp, 4
		mov result, eax
	}

	return result;
}

/* Play a sound entry from "event_adx.afs"
@param num		: entry index
*/
static Void Serif_Play(Sint32 num)
{
	Int fptr = 0x004431A0;

	__asm
	{
		mov eax, [num]
		call fptr
	}
}

/* Stop a currently playing sound entry.
@param num		: entry index (0-2, anything beyond will crash)
*/
static Void Serif_StopNum(Sint32 num)
{
	Int fptr = 0x00443200;

	__asm
	{
		mov eax, [num]
		call fptr
	}
}

/* Stop all currently playing sound entries. */
VoidFunc(Serif_Stop, 0x004431B0);

#pragma endregion

#pragma region figure

#pragma region sonic

FunctionPointer(Void, CreateSonic, (Uint8 pnum), 0x00716E00);
FunctionPointer(Void, CreateShadow, (Uint8 pnum), 0x00717360);
FunctionPointer(Void, CreateAmy, (Uint8 pnum), 0x007170E0);
FunctionPointer(Void, CreateMetalSonic, (Uint8 pnum), 0x00717640);

FunctionPointer(Void, SonicTheHedgehog, (task* tp), 0x00717840);
FunctionPointer(Void, SonicCheckMode, (taskwk* twp, motionwk* mwp, playerwk* pwp, sonicwk* work), 0x00719920);
static Bool SonicCheckJump(taskwk* twp, playerwk* pwp, sonicwk* work)
{
	Int fptr = 0x00721C00;

	Bool result;
	__asm
	{
		push[work]
		push[pwp]
		mov eax, [twp]
		call fptr
		add esp, 8
		mov result, eax
	}
	return result;
}
static Bool SonicCheckSomersault(taskwk* twp, playerwk* pwp, sonicwk* work)
{
	Int fptr = 0x00723880;

	Bool result;
	__asm
	{
		push[pwp]
		push[twp]
		mov eax, [work]
		call fptr
		add esp, 8
		mov result, eax
	}
	return result;
}
static Bool SonicCheckBlackShield(taskwk* twp, playerwk* pwp, sonicwk* work)
{
	Int fptr = 0x00723790;

	Bool result;
	__asm
	{
		mov edi, [work]
		mov ecx, [pwp]
		mov eax, [twp]
		call fptr
		mov result, eax
	}
	return result;
}
static Bool SonicCheckBoundJump(taskwk* twp, playerwk* pwp, sonicwk* work)
{
	Int fptr = 0x00725270;

	Bool result;
	__asm
	{
		push[work]
		mov eax, [pwp]
		mov ecx, [twp]
		call fptr
		add esp, 4
		mov result, eax
	}
	return result;
}

FunctionPointer(Void, SonicDisp, (task* tp), 0x00720090);
FunctionPointer(Void, SonicDispDely, (task* tp), 0x00720B50);
FunctionPointer(Void, SonicShadow, (task* tp), 0x0071E520);
FunctionPointer(Void, SonicDest, (task* tp), 0x0071E300);
FunctionPointer(Void, ShadowSkateDisp, (task* tp), 0x00720C10);

ChunkCallbackFunc(SonicMotionCallBack, 0x0071EAA0);
ChunkCallbackFunc(ShadowMotionCallBack, 0x0071F5E0);
ChunkCallbackFunc(AmyMotionCallBack, 0x0071F040);
ChunkCallbackFunc(MetalMotionCallBack, 0x0071FBE0);

VoidFunc(LoadSonicEffectTextures, 0x00755DA0);
VoidFunc(LoadShadowEffectTextures, 0x00755DE0);
VoidFunc(LoadAmyEffectTextures, 0x00755E20);
VoidFunc(LoadMetalEffectTextures, 0x00755E60);

#pragma endregion

#pragma region son_eff

static task* CreateSonEffTask(Void(*exec)(task* tp))
{
	Int fptr = 0x00755EA0;

	task* result;
	__asm
	{
		mov edi, [exec]
		call fptr
		mov result, eax
	}
	return result;
}

FunctionPointer(Void, EffectJumpAura, (task* tp), 0x00756AA0);
FunctionPointer(Void, EffectJumpDash, (task* tp), 0x00756260);
FunctionPointer(Void, EffectDash, (task* tp), 0x00757190);
FunctionPointer(Void, EffectBounce, (task* tp), 0x00756A60);

static Void InitEffectJumpAura(task* tp)
{
	Int fptr = 0x00756AE0;

	__asm
	{
		mov edi, [tp]
		call fptr
	}
}
static Void InitEffectJumpDash(task* tp)
{
	Int fptr = 0x007566C0;

	__asm
	{
		mov edi, [tp]
		call fptr
	}
}
FunctionPointer(Void, InitEffectDash, (task* tp), 0x00757600);
static Void InitEffectSpinTrail(task* tp)
{
	Int fptr = 0x007562A0;

	__asm
	{
		mov edi, [tp]
		call fptr
	}
}

static Void SonicJumpAura(Uint8 pnum)
{
	task* tp = CreateSonEffTask(EffectJumpAura);

	if (tp)
	{
		soneffwk* soneff = (soneffwk*)tp->awp;

		soneff->pnum = pnum;
		InitEffectJumpAura(tp);
		soneff->curTex = 0;
	}
}
FunctionPointer(Void, SonicJumpDashAura, (Uint8 pnum), 0x00756930);
FunctionPointer(Void, SonicJumpDashTrail, (Uint8 pnum), 0x007577E0);
static Void SonicBounceTrail(Uint8 pnum)
{
	task* tp = CreateSonEffTask(EffectBounce);

	if (tp)
	{
		soneffwk* soneff = (soneffwk*)tp->awp;

		soneff->pnum = pnum;
		InitEffectJumpAura(tp);
	}
}
static Void SonicSpinTrail(Uint8 pnum)
{
	task* tp = CreateSonEffTask(EffectJumpDash);

	if (tp)
	{
		soneffwk* soneff = (soneffwk*)tp->awp;

		soneff->pnum = pnum;
		InitEffectSpinTrail(tp);
	}
}

#pragma endregion

#pragma region knuckles

FunctionPointer(Void, CreateKnuckles, (Uint8 pnum), 0x00728110);
FunctionPointer(Void, CreateRouge, (Uint8 pnum), 0x00728460);
FunctionPointer(Void, CreateTical, (Uint8 pnum), 0x007288B0);
FunctionPointer(Void, CreateChaos, (Uint8 pnum), 0x00728B60);

ChunkCallbackFunc(KnucklesMotionCallBack, 0x0072EAA0);
ChunkCallbackFunc(RougeMotionCallBack, 0x007304D0);
ChunkCallbackFunc(TicalMotionCallBack, 0x0072F690);
ChunkCallbackFunc(ChaosMotionCallBack, 0x007315E0);

VoidFunc(CreateSearchEmeraldsGameManager, 0x0073AA70);

#pragma endregion

#pragma region walker

FunctionPointer(Void, CreateTailsWalker, (Uint8 pnum), 0x00740EB0);
FunctionPointer(Void, CreateEggWalker, (Uint8 pnum), 0x00740C50);
FunctionPointer(Void, CreateChaoWalker, (Uint8 pnum), 0x00741110);
FunctionPointer(Void, CreateDarkWalker, (Uint8 pnum), 0x007412F0);

ChunkCallbackFunc(TailsWalkerMotionCallBack, 0x00747940);
ChunkCallbackFunc(EggwalkerMotionCallBack, 0x00744020);
ChunkCallbackFunc(ChaoWalkerMotionCallBack, 0x00745CC0);
ChunkCallbackFunc(DarkWalkerMotionCallBack, 0x00746B00);

#pragma endregion

#pragma region miles

static Void CreateMiles(Uint8 pnum)
{
	Int fptr = 0x0074CF00;

	__asm
	{
		mov al, pnum

		call fptr
	}
}

ChunkCallbackFunc(MilesMotionCallBack, 0x00750320);

#pragma endregion

#pragma region eggman

static Void CreateEggman(Uint8 pnum)
{
	Int fptr = 0x0073C220;

	__asm
	{
		mov al, pnum

		call fptr
	}
}

ChunkCallbackFunc(EggmanMotionCallBack, 0x0073EAD0);

#pragma endregion

#pragma endregion

#pragma region playersub

static Void CreateHeadTracking(Sint32 pnum, head_tracking* tracking)
{
	Int fptr = 0x00476530;

	__asm
	{
		mov edi, [tracking]
		mov ebx, [pnum]
		call fptr
	}
}

FunctionPointer(Void, SE_ModeLoop, (Uint32 tone, Uint32 pno, Sint16 mode), 0x00476F70);

FunctionPointer(Void, CreatePlayerAfterimage, (NJS_CNK_OBJECT* object, NJS_MOTION* motion, NJS_TEXLIST* texlist, Float frame, Uint8 pnum), 0x00476C20);

#pragma endregion

#pragma region mdlmtnld

/* Load a model pack file

@param filename	:	name of the archive (ex: SONICMDL.PRS)
*/
static MML_MODELTABLE* LoadMDLFile(const char* filename)
{
	Int fptr = 0x00476530;

	MML_MODELTABLE* result;
	__asm
	{
		mov eax, [filename]
		call fptr
		mov result, eax
	}
	return result;
}
static Void FreeMDLFile(MML_MODELTABLE* pMdl)
{
	Int fptr = 0x004596D0;

	__asm
	{
		mov esi, [pMdl]
		call fptr
	}
}

/* Load a motion pack file

@param filename	:	name of the archive (ex: SONICMTN.PRS)
*/
static MML_MOTIONTABLE* LoadMTNFile(const char* filename)
{
	Int fptr = 0x00459740;

	MML_MOTIONTABLE* result;
	__asm
	{
		mov eax, [filename]
		call fptr
		mov result, eax
	}
	return result;
}
static Void FreeMTNFile(MML_MOTIONTABLE* pMtn)
{
	Int fptr = 0x00459890;

	__asm
	{
		mov esi, [pMtn]
		call fptr
	}
}

#pragma endregion

#pragma region shadow

FunctionPointer(Void, ProjectShadow2, (Uint32 flag, NJS_VECTOR* pos, NJS_MATRIX* matrix, Angle* angx, Angle* angy, Void* pStencil), 0x00495A90);
VoidFunc(UnsetShadowTex, 0x0041B1D0);

#pragma endregion

#pragma region bosslast2

#pragma region supersonic

FunctionPointer(Void, CreateSuperSonic, (Uint8 pnum), 0x0049A950);
FunctionPointer(Void, CreateSuperShadow, (Uint8 pnum), 0x0049ABB0);

#pragma endregion

#pragma endregion

#pragma region set

static Bool CheckRangeOut(task* tp)
{
	Int fptr = 0x00488C50;

	Bool result;
	__asm
	{
		mov edx, [tp]

		call fptr

		mov result, eax
	}
	return result;
}

static Bool CheckRangeOutWithR(task* tp, Float fRange)
{
	Int fptr = 0x00488C80;

	Bool result;
	__asm
	{
		push[fRange]
		mov edx, [tp]

		call fptr

		mov result, eax

		add esp, 4
	}
	return result;
}

FunctionPointer(Bool, CreateSetObject, (OBJ_ITEMTABLE* list, OBJ_EDITTABLE* file), 0x00487E40);
VoidFunc(DestroySetObject, 0x00487F00);

/* Load a SET binary file to memory.

@param pcFileNameS	:	name of the _S file.
@param pcFileNameU	:	name of the _U file.
@param objNum		:	number of objects.

@return A pointer to the loaded data.
*/
static Void* LoadSetFile(const char* pcFileNameS, const char* pcFileNameU, size_t objnum)
{
	Int fptr = 0x00488DD0;

	void* result;
	__asm
	{
		mov eax, [objnum]
		push[pcFileNameU]
		mov ecx, [pcFileNameS]
		call fptr
		add esp, 4
		mov result, eax
	}
	return result;
}

/* Load a SET binary file to memory.

@param pcFileName	:	name of the file group. inputting no name will automatically read the file corresponding to the current stage
@param objNum		:	number of objects.

@return A pointer to the loaded data.
*/
ThiscallFunctionPointer(Void*, LoadSetFileEx, (const char* pcFileName, size_t objnum), 0x00488F60);

#pragma endregion

#pragma region sound

//***** play sound *****//

/* Play a sound effect once

@param tone		:	sound effect number
@param id		:	sound source id
@param volofs	:	volume offset
*/
static Sint8 SE_Call(Sint32 tone, const Void* id, Sint32 pri, Sint32 volofs)
{
	Int fptr = 0x00437260;

	Sint8 result;

	__asm
	{
		push[volofs]
		push[pri]
		push[id]
		mov esi, [tone]
		call fptr
		add esp, 12
		mov result, al
	}

	return result;
}

/* Play an indefinitely looping sound effect. Stop by using an SE_Stop function.

@param tone		:	sound effect number
@param id		:	sound source id
@param volofs	:	volume offset
*/
static Sint8 SE_CallLoop(Sint32 tone, const Void* id, Sint32 volofs)
{
	Int fptr = 0x00437360;

	Sint8 result;

	__asm
	{
		push[volofs]
		push[id]
		mov esi, [tone]
		call fptr
		add esp, 8
		mov result, al
	}

	return result;
}

/* Play a sound effect for a set amount of frames.

@param tone		:	sound effect number
@param id		:	sound source id
@param pri		:	sound priority
@param volofs	:	volume offset
@param timer	:	sound lifetime (in frames)
*/
static Sint8 SE_CallTimer(Sint32 tone, const Void* id, Sint32 pri, Sint32 volofs, Sint32 timer)
{
	Int fptr = 0x004374D0;

	Sint8 result;

	__asm
	{
		push[timer]
		push[volofs]
		push[pri]
		push[id]
		mov esi, [tone]
		call fptr
		add esp, 16
		mov result, al
	}

	return result;
}
static Sint8 SE_CallSCLoop(Sint32 tone, const Void* id, Sint32 pri, Sint32 volofs, Sint32 sctimer)
{
	Int fptr = 0x00437640;

	Sint8 result;

	__asm
	{
		push[sctimer]
		push[volofs]
		push[pri]
		push[id]
		mov eax, [tone]
		call fptr
		add esp, 16
		mov result, al
	}

	return result;
}


/* Play a sound effect in 3D space once

@param tone		:	sound effect number
@param id		:	sound source id
@param volofs	:	volume offset
@param pPos		:	position in 3D space
*/
static Sint8 SE_CallV2(Sint32 tone, const Void* id, Sint32 pri, Sint32 volofs, const NJS_POINT3* pPos)
{
	Int fptr = 0x004372E0;

	Sint8 result;

	__asm
	{
		push[volofs]
		push[pri]
		push[id]
		mov esi, [pPos]
		mov edi, [tone]
		call fptr
		add esp, 12
		mov result, al
	}

	return result;
}

/* Play an indefinitely looping sound effect in 3D space. Stop by using an SE_Stop function.

@param tone		:	sound effect number
@param id		:	sound source id
@param volofs	:	volume offset
@param pPos		:	position in 3D space
*/
static Sint8 SE_CallV2Loop(Sint32 tone, const Void* id, Sint32 volofs, const NJS_POINT3* pPos)
{
	Int fptr = 0x00437420;

	Sint8 result;

	__asm
	{
		push[volofs]
		mov edx, [id]
		mov esi, [pPos]
		mov edi, [tone]
		call fptr
		add esp, 4
		mov result, al
	}

	return result;
}

/* Play a sound effect in 3D space for a set amount of frames.

@param tone		:	sound effect number
@param id		:	sound source id
@param pri		:	sound priority
@param volofs	:	volume offset
@param timer	:	sound lifetime (in frames)
@param pPos		:	position in 3D space
*/
static Sint8 SE_CallV2Timer(Sint32 tone, const Void* id, Sint32 pri, Sint32 volofs, Sint32 timer, const NJS_POINT3* pPos)
{
	Int fptr = 0x00437590;

	Sint8 result;

	__asm
	{
		push[timer]
		push[volofs]
		push[pri]
		mov esi, [pPos]
		mov ebx, [id]
		mov edi, [tone]
		call fptr
		add esp, 12
		mov result, al
	}

	return result;
}
static Sint8 SE_CallV2SCLoop(Sint32 tone, const Void* id, Sint32 pri, Sint32 volofs, Sint32 sctimer, const NJS_POINT3* pPos)
{
	Int fptr = 0x00437710;

	Sint8 result;

	__asm
	{
		push[sctimer]
		push[volofs]
		push[pri]
		mov esi, [pPos]
		mov ebx, [id]
		mov edi, [tone]
		call fptr
		add esp, 12
		mov result, al
	}

	return result;
}

FunctionPointer(Sint8, SE_CallRing, (Sint8 pnum), 0x004377D0);
static Sint8 SE_CallEvent(Sint32 tone)
{
	Int fptr = 0x00437960;

	Sint8 result;

	__asm
	{
		mov esi, [tone]
		call fptr
		mov result, al
	}

	return result;
}

//***** modify sound *****//

static Void SE_ChangeVolume(Sint32 tone, const Void* id, Sint32 volofs)
{
	Int fptr = 0x00437F60;

	__asm
	{
		mov edx, [volofs]
		mov edi, [id]
		mov esi, [tone]
		call fptr
	}
}
static Void SE_ChangePan(Sint32 tone, const Void* id, Sint32 pan)
{
	Int fptr = 0x00437FB0;

	__asm
	{
		mov edx, [pan]
		mov edi, [id]
		mov esi, [tone]
		call fptr
	}
}
static Void SE_ChangePitch(Sint32 tone, const Void* id, Sint32 pitch)
{
	Int fptr = 0x00438000;

	__asm
	{
		mov edx, [pitch]
		mov edi, [id]
		mov esi, [tone]
		call fptr
	}
}


static Void SE_CalcPan(Sint32 tone, const Void* id)
{
	Int fptr = 0x00438050;

	__asm
	{
		mov edx, [id]
		mov esi, [tone]
		call fptr
	}
}
static Void SE_CalcPitch(Sint32 tone, const Void* id, NJS_POINT3* pPos)
{
	Int fptr = 0x00438050;

	__asm
	{
		mov ecx, [pPos]
		mov edx, [id]
		mov esi, [tone]
		call fptr
	}
}

//***** stop sound *****//

// Stop all sound effects
VoidFunc(SE_StopAll, 0x00437E90);

/* Stop a sound effect

@param tone		:	sound effect number
@param id		:	sound source id
*/
static Void SE_Stop(Sint32 tone, const Void* id)
{
	Int fptr = 0x00437E50;

	__asm
	{
		mov edx, [id]
		mov esi, [tone]
		call fptr
	}
}

/* Stop a sound effect by tone

@param tone		:	sound effect number
*/
static Void SE_StopTone(Sint32 tone)
{
	Int fptr = 0x00437DD0;

	__asm
	{
		mov edx, [tone]
		call fptr
	}
}

/* Stop a sound effect by ID

@param id		:	sound source id
*/
static Void SE_StopID(const Void* id)
{
	Int fptr = 0x00437E10;

	__asm
	{
		mov edx, [id]
		call fptr
	}
}

static Void SE_LoadSEEntry(const char* fname, SE_ENTRY* pList)
{
	Int fptr = 0x004355A0;

	__asm
	{
		push[pList]
		mov esi, [fname]
		call fptr
		add esp, 4
	}
}

ThiscallFunctionPointer(Sint32, MLTLoadFile, (const char* filename), 0x00435880);
FunctionPointer(Void, MPBLoadFile, (const char* filename), 0x00435C00);

#pragma endregion

#pragma region pathctrl

/* Create a list of paths

@param pPath	:	list of paths (must end with a null entry)
*/
FunctionPointer(Sint32, CreatePathList, (PATH_TAG** pPath), 0x00490110);

FunctionPointer(Void, PathAutoRun, (task* tp), 0x00497B50); // Auto running function for paths
FunctionPointer(Void, PathSpiral, (task* tp), 0x004981C0); // Used in the Radical Highway corkscrew
FunctionPointer(Void, PathGrindRail, (task* tp), 0x004980C0); // Grinding function for paths
FunctionPointer(Void, PathHandRail, (task* tp), 0x00498140); // Used in Crazy Gadget and Cannon's Core

#pragma endregion

#pragma region land

FunctionPointer(Sint32, CreateLandManager, (OBJ_LANDTABLE* pOLT), 0x0047BD30);
VoidFunc(FreeLandManager, 0x0047C0F0);

/* Load a landtable with Ginja objects.

@param pOLT	:	ginja landtable
*/
static Sint32 LoadGinjaLandTable(OBJ_LANDTABLE* pOLT)
{
	Int fptr = 0x0047BE10;

	__asm
	{
		mov eax, [pOLT]
		call fptr
	}
}

/* Inlined out of the PC build.
Load a landtable with Chunk objects.

@param pOLT	:	chunk landtable
*/
static Sint32 LoadCnkLandTable(OBJ_LANDTABLE* pOLT)
{
	boolLandTableGinja = FALSE;
	return CreateLandManager(pOLT);
}

#pragma endregion

#pragma region particlecore

static Void LoadParticleCore(OBJ_LANDTABLE* land, Int particle_count)
{
	Int fptr = 0x00492C70;

	__asm
	{
		mov ebx, [particle_count]
		push[land]
		call fptr
		add esp, 4
	}
}
FunctionPointer(Sint32, LoadLandTableAndParticleCore, (Int particle_count, OBJ_LANDTABLE* land), 0x004929D0);

VoidFunc(CreateParticleCore, 0x00491C40);
VoidFunc(FreeParticleCore, 0x00491C70);

/* Draw a Ginja object with a UV offset
@param object	: ginja object
@param u		: U offset
@param v		: V offset
*/
FunctionPointer(Void, UvScrollGjsObject, (GJS_OBJECT* object, Sint16 u, Sint16 v), 0x00493570);

/* Draw a Ginja model with a UV offset
@param model	: ginja model
@param u		: U offset
@param v		: V offset
*/
static Void UvScrollGjsModel(GJS_MODEL* model, Sint16 u, Sint16 v)
{
	Int fptr = 0x00493660;

	__asm
	{
		push[v]
		push[u]
		mov ebx, [model]
		call fptr
		add esp, 8
	}
}

/* Draw a Ginja model with a vertex color
@param model	: ginja model
@param color	: color in hexadecimal form
*/
static Void ColorGjsModel(GJS_MODEL* model, Uint32 color)
{
	Int fptr = 0x00493860;

	__asm
	{
		push[color]
		mov ebx, [model]
		call fptr
		add esp, 4
	}
}

/* Draw a Chunk model with a vertex color
@param model	: chunk object
@param color	: color in hexadecimal form
*/
static Void ColorChunkModel(NJS_CNK_MODEL* model, Uint32 color)
{
	Int fptr = 0x006BB450;

	__asm
	{
		mov eax, [color]
		mov esi, [model]

		call fptr
	}
}

#pragma endregion

#pragma region file_ctl

VoidFunc(fcLoadCameraFile, 0x00453A90);

static Void fcSetModuleInfo(fcModuleInfo* pInfo)
{
	Int fptr = 0x004549B0;

	__asm
	{
		mov eax, [pInfo]

		call fptr
	}
}

static Void fcLoadFileModule(const char* fcModuleName, Int useSubPrg)
{
	Int fptr = 0x004549C0;

	__asm
	{
		mov ecx, [useSubPrg]
		push[fcModuleName]

		call fptr

		add esp, 4
	}
}

VoidFunc(fcFreeFileModule, 0x00454CC0);

static Int LoadandDecompressPRS(const char* fname, Void* dst)
{
	Int fptr = 0x00454980;

	Int result;
	__asm
	{
		push dst
		mov eax, fname

		call fptr

		add esp, 4

		mov result, eax
	}
	return result;
}

#pragma endregion

#pragma region Boss

#pragma region BossGuardRobo

#pragma region GroboLib

FunctionPointer(Void, CreateBossGroboMSmokeC, (NJS_POINT3* pos, NJS_POINT3* scl), 0x005D6EA0);
FunctionPointer(Void, CreateBossGroboEBeamC, (NJS_POINT3* pos, NJS_POINT3* scl), 0x005D9AA0);
FunctionPointer(Void, CreateBossGroboEBomb, (NJS_POINT3* pos, Angle ang), 0x005D9E80);
static Void CreateBossGroboEHasira(NJS_POINT3* pos, Float unk1)
{
	Int fptr = 0x005DA4C0;

	__asm
	{
		push[unk1]
		mov ebx, [pos]

		call fptr
	}
}
static Void CreateBossGroboETorus(NJS_POINT3* pos, Float unk1)
{
	Int fptr = 0x005DA190;

	__asm
	{
		push[unk1]
		mov ebx, [pos]

		call fptr
	}
}

#pragma endregion

#pragma region BigFoot

TaskFunc(BossBigFootExec, 0x005CFE40);
TaskFunc(BossBigFootDisp, 0x005D0620);
TaskFunc(BossBigFootShad, 0x005D0B30);
TaskFunc(BossBigFootDest, 0x005CC640);
TaskFunc(CreateBossBigFoot, 0x005CC350);

#pragma endregion

#pragma region HotShot

TaskFunc(BossHotShotExec, 0x005CB2D0);
TaskFunc(BossHotShotDisp, 0x005CBB60);
TaskFunc(BossHotShotShad, 0x005CC110);
TaskFunc(BossHotShotDest, 0x005C7400);
TaskFunc(CreateBossHotShot, 0x005C7120);

#pragma endregion

#pragma region FlyingDog

TaskFunc(BossFlyingDogExec, 0x005D35E0);
TaskFunc(BossFlyingDogDisp, 0x005D40A0);
TaskFunc(BossFlyingDogShad, 0x005D4410);
TaskFunc(BossFlyingDogDest, 0x005D10B0);
TaskFunc(CreateBossFlyingDog, 0x005D0D70);

#pragma endregion

#pragma endregion

#pragma region BossBigBogy

FunctionPointer(Void, CreateBossBigBogy, (NJS_POINT3* pos, Angle angy, NJS_POINT3* scl), 0x0060B1E0);

#pragma endregion

#pragma region boss

static Void* GetBossWork(task* tp, Int move)
{
	Int fptr = 0x007619A0;

	Void* result;
	__asm
	{
		push[move]
		mov eax, tp

		call fptr
	}
	return result;
}

#pragma endregion

#pragma region boss_title

TaskFunc(BossTitleExec, 0x00762E00);
TaskFunc(BossTitleDest, 0x00762F30);

static Void CreateBossTitle(task* tp, bosstitle* pTitle)
{
	Int fptr = 0x00762FA0;

	__asm
	{
		push[pTitle]
		mov eax, [tp]

		call fptr
	}
}

#pragma endregion

#pragma endregion

#pragma region stage

VoidFunc(LoadHeader_stg07, 0x004D4C30);

#pragma endregion

#pragma region cart

VoidFunc(InitCart, 0x0061A3B0);
VoidFunc(FreeCart, 0x0061A917);
TaskFunc(ExecCart, 0x0061A390);

// Sets the current stats for CPUs in Kart Racing
VoidFunc(SetCPUStats, 0x0061FE20);
// Load the models for Kart Racing
VoidFunc(LoadKartModels, 0x0061FFE0);
// Load the textures for Kart Racing (and replace the models for the EX Karts)
VoidFunc(LoadKartTextures, 0x006200A0);

#pragma endregion

#pragma region Objects

#pragma region comobj

FunctionPointer(Void, DrawBlareSprite, (spriteblurinfo* info, blarespritewk* work, NJS_POINT3* pos), 0x006BC450);
FunctionPointer(blarespritewk*, InitBlareSprite, (spriteblurinfo* info, Sint32 nb), 0x006BBAE0);
FunctionPointer(Void, FreeBlareSprite, (spriteblurinfo* info, blarespritewk* work), 0x006BC4A0);

static Void DeadOut(task* tp)
{
	Int fptr = 0x00488DA0;

	__asm
	{
		mov eax, [tp]
		call fptr
	}
}

#pragma endregion

#pragma region ef_objlight

static Void SetLight(Int idx, lightData* pLight)
{
	Int fptr = 0x00486DE0;

	__asm
	{
		mov edx, [pLight]
		mov eax, [idx]

		call fptr
	}
}
static Void SetPlayerLight(Int player, Int lightIdx)
{
	Int fptr = 0x00486DE0;

	__asm
	{
		push[lightIdx]
		mov eax, [player]

		call fptr

		add esp, 4
	}
}

FunctionPointer(Void, SetDefaultLight, (Sint8 idx), 0x00486E20);
FunctionPointer(Void, SetDefaultPlayerLight, (Sint8 idx), 0x00486E10);

FastcallFunctionPointer(Sint32, lightLoadFile, (const char* fname), 0x006C3AE0);

#pragma endregion

#pragma region o_ring

static Void InitRingSparkleParticle(task* tp)
{
	Int fptr = 0x006C0EC0;

	__asm
	{
		mov eax, tp

		call fptr
	}
}

#pragma endregion

#pragma region o_messenger

static Sint32 LoadMessengerHintFile(const char* filename)
{
	Int fptr = 0x006BD650;

	__asm
	{
		mov eax, [filename]
		call fptr
	}
}
VoidFunc(FreeMessengerHintFile, 0x006BD5D0);

/* Show a hint.

@param pos		:	position to spawn Omochao
@param angy		:	angle to spawn Omochao
@param pnum		:	player for Omochao to focus on
@param hintIdx	:	index of hint in currently loaded file
@param hintType	:	type of hint (2 will spawn Omochao)
@param ptp		:	parent task

*/
static Void SetMsgrDmyTask(NJS_POINT3* pos, Angle angy, Int pnum, Int hintIdx, Int hintType, task* ptp)
{
	Int fptr = 0x006C0A90;

	__asm
	{
		push[hintIdx]
		push[pnum]
		mov eax, [hintType]
		mov ecx, [ptp]
		mov ebx, [pos]

		call fptr

		add esp, 8
	}
}

#pragma endregion

TaskFunc(Ring, 0x006C0F80);
TaskFunc(RingLinear, 0x006C5ED0);
TaskFunc(RingCircle, 0x006C6180);

TaskFunc(SpringA, 0x006C4480);
TaskFunc(SpringB, 0x006C4E90);
TaskFunc(ThreeSpring, 0x006D9310);
TaskFunc(BigJump, 0x006D7130);
TaskFunc(Kasoku, 0x006CFBF0);			// Dash Panel
TaskFunc(Savepoint, 0x006D99A0);		// Checkpoint
TaskFunc(Switch, 0x006DCDC0);

TaskFunc(ItemBox, 0x006C7C10);
TaskFunc(ItemBoxAir, 0x006C8EF0);
TaskFunc(ItemBoxBalloon, 0x006DB030);

TaskFunc(LevUpDai, 0x006D8540);			// Upgrade Platform

TaskFunc(GoalRing, 0x006C63C0);

TaskFunc(Emerald, 0x006D00C0);			// Emerald Shard

TaskFunc(Udreel, 0x006E5620);			// 

TaskFunc(Dynamite, 0x006DA720);

TaskFunc(Ori, 0x006D29F0);				// Metal Cage
TaskFunc(ContWood, 0x006CD7F0);			// Wooden GUN Crate
TaskFunc(ContIron, 0x006D63F0);			// Iron GUN Container
TaskFunc(ContChao, 0x006DE3B0);			// Chao Box
TaskFunc(ContWood_egg, 0x006FB200);		// Wooden Eggman Crate
TaskFunc(ContIron_egg, 0x006FBBA0);		// Iron Eggman Container
TaskFunc(SolidBox, 0x006E70B0);			// Indestructible GUN Box
TaskFunc(SolidBox_egg, 0x006FC330);		// Indestructible Eggman Box

TaskFunc(Rocket, 0x006D4EA0);
TaskFunc(RocketMissile, 0x006CE4C0);

TaskFunc(SchBox, 0x006E7F60);
TaskFunc(HintBox, 0x006E2700);

TaskFunc(Messenger, 0x006C0780);		// Omochao

TaskFunc(SSS, 0x006DE130);

TaskFunc(DummyObject, 0x006D34B0);

TaskFunc(LightSW, 0x006C9910);
TaskFunc(SoapSW, 0x006DAEB0);

TaskFunc(Skull, 0x006D4E30);
TaskFunc(Pskull, 0x006D4890);
TaskFunc(ChaoPipe, 0x006D95E0);

TaskFunc(Minimal, 0x0048ADE0);

TaskFunc(WSMMLS, 0x006EA1E0);

TaskFunc(StopLSD, 0x006DE270);			// StopLSD might mean Stop Light Speed Dash

TaskFunc(Knudai, 0x006E7480);			// Ancient Shrine
TaskFunc(KnudaiAshiba, 0x006E6680);		// Ancient Platform
TaskFunc(KnudaiWarphole, 0x006E2F00);	// Warphole from Ancient Shrine
TaskFunc(KnudaiDoor, 0x006E3F80);		// Ancient Door
TaskFunc(KnudaiItembox, 0x006E9350);	// Item Box summoned by Mystic Melody
TaskFunc(KnudaiRingL, 0x006E4830);		// Ring Line summoned by Mystic Melody
TaskFunc(KnudaiRingC, 0x006E4FB0);		// Ring Circle summoned by Mystic Melody
TaskFunc(KnudaiSpringA, 0x006E94C0);	// Spring summoned by Mystic Melody
TaskFunc(KnudaiSpringB, 0x006E9510);	// SpringB summoned by Mystic Melody

TaskFunc(Sphere, 0x006E5400);
TaskFunc(Cylinder, 0x006E5470);
TaskFunc(Cube, 0x006E54E0);
TaskFunc(Wall, 0x006E5550);
TaskFunc(Circle, 0x006E55C0);

TaskFunc(ModMod, 0x005F5580);

TaskFunc(EffectObj0, 0x006C5570);
TaskFunc(EffectLensF0, 0x006C75C0);

TaskFunc(Bunchin, 0x006DBB90);			// Crushing Weight
TaskFunc(IronBall2, 0x006D3C00);		// Spinning Iron Balls

TaskFunc(BigTheCat, 0x004F61E0);

TaskFunc(Hammer_stg13, 0x005EA9C0);

TaskFunc(Toge, 0x005DC580);				// Green Hill Spikes

#pragma region enemy

TaskFunc(EnemyKumi, 0x00501530);		// GUN Beetle
TaskFunc(EnemyAI, 0x004FF990);			// GUN Hunter
TaskFunc(EnemyPath, 0x00505C20);		// GUN Gun Wing Beetle or GUN Sky Hawk
TaskFunc(EnemyGold, 0x00506510);		// Golden GUN Beetle
TaskFunc(EnemyShouko, 0x004F9F00);		// GUN Blue Eagle
TaskFunc(EnemySWShouko, 0x004FA070);	// GUN Blue Eagle (Shaded)
TaskFunc(EnemyKyoko, 0x004FC700);		// GUN Hawk
TaskFunc(EnemyNamie, 0x004F8F90);		// GUN Hornet
TaskFunc(EnemyAkahige, 0x004FC700);		// GUN Phoenix
TaskFunc(EnemyEmi, 0x004FDD00);			// GUN Rhino

TaskFunc(EnemyE1000, 0x0050D790);		// Eggman E-1000
TaskFunc(EnemyUnidu, 0x0050F150);		// Eggman Unidu
TaskFunc(EnemySaru, 0x0050E4D0);		// Eggman Ukiki
TaskFunc(EnemyBeeton, 0x007A21C0);		// Eggman Buzz Bomber
TaskFunc(EnemyBatabata, 0x007A1600);	// Eggman Chopper

TaskFunc(EnemyChaos, 0x0050A850);		// Artificial Chaos
TaskFunc(EnemyPathChaos, 0x0050C3F0);	// Flying Artificial Chaos

TaskFunc(EnemyGhost, 0x00506510);		// Boo

#pragma endregion

#pragma endregion

#pragma endregion

#pragma region Chao World

FunctionPointer(Void*, AL_GetOdekakeCoverModel, (), 0x0041DFB0);

#pragma endregion

#endif // !SA2MODLOADER_FUNCTIONS_H
