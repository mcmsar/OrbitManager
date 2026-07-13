#ifndef __EMSEXTMSG_H__
#define __EMSEXTMSG_H__

#include "unknwn.h"
#include "EMSTYPEX.H"
#include "EMSTIME.H"

// Orbit Vector
typedef struct tagMeoOrbitVector
{
	EMSCOORDD		vectorPosVel;
	unsigned long	ulSatID;
	unsigned long	ulOrbNum;
	EMSTIMEFIELDS	tmfldsDate;
} HGTMEOORBITVECTOR;

#endif
